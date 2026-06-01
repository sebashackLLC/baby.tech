#include "../../SDK/SDK.h"

#include "../Features/CFG.h"

#include "../Features/Aimbot/Aimbot.h"
#include "../Features/EnginePrediction/EnginePrediction.h"
#include "../Features/Misc/Misc.h"
#include "../Features/RapidFire/RapidFire.h"
#include "../Features/Triggerbot/Triggerbot.h"
#include "../Features/Triggerbot/AutoVaccinator/AutoVaccinator.h"
#include "../Features/SeedPred/SeedPred.h"
#include "../Features/StickyJump/StickyJump.h"
#include "../Features/Crits/Crits.h"
#include "../Features/LegitBot/LegitBot.h"
#include "../Features/AntiAim/AntiAim.h"
#include "../Features/Chat/ChatSpammer.h"
#include "../Features/MovementRecorder/MovementRecorder.h"

MAKE_HOOK(ClientModeShared_CreateMove, Memory::GetVFunc(I::ClientModeShared, 21), bool, __fastcall,
	CClientModeShared* ecx, float flInputSampleTime, CUserCmd* pCmd)
{
	// Ping notifier on join
	if (CFG::Visuals_Chat_Ping_Notifier)
	{
		static bool bLevelJoined = false;
		static int nJoinedTick = 0;
		static bool bPingNotified = false;

		if (I::EngineClient->IsInGame())
		{
			if (!bLevelJoined)
			{
				bLevelJoined = true;
				nJoinedTick = I::GlobalVars->tickcount;
				bPingNotified = false;
			}

			if (!bPingNotified)
			{
				float flLatency = SDKUtils::GetLatency();
				if (I::GlobalVars->tickcount - nJoinedTick > 150 && flLatency > 0.f)
				{
					int nPing = static_cast<int>(flLatency * 1000.f);

					std::string pingColor = "2ECC71FF"; // Default Green
					if (nPing >= 150)
					{
						pingColor = "E74C3CFF"; // Red
					}
					else if (nPing >= 80)
					{
						pingColor = "F1C40FFF"; // Yellow
					}

					if (I::ClientModeShared && I::ClientModeShared->m_pChatElement)
					{
						std::string msg = std::format("\x8{}[baby]\x1 Your current ping: \x8{}{:d}ms.", "00E5FFFF", pingColor, nPing);
						I::ClientModeShared->m_pChatElement->ChatPrintf(0, msg.c_str());
					}
					bPingNotified = true;
				}
			}
		}
		else
		{
			bLevelJoined = false;
			bPingNotified = false;
		}
	}

	G::bSilentAngles = false;
	G::bPSilentAngles = false;
	G::bFiring = false;

	if (!pCmd || !pCmd->command_number)
	{
		return CALL_ORIGINAL(ecx, flInputSampleTime, pCmd);
	}

	I::Prediction->Update
	(
		I::ClientState->m_nDeltaTick,
		I::ClientState->m_nDeltaTick > 0,
		I::ClientState->last_command_ack,
		I::ClientState->lastoutgoingcommand + I::ClientState->chokedcommands
	);

	F::AutoVaccinator->PreventReload(pCmd);

	F::MovementRecorder->RunReplay(pCmd);

	if (F::MovementRecorder->IsReplaying())
	{
		F::EnginePrediction->Start(pCmd);
		F::EnginePrediction->End();

		G::nOldButtons = pCmd->buttons;
		G::vUserCmdAngles = pCmd->viewangles;

		return false;
	}

	if (F::RapidFire->ShouldExitCreateMove(pCmd))
	{
		F::Crits->Run(pCmd);

		return F::RapidFire->GetShiftSilentAngles() ? false : CALL_ORIGINAL(ecx, flInputSampleTime, pCmd);
	}

	if (Shifting::bRecharging)
	{
		if (pCmd->buttons & IN_JUMP)
		{
			pCmd->buttons &= ~IN_JUMP;
		}

		return CALL_ORIGINAL(ecx, flInputSampleTime, pCmd);
	}
	static uintptr_t nSendPacketOffset = 0x128; // Default fallback
	static bool bOffsetFound = false;

	if (!bOffsetFound)
	{
		static uintptr_t candidates[64];
		static size_t candidateCount = 0;
		static size_t currentCandidateIndex = 0;
		static uintptr_t lastTestedOffset = 0;
		static int lastChokedCount = 0;

		int currentChoked = I::ClientState->chokedcommands;

		if (lastTestedOffset != 0)
		{
			if (currentChoked > lastChokedCount)
			{
				nSendPacketOffset = lastTestedOffset;
				bOffsetFound = true;
			}
			lastTestedOffset = 0;
		}

		if (!bOffsetFound)
		{
			if (candidateCount == 0)
			{
				uintptr_t stackBase = uintptr_t(_AddressOfReturnAddress());
				for (uintptr_t off = 0x100; off <= 0x1A0; off += 1)
				{
					bool* ptr = reinterpret_cast<bool*>(stackBase + off);
					if (*ptr == true)
					{
						if (candidateCount < 64)
						{
							candidates[candidateCount++] = off;
						}
					}
				}
			}

			if (currentCandidateIndex < candidateCount)
			{
				uintptr_t testingOffset = candidates[currentCandidateIndex];
				lastTestedOffset = testingOffset;
				lastChokedCount = currentChoked;

				bool* ptr = reinterpret_cast<bool*>(uintptr_t(_AddressOfReturnAddress()) + testingOffset);
				*ptr = false;

				currentCandidateIndex++;
			}
			else
			{
				bOffsetFound = true;
			}
		}
	}

	bool* pSendPacket = reinterpret_cast<bool*>(uintptr_t(_AddressOfReturnAddress()) + nSendPacketOffset);

	Vec3 vOldAngles = pCmd->viewangles;
	float flOldSide = pCmd->sidemove;
	float flOldForward = pCmd->forwardmove;

	if (auto pLocal = H::Entities->GetLocal())
	{
		if (auto pWeapon = H::Entities->GetWeapon())
		{
			//TODO?: do we really need to cache these?
			G::bCanPrimaryAttack = pWeapon->CanPrimaryAttack(pLocal);
			G::bCanSecondaryAttack = pWeapon->CanSecondaryAttack(pLocal);
			G::bCanHeadshot = pWeapon->CanHeadShot(pLocal);
		}
	}

	//nTicksSinceCanFire
	{
		static bool bOldCanFire = G::bCanPrimaryAttack;

		if (G::bCanPrimaryAttack != bOldCanFire)
		{
			G::nTicksSinceCanFire = 0;
			bOldCanFire = G::bCanPrimaryAttack;
		}

		else
		{
			if (G::bCanPrimaryAttack)
				G::nTicksSinceCanFire++;

			else G::nTicksSinceCanFire = 0;
		}
	}

	F::Misc->Bunnyhop(pCmd);
	F::Misc->AutoStrafer(pCmd);
	F::Misc->FastStop(pCmd);
	F::Misc->NoiseMakerSpam();
	F::Misc->AutoRocketJump(pCmd);
	F::Misc->AutoDisguise(pCmd);
	F::Misc->MovementLock(pCmd);
	F::Misc->MvmInstaRespawn();
	F::ChatSpammer->Run();

	F::EnginePrediction->Start(pCmd);
	{
		if (CFG::Misc_Choke_On_Bhop && CFG::Misc_Bunnyhop)
		{
			if (C_TFPlayer* const local{ H::Entities->GetLocal() })
			{
				if ((local->m_fFlags() & FL_ONGROUND) && !(F::EnginePrediction->flags & FL_ONGROUND))
				{
					*pSendPacket = false;
				}
			}
		}

		F::Misc->AutoMedigun(pCmd);
		F::Aimbot->Run(pCmd);
		F::Triggerbot->Run(pCmd);
		F::LegitBot->Run(pCmd);
	}
	F::EnginePrediction->End();

	F::AntiAim->Run(pCmd, pSendPacket);

	F::SeedPred->AdjustAngles(pCmd);
	F::StickyJump->Run(pCmd);

	F::Crits->Run(pCmd);

	//nTicksTargetSame
	{
		static int nOldTargetIndex = G::nTargetIndexEarly;

		if (G::nTargetIndexEarly != nOldTargetIndex)
		{
			G::nTicksTargetSame = 0;
			nOldTargetIndex = G::nTargetIndexEarly;
		}

		else
		{
			G::nTicksTargetSame++;
		}

		if (G::nTargetIndexEarly <= 1)
			G::nTicksTargetSame = 0;
	}

	/* Taunt Slide */
	if (CFG::Misc_Taunt_Slide)
	{
		if (auto pLocal = H::Entities->GetLocal())
		{
			if (pLocal->InCond(TF_COND_TAUNTING) && pLocal->m_bAllowMoveDuringTaunt())
			{
				static float flYaw = pCmd->viewangles.y;

				if (H::Input->IsDown(CFG::Misc_Taunt_Spin_Key) && fabsf(CFG::Misc_Taunt_Spin_Speed))
				{
					float yaw{ CFG::Misc_Taunt_Spin_Speed };

					if (CFG::Misc_Taunt_Spin_Sine)
					{
						yaw = sinf(I::GlobalVars->curtime) * CFG::Misc_Taunt_Spin_Speed;
					}

					flYaw -= yaw;
					flYaw = Math::NormalizeAngle(flYaw);

					pCmd->viewangles.y = flYaw;
				}

				else
				{
					flYaw = pCmd->viewangles.y;
				}

				if (CFG::Misc_Taunt_Slide_Control)
					pCmd->viewangles.x = (pCmd->buttons & IN_BACK) ? 91.0f : (pCmd->buttons & IN_FORWARD) ? 0.0f : 90.0f;

				G::bSilentAngles = true;
			}
		}
	}

	/* Warp */
	if (CFG::Exploits_Warp_Exploit && CFG::Exploits_Warp_Mode == 1 && Shifting::bShiftingWarp)
	{
		if (auto pLocal = H::Entities->GetLocal())
		{
			if (CFG::Exploits_Warp_Exploit == 1)
			{
				if (Shifting::nAvailableTicks <= (MAX_COMMANDS - 1))
				{
					Vec3 vAngle = {};
					Math::VectorAngles(pLocal->m_vecVelocity(), vAngle);
					pCmd->viewangles.x = 90.0f;
					pCmd->viewangles.y = vAngle.y;
					G::bSilentAngles = true;
					pCmd->sidemove = pCmd->forwardmove = 0;
				}
			}

			if (CFG::Exploits_Warp_Exploit == 2)
			{
				if (Shifting::nAvailableTicks <= 1)
				{
					Vec3 vAngle = {};
					Math::VectorAngles(pLocal->m_vecVelocity(), vAngle);
					pCmd->viewangles.x = 90.0f;
					pCmd->viewangles.y = vAngle.y;
					G::bSilentAngles = true;
					pCmd->sidemove = pCmd->forwardmove = 0;
				}
			}
		}
	}

	//pSilent
	{
		static bool bWasSet = false;

		if (G::bPSilentAngles)
		{
			*pSendPacket = false;
			bWasSet = true;
		}

		else
		{
			if (bWasSet)
			{
				*pSendPacket = true;
				pCmd->viewangles = vOldAngles;
				pCmd->sidemove = flOldSide;
				pCmd->forwardmove = flOldForward;
				bWasSet = false;
			}
		}
	}

	// Don't choke too much
	if (I::ClientState->chokedcommands > 22)
	{
		*pSendPacket = true;
	}

	F::RapidFire->Run(pCmd, pSendPacket);

	G::nOldButtons = pCmd->buttons;
	G::vUserCmdAngles = pCmd->viewangles;

	F::MovementRecorder->RunRecord(pCmd);

	return (G::bSilentAngles || G::bPSilentAngles) ? false : CALL_ORIGINAL(ecx, flInputSampleTime, pCmd);
}
