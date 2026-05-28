#pragma once
#include "../../../../SDK/SDK.h"
#include "../../LagRecords/LagRecords.h"

class CMedicAimbot
{
public:
	void Run(CUserCmd* pCmd, C_TFPlayer* pLocal, C_TFWeaponBase* pWeapon);
};

MAKE_SINGLETON_SCOPED(CMedicAimbot, MedicAimbot, F);
