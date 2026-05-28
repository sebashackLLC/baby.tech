#include "Resolver.h"
#include "../CFG.h"
#include "../LagRecords/LagRecords.h"

ResolverData_t& CResolver::GetData(int nIndex)
{
	return m_Data[nIndex];
}

void CResolver::DetectYawAntiaim(C_TFPlayer* pPlayer, C_TFPlayer* pLocal)
{
	if (!pPlayer || !pLocal)
		return;

	const int nIndex = pPlayer->entindex();
	auto& data = GetData(nIndex);

	// Check lag records for yaw delta / choke detection
	if (!F::LagRecords->HasRecords(pPlayer, nullptr))
	{
		return;
	}

	int nRecords = 0;
	F::LagRecords->HasRecords(pPlayer, &nRecords);

	if (nRecords < 2)
		return;

	int nCollected = 0;
	int nAvgChokeTicks = 0;
	float flAvgYawDelta = 0.0f;

	for (int i = 1; i < nRecords; i++)
	{
		const auto pLast = F::LagRecords->GetRecord(pPlayer, i - 1, true);
		const auto pCurrent = F::LagRecords->GetRecord(pPlayer, i, true);

		if (!pLast || !pCurrent)
			continue;

		float flCurYaw = Math::NormalizeAngle(pCurrent->EyeAngles.y);
		float flLastYaw = Math::NormalizeAngle(pLast->EyeAngles.y);

		flAvgYawDelta += fabsf(flCurYaw - flLastYaw);
		nAvgChokeTicks += TIME_TO_TICKS(fabsf(pCurrent->SimulationTime - pLast->SimulationTime));
		nCollected++;
	}

	if (nCollected > 0)
	{
		if (nAvgChokeTicks > 0)
			nAvgChokeTicks /= nCollected;

		if (flAvgYawDelta > 0.0f)
		{
			flAvgYawDelta /= static_cast<float>(nCollected);
			if (nAvgChokeTicks > 2)
				flAvgYawDelta /= static_cast<float>(nAvgChokeTicks);
		}
	}

	// If choking 2+ ticks or yaw deltas are large, mark as using yaw antiaim
	if (nAvgChokeTicks >= 2 || flAvgYawDelta >= 25.0f)
		data.flYawActiveTime = I::EngineClient->Time() + 3.0f;
}

void CResolver::Run()
{
	if (!CFG::Resolver_Active)
		return;

	const auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->deadflag())
	{
		Reset();
		return;
	}

	const float flTime = I::EngineClient->Time();

	for (auto pEntity : H::Entities->GetGroup(EEntGroup::PLAYERS_ALL))
	{
		if (!pEntity)
			continue;

		auto pPlayer = pEntity->As<C_TFPlayer>();

		if (!pPlayer || pPlayer == pLocal || pPlayer->deadflag())
			continue;

		// Only resolve enemies
		if (pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
			continue;

		const int nIndex = pPlayer->entindex();
		auto& data = GetData(nIndex);

		// Detect yaw antiaim from lag record analysis
		DetectYawAntiaim(pPlayer, pLocal);

		Vec3 vViewAngle = pPlayer->GetEyeAngles();

		// Store the networked angle
		data.vNetworkedAngle = vViewAngle;
		data.bHasNetworkedAngle = true;

		bool bUsingPitchAA = fabsf(vViewAngle.x) >= 90.0f;
		bool bUsingYawAA = data.flYawActiveTime > flTime;

		// Skip if taunting
		if (pPlayer->InCond(TF_COND_TAUNTING))
			continue;

		// Calculate view angle from enemy to us (for yaw corrections)
		Vec3 vDelta = pLocal->GetCenter() - pPlayer->GetCenter();
		Vec3 vViewToLocal = {};
		Math::VectorAngles(vDelta, vViewToLocal);

		// === PITCH RESOLVER ===
		if (bUsingPitchAA)
		{
			switch (data.nPitchCycle)
			{
			default:
				break;
			case 1: // Invert
				if (vViewAngle.x >= 90.0f)
					vViewAngle.x = -89.0f;
				else if (vViewAngle.x <= -90.0f)
					vViewAngle.x = 89.0f;
				break;
			case 2:
				vViewAngle.x = 1.0f;
				break;
			case 3:
				vViewAngle.x = -45.0f;
				break;
			}
		}

		// === YAW RESOLVER ===
		if (bUsingYawAA)
		{
			switch (data.nYawCycle)
			{
			default:
				break;
			case 0:
				vViewAngle.y = vViewToLocal.y - 90.0f;
				break;
			case 1:
				vViewAngle.y = vViewToLocal.y - 45.0f;
				break;
			case 2:
				vViewAngle.y = vViewToLocal.y + 90.0f;
				break;
			case 3:
				vViewAngle.y = vViewToLocal.y + 45.0f;
				break;
			case 4:
				vViewAngle.y = vViewToLocal.y;
				break;
			}
		}

		// Apply the resolved angles
		if (bUsingPitchAA || bUsingYawAA)
		{
			pPlayer->m_angEyeAnglesX() = vViewAngle.x;
			pPlayer->m_angEyeAnglesY() = vViewAngle.y;
		}
	}
}

void CResolver::Reset()
{
	m_Data.clear();
}
