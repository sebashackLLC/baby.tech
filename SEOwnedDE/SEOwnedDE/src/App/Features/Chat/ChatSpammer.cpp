#include "ChatSpammer.h"
#include "../CFG.h"

void CChatSpammer::Run()
{
	if (!CFG::Misc_Chat_Spammer)
		return;

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->deadflag())
		return;

	static float flLastSpamTime = 0.0f;
	float flCurTime = I::GlobalVars->realtime;

	if (flCurTime < flLastSpamTime)
	{
		flLastSpamTime = flCurTime;
	}

	float flDelay = std::max(0.5f, CFG::Misc_Chat_Spammer_Interval);

	if (flCurTime - flLastSpamTime >= flDelay)
	{
		flLastSpamTime = flCurTime;

		std::string spamMessage = "baby.tech";

		std::string cmd = std::format("say \"{}\"", spamMessage);
		I::EngineClient->ClientCmd_Unrestricted(cmd.c_str());
	}
}
