#pragma once

#include "../../../SDK/SDK.h"

class CESP
{
	bool GetDrawBounds(C_BaseEntity* pEntity, int& x, int& y, int& w, int& h);
	void DrawBones(C_TFPlayer* pPlayer, Color_t color);
	std::map<int, float> m_mapHealth;

public:
	void Run();
};

MAKE_SINGLETON_SCOPED(CESP, ESP, F);
