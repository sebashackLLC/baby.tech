#pragma once
#include "../../../SDK/SDK.h"

class CAntiAim
{
public:
	void Run(CUserCmd* pCmd, bool* pSendPacket);

private:
	// Pitch
	void Pitch(CUserCmd* pCmd, C_TFPlayer* pLocal);

	// Yaw (real & fake choking)
	void Yaw(CUserCmd* pCmd, bool* pSendPacket, C_TFPlayer* pLocal);

	// Helpers
	bool ShouldRun(CUserCmd* pCmd, C_TFPlayer* pLocal) const;
	float NormalizeAngle(float ang) const;
};

MAKE_SINGLETON_SCOPED(CAntiAim, AntiAim, F);
