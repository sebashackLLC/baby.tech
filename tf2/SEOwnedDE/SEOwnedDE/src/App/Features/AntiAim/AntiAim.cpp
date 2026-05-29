#include "AntiAim.h"
#include "../CFG.h"

// ──────────────────────────────────────────────────────────────────────────────
//  Helpers
// ──────────────────────────────────────────────────────────────────────────────

float CAntiAim::NormalizeAngle(float ang) const
{
	while (ang > 180.f)  ang -= 360.f;
	while (ang < -180.f) ang += 360.f;
	return ang;
}

bool CAntiAim::ShouldRun(CUserCmd* pCmd, C_TFPlayer* pLocal) const
{
	if (!CFG::AntiAim_Active)
		return false;

	if (G::bFiring || (pCmd->buttons & IN_ATTACK && G::bCanPrimaryAttack))
		return false;

	if (!pLocal || pLocal->deadflag())
		return false;

	if (pLocal->InCond(TF_COND_TAUNTING)
		|| pLocal->InCond(TF_COND_HALLOWEEN_KART)
		|| pLocal->InCond(TF_COND_HALLOWEEN_GHOST_MODE))
		return false;

	if (I::EngineVGui->IsGameUIVisible() || I::MatSystemSurface->IsCursorVisible())
		return false;

	if (SDKUtils::BInEndOfMatch())
		return false;

	// Key gating
	if (CFG::AntiAim_On_Key && !H::Input->IsDown(CFG::AntiAim_Key))
		return false;

	return true;
}

// ──────────────────────────────────────────────────────────────────────────────
//  Pitch
// ──────────────────────────────────────────────────────────────────────────────

void CAntiAim::Pitch(CUserCmd* pCmd, C_TFPlayer* pLocal)
{
	if (CFG::AntiAim_Pitch_Disabled)
		return;

	switch (CFG::AntiAim_Pitch)
	{
		default:
		case 0: // Off – leave pitch alone
			break;

		case 1: // Up (-89)
			pCmd->viewangles.x = -89.f;
			break;

		case 2: // Down (+89)
			pCmd->viewangles.x = 89.f;
			break;

		case 3: // Zero
			pCmd->viewangles.x = 0.f;
			break;

		case 4: // Jitter (flip each sent packet)
		{
			static bool bFlip = false;
			pCmd->viewangles.x = bFlip ? -89.f : 89.f;
			bFlip = !bFlip;
			break;
		}
	}
}

// ──────────────────────────────────────────────────────────────────────────────
//  Yaw
// ──────────────────────────────────────────────────────────────────────────────

void CAntiAim::Yaw(CUserCmd* pCmd, bool* pSendPacket, C_TFPlayer* pLocal)
{
	// ─── Spin state ───────────────────────────────────────────────────────────
	static float flRealSpin = 0.f;
	static float flFakeSpin = 0.f;

	// Clamp
	flRealSpin = NormalizeAngle(flRealSpin);
	flFakeSpin = NormalizeAngle(flFakeSpin);

	// ─── Choke every other tick to produce desync ────────────────────────────
	// Only choke if fake yaw is not disabled (yaw != 0 and fake yaw != same real)
	if (CFG::AntiAim_Yaw_Fake != 0 || CFG::AntiAim_Yaw_Real != 0)
	{
		static int nChokeTick = 0;
		nChokeTick++;

		if (nChokeTick % 2 == 0)
		{
			*pSendPacket = false; // Choke this tick → sends fake angle
		}
		else
		{
			*pSendPacket = true; // Send this tick → sends real angle
		}
	}

	// Determine if we are currently sending a real packet or choking (fake)
	bool bChoking = !(*pSendPacket);

	// ─── Real angles (sent packets) ───────────────────────────────────────────
	if (!bChoking)
	{
		switch (CFG::AntiAim_Yaw_Real)
		{
			default:
			case 0: // Backwards
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + 180.f);
				break;

			case 1: // Left
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + 90.f);
				break;

			case 2: // Right
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y - 90.f);
				break;

			case 3: // Spin
				flRealSpin += CFG::AntiAim_Spin_Speed;
				pCmd->viewangles.y = flRealSpin;
				break;

			case 4: // Jitter (flip ±90 each tick)
			{
				static bool bSide = false;
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + (bSide ? 90.f : -90.f));
				bSide = !bSide;
				break;
			}

			case 5: // Static offset
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + CFG::AntiAim_Yaw_Real_Offset);
				break;
		}
	}
	// ─── Fake angles (choked packets) ────────────────────────────────────────
	else
	{
		switch (CFG::AntiAim_Yaw_Fake)
		{
			default:
			case 0: // Mirror (180 offset from real → looks like real)
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + 180.f);
				break;

			case 1: // Left
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + 90.f);
				break;

			case 2: // Right
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y - 90.f);
				break;

			case 3: // Spin
				flFakeSpin += CFG::AntiAim_Spin_Speed;
				pCmd->viewangles.y = flFakeSpin;
				break;

			case 4: // Jitter
			{
				static bool bFakeSide = false;
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + (bFakeSide ? 90.f : -90.f));
				bFakeSide = !bFakeSide;
				break;
			}

			case 5: // Static offset
				pCmd->viewangles.y = NormalizeAngle(pCmd->viewangles.y + CFG::AntiAim_Yaw_Fake_Offset);
				break;
		}
	}
}

// ──────────────────────────────────────────────────────────────────────────────
//  Run
// ──────────────────────────────────────────────────────────────────────────────

void CAntiAim::Run(CUserCmd* pCmd, bool* pSendPacket)
{
	auto pLocal = H::Entities->GetLocal();
	if (!ShouldRun(pCmd, pLocal))
		return;

	Vec3 vOldAngles = pCmd->viewangles;

	Pitch(pCmd, pLocal);
	Yaw(pCmd, pSendPacket, pLocal);

	Vec3 vNewAngles = pCmd->viewangles;
	pCmd->viewangles = vOldAngles;
	H::AimUtils->FixMovement(pCmd, vNewAngles);
	pCmd->viewangles = vNewAngles;

	if (*pSendPacket)
		G::vRealAngles = pCmd->viewangles;
	else
		G::vFakeAngles = pCmd->viewangles;

	// Mark that angles were modified without the player seeing them
	G::bSilentAngles = true;
}
