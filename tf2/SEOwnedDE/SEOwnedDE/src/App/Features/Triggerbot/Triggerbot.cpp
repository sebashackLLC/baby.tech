#include "Triggerbot.h"

#include "../CFG.h"

#include "AutoAirblast/AutoAirblast.h"
#include "AutoBackstab/AutoBackstab.h"
#include "AutoDetonate/AutoDetonate.h"
#include "AutoVaccinator/AutoVaccinator.h"

void CTriggerbot::Run(CUserCmd* pCmd)
{
	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal || pLocal->deadflag()
		|| pLocal->InCond(TF_COND_HALLOWEEN_GHOST_MODE)
		|| pLocal->InCond(TF_COND_HALLOWEEN_BOMB_HEAD)
		|| pLocal->InCond(TF_COND_HALLOWEEN_KART))
		return;

	const auto vars = CFG::GetTriggerbotSettings(pLocal->m_iClass());

	if (!vars.Active || (vars.Key && !H::Input->IsDown(vars.Key)))
		return;

	const auto pWeapon = H::Entities->GetWeapon();

	if (!pWeapon)
		return;

	F::AutoAirblast->Run(pLocal, pWeapon, pCmd);
	F::AutoBackstab->Run(pLocal, pWeapon, pCmd);
	F::AutoDetonate->Run(pLocal, pWeapon, pCmd);
	F::AutoVaccinator->Run(pLocal, pWeapon, pCmd);
}
