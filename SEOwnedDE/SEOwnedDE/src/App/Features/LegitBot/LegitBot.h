#pragma once

#include "../../../SDK/SDK.h"
#include "../LagRecords/LagRecords.h"

class CLegitBot
{
public:
	void Run(CUserCmd* pCmd);

private:
	C_TFPlayer* GetBestTarget(C_TFPlayer* pLocal, CUserCmd* pCmd);
	void Aim(CUserCmd* pCmd, C_TFPlayer* pLocal, C_TFPlayer* pTarget);
	void Triggerbot(CUserCmd* pCmd, C_TFPlayer* pLocal);
	float m_flSimulationTime = 0.0f;
	const LagRecord_t* m_pLagRecord = nullptr;
	std::unordered_map<int, float> m_mapFirstVisibleTime = {};
	int m_nHoveredEntity = 0;
	float m_flHoverStartTime = 0.0f;
};

MAKE_SINGLETON_SCOPED(CLegitBot, LegitBot, F);
