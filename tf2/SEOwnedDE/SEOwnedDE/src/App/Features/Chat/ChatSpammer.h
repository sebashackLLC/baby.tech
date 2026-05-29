#pragma once

#include "../../../SDK/SDK.h"

class CChatSpammer
{
public:
	void Run();
};

MAKE_SINGLETON_SCOPED(CChatSpammer, ChatSpammer, F);
