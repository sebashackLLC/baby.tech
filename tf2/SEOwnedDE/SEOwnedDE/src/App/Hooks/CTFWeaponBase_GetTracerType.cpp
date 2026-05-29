#include "../../SDK/SDK.h"

#include "../Features/CFG.h"

MAKE_SIGNATURE(CTFWeaponBase_GetTracerType, "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 4C 8D 0D", 0x0);

MAKE_HOOK(CTFWeaponBase_GetTracerType, Signatures::CTFWeaponBase_GetTracerType.Get(), const char*, __fastcall,
	C_TFWeaponBase* ecx)
{
	if (const auto nType = CFG::Visuals_Tracer_Type)
	{
		if (const auto pLocal = H::Entities->GetLocal())
		{
			if (const auto pWeapon = ecx)
			{
				if (pWeapon->m_hOwner().Get() == pLocal)
				{
					auto getTracerName = [&](int nIndex)
					{
						switch (nIndex)
						{
							case 1: return pLocal->m_iTeamNum() == 2 ? "bullet_tracer_raygun_red" : "bullet_tracer_raygun_blue";
							case 2: return "dxhr_sniper_rail";
							case 3: return pLocal->m_iTeamNum() == 2 ? "dxhr_sniper_rail_red" : "dxhr_sniper_rail_blue";
							case 4: return pLocal->m_iTeamNum() == 2 ? "bullet_bignasty_tracer01_red" : "bullet_bignasty_tracer01_blue";
							case 5: return pLocal->m_iTeamNum() == 2 ? "dxhr_lightningball_hit_zap_red" : "dxhr_lightningball_hit_zap_blue";
							case 6: return "merasmus_zap";
							case 9: return pLocal->m_iTeamNum() == 2 ? "bullet_tracer_crit_red" : "bullet_tracer_crit_blue";
							case 10: return pLocal->m_iTeamNum() == 2 ? "bullet_tracer_machina_red" : "bullet_tracer_machina_blue";
							case 11: return "dxhr_heavy_shot";
							case 12: return "bullet_tracer_tether";
							case 13: return "bullet_tracer_teleport";
							default: return CALL_ORIGINAL(ecx);
						}
					};

					const bool bIsTF2DevsHorribleCode = pWeapon->m_iItemDefinitionIndex() == Sniper_m_TheMachina
						|| pWeapon->m_iItemDefinitionIndex() == Sniper_m_ShootingStar;

					int resolvedType = nType;
					if (nType == 7) // Random (all modes)
					{
						// Select from C.A.P.P.E.R, Sniper Rail, team rails, Big Nasty, Short Circuit, Merasmus Zap, Crit, Machina, Heavy, Tether, Teleport
						static const std::vector<int> randomPool = { 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 13 };
						resolvedType = randomPool[SDKUtils::RandomInt(0, static_cast<int>(randomPool.size()) - 1)];
					}
					else if (nType == 8) // Random (no merasmus zap)
					{
						static const std::vector<int> randomPoolNoZap = { 1, 2, 3, 4, 5, 9, 10, 11, 12, 13 };
						resolvedType = randomPoolNoZap[SDKUtils::RandomInt(0, static_cast<int>(randomPoolNoZap.size()) - 1)];
					}

					return getTracerName(resolvedType);
				}
			}
		}
	}

	return CALL_ORIGINAL(ecx);
}
