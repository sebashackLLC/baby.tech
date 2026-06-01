#include "LegitBot.h"
#include "../CFG.h"
#include "../Aimbot/AimbotProjectile/AimbotProjectile.h"

struct LegitBotSettings {
	bool Active = false;
	int Hitbox = 0;
	float FOV = 10.0f;
	float ReactionTime = 0.0f;
	float Smoothing_X = 10.0f;
	float Smoothing_Y = 10.0f;
	float Jitter = 0.0f;
	bool AutoShoot = false;
	bool IgnoreInvisible = false;
	bool Triggerbot = false;
	float Triggerbot_Delay = 0.0f;
	bool Backtrack = false;
	float Backtrack_Time = 200.0f;
	bool AutoCharge = false;
};

LegitBotSettings GetSettings(int iClass) {
	switch (iClass) {
		case TF_CLASS_SCOUT: return { CFG::LegitBot_Scout_Active, CFG::LegitBot_Scout_Hitbox, CFG::LegitBot_Scout_FOV, CFG::LegitBot_Scout_ReactionTime, CFG::LegitBot_Scout_Smoothing_X, CFG::LegitBot_Scout_Smoothing_Y, CFG::LegitBot_Scout_Jitter, CFG::LegitBot_Scout_AutoShoot, CFG::LegitBot_Scout_IgnoreInvisible, CFG::LegitBot_Scout_Triggerbot, CFG::LegitBot_Scout_Triggerbot_Delay, CFG::LegitBot_Scout_Backtrack, CFG::LegitBot_Scout_Backtrack_Time, CFG::LegitBot_Scout_AutoCharge };
		case TF_CLASS_SNIPER: return { CFG::LegitBot_Sniper_Active, CFG::LegitBot_Sniper_Hitbox, CFG::LegitBot_Sniper_FOV, CFG::LegitBot_Sniper_ReactionTime, CFG::LegitBot_Sniper_Smoothing_X, CFG::LegitBot_Sniper_Smoothing_Y, CFG::LegitBot_Sniper_Jitter, CFG::LegitBot_Sniper_AutoShoot, CFG::LegitBot_Sniper_IgnoreInvisible, CFG::LegitBot_Sniper_Triggerbot, CFG::LegitBot_Sniper_Triggerbot_Delay, CFG::LegitBot_Sniper_Backtrack, CFG::LegitBot_Sniper_Backtrack_Time, CFG::LegitBot_Sniper_AutoCharge };
		case TF_CLASS_SOLDIER: return { CFG::LegitBot_Soldier_Active, CFG::LegitBot_Soldier_Hitbox, CFG::LegitBot_Soldier_FOV, CFG::LegitBot_Soldier_ReactionTime, CFG::LegitBot_Soldier_Smoothing_X, CFG::LegitBot_Soldier_Smoothing_Y, CFG::LegitBot_Soldier_Jitter, CFG::LegitBot_Soldier_AutoShoot, CFG::LegitBot_Soldier_IgnoreInvisible, CFG::LegitBot_Soldier_Triggerbot, CFG::LegitBot_Soldier_Triggerbot_Delay, CFG::LegitBot_Soldier_Backtrack, CFG::LegitBot_Soldier_Backtrack_Time, CFG::LegitBot_Soldier_AutoCharge };
		case TF_CLASS_DEMOMAN: return { CFG::LegitBot_Demoman_Active, CFG::LegitBot_Demoman_Hitbox, CFG::LegitBot_Demoman_FOV, CFG::LegitBot_Demoman_ReactionTime, CFG::LegitBot_Demoman_Smoothing_X, CFG::LegitBot_Demoman_Smoothing_Y, CFG::LegitBot_Demoman_Jitter, CFG::LegitBot_Demoman_AutoShoot, CFG::LegitBot_Demoman_IgnoreInvisible, CFG::LegitBot_Demoman_Triggerbot, CFG::LegitBot_Demoman_Triggerbot_Delay, CFG::LegitBot_Demoman_Backtrack, CFG::LegitBot_Demoman_Backtrack_Time, CFG::LegitBot_Demoman_AutoCharge };
		case TF_CLASS_MEDIC: return { CFG::LegitBot_Medic_Active, CFG::LegitBot_Medic_Hitbox, CFG::LegitBot_Medic_FOV, CFG::LegitBot_Medic_ReactionTime, CFG::LegitBot_Medic_Smoothing_X, CFG::LegitBot_Medic_Smoothing_Y, CFG::LegitBot_Medic_Jitter, CFG::LegitBot_Medic_AutoShoot, CFG::LegitBot_Medic_IgnoreInvisible, CFG::LegitBot_Medic_Triggerbot, CFG::LegitBot_Medic_Triggerbot_Delay, CFG::LegitBot_Medic_Backtrack, CFG::LegitBot_Medic_Backtrack_Time, CFG::LegitBot_Medic_AutoCharge };
		case TF_CLASS_HEAVYWEAPONS: return { CFG::LegitBot_Heavy_Active, CFG::LegitBot_Heavy_Hitbox, CFG::LegitBot_Heavy_FOV, CFG::LegitBot_Heavy_ReactionTime, CFG::LegitBot_Heavy_Smoothing_X, CFG::LegitBot_Heavy_Smoothing_Y, CFG::LegitBot_Heavy_Jitter, CFG::LegitBot_Heavy_AutoShoot, CFG::LegitBot_Heavy_IgnoreInvisible, CFG::LegitBot_Heavy_Triggerbot, CFG::LegitBot_Heavy_Triggerbot_Delay, CFG::LegitBot_Heavy_Backtrack, CFG::LegitBot_Heavy_Backtrack_Time, CFG::LegitBot_Heavy_AutoCharge };
		case TF_CLASS_PYRO: return { CFG::LegitBot_Pyro_Active, CFG::LegitBot_Pyro_Hitbox, CFG::LegitBot_Pyro_FOV, CFG::LegitBot_Pyro_ReactionTime, CFG::LegitBot_Pyro_Smoothing_X, CFG::LegitBot_Pyro_Smoothing_Y, CFG::LegitBot_Pyro_Jitter, CFG::LegitBot_Pyro_AutoShoot, CFG::LegitBot_Pyro_IgnoreInvisible, CFG::LegitBot_Pyro_Triggerbot, CFG::LegitBot_Pyro_Triggerbot_Delay, CFG::LegitBot_Pyro_Backtrack, CFG::LegitBot_Pyro_Backtrack_Time, CFG::LegitBot_Pyro_AutoCharge };
		case TF_CLASS_SPY: return { CFG::LegitBot_Spy_Active, CFG::LegitBot_Spy_Hitbox, CFG::LegitBot_Spy_FOV, CFG::LegitBot_Spy_ReactionTime, CFG::LegitBot_Spy_Smoothing_X, CFG::LegitBot_Spy_Smoothing_Y, CFG::LegitBot_Spy_Jitter, CFG::LegitBot_Spy_AutoShoot, CFG::LegitBot_Spy_IgnoreInvisible, CFG::LegitBot_Spy_Triggerbot, CFG::LegitBot_Spy_Triggerbot_Delay, CFG::LegitBot_Spy_Backtrack, CFG::LegitBot_Spy_Backtrack_Time, CFG::LegitBot_Spy_AutoCharge };
		case TF_CLASS_ENGINEER: return { CFG::LegitBot_Engineer_Active, CFG::LegitBot_Engineer_Hitbox, CFG::LegitBot_Engineer_FOV, CFG::LegitBot_Engineer_ReactionTime, CFG::LegitBot_Engineer_Smoothing_X, CFG::LegitBot_Engineer_Smoothing_Y, CFG::LegitBot_Engineer_Jitter, CFG::LegitBot_Engineer_AutoShoot, CFG::LegitBot_Engineer_IgnoreInvisible, CFG::LegitBot_Engineer_Triggerbot, CFG::LegitBot_Engineer_Triggerbot_Delay, CFG::LegitBot_Engineer_Backtrack, CFG::LegitBot_Engineer_Backtrack_Time, CFG::LegitBot_Engineer_AutoCharge };
		default: return {};
	}
}

void CLegitBot::Run(CUserCmd* pCmd)
{
	auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->m_lifeState() != 0)
		return;

	auto settings = GetSettings(pLocal->m_iClass());
	if (!settings.Active)
		return;

	auto pWeapon = H::Entities->GetWeapon();
	if (!pWeapon)
		return;

	if (settings.Triggerbot)
	{
		if (CFG::LegitBot_Triggerbot_Key == 0 || H::Input->IsDown(CFG::LegitBot_Triggerbot_Key))
		{
			Triggerbot(pCmd, pLocal);
		}
		else
		{
			m_nHoveredEntity = 0;
		}
	}
	else
	{
		m_nHoveredEntity = 0;
	}

	m_pLagRecord = nullptr;
	m_flSimulationTime = 0.0f;

	auto pTarget = GetBestTarget(pLocal, pCmd);
	if (pTarget)
	{
		Aim(pCmd, pLocal, pTarget);
	}
}

C_TFPlayer* CLegitBot::GetBestTarget(C_TFPlayer* pLocal, CUserCmd* pCmd)
{
	auto settings = GetSettings(pLocal->m_iClass());

	C_TFPlayer* pBestTarget = nullptr;
	float flBestFOV = settings.FOV;

	auto pWeapon = H::Entities->GetWeapon();
	if (!pWeapon)
		return nullptr;

	bool bIsProjectile = F::AimbotProjectile->GetProjectileInfo(pWeapon);

	for (int i = 1; i <= I::EngineClient->GetMaxClients(); i++)
	{
		auto pEntity = I::ClientEntityList->GetClientEntity(i);
		if (!pEntity || pEntity->IsDormant())
		{
			m_mapFirstVisibleTime.erase(i);
			continue;
		}

		auto pPlayer = reinterpret_cast<C_TFPlayer*>(pEntity);
		if (pPlayer->m_lifeState() != 0 || pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
		{
			m_mapFirstVisibleTime.erase(i);
			continue;
		}

		if (settings.IgnoreInvisible && pPlayer->IsInvisible())
		{
			m_mapFirstVisibleTime.erase(i);
			continue;
		}

		int nAimHitbox = (settings.Hitbox == 1) ? HITBOX_PELVIS : HITBOX_HEAD;
		Vec3 vTargetPos = pPlayer->GetHitboxPos(nAimHitbox);

		if (settings.Hitbox == 2) {
			if (H::AimUtils->TraceEntityBullet(pPlayer, pLocal->GetShootPos(), pPlayer->GetHitboxPos(HITBOX_HEAD)))
				vTargetPos = pPlayer->GetHitboxPos(HITBOX_HEAD);
			else
				vTargetPos = pPlayer->GetHitboxPos(HITBOX_PELVIS);
		}

		bool bVisible = false;
		Vec3 vPredictedPos = vTargetPos;

		if (bIsProjectile)
		{
			// Simple fixed-point iteration for prediction
			float flTime = 0.0f;
			Vec3 vPredicted = vTargetPos;
			for (int iter = 0; iter < 5; iter++)
			{
				Vec3 vAngle;
				if (!F::AimbotProjectile->CalcProjAngle(pLocal->GetShootPos(), vPredicted, vAngle, flTime))
					break; // Can't reach!
				
				vPredicted = vTargetPos + pPlayer->m_vecVelocity() * flTime;
			}
			
			vPredictedPos = vPredicted;
			// For projectiles, we usually check visibility to the predicted position!
			bVisible = H::AimUtils->TraceEntityBullet(pPlayer, pLocal->GetShootPos(), vPredictedPos);
		}
		else
		{
			bVisible = H::AimUtils->TraceEntityBullet(pPlayer, pLocal->GetShootPos(), vTargetPos);
		}
		
		bool bRecordVisible = false;
		const LagRecord_t* pBestRecord = nullptr;

		// Backtrack only for hitscan!
		if (!bIsProjectile && !bVisible && settings.Backtrack)
		{
			int nRecords = 0;
			if (F::LagRecords->HasRecords(pPlayer, &nRecords))
			{
				for (int n = 1; n < nRecords; n++)
				{
					const auto pRecord = F::LagRecords->GetRecord(pPlayer, n, true);
					if (!pRecord || !F::LagRecords->DiffersFromCurrent(pRecord))
						continue;

					if (!F::LagRecords->IsRecordBacktrackable(pRecord))
						continue;

					float flTimeDiff = I::GlobalVars->curtime - pRecord->SimulationTime;
					if (flTimeDiff > settings.Backtrack_Time / 1000.0f)
						continue;

					Vec3 vRecordPos = SDKUtils::GetHitboxPosFromMatrix(pPlayer, nAimHitbox, const_cast<matrix3x4_t*>(pRecord->BoneMatrix));
					
					F::LagRecordMatrixHelper->Set(pRecord);
					bool bThisRecordVisible = H::AimUtils->TraceEntityBullet(pPlayer, pLocal->GetShootPos(), vRecordPos);
					F::LagRecordMatrixHelper->Restore();

					if (bThisRecordVisible)
					{
						bRecordVisible = true;
						pBestRecord = pRecord;
						vPredictedPos = vRecordPos;
						break;
					}
				}
			}
		}

		if (bVisible || bRecordVisible)
		{
			if (m_mapFirstVisibleTime.find(i) == m_mapFirstVisibleTime.end())
			{
				m_mapFirstVisibleTime[i] = I::GlobalVars->curtime;
			}

			float flVisibleTime = I::GlobalVars->curtime - m_mapFirstVisibleTime[i];
			if (flVisibleTime < settings.ReactionTime)
				continue;

			Vec3 vAngle;
			if (bIsProjectile)
			{
				float flTime;
				F::AimbotProjectile->CalcProjAngle(pLocal->GetShootPos(), vPredictedPos, vAngle, flTime);
			}
			else
			{
				vAngle = Math::CalcAngle(pLocal->GetShootPos(), vPredictedPos);
			}

			float flFOV = Math::CalcFov(pCmd->viewangles, vAngle);

			if (flFOV < flBestFOV)
			{
				flBestFOV = flFOV;
				pBestTarget = pPlayer;
				
				if (bRecordVisible && pBestRecord)
				{
					m_flSimulationTime = pBestRecord->SimulationTime;
					m_pLagRecord = pBestRecord;
				}
				else
				{
					m_flSimulationTime = pPlayer->m_flSimulationTime();
					m_pLagRecord = nullptr;
				}
			}
		}
		else
		{
			m_mapFirstVisibleTime.erase(i);
		}
	}

	return pBestTarget;
}

void CLegitBot::Aim(CUserCmd* pCmd, C_TFPlayer* pLocal, C_TFPlayer* pTarget)
{
	auto settings = GetSettings(pLocal->m_iClass());

	int nAimHitbox = (settings.Hitbox == 1) ? HITBOX_PELVIS : HITBOX_HEAD;
	Vec3 vTargetPos = {};

	auto pWeapon = H::Entities->GetWeapon();
	bool bIsProjectile = pWeapon && F::AimbotProjectile->GetProjectileInfo(pWeapon);

	if (bIsProjectile)
	{
		// Recalculate predicted position for the selected target
		vTargetPos = pTarget->GetHitboxPos(nAimHitbox);
		float flTime = 0.0f;
		Vec3 vPredicted = vTargetPos;
		for (int iter = 0; iter < 5; iter++)
		{
			Vec3 vAngle;
			if (!F::AimbotProjectile->CalcProjAngle(pLocal->GetShootPos(), vPredicted, vAngle, flTime))
				break;
			
			vPredicted = vTargetPos + pTarget->m_vecVelocity() * flTime;
		}
		vTargetPos = vPredicted;
	}
	else if (m_pLagRecord)
	{
		vTargetPos = SDKUtils::GetHitboxPosFromMatrix(pTarget, nAimHitbox, const_cast<matrix3x4_t*>(m_pLagRecord->BoneMatrix));
	}
	else
	{
		vTargetPos = pTarget->GetHitboxPos(nAimHitbox);
		if (settings.Hitbox == 2) {
			if (H::AimUtils->TraceEntityBullet(pTarget, pLocal->GetShootPos(), pTarget->GetHitboxPos(HITBOX_HEAD)))
				vTargetPos = pTarget->GetHitboxPos(HITBOX_HEAD);
			else
				vTargetPos = pTarget->GetHitboxPos(HITBOX_PELVIS);
		}
	}

	Vec3 vAngle;
	if (bIsProjectile)
	{
		float flTime;
		F::AimbotProjectile->CalcProjAngle(pLocal->GetShootPos(), vTargetPos, vAngle, flTime);
	}
	else
	{
		vAngle = Math::CalcAngle(pLocal->GetShootPos(), vTargetPos);
	}

	if (settings.Jitter > 0.0f)
	{
		float flJitterX = ((float)rand() / RAND_MAX) * settings.Jitter - (settings.Jitter / 2.0f);
		float flJitterY = ((float)rand() / RAND_MAX) * settings.Jitter - (settings.Jitter / 2.0f);
		vAngle.x += flJitterX;
		vAngle.y += flJitterY;
	}

	Vec3 vDelta = vAngle - pCmd->viewangles;
	vDelta.x = Math::NormalizeAngle(vDelta.x);
	vDelta.y = Math::NormalizeAngle(vDelta.y);

	if (settings.Smoothing_X > 1.0f)
		pCmd->viewangles.y += vDelta.y / settings.Smoothing_X;
	else
		pCmd->viewangles.y = vAngle.y;

	if (settings.Smoothing_Y > 1.0f)
		pCmd->viewangles.x += vDelta.x / settings.Smoothing_Y;
	else
		pCmd->viewangles.x = vAngle.x;

	I::EngineClient->SetViewAngles(pCmd->viewangles);

	if (settings.AutoShoot)
	{
		Vec3 vCurrentAngle = {};
		I::EngineClient->GetViewAngles(vCurrentAngle);
		float flCurrentFOV = Math::CalcFov(vCurrentAngle, vAngle);

		if (flCurrentFOV < 2.0f)
		{
			pCmd->buttons |= IN_ATTACK;
		}
	}

	if (settings.AutoCharge && (pCmd->buttons & IN_ATTACK))
	{
		auto pWeapon = H::Entities->GetWeapon();
		if (pWeapon)
		{
			int nIdx = pWeapon->m_iItemDefinitionIndex();
			if (nIdx == 20 || nIdx == 130 || nIdx == 1150)
			{
				float flCharge = pWeapon->As<C_WeaponMedigun>()->m_flChargeLevel();
				if (flCharge < 1.0f)
				{
					pCmd->buttons |= IN_ATTACK;
				}
				else
				{
					pCmd->buttons &= ~IN_ATTACK;
				}
			}
		}
	}

	if (!bIsProjectile && (pCmd->buttons & IN_ATTACK))
	{
		pCmd->tick_count = TIME_TO_TICKS(m_flSimulationTime + SDKUtils::GetLerp());
	}
}

void CLegitBot::Triggerbot(CUserCmd* pCmd, C_TFPlayer* pLocal)
{
	auto settings = GetSettings(pLocal->m_iClass());

	Vec3 vForward = {};
	Math::AngleVectors(pCmd->viewangles, &vForward);
	
	Vec3 vStart = pLocal->GetShootPos();
	Vec3 vEnd = vStart + (vForward * 8192.0f);

	bool bHit = false;

	for (int i = 1; i <= I::EngineClient->GetMaxClients(); i++)
	{
		auto pEntity = I::ClientEntityList->GetClientEntity(i);
		if (!pEntity || pEntity->IsDormant())
			continue;

		auto pPlayer = reinterpret_cast<C_TFPlayer*>(pEntity);
		if (pPlayer->m_lifeState() != 0 || pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
			continue;

		if (settings.IgnoreInvisible && pPlayer->IsInvisible())
			continue;

		if (H::AimUtils->TraceEntityBullet(pPlayer, vStart, vEnd))
		{
			bHit = true;
			if (m_nHoveredEntity != i)
			{
				m_nHoveredEntity = i;
				m_flHoverStartTime = I::GlobalVars->curtime;
			}

			float flHoverTime = I::GlobalVars->curtime - m_flHoverStartTime;
			if (flHoverTime >= settings.Triggerbot_Delay)
			{
				pCmd->buttons |= IN_ATTACK;
			}
			break;
		}
	}

	if (!bHit)
	{
		m_nHoveredEntity = 0;
	}
}
