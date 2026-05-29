#include "../../SDK/SDK.h"

#include "../Features/CFG.h"
#include "../Features/Triggerbot/AutoVaccinator/AutoVaccinator.h"
#include "../Features/Players/Players.h"
#include "../Features/MiscVisuals/MiscVisuals.h"
#include "../Features/Materials/Materials.h"

MAKE_SIGNATURE(CGameEventManager_FireEventIntern, "engine.dll", "44 88 44 24 ? 48 89 4C 24 ? 55 57", 0x0);

void OnVoteCast(IGameEvent* event)
{
	if (!CFG::Visuals_Chat_Teammate_Votes && !CFG::Visuals_Chat_Enemy_Votes)
		return;

	if (event->GetInt("team") == -1)
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	if (!CFG::Visuals_Chat_Teammate_Votes && pLocal->m_iTeamNum() == event->GetInt("team"))
		return;

	if (!CFG::Visuals_Chat_Enemy_Votes && pLocal->m_iTeamNum() != event->GetInt("team"))
		return;

	player_info_t pi{};
	if (!I::EngineClient->GetPlayerInfo(event->GetInt("entityid"), &pi))
		return;

	if (event->GetInt("vote_option") == 0)
	{
		I::ClientModeShared->m_pChatElement->ChatPrintf(0, std::format("\x1[\x8{}baby\x1] {} voted \x8{}YES", CFG::Menu_Accent_Primary.toHexStr(), pi.name, Color_t{ 46, 204, 113, 255 }.toHexStr()).c_str());
	}

	if (event->GetInt("vote_option") == 1)
	{
		I::ClientModeShared->m_pChatElement->ChatPrintf(0, std::format("\x1[\x8{}baby\x1] {} voted \x8{}NO", CFG::Menu_Accent_Primary.toHexStr(), pi.name, Color_t{ 231, 76, 60, 255 }.toHexStr()).c_str());
	}
}

MAKE_HOOK(CGameEventManager_FireEventIntern, Signatures::CGameEventManager_FireEventIntern.Get(), bool, __fastcall,
	void* ecx, IGameEvent* event, bool bServerOnly, bool bClientOnly)
{
	if (event)
	{
		static constexpr auto vote_cast{ HASH_CT("vote_cast") };
		static constexpr auto player_hurt{ HASH_CT("player_hurt") };
		static constexpr auto revive_player_notify{ HASH_CT("revive_player_notify") };
		static constexpr auto player_connect_client{ HASH_CT("player_connect_client") };

		if (HASH_RT(event->GetName()) == vote_cast)
		{
			OnVoteCast(event);
		}

		if (HASH_RT(event->GetName()) == player_hurt)
		{
			F::AutoVaccinator->ProcessPlayerHurt(event);

			if (const auto pLocal = H::Entities->GetLocal())
			{
				player_info_t pi{};
				if (I::EngineClient->GetPlayerInfo(pLocal->entindex(), &pi))
				{
					if (event->GetInt("attacker") == pi.userID)
					{
						int victim_index = I::EngineClient->GetPlayerForUserID(event->GetInt("userid"));
						if (victim_index > 0 && victim_index <= 64)
						{
							if (auto pVictim = I::ClientEntityList->GetClientEntity(victim_index)->As<C_TFPlayer>())
							{
								if (pVictim != pLocal && !pVictim->deadflag())
								{
									F::Materials->AddHitCham(pVictim);

									if (CFG::Visuals_Hitmarker_Active)
									{
										if (std::abs(I::GlobalVars->curtime - F::MiscVisuals->m_flLastShotImpactTime) < 0.1f && !F::MiscVisuals->m_vLastShotImpactPos.IsZero())
										{
											F::MiscVisuals->AddHitmarker(F::MiscVisuals->m_vLastShotImpactPos, CFG::Color_Hitmarker);
											F::MiscVisuals->m_vLastShotImpactPos = {};
										}
										else
										{
											Vec3 vHitboxPos = pVictim->GetHitboxPos(HITBOX_CHEST);
											if (vHitboxPos.IsZero())
												vHitboxPos = pVictim->m_vecOrigin();
											F::MiscVisuals->AddHitmarker(vHitboxPos, CFG::Color_Hitmarker);
										}
									}
								}
							}
						}

						const auto weapon = H::Entities->GetWeapon();
						if (weapon)
						{
							float max_bucket = 1000.0f;
							if (static auto tf_weapon_criticals_bucket_cap = I::CVar->FindVar("tf_weapon_criticals_bucket_cap")) {
								max_bucket = tf_weapon_criticals_bucket_cap->GetFloat();
							}
							
							int base_damage = 0;
							if (auto info = weapon->GetWeaponInfo()) {
								base_damage = info->GetWeaponData(0).m_nDamage;
							}
							if (base_damage <= 0) {
								base_damage = 40;
							}
							float crit_cost = 3.0f * static_cast<float>(base_damage);
							
							if (weapon->m_flCritTokenBucket() == 1000.0f) {
								weapon->m_flCritTokenBucket() = crit_cost;
							}
							
							weapon->m_flCritTokenBucket() = std::min(weapon->m_flCritTokenBucket() + static_cast<float>(event->GetInt("damageamount")), max_bucket);
						}

						if (CFG::Visuals_Damage_Notifications)
						{
							player_info_t victim_pi{};
							int victim_index = I::EngineClient->GetPlayerForUserID(event->GetInt("userid"));
							if (victim_index != pLocal->entindex() && I::EngineClient->GetPlayerInfo(victim_index, &victim_pi))
							{
								int damage = event->GetInt("damageamount");
								int hitgroup = event->GetInt("hitgroup");

								auto GetHitgroupName = [](int hg) -> const char* {
									switch (hg)
									{
										case 1: return "head";
										case 2: return "chest";
										case 3: return "stomach";
										case 4: return "left arm";
										case 5: return "right arm";
										case 6: return "left leg";
										case 7: return "right leg";
										default: return "generic";
									}
								};

								std::string text = std::format("Hit {} for {} damage ({})", victim_pi.name, damage, GetHitgroupName(hitgroup));
								F::MiscVisuals->AddDamageNotification(text);
							}
						}
					}
				}
			}
		}

		if (HASH_RT(event->GetName()) == player_connect_client && bClientOnly && CFG::Visuals_Chat_Player_List_Info)
		{
			PlayerPriority pi{};

			if (F::Players->GetInfoGUID(event->GetString("networkid"), pi))
			{
				const char* const name{ event->GetString("name") };

				if (pi.Ignored)
				{
					I::ClientModeShared->m_pChatElement->ChatPrintf(0, std::format("\x1{} is marked as \x8{}[Ignored]", name, CFG::Color_Friend.toHexStr()).c_str());
				}

				if (pi.Cheater)
				{
					I::ClientModeShared->m_pChatElement->ChatPrintf(0, std::format("\x1{} is marked as \x8{}[Cheater]", name, CFG::Color_Cheater.toHexStr()).c_str());
				}

				if (pi.RetardLegit)
				{
					I::ClientModeShared->m_pChatElement->ChatPrintf(0, std::format("\x1{} is marked as \x8{}[Retard Legit]", name, CFG::Color_RetardLegit.toHexStr()).c_str());
				}
			}
		}

		if (const auto pLocal = H::Entities->GetLocal())
		{
			if (CFG::Misc_MVM_Instant_Revive && HASH_RT(event->GetName()) == revive_player_notify)
			{
				if (event->GetInt("entindex") == pLocal->entindex())
				{
					auto* kv = new KeyValues("MVM_Revive_Response");
					kv->SetInt("accepted", 1);

					I::EngineClient->ServerCmdKeyValues(kv);
				}
			}
		}
	}

	return CALL_ORIGINAL(ecx, event, bServerOnly, bClientOnly);
}
