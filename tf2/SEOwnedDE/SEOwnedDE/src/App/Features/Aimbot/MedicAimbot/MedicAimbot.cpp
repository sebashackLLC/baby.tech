#include "MedicAimbot.h"
#include "../../CFG.h"

void CMedicAimbot::Run(CUserCmd* pCmd, C_TFPlayer* pLocal, C_TFWeaponBase* pWeapon)
{
	if (!CFG::Aimbot_Medic_Healthbot_Active)
		return;

	const auto vars = CFG::GetAimbotSettings(pLocal->m_iClass());
	if (!H::Input->IsDown(vars.Key))
		return;

	const auto pMedigun = pWeapon->As<C_WeaponMedigun>();
	if (!pMedigun)
		return;

	// State tracking for Uber sharing and Target switching delay
	static C_BaseEntity* pLastTarget = nullptr;
	static float flTargetStartTime = 0.0f;

	C_BaseEntity* pCurrentHealTarget = pMedigun->m_hHealingTarget().Get();

	bool bIsCurrentHealTargetDead = false;
	if (pCurrentHealTarget && pCurrentHealTarget->GetClassId() == ETFClassIds::CTFPlayer)
	{
		auto pl = pCurrentHealTarget->As<C_TFPlayer>();
		if (pl && pl->deadflag())
			bIsCurrentHealTargetDead = true;
	}

	// Clear target tracker if we are no longer healing anyone or the target is invalid/dead
	if (!pCurrentHealTarget || bIsCurrentHealTargetDead)
	{
		pLastTarget = nullptr;
		flTargetStartTime = 0.0f;
	}
	else if (pCurrentHealTarget != pLastTarget)
	{
		pLastTarget = pCurrentHealTarget;
		flTargetStartTime = I::GlobalVars->curtime;
	}

	C_BaseEntity* pForcedTarget = nullptr;

	if (pCurrentHealTarget)
	{
		float flTimeHealed = I::GlobalVars->curtime - flTargetStartTime;

		// 1. Uber sharing lock-on
		if (CFG::Aimbot_Medic_Healthbot_Uber_Sharing && pMedigun->m_bChargeRelease())
		{
			if (flTimeHealed < CFG::Aimbot_Medic_Healthbot_Uber_Sharing_Time)
			{
				pForcedTarget = pCurrentHealTarget;
			}
		}
		// 2. Next target delay lock-on
		else if (CFG::Aimbot_Medic_Healthbot_Next_Target_Delay > 0.0f)
		{
			if (flTimeHealed < CFG::Aimbot_Medic_Healthbot_Next_Target_Delay)
			{
				pForcedTarget = pCurrentHealTarget;
			}
		}
	}

	// Determine heal_type based on whether any nearby teammate is actively hurt
	bool bAnyTeammateHurt = false;
	const auto& teammates = H::Entities->GetGroup(EEntGroup::PLAYERS_TEAMMATES);
	for (const auto ent : teammates)
	{
		if (!ent || ent == pLocal)
			continue;

		auto pl = ent->As<C_TFPlayer>();
		if (!pl || pl->deadflag())
			continue;

		if (pLocal->GetShootPos().DistTo(pl->GetCenter()) > 900.0f)
			continue;

		if (pl->m_iHealth() < pl->GetMaxHealth())
		{
			bAnyTeammateHurt = true;
			break;
		}
	}

	int nHealType = bAnyTeammateHurt ? 0 : 1;

	// Loop through teammates and revive markers to evaluate the best target
	C_BaseEntity* pBestTarget = nullptr;
	const LagRecord_t* pBestRecord = nullptr;
	Vec3 vBestAimPoint = {};
	int nBestPriority = -99999;
	int nBestHpLoss = -99999;

	auto evaluateTarget = [&](C_BaseEntity* pTargetEntity) -> void
	{
		if (!pTargetEntity || pTargetEntity == pLocal)
			return;

		bool bIsPlayer = pTargetEntity->GetClassId() == ETFClassIds::CTFPlayer;
		bool bIsReviveMarker = pTargetEntity->GetClassId() == ETFClassIds::CTFReviveMarker;

		if (!bIsPlayer && !bIsReviveMarker)
			return;

		auto pl = bIsPlayer ? pTargetEntity->As<C_TFPlayer>() : nullptr;

		// 1. Validation checks
		if (bIsPlayer)
		{
			if (pl->deadflag())
				return;

			if (pl->InCond(TF_COND_STEALTHED))
				return;

			// Can't heal players being ubercharged by someone else if we're not currently healing them
			if (pMedigun->m_bChargeRelease() && pl->IsInvulnerable() && pCurrentHealTarget != pl)
				return;
		}

		// 2. Distance validation
		float flDistance = pLocal->GetShootPos().DistTo(pTargetEntity->GetCenter());
		float flMaxRange = (pCurrentHealTarget == pTargetEntity) ? 570.0f : 470.0f;
		if (flDistance > flMaxRange)
			return;

		// 3. Priority and HP Loss calculations
		int nHpLoss = 0;
		int nPriority = 0;

		if (bIsPlayer)
		{
			// Base HP Loss
			if (nHealType == 0) // Missing health
			{
				nHpLoss = std::max(0, pl->GetMaxHealth() - pl->m_iHealth());
			}
			else // Overheal
			{
				float flMaxBuffedHealth = static_cast<float>(pl->GetMaxHealth()) * 1.5f;
				if (pMedigun->GetMedigunType() == MEDIGUN_QUICKFIX)
				{
					flMaxBuffedHealth = static_cast<float>(pl->GetMaxHealth()) * 1.25f;
				}
				nHpLoss = std::max(0, static_cast<int>(flMaxBuffedHealth) - pl->m_iHealth());
			}

			// Friends boost
			if (CFG::Aimbot_Medic_Healthbot_Prefer_Friends && pl->IsPlayerOnSteamFriendsList())
			{
				nHpLoss += 500;
				nPriority += 100;
			}

			// Under 95% buffed health
			float flMaxBuffed = static_cast<float>(pl->GetMaxHealth()) * 1.5f;
			if (pMedigun->GetMedigunType() == MEDIGUN_QUICKFIX)
			{
				flMaxBuffed = static_cast<float>(pl->GetMaxHealth()) * 1.25f;
			}
			if (static_cast<float>(pl->m_iHealth()) < flMaxBuffed * 0.95f)
			{
				nPriority++;
			}

			// Under max health
			if (pl->m_iHealth() < pl->GetMaxHealth())
			{
				nPriority++;
				if (pMedigun->GetMedigunType() == MEDIGUN_RESIST)
				{
					nPriority++;
				}
			}

			// Low health priority scaling
			float flQuarterHP = static_cast<float>(pl->GetMaxHealth()) * 0.25f;
			while (flQuarterHP > 1.0f && static_cast<float>(pl->m_iHealth()) < flQuarterHP)
			{
				nPriority++;
				flQuarterHP *= 0.25f;
			}

			// Existing healers penalty
			int nHealersCount = pl->m_nNumHealers();
			if (nHealersCount > 0)
			{
				if (pCurrentHealTarget == pl)
				{
					nHealersCount--;
				}
				nPriority -= nHealersCount;
			}
		}
		else if (bIsReviveMarker)
		{
			nHpLoss = 1000;
			nPriority = 100;
		}

		// 4. Backtrack/LagRecords scanning & Visibility trace
		const LagRecord_t* pRecord = nullptr;
		Vec3 vAimPoint = {};
		bool bVisible = false;

		if (bIsPlayer)
		{
			int nRecords = 0;
			if (F::LagRecords->HasRecords(pl, &nRecords))
			{
				for (int n = 0; n < nRecords; n++)
				{
					const auto rec = F::LagRecords->GetRecord(pl, n, true);
					if (!rec)
						continue;

					F::LagRecordMatrixHelper->Set(rec);

					Vec3 vPos = rec->Center;
					CTraceFilterHitscan filter{};
					trace_t tr{};
					H::AimUtils->Trace(pLocal->GetShootPos(), vPos, (MASK_SHOT & ~CONTENTS_HITBOX), &filter, &tr);

					F::LagRecordMatrixHelper->Restore();

					if (tr.fraction > 0.99f || tr.m_pEnt == pl)
					{
						pRecord = rec;
						vAimPoint = vPos;
						bVisible = true;
						break;
					}
				}
			}

			// Current state visibility fallback
			if (!bVisible)
			{
				Vec3 vPos = pl->GetCenter();
				CTraceFilterHitscan filter{};
				trace_t tr{};
				H::AimUtils->Trace(pLocal->GetShootPos(), vPos, (MASK_SHOT & ~CONTENTS_HITBOX), &filter, &tr);

				if (tr.fraction > 0.99f || tr.m_pEnt == pl || pCurrentHealTarget == pl)
				{
					vAimPoint = vPos;
					bVisible = true;
				}
			}
		}
		else if (bIsReviveMarker)
		{
			Vec3 vPos = pTargetEntity->GetCenter();
			CTraceFilterHitscan filter{};
			trace_t tr{};
			H::AimUtils->Trace(pLocal->GetShootPos(), vPos, (MASK_SHOT & ~CONTENTS_HITBOX), &filter, &tr);

			if (tr.fraction > 0.99f || tr.m_pEnt == pTargetEntity)
			{
				vAimPoint = vPos;
				bVisible = true;
			}
		}

		if (!bVisible)
			return;

		// 5. Compare with current best target
		if (nPriority > nBestPriority)
		{
			pBestTarget = pTargetEntity;
			pBestRecord = pRecord;
			vBestAimPoint = vAimPoint;
			nBestPriority = nPriority;
			nBestHpLoss = nHpLoss;
		}
		else if (nPriority == nBestPriority)
		{
			if (nHpLoss > nBestHpLoss)
			{
				pBestTarget = pTargetEntity;
				pBestRecord = pRecord;
				vBestAimPoint = vAimPoint;
				nBestPriority = nPriority;
				nBestHpLoss = nHpLoss;
			}
			else if (nHpLoss == nBestHpLoss)
			{
				float flDistBest = pBestTarget ? pLocal->GetShootPos().DistTo(pBestTarget->GetCenter()) : 99999.0f;
				if (flDistance < flDistBest)
				{
					pBestTarget = pTargetEntity;
					pBestRecord = pRecord;
					vBestAimPoint = vAimPoint;
					nBestPriority = nPriority;
					nBestHpLoss = nHpLoss;
				}
			}
		}
	};

	// If forced target exists and is still valid, evaluate only the forced target
	if (pForcedTarget)
	{
		evaluateTarget(pForcedTarget);
	}
	else
	{
		// Evaluate teammate players
		for (const auto ent : teammates)
		{
			evaluateTarget(ent);
		}

		// Evaluate revive markers
		for (int n = 1; n <= I::ClientEntityList->GetHighestEntityIndex(); n++)
		{
			const auto pEntity = I::ClientEntityList->GetClientEntity(n);
			if (!pEntity || pEntity->GetClassId() != ETFClassIds::CTFReviveMarker)
				continue;

			evaluateTarget(pEntity->As<C_BaseEntity>());
		}
	}

	// Apply aim angles and attack command
	if (pBestTarget)
	{
		if (pBestTarget != pLastTarget)
		{
			pLastTarget = pBestTarget;
			flTargetStartTime = I::GlobalVars->curtime;
		}

		if (pCurrentHealTarget == pBestTarget)
		{
			pCmd->buttons |= IN_ATTACK;
			G::bFiring = true;
		}
		else
		{
			Vec3 vAngle = Math::CalcAngle(pLocal->GetShootPos(), vBestAimPoint);

			pCmd->viewangles = vAngle;
			G::bPSilentAngles = true;

			H::AimUtils->FixMovement(pCmd, vAngle);

			pCmd->buttons |= IN_ATTACK;
			G::bFiring = true;
			G::nTargetIndex = pBestTarget->entindex();

			if (pBestRecord)
			{
				pCmd->tick_count = TIME_TO_TICKS(pBestRecord->SimulationTime + GetClientInterpAmount());
			}
		}
	}
}
