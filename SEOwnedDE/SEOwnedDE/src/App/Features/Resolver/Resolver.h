#pragma once

#include "../../../SDK/SDK.h"

#define RESOLVER_MAX_PITCH_CYCLE 4
#define RESOLVER_MAX_YAW_CYCLE 5

struct ResolverData_t
{
	int nPitchCycle = 0;
	int nYawCycle = 0;
	float flYawActiveTime = 0.0f;
	bool bHasNetworkedAngle = false;
	Vec3 vNetworkedAngle = {};
	Vec3 vRealAngle = {};
	int nRealAngUpdated = 0; // bitmask: bit1 = pitch, bit2 = yaw
};

class CResolver
{
private:
	std::unordered_map<int, ResolverData_t> m_Data;

	ResolverData_t& GetData(int nIndex);
	void DetectYawAntiaim(C_TFPlayer* pPlayer, C_TFPlayer* pLocal);

public:
	void Run();
	void Reset();
};

MAKE_SINGLETON_SCOPED(CResolver, Resolver, F);
