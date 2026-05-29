#include "MiscVisuals.h"

#include "../CFG.h"
#include "../RapidFire/RapidFire.h"

#include "../VisualUtils/VisualUtils.h"
#include "../SpyCamera/SpyCamera.h"
#include "../ProjectileSim/ProjectileSim.h"
#include "../SeedPred/SeedPred.h"
#include "../../../SDK/TF2/c_tf_playerresource.h"
#include "../Menu/Menu.h"

void CMiscVisuals::AimbotFOVCircle()
{
	if (I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	if (!CFG::Visuals_Aimbot_FOV_Circle
		|| I::EngineVGui->IsGameUIVisible()
		|| I::Input->CAM_IsThirdPerson())
		return;

	if (const auto pLocal = H::Entities->GetLocal())
	{
		if (const auto flAimFOV = G::flAimbotFOV)
		{
			const float flRadius = tanf(DEG2RAD(flAimFOV) / 2.0f) / tanf(DEG2RAD(static_cast<float>(pLocal->m_iFOV())) / 2.0f) * H::Draw->GetScreenW();
			H::Draw->OutlinedCircle(H::Draw->GetScreenW() / 2, H::Draw->GetScreenH() / 2, static_cast<int>(flRadius), 70, {255, 255, 255, static_cast<byte>(255.0f * CFG::Visuals_Aimbot_FOV_Circle_Alpha)});
		}
	}
}

void CMiscVisuals::ViewModelSway()
{
	static ConVar* cl_wpn_sway_interp = I::CVar->FindVar("cl_wpn_sway_interp");

	if (!cl_wpn_sway_interp)
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	if (CFG::Visuals_ViewModel_Active && CFG::Visuals_ViewModel_Sway && !pLocal->deadflag())
	{
		if (const auto pWeapon = H::Entities->GetWeapon())
		{
			const float flBaseValue = pWeapon->GetWeaponID() == TF_WEAPON_COMPOUND_BOW ? 0.02f : 0.05f;

			cl_wpn_sway_interp->SetValue(flBaseValue * CFG::Visuals_ViewModel_Sway_Scale);
		}
	}
	else
	{
		if (cl_wpn_sway_interp->GetFloat() != 0.f)
		{
			cl_wpn_sway_interp->SetValue(0.0f);
		}
	}
}

void CMiscVisuals::DetailProps()
{
	if (!CFG::Visuals_Disable_Detail_Props)
		return;

	static ConVar* r_drawdetailprops = I::CVar->FindVar("r_drawdetailprops");

	if (r_drawdetailprops && r_drawdetailprops->GetInt())
		r_drawdetailprops->SetValue(0);
}

void CMiscVisuals::ShiftBar()
{
	if (CFG::Misc_Ateris_Mode)
		return;

	if (!CFG::Exploits_Shifting_Draw_Indicator)
		return;

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	if (I::EngineVGui->IsGameUIVisible() || SDKUtils::BInEndOfMatch())
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal || pLocal->deadflag())
		return;

	const auto pWeapon = H::Entities->GetWeapon();

	if (!pWeapon)
		return;

	static int nBarW = 80;
	static int nBarH = 4;

	const int nBarX = (H::Draw->GetScreenW() / 2) - (nBarW / 2);
	const int nBarY = (H::Draw->GetScreenH() / 2) + 100;
	const int circleX = H::Draw->GetScreenW() / 2;

	if (CFG::Exploits_Shifting_Indicator_Style == 0)
	{
		H::Draw->Rect(nBarX - 1, nBarY - 1, nBarW + 2, nBarH + 2, CFG::Menu_Background);

		if (Shifting::nAvailableTicks > 0)
		{
			const Color_t color = CFG::Menu_Accent_Secondary;
			const Color_t colorDim = {color.r, color.g, color.b, 25};

			const int nFillWidth = static_cast<int>(Math::RemapValClamped(
				static_cast<float>(Shifting::nAvailableTicks),
				0.0f, static_cast<float>(MAX_COMMANDS),
				0.0f, static_cast<float>(nBarW)
			));

			H::Draw->GradientRect(nBarX, nBarY, nFillWidth, nBarH, colorDim, color, false);
			H::Draw->OutlinedRect(nBarX, nBarY, nFillWidth, nBarH, color);
		}
	}

	if (CFG::Exploits_Shifting_Indicator_Style == 1)
	{
		const float end{Math::RemapValClamped(static_cast<float>(Shifting::nAvailableTicks), 0.0f, MAX_COMMANDS, -90.0f, 359.0f)};

		H::Draw->Arc(circleX, nBarY, 21, 6.0f, -90.0f, 359.0f, CFG::Menu_Background);
		H::Draw->Arc(circleX, nBarY, 20, 4.0f, -90.0f, end, CFG::Menu_Accent_Secondary);
	}

	if (G::nTicksSinceCanFire < 30 && F::RapidFire->IsWeaponSupported(pWeapon))
	{
		if (CFG::Exploits_Shifting_Indicator_Style == 0)
		{
			H::Draw->Rect(nBarX - 1, (nBarY + nBarH + 4) - 1, nBarW + 2, nBarH + 2, CFG::Menu_Background);

			if (G::nTicksSinceCanFire > 0)
			{
				constexpr Color_t color = {241, 196, 15, 255};
				constexpr Color_t colorDim = {color.r, color.g, color.b, 25};

				const int nFillWidth = static_cast<int>(Math::RemapValClamped(
					static_cast<float>(G::nTicksSinceCanFire),
					0.0f, 24.0f,
					0.0f, static_cast<float>(nBarW)
				));

				H::Draw->GradientRect(nBarX, nBarY + nBarH + 4, nFillWidth, nBarH, colorDim, color, false);
				H::Draw->OutlinedRect(nBarX, nBarY + nBarH + 4, nFillWidth, nBarH, color);
			}
		}

		if (CFG::Exploits_Shifting_Indicator_Style == 1)
		{
			const float end{Math::RemapValClamped(static_cast<float>(G::nTicksSinceCanFire), 0.0f, 24.0f, -90.0f, 359.0f)};

			H::Draw->Arc(circleX, nBarY, 24, 2.0f, -90.0f, 359.0f, CFG::Menu_Background);
			H::Draw->Arc(circleX, nBarY, 24, 2.0f, -90.0f, end, {241, 196, 15, 255});
		}
	}
}

void CMiscVisuals::SniperLines()
{
	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	auto getMaxViewOffsetZ = [](C_TFPlayer* pPlayer)
	{
		if (pPlayer->m_fFlags() & FL_DUCKING)
			return 45.0f;

		switch (pPlayer->m_iClass())
		{
			case TF_CLASS_SCOUT: return 65.0f;
			case TF_CLASS_SOLDIER: return 68.0f;
			case TF_CLASS_PYRO: return 68.0f;
			case TF_CLASS_DEMOMAN: return 68.0f;
			case TF_CLASS_HEAVYWEAPONS: return 75.0f;
			case TF_CLASS_ENGINEER: return 68.0f;
			case TF_CLASS_MEDIC: return 75.0f;
			case TF_CLASS_SNIPER: return 75.0f;
			case TF_CLASS_SPY: return 75.0f;
			default: return 0.0f;
		}
	};

	if (!CFG::ESP_Active || !CFG::ESP_Players_Active || !CFG::ESP_Players_Sniper_Lines
		|| I::EngineVGui->IsGameUIVisible() || SDKUtils::BInEndOfMatch() || F::SpyCamera->IsRendering())
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	for (const auto pEntity : H::Entities->GetGroup(EEntGroup::PLAYERS_ALL))
	{
		if (!pEntity)
			continue;

		const auto pPlayer = pEntity->As<C_TFPlayer>();

		if (!pPlayer || pPlayer == pLocal || pPlayer->deadflag() || pPlayer->m_iClass() != TF_CLASS_SNIPER)
			continue;

		const auto pWeapon = pPlayer->m_hActiveWeapon().Get();

		if (!pWeapon)
		{
			continue;
		}

		const bool classicCharging = pWeapon->As<C_TFWeaponBase>()->m_iItemDefinitionIndex() == Sniper_m_TheClassic && pWeapon->As<C_TFSniperRifleClassic>()->m_bCharging();

		if (!pPlayer->InCond(TF_COND_ZOOMED) && !classicCharging)
		{
			continue;
		}

		const bool bIsFriend = pPlayer->IsPlayerOnSteamFriendsList();

		if (CFG::ESP_Players_Ignore_Friends && bIsFriend)
			continue;

		if (!bIsFriend)
		{
			if (CFG::ESP_Players_Ignore_Teammates && pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
				continue;

			if (CFG::ESP_Players_Ignore_Enemies && pPlayer->m_iTeamNum() != pLocal->m_iTeamNum())
				continue;
		}

		Vec3 vForward = {};
		Math::AngleVectors(pPlayer->GetEyeAngles(), &vForward);

		Vec3 vStart = pPlayer->m_vecOrigin() + Vec3(0.0f, 0.0f, getMaxViewOffsetZ(pPlayer));
		Vec3 vEnd = vStart + (vForward * 8192.0f);

		CTraceFilterWorldCustom traceFilter = {};
		trace_t trace = {};

		H::AimUtils->Trace(vStart, vEnd, MASK_SOLID, &traceFilter, &trace);

		vEnd = trace.endpos;

		RenderUtils::RenderLine(vStart, vEnd, F::VisualUtils->GetEntityColor(pLocal, pPlayer), true);
	}
}

void CMiscVisuals::ProjectileArc()
{
	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	if (I::Input->CAM_IsThirdPerson())
	{
		return;
	}

	if (!CFG::Visuals_Draw_Projectile_Arc)
	{
		return;
	}

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
	{
		return;
	}

	const auto pWeapon = H::Entities->GetWeapon();

	if (!pWeapon)
	{
		return;
	}

	ProjectileInfo info{};
	const auto backupOrigin = pLocal->m_vecOrigin();

	pLocal->m_vecOrigin() = pLocal->GetAbsOrigin();

	if (!F::ProjectileSim->GetInfo(pLocal, pWeapon, I::EngineClient->GetViewAngles(), info))
	{
		pLocal->m_vecOrigin() = backupOrigin;

		return;
	}

	pLocal->m_vecOrigin() = backupOrigin;

	if (!F::ProjectileSim->Init(info))
	{
		return;
	}

	CTraceFilterArc filter{};
	auto maxTime = 5.0f;

	if (info.m_type == TF_PROJECTILE_PIPEBOMB)
	{
		maxTime = pWeapon->m_iItemDefinitionIndex() == Demoman_m_TheIronBomber ? 1.54f : 2.2f;
	}

	if (info.m_type == TF_PROJECTILE_CANNONBALL)
	{
		maxTime = 1.0f;
	}

	for (auto n{ 0 }; n < TIME_TO_TICKS(maxTime); n++)
	{
		auto pre{ F::ProjectileSim->GetOrigin() };

		F::ProjectileSim->RunTick();

		auto post{ F::ProjectileSim->GetOrigin() };

		auto clr{ F::VisualUtils->RainbowTickOffset(n) };

		if (CFG::Visuals_Draw_Projectile_Arc_Color_Mode == 0)
		{
			clr = CFG::Color_Projectile_Arc;
		}

		trace_t trace{};

		H::AimUtils->TraceHull(pre, post, { -2.0f, -2.0f, -2.0f }, { 2.0f, 2.0f, 2.0f }, MASK_SOLID, &filter, &trace);

		if (trace.DidHit())
		{
			Vec3 angles{};

			Math::VectorAngles(trace.plane.normal, angles);

			RenderUtils::RenderBox(trace.endpos, angles, { -1.0f, -10.0f, -10.0f }, { 1.0f, 10.0f, 10.0f }, { clr.r, clr.g, clr.b, 50 }, false);
			RenderUtils::RenderWireframeBox(trace.endpos, angles, { -1.0f, -10.0f, -10.0f }, { 1.0f, 10.0f, 10.0f }, clr, true);

			break;
		}

		RenderUtils::RenderLine(pre, post, clr, false);
	}
}

void CMiscVisuals::CustomFOV(CViewSetup* pSetup)
{
	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	if (CFG::Visuals_Removals_Mode == 1 && pLocal->m_iObserverMode() == OBS_MODE_IN_EYE)
		return;

	if (!CFG::Visuals_Remove_Zoom && pLocal->IsZoomed())
		return;

	if (!pLocal->deadflag())
		pLocal->m_iFOV() = static_cast<int>(CFG::Visuals_FOV_Override);

	pSetup->fov = CFG::Visuals_FOV_Override;
}

void CMiscVisuals::Thirdperson(CViewSetup* pSetup)
{
	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal || pLocal->deadflag())
		return;

	if (!I::MatSystemSurface->IsCursorVisible() && !I::EngineVGui->IsGameUIVisible() && !SDKUtils::BInEndOfMatch() && !G::bStartedFakeTaunt)
	{
		if (H::Input->IsPressed(CFG::Visuals_Thirdperson_Key))
			CFG::Visuals_Thirdperson_Active = !CFG::Visuals_Thirdperson_Active;
	}

	const bool bShouldDoTP = CFG::Visuals_Thirdperson_Active
		|| pLocal->InCond(TF_COND_TAUNTING)
		|| pLocal->InCond(TF_COND_HALLOWEEN_KART)
		|| pLocal->InCond(TF_COND_HALLOWEEN_THRILLER)
		|| pLocal->InCond(TF_COND_HALLOWEEN_GHOST_MODE)
		|| G::bStartedFakeTaunt;

	if (bShouldDoTP)
	{
		I::Input->CAM_ToThirdPerson();
	}

	else
	{
		I::Input->CAM_ToFirstPerson();
	}

	pLocal->ThirdPersonSwitch();

	if (bShouldDoTP)
	{
		Vec3 vForward = {}, vRight = {}, vUp = {};
		Math::AngleVectors(pSetup->angles, &vForward, &vRight, &vUp);

		const Vec3 vOffset = (vForward * CFG::Visuals_Thirdperson_Offset_Forward)
			- (vRight * CFG::Visuals_Thirdperson_Offset_Right)
			- (vUp * CFG::Visuals_Thirdperson_Offset_Up);

		const Vec3 vDesiredOrigin = pSetup->origin - vOffset;

		Ray_t ray = {};
		ray.Init(pSetup->origin, vDesiredOrigin, { -10.0f, -10.0f, -10.0f }, { 10.0f, 10.0f, 10.0f });
		CTraceFilterWorldCustom traceFilter = {};
		trace_t trace = {};
		I::EngineTrace->TraceRay(ray, MASK_SOLID, &traceFilter, &trace);

		pSetup->origin -= vOffset * trace.fraction;
	}
}

void CMiscVisuals::InfoPanels()
{
	if (!I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible() || SDKUtils::BInEndOfMatch())
		return;

	// Anti-Screenshot
	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
		return;

	static int dragged_panel = -1;
	static int drag_offset_x = 0;
	static int drag_offset_y = 0;

	int mouse_x = H::Input->GetMouseX();
	int mouse_y = H::Input->GetMouseY();
	
	auto HandleDrag = [&](int& x, int& y, int w, int h, int id)
	{
		if (!F::Menu->IsOpen())
		{
			if (dragged_panel == id) dragged_panel = -1;
			return;
		}

		bool is_hovered = (mouse_x >= x && mouse_x <= x + w && mouse_y >= y && mouse_y <= y + h);

		if (H::Input->IsPressed(VK_LBUTTON) && is_hovered && dragged_panel == -1)
		{
			dragged_panel = id;
			drag_offset_x = mouse_x - x;
			drag_offset_y = mouse_y - y;
		}

		if (dragged_panel == id)
		{
			if (H::Input->IsDown(VK_LBUTTON))
			{
				x = mouse_x - drag_offset_x;
				y = mouse_y - drag_offset_y;
			}
			else
			{
				dragged_panel = -1;
			}
		}
	};

	int w = 224;
	int header_h = 16;
	int pad = 8;

	Color_t bg_color = { 15, 15, 15, 255 };
	Color_t border_color = { 0, 0, 0, 255 };
	Color_t line_color = CFG::Menu_Accent_Primary;
	Color_t text_color_white = { 255, 255, 255, 255 };
	Color_t text_color_red = { 225, 130, 130, 255 };
	Color_t text_color_green = { 160, 225, 160, 255 };

	auto& font = H::Fonts->Get(EFonts::Menu); // Verdana 12

	// Spectators Panel
	{
		std::vector<std::string> spectators;
		if (auto pLocal = H::Entities->GetLocal())
		{
			for (auto pEntity : H::Entities->GetGroup(EEntGroup::PLAYERS_ALL))
			{
				auto pPlayer = pEntity->As<C_TFPlayer>();
				if (!pPlayer || pPlayer == pLocal || !pPlayer->deadflag())
					continue;

				auto hTarget = pPlayer->m_hObserverTarget();
				if (!hTarget)
					continue;

				auto pTarget = I::ClientEntityList->GetClientEntityFromHandle(hTarget);
				if (pTarget == pLocal)
				{
					player_info_t info;
					if (I::EngineClient->GetPlayerInfo(pPlayer->entindex(), &info))
					{
						spectators.push_back(info.name);
					}
				}
			}
		}

		static float animated_body_h = 0.0f;
		float target_body_h = spectators.empty() ? 0.0f : static_cast<float>(spectators.size() * 14 + 8);
		animated_body_h += (target_body_h - animated_body_h) * 12.0f * I::GlobalVars->frametime;
		if (std::abs(animated_body_h - target_body_h) < 0.1f)
			animated_body_h = target_body_h;

		int body_h = static_cast<int>(animated_body_h);
		int total_h = header_h + body_h + 1;
		HandleDrag(CFG::Misc_Ateris_Spectators_X, CFG::Misc_Ateris_Spectators_Y, w, total_h, 2);

		int start_x = CFG::Misc_Ateris_Spectators_X;
		int start_y = CFG::Misc_Ateris_Spectators_Y;

		// Header bg
		H::Draw->Rect(start_x, start_y, w, header_h, bg_color);
		H::Draw->OutlinedRect(start_x, start_y, w, header_h, border_color);

		// Header text
		H::Draw->String(font, start_x + 4, start_y + 1, text_color_white, POS_DEFAULT, "spectators");

		// Separator line
		H::Draw->Line(start_x, start_y + header_h, start_x + w, start_y + header_h, line_color);

		if (body_h > 0)
		{
			// Body bg
			H::Draw->Rect(start_x, start_y + header_h + 1, w, body_h, bg_color);
			H::Draw->OutlinedRect(start_x, start_y + header_h + 1, w, body_h, border_color);

			int y_offset = start_y + header_h + 4;
			for (const auto& name : spectators)
			{
				// Only draw spectators that currently fit in the dropdown animated bounds
				if (y_offset + 12 <= start_y + header_h + 1 + body_h)
				{
					H::Draw->String(font, start_x + pad, y_offset, text_color_white, POS_DEFAULT, name.c_str());
				}
				y_offset += 14;
			}
		}

		// Double Outlining (Slide Padding Outlining)
		H::Draw->OutlinedRect(start_x - 1, start_y - 1, w + 2, total_h + 2, Color_t{ 12, 12, 12, 255 });
		H::Draw->OutlinedRect(start_x - 2, start_y - 2, w + 4, total_h + 4, Color_t{ 45, 45, 45, 255 });
		H::Draw->OutlinedRect(start_x - 3, start_y - 3, w + 6, total_h + 6, Color_t{ 12, 12, 12, 255 });
	}

	// Doubletap / Tick Shifting Panel
	if (CFG::Exploits_Shifting_Draw_Indicator)
	{
		int body_h = 36;
		int total_h = header_h + body_h + 1;
		HandleDrag(CFG::Misc_Ateris_Doubletap_X, CFG::Misc_Ateris_Doubletap_Y, w, total_h, 3);

		int start_x = CFG::Misc_Ateris_Doubletap_X;
		int start_y = CFG::Misc_Ateris_Doubletap_Y;

		// Header bg
		H::Draw->Rect(start_x, start_y, w, header_h, bg_color);
		H::Draw->OutlinedRect(start_x, start_y, w, header_h, border_color);

		// Header text
		H::Draw->String(font, start_x + 4, start_y + 1, text_color_white, POS_DEFAULT, "doubletap");

		// Separator line
		H::Draw->Line(start_x, start_y + header_h, start_x + w, start_y + header_h, line_color);

		// Body bg
		H::Draw->Rect(start_x, start_y + header_h + 1, w, body_h, bg_color);
		H::Draw->OutlinedRect(start_x, start_y + header_h + 1, w, body_h, border_color);

		// Shifting data
		int availableTicks = Shifting::nAvailableTicks;
		int maxTicks = CFG::Exploits_RapidFire_Ticks;
		float chargeFrac = std::clamp(static_cast<float>(availableTicks) / (maxTicks > 0 ? maxTicks : 22), 0.0f, 1.0f);
		
		auto weapon = H::Entities->GetWeapon();
		bool canDT = weapon && weapon->GetWeaponID() != TF_WEAPON_PDA && weapon->GetWeaponID() != TF_WEAPON_PDA_ENGINEER_BUILD && weapon->GetWeaponID() != TF_WEAPON_PDA_ENGINEER_DESTROY;

		const char* status_text = "CHARGED";
		Color_t status_color = text_color_green;

		if (!canDT)
		{
			status_text = "WEAPON CANT DT";
			status_color = text_color_red;
		}
		else if (availableTicks >= CFG::Exploits_RapidFire_Ticks)
		{
			status_text = "CHARGED";
			status_color = text_color_green;
		}
		else if (Shifting::bRecharging)
		{
			status_text = "CHARGING";
			status_color = { 241, 196, 15, 255 }; // Amber/yellow
		}
		else
		{
			status_text = "NOT READY";
			status_color = text_color_red;
		}

		// Text (With drop shadow offset by +1,+1)
		char ticks_label[64];
		snprintf(ticks_label, sizeof(ticks_label), "ticks: %d", availableTicks);
		
		int text_y = start_y + header_h + 5;

		// Drop shadows
		H::Draw->String(font, start_x + pad + 1, text_y + 1, Color_t{ 0, 0, 0, 180 }, POS_DEFAULT, ticks_label);
		H::Draw->String(font, start_x + w - pad + 1, text_y + 1, Color_t{ 0, 0, 0, 180 }, POS_RIGHT, status_text);
		
		// Foreground texts
		H::Draw->String(font, start_x + pad, text_y, text_color_white, POS_DEFAULT, ticks_label);
		H::Draw->String(font, start_x + w - pad, text_y, status_color, POS_RIGHT, status_text);

		// Progress Bar
		int bar_x = start_x + pad;
		int bar_y = start_y + header_h + 20;
		int bar_w = w - (pad * 2);
		int bar_h = 12;

		// Fill (Minimum 12 pixels if 0 ticks so a small part of the bar is always beautifully visible)
		int fill_w = std::max(12, static_cast<int>(chargeFrac * bar_w));
		if (fill_w > 0)
		{
			// Soft drop shadow backing for the entire bar
			H::Draw->Rect(bar_x + 1, bar_y + 1, fill_w, bar_h, Color_t{ 0, 0, 0, 160 });

			// Draw clean solid filled bar using the menu accent color
			H::Draw->Rect(bar_x, bar_y, fill_w, bar_h, line_color);

			// Outer black outline
			H::Draw->OutlinedRect(bar_x, bar_y, fill_w, bar_h, Color_t{ 0, 0, 0, 255 });
		}

		// Double Outlining (Slide Padding Outlining)
		H::Draw->OutlinedRect(start_x - 1, start_y - 1, w + 2, total_h + 2, Color_t{ 12, 12, 12, 255 });
		H::Draw->OutlinedRect(start_x - 2, start_y - 2, w + 4, total_h + 4, Color_t{ 45, 45, 45, 255 });
		H::Draw->OutlinedRect(start_x - 3, start_y - 3, w + 6, total_h + 6, Color_t{ 12, 12, 12, 255 });
	}

	// Keybinds Panel
	{
		struct ActiveBind {
			std::string name;
			std::string mode;
		};
		std::vector<ActiveBind> active_binds;

		if (CFG::Aimbot_Active && CFG::Aimbot_Key != 0 && H::Input->IsDown(CFG::Aimbot_Key))
			active_binds.push_back({ "aimbot", "[hold]" });

		if (CFG::Triggerbot_Active && CFG::Triggerbot_Key != 0 && H::Input->IsDown(CFG::Triggerbot_Key))
			active_binds.push_back({ "triggerbot", "[hold]" });

		if (CFG::Exploits_RapidFire_Key != 0 && H::Input->IsDown(CFG::Exploits_RapidFire_Key))
			active_binds.push_back({ "doubletap", "[hold]" });

		if (CFG::Exploits_Warp_Key != 0 && H::Input->IsDown(CFG::Exploits_Warp_Key))
			active_binds.push_back({ "warp", "[hold]" });

		if (CFG::Exploits_Crits_Force_Crit_Key != 0 && H::Input->IsDown(CFG::Exploits_Crits_Force_Crit_Key))
			active_binds.push_back({ "crit force", "[hold]" });

		if (CFG::Exploits_Crits_Force_Crit_Key_Melee != 0 && H::Input->IsDown(CFG::Exploits_Crits_Force_Crit_Key_Melee))
			active_binds.push_back({ "melee crit force", "[hold]" });

		if (CFG::AntiAim_Active && CFG::AntiAim_Key != 0 && H::Input->IsDown(CFG::AntiAim_Key))
			active_binds.push_back({ "antiaim", "[hold]" });

		if (CFG::AntiAim_FakeDuck && CFG::AntiAim_FakeDuck_Key != 0 && H::Input->IsDown(CFG::AntiAim_FakeDuck_Key))
			active_binds.push_back({ "fakeduck", "[hold]" });

		if (CFG::Visuals_Thirdperson_Active)
			active_binds.push_back({ "thirdperson", "[toggle]" });

		if (CFG::Misc_Movement_Lock_Key != 0 && H::Input->IsDown(CFG::Misc_Movement_Lock_Key))
			active_binds.push_back({ "movement lock", "[hold]" });

		if (CFG::Misc_Edge_Jump_Key != 0 && H::Input->IsDown(CFG::Misc_Edge_Jump_Key))
			active_binds.push_back({ "edge jump", "[hold]" });

		if (CFG::Misc_Auto_Rocket_Jump_Key != 0 && H::Input->IsDown(CFG::Misc_Auto_Rocket_Jump_Key))
			active_binds.push_back({ "rocket jump", "[hold]" });

		if (CFG::Misc_Auto_Air_Pogo_Key != 0 && H::Input->IsDown(CFG::Misc_Auto_Air_Pogo_Key))
			active_binds.push_back({ "air pogo", "[hold]" });

		if (CFG::Misc_Auto_Medigun_Key != 0 && H::Input->IsDown(CFG::Misc_Auto_Medigun_Key))
			active_binds.push_back({ "auto medigun", "[hold]" });

		if (CFG::Exploits_Shifting_Recharge_Key != 0 && H::Input->IsDown(CFG::Exploits_Shifting_Recharge_Key))
			active_binds.push_back({ "dt recharge", "[hold]" });

		if (CFG::MovementRecorder_Active)
		{
			if (CFG::MovementRecorder_Record_Key != 0 && H::Input->IsDown(CFG::MovementRecorder_Record_Key))
				active_binds.push_back({ "record movement", "[hold]" });

			if (CFG::MovementRecorder_Replay_Key != 0 && H::Input->IsDown(CFG::MovementRecorder_Replay_Key))
				active_binds.push_back({ "replay movement", "[hold]" });
		}

		bool should_draw = true;

		if (should_draw)
		{
			static float animated_body_h = 0.0f;
			float target_body_h = 0.0f;
			if (!active_binds.empty())
			{
				target_body_h = static_cast<float>(active_binds.size() * 14 + 8);
			}
			else if (F::Menu->IsOpen())
			{
				target_body_h = 14.0f;
			}

			animated_body_h += (target_body_h - animated_body_h) * 12.0f * I::GlobalVars->frametime;
			if (std::abs(animated_body_h - target_body_h) < 0.1f)
				animated_body_h = target_body_h;

			int body_h = static_cast<int>(animated_body_h);
			int total_h = header_h + body_h + 1;
			HandleDrag(CFG::Misc_Ateris_Keybinds_X, CFG::Misc_Ateris_Keybinds_Y, w, total_h, 4);

			int start_x = CFG::Misc_Ateris_Keybinds_X;
			int start_y = CFG::Misc_Ateris_Keybinds_Y;

			// Header bg
			H::Draw->Rect(start_x, start_y, w, header_h, bg_color);
			H::Draw->OutlinedRect(start_x, start_y, w, header_h, border_color);

			// Header text
			H::Draw->String(font, start_x + 4, start_y + 1, text_color_white, POS_DEFAULT, "keybinds");

			// Separator line
			H::Draw->Line(start_x, start_y + header_h, start_x + w, start_y + header_h, line_color);

			if (body_h > 0)
			{
				// Body bg
				H::Draw->Rect(start_x, start_y + header_h + 1, w, body_h, bg_color);
				H::Draw->OutlinedRect(start_x, start_y + header_h + 1, w, body_h, border_color);

				int y_offset = start_y + header_h + 4;
				if (active_binds.empty())
				{
					if (y_offset + 12 <= start_y + header_h + 1 + body_h)
					{
						H::Draw->String(font, start_x + w / 2, y_offset, { 180, 180, 180, 255 }, POS_CENTERX, "no active binds");
					}
				}
				else
				{
					for (const auto& bind : active_binds)
					{
						if (y_offset + 12 <= start_y + header_h + 1 + body_h)
						{
							H::Draw->String(font, start_x + pad, y_offset, text_color_white, POS_DEFAULT, bind.name.c_str());
							H::Draw->String(font, start_x + w - pad, y_offset, CFG::Menu_Accent_Primary, POS_RIGHT, bind.mode.c_str());
						}
						y_offset += 14;
					}
				}
			}

			// Double Outlining (Slide Padding Outlining)
			H::Draw->OutlinedRect(start_x - 1, start_y - 1, w + 2, total_h + 2, Color_t{ 12, 12, 12, 255 });
			H::Draw->OutlinedRect(start_x - 2, start_y - 2, w + 4, total_h + 4, Color_t{ 45, 45, 45, 255 });
			H::Draw->OutlinedRect(start_x - 3, start_y - 3, w + 6, total_h + 6, Color_t{ 12, 12, 12, 255 });
		}
	}
}

void CMiscVisuals::RijinPanels()
{
	if (!CFG::Misc_Rijin_Mode)
		return;

	if (!I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible() || SDKUtils::BInEndOfMatch())
		return;

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
		return;

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->deadflag())
		return;

	static int dragged_panel = -1;
	static int drag_offset_x = 0;
	static int drag_offset_y = 0;

	int mouse_x = H::Input->GetMouseX();
	int mouse_y = H::Input->GetMouseY();
	
	auto HandleDrag = [&](int& x, int& y, int w, int h, int id)
	{
		if (!F::Menu->IsOpen())
		{
			if (dragged_panel == id) dragged_panel = -1;
			return;
		}

		bool is_hovered = (mouse_x >= x && mouse_x <= x + w && mouse_y >= y && mouse_y <= y + h);

		if (H::Input->IsPressed(VK_LBUTTON) && is_hovered && dragged_panel == -1)
		{
			dragged_panel = id;
			drag_offset_x = mouse_x - x;
			drag_offset_y = mouse_y - y;
		}

		if (dragged_panel == id)
		{
			if (H::Input->IsDown(VK_LBUTTON))
			{
				x = mouse_x - drag_offset_x;
				y = mouse_y - drag_offset_y;
			}
			else
			{
				dragged_panel = -1;
			}
		}
	};

	auto& font = H::Fonts->Get(EFonts::Indicator);
	auto& fontSmall = H::Fonts->Get(EFonts::ESP_SMALL);
	
	Color_t bg_color = { 25, 25, 25, 240 };
	Color_t border_color = { 0, 0, 0, 255 };
	Color_t text_color_white = { 255, 255, 255, 255 };
	Color_t text_color_gray = { 188, 188, 188, 255 };
	Color_t text_color_green = { 11, 232, 129, 255 };
	Color_t text_color_orange = { 255, 168, 1, 255 };
	Color_t text_color_red = { 255, 63, 52, 255 };
	Color_t line_color = CFG::Menu_Accent_Primary;
	
	// Double tap panel
	if (CFG::Exploits_Shifting_Draw_Indicator && !CFG::Misc_Ateris_Mode)
	{
		int w = 150;
		int h = 40;
		
		HandleDrag(CFG::Misc_Rijin_Doubletap_X, CFG::Misc_Rijin_Doubletap_Y, w, h, 0);
		
		int start_x = CFG::Misc_Rijin_Doubletap_X;
		int start_y = CFG::Misc_Rijin_Doubletap_Y;
		
		// Header bg
		H::Draw->Rect(start_x, start_y, w, 16, bg_color);
		H::Draw->OutlinedRect(start_x, start_y, w, 16, border_color);

		// Header text
		H::Draw->String(font, start_x + w / 2, start_y + 1, text_color_white, POS_CENTERX, "Double tap");

		// Separator line
		H::Draw->Line(start_x, start_y + 16, start_x + w, start_y + 16, line_color);

		// Body bg
		H::Draw->Rect(start_x, start_y + 16, w, h - 16, bg_color);
		H::Draw->OutlinedRect(start_x, start_y + 16, w, h - 16, border_color);

		// Charge text
		H::Draw->String(fontSmall, start_x + 4, start_y + 20, text_color_gray, POS_DEFAULT, "CHARGE");
		
		int availableTicks = Shifting::nAvailableTicks;
		int maxTicks = CFG::Exploits_RapidFire_Ticks;
		float chargeFrac = std::clamp(static_cast<float>(availableTicks) / (maxTicks > 0 ? maxTicks : 22), 0.0f, 1.0f);
		
		auto weapon = H::Entities->GetWeapon();
		bool canDT = weapon && weapon->GetWeaponID() != TF_WEAPON_PDA && weapon->GetWeaponID() != TF_WEAPON_PDA_ENGINEER_BUILD && weapon->GetWeaponID() != TF_WEAPON_PDA_ENGINEER_DESTROY;
		
		if (!canDT)
		{
			H::Draw->String(fontSmall, start_x + w - 4, start_y + 20, text_color_red, POS_RIGHT, "WEAPON CANT DT");
		}
		else if (availableTicks >= CFG::Exploits_RapidFire_Ticks)
		{
			H::Draw->String(fontSmall, start_x + w - 4, start_y + 20, text_color_green, POS_RIGHT, "READY");
		}
		else if (Shifting::bRecharging)
		{
			H::Draw->String(fontSmall, start_x + w - 4, start_y + 20, text_color_orange, POS_RIGHT, "CHARGING");
		}
		else
		{
			H::Draw->String(fontSmall, start_x + w - 4, start_y + 20, text_color_red, POS_RIGHT, "NOT ENOUGH CHARGE");
		}
		
		// Gradient Bar (simulated with solid for now, or just primary color)
		int bar_w = static_cast<int>(chargeFrac * w);
		if (bar_w > 0)
			H::Draw->Rect(start_x, start_y + h - 2, bar_w, 2, line_color);
	}
	
	// Crithack panel
	{
		int w = 150;
		int h = 40; 
		
		HandleDrag(CFG::Misc_Rijin_Crithack_X, CFG::Misc_Rijin_Crithack_Y, w, h, 1);
		
		int start_x = CFG::Misc_Rijin_Crithack_X;
		int start_y = CFG::Misc_Rijin_Crithack_Y;
		
		// Header bg
		H::Draw->Rect(start_x, start_y, w, 16, bg_color);
		H::Draw->OutlinedRect(start_x, start_y, w, 16, border_color);

		// Header text
		H::Draw->String(font, start_x + w / 2, start_y + 1, text_color_white, POS_CENTERX, "Crit hack");

		// Separator line
		H::Draw->Line(start_x, start_y + 16, start_x + w, start_y + 16, line_color);

		// Body bg
		H::Draw->Rect(start_x, start_y + 16, w, h - 16, bg_color);
		H::Draw->OutlinedRect(start_x, start_y + 16, w, h - 16, border_color);

		auto weapon = H::Entities->GetWeapon();
		static auto tf_weapon_criticals = I::CVar->FindVar("tf_weapon_criticals");
		
		if (!tf_weapon_criticals->GetInt())
		{
			H::Draw->String(fontSmall, start_x + w / 2, start_y + 20, text_color_gray, POS_CENTERX, "SERVER DISABLED CRITS");
		}
		else if (pLocal->IsCritBoosted())
		{
			H::Draw->String(fontSmall, start_x + w / 2, start_y + 20, line_color, POS_CENTERX, "CRIT BOOST");
		}
		else if (weapon)
		{
			H::Draw->String(fontSmall, start_x + w / 2, start_y + 20, text_color_green, POS_CENTERX, "ACTIVE");
		}
		else
		{
			H::Draw->String(fontSmall, start_x + w / 2, start_y + 20, text_color_gray, POS_CENTERX, "WAITING");
		}
	}
}

void CMiscVisuals::CowboyPanels()
{
	if (!CFG::Misc_Cowboy_Mode)
		return;

	if (!I::EngineClient->IsInGame() || I::EngineVGui->IsGameUIVisible() || SDKUtils::BInEndOfMatch())
		return;

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
		return;

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->deadflag())
		return;

	auto weapon = H::Entities->GetWeapon();
	if (!weapon)
		return;

	float bucket = weapon->m_flCritTokenBucket();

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

	// Initialize bucket if it is still at default 1000.0f
	static int last_weapon_handle = 0;
	int active_handle = weapon->GetRefEHandle().ToInt();
	if (active_handle != last_weapon_handle) {
		last_weapon_handle = active_handle;
		if (bucket == 1000.0f) {
			weapon->m_flCritTokenBucket() = crit_cost;
			bucket = crit_cost;
		}
	}

	int num_crits_charged = static_cast<int>(bucket / crit_cost);
	float current_bucket_towards_next = bucket - (static_cast<float>(num_crits_charged) * crit_cost);
	float chargeFrac = std::clamp(current_bucket_towards_next / crit_cost, 0.0f, 1.0f);

	static int dragged_panel = -1;
	static int drag_offset_x = 0;
	static int drag_offset_y = 0;

	int mouse_x = H::Input->GetMouseX();
	int mouse_y = H::Input->GetMouseY();
	
	auto HandleDrag = [&](int& x, int& y, int w, int h, int id)
	{
		if (!F::Menu->IsOpen())
		{
			if (dragged_panel == id) dragged_panel = -1;
			return;
		}

		bool is_hovered = (mouse_x >= x && mouse_x <= x + w && mouse_y >= y && mouse_y <= y + h);

		if (H::Input->IsPressed(VK_LBUTTON) && is_hovered && dragged_panel == -1)
		{
			dragged_panel = id;
			drag_offset_x = mouse_x - x;
			drag_offset_y = mouse_y - y;
		}

		if (dragged_panel == id)
		{
			if (H::Input->IsDown(VK_LBUTTON))
			{
				x = mouse_x - drag_offset_x;
				y = mouse_y - drag_offset_y;
			}
			else
			{
				dragged_panel = -1;
			}
		}
	};

	int w = 220;
	
	// Dynamic height calculation
	bool is_melee = (weapon->GetSlot() == 2);
	int h = is_melee ? 44 : 56;
	
	HandleDrag(CFG::Misc_Cowboy_Crithack_X, CFG::Misc_Cowboy_Crithack_Y, w, h, 0);

	int start_x = CFG::Misc_Cowboy_Crithack_X;
	int start_y = CFG::Misc_Cowboy_Crithack_Y;

	// 1. Draw glowing background shadow
	Color_t glow_color = { 100, 160, 220, 255 };
	for (int i = 12; i > 0; --i) {
		H::Draw->FillRectRounded(start_x - i, start_y - i, w + i * 2, h + i * 2, 8 + i, Color_t{ glow_color.r, glow_color.g, glow_color.b, static_cast<byte>(15 / i) });
	}

	// 2. Draw low-opacity black rounded-rectangle background
	Color_t bg_color = { 10, 10, 10, 150 };
	H::Draw->FillRectRounded(start_x, start_y, w, h, 8, bg_color);

	auto& font = H::Fonts->Get(EFonts::Menu);

	// Draw Status
	static auto tf_weapon_criticals = I::CVar->FindVar("tf_weapon_criticals");
	Color_t status_color = { 100, 160, 220, 255 };
	const char* status_text = "Ready";

	if (!tf_weapon_criticals->GetInt()) {
		status_text = "No Crits";
		status_color = { 200, 80, 80, 255 };
	} else if (pLocal->IsCritBoosted()) {
		status_text = "Boosted";
		status_color = { 241, 196, 15, 255 };
	} else if (is_melee) {
		status_text = "Melee";
		status_color = { 46, 204, 113, 255 };
	} else if (weapon) {
		if (bucket < crit_cost) {
			status_text = "Charging";
			status_color = { 230, 126, 34, 255 };
		}
	} else {
		status_text = "Waiting";
		status_color = { 127, 140, 141, 255 };
	}

	// Draw Status Text
	H::Draw->String(font, start_x + 12, start_y + 8, status_color, POS_DEFAULT, status_text);

	// Draw Damage Text (Stacking/Accumulating total bucket damage value)
	int dmg_val = static_cast<int>(bucket);
	char dmg_str[32];
	snprintf(dmg_str, sizeof(dmg_str), "%d", dmg_val);

	int dmg_w, dmg_h;
	I::MatSystemSurface->GetTextSize(font.m_dwFont, Utils::ConvertUtf8ToWide(dmg_str).c_str(), dmg_w, dmg_h);

	H::Draw->String(font, start_x + w - 12 - dmg_w, start_y + 8, status_color, POS_DEFAULT, dmg_str);
	
	int prefix_w, prefix_h;
	I::MatSystemSurface->GetTextSize(font.m_dwFont, Utils::ConvertUtf8ToWide("Damage: ").c_str(), prefix_w, prefix_h);
	H::Draw->String(font, start_x + w - 12 - dmg_w - prefix_w, start_y + 8, Color_t{ 200, 200, 200, 255 }, POS_DEFAULT, "Damage: ");

	// Draw Progress Bar
	int bar_x = start_x + 12;
	int bar_y = start_y + 30;
	int bar_w = w - 24;
	int bar_h = 6;

	// Background track
	H::Draw->FillRectRounded(bar_x, bar_y, bar_w, bar_h, 3, Color_t{ 25, 25, 25, 255 });

	// Fill bar
	int fill_w = static_cast<int>(chargeFrac * bar_w);
	if (fill_w > 0) {
		H::Draw->FillRectRounded(bar_x, bar_y, fill_w, bar_h, 3, status_color);
	}

	// Draw notches under the bar if not melee weapon
	if (!is_melee) {
		int max_possible_charges = static_cast<int>(max_bucket / crit_cost);
		if (max_possible_charges > 0) {
			int notch_width = 8;
			int notch_gap = 4;
			int total_notches_w = (max_possible_charges * notch_width) + ((max_possible_charges - 1) * notch_gap);
			int notches_start_x = bar_x + (bar_w / 2) - (total_notches_w / 2);
			
			for (int i = 0; i < max_possible_charges; ++i) {
				int nx = notches_start_x + i * (notch_width + notch_gap);
				Color_t notch_color = (i < num_crits_charged) ? status_color : Color_t{ 40, 40, 40, 255 };
				H::Draw->FillRectRounded(nx, bar_y + 10, notch_width, 3, 1, notch_color);
			}
		}
	}
}

void CMiscVisuals::AddDamageNotification(const std::string& text)
{
	ScreenNotification_t n = {};
	n.text = text;
	n.spawnTime = I::GlobalVars->realtime;
	n.duration = 3.5f;

	// Prevent duplicate events fired in the same frame/tick
	if (!m_DamageNotifications.empty())
	{
		const auto& last = m_DamageNotifications.back();
		if (last.text == text && std::abs(last.spawnTime - n.spawnTime) < 0.01f)
		{
			return;
		}
	}

	// Force oldest active notification to slide out early when queue is full
	int activeCount = 0;
	for (const auto& dn : m_DamageNotifications)
	{
		float elapsed = I::GlobalVars->realtime - dn.spawnTime;
		if (elapsed <= dn.duration - 0.12f)
		{
			activeCount++;
		}
	}

	if (activeCount >= 10)
	{
		for (auto& dn : m_DamageNotifications)
		{
			float elapsed = I::GlobalVars->realtime - dn.spawnTime;
			if (elapsed <= dn.duration - 0.12f)
			{
				dn.duration = elapsed + 0.12f;
				break;
			}
		}
	}

	m_DamageNotifications.push_back(n);
}

void CMiscVisuals::DrawDamageNotifications()
{
	if (m_DamageNotifications.empty())
		return;

	const float curTime = I::GlobalVars->realtime;

	// Remove expired notifications
	std::erase_if(m_DamageNotifications, [curTime](const auto& n) {
		return curTime - n.spawnTime >= n.duration;
	});

	if (m_DamageNotifications.empty())
		return;

	// Draw notifications
	int startY = 10;
	if (CFG::Misc_Ateris_Mode)
	{
		startY = 43; // Right below the ateris watermark
	}
	else if (CFG::Misc_Cowboy_Mode)
	{
		startY = 70;
	}

	const float slideDuration = 0.12f;
	const int padding_x = 5;
	const int padding_y = 3;
	const int accent_bar_w = 2;
	const int gap = 8;

	int currentY = startY;

	for (const auto& n : m_DamageNotifications)
	{
		const float t = curTime - n.spawnTime;
		
		int text_w = 0, text_h = 0;
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::ESP_SMALL).m_dwFont, Utils::ConvertUtf8ToWide(n.text).c_str(), text_w, text_h);

		const int box_w = text_w + padding_x * 2 + accent_bar_w + 4;
		const int box_h = text_h + padding_y * 2;

		const float targetX = 3.0f;
		const float startX = -static_cast<float>(box_w) - 10.0f;

		float x = targetX;

		if (t < slideDuration)
		{
			// Slide in
			const float progress = t / slideDuration;
			// Smooth ease out: progress * (2 - progress)
			const float ease = progress * (2.0f - progress);
			x = startX + (targetX - startX) * ease;
		}
		else if (t > n.duration - slideDuration)
		{
			// Slide out
			const float progress = (n.duration - t) / slideDuration;
			// Smooth ease in: progress * progress
			const float ease = progress * progress;
			x = startX + (targetX - startX) * ease;
		}

		// Background & Main Inner Outline
		H::Draw->Rect(static_cast<int>(x), currentY, box_w, box_h, Color_t{ 15, 15, 15, 255 });
		H::Draw->OutlinedRect(static_cast<int>(x), currentY, box_w, box_h, Color_t{ 0, 0, 0, 255 });

		// Ateris mode premium slide-padding outlines
		H::Draw->OutlinedRect(static_cast<int>(x) - 1, currentY - 1, box_w + 2, box_h + 2, Color_t{ 12, 12, 12, 255 });
		H::Draw->OutlinedRect(static_cast<int>(x) - 2, currentY - 2, box_w + 4, box_h + 4, Color_t{ 45, 45, 45, 255 });
		H::Draw->OutlinedRect(static_cast<int>(x) - 3, currentY - 3, box_w + 6, box_h + 6, Color_t{ 12, 12, 12, 255 });

		// Accent bar on the left (shorter and centered)
		H::Draw->Rect(static_cast<int>(x) + 2, currentY + 3, accent_bar_w, box_h - 6, CFG::Menu_Accent_Primary);

		// Text
		H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), static_cast<int>(x) + accent_bar_w + 4, currentY + padding_y, Color_t{ 255, 255, 255, 255 }, POS_DEFAULT, n.text.c_str());

		currentY += box_h + gap;
	}
}

void CMiscVisuals::ShowWelcomeNotification()
{
	static ULONGLONG startTick = 0;
	static std::string welcomeText;

	// First call: capture time and build text
	if (startTick == 0)
	{
		startTick = GetTickCount64();

		std::string staticUserName = "";
		// 1. Try to fetch from Named Shared Memory (Fileless / No TXT dependency)
		static HANDLE hMapPersistent = nullptr;
		HANDLE hMapFile = OpenFileMappingA(FILE_MAP_READ, FALSE, "Local\\BabyUserSharedMemory");
		if (hMapFile != nullptr)
		{
			char* pBuf = (char*)MapViewOfFile(hMapFile, FILE_MAP_READ, 0, 0, 256);
			if (pBuf != nullptr)
			{
				staticUserName = pBuf;
				UnmapViewOfFile(pBuf);
			}
			hMapPersistent = hMapFile; // Keep open to preserve memory allocation
		}

		// 2. Fallback to baby_user.txt if shared memory was empty
		if (staticUserName.empty())
		{
			char tempPath[MAX_PATH];
			if (GetTempPathA(MAX_PATH, tempPath) > 0)
			{
				char userFilePath[MAX_PATH];
				sprintf_s(userFilePath, "%sbaby_user.txt", tempPath);
				
				FILE* f = nullptr;
				if (fopen_s(&f, userFilePath, "r") == 0 && f != nullptr)
				{
					char buf[128] = { 0 };
					if (fgets(buf, sizeof(buf), f) != nullptr)
					{
						size_t len = strlen(buf);
						while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
						{
							buf[len - 1] = '\0';
							len--;
						}
						staticUserName = buf;
					}
					fclose(f);
				}
			}
		}
		if (staticUserName.empty())
		{
			staticUserName = "guest";
		}

		welcomeText = std::string("Welcome, ") + staticUserName;
	}

	const float duration = 4.0f;
	const float slideDuration = 0.15f;
	float t = static_cast<float>(GetTickCount64() - startTick) / 1000.0f;

	if (t >= duration)
		return; // Expired, stop drawing

	int text_w = 0, text_h = 0;
	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::ESP_SMALL).m_dwFont, Utils::ConvertUtf8ToWide(welcomeText).c_str(), text_w, text_h);

	const int padding_x = 5;
	const int padding_y = 3;
	const int accent_bar_w = 2;

	const int box_w = text_w + padding_x * 2 + accent_bar_w + 4;
	const int box_h = text_h + padding_y * 2;

	const float targetX = 3.0f;
	const float startX = -static_cast<float>(box_w) - 10.0f;

	float x = targetX;

	if (t < slideDuration)
	{
		float progress = t / slideDuration;
		float ease = progress * (2.0f - progress);
		x = startX + (targetX - startX) * ease;
	}
	else if (t > duration - slideDuration)
	{
		float progress = (duration - t) / slideDuration;
		float ease = progress * progress;
		x = startX + (targetX - startX) * ease;
	}

	int currentY = 10;
	if (CFG::Misc_Ateris_Mode)
		currentY = 43;
	else if (CFG::Misc_Cowboy_Mode)
		currentY = 70;

	// Background & outlines
	H::Draw->Rect(static_cast<int>(x), currentY, box_w, box_h, Color_t{ 15, 15, 15, 255 });
	H::Draw->OutlinedRect(static_cast<int>(x), currentY, box_w, box_h, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(static_cast<int>(x) - 1, currentY - 1, box_w + 2, box_h + 2, Color_t{ 12, 12, 12, 255 });
	H::Draw->OutlinedRect(static_cast<int>(x) - 2, currentY - 2, box_w + 4, box_h + 4, Color_t{ 45, 45, 45, 255 });
	H::Draw->OutlinedRect(static_cast<int>(x) - 3, currentY - 3, box_w + 6, box_h + 6, Color_t{ 12, 12, 12, 255 });

	// Accent bar
	H::Draw->Rect(static_cast<int>(x) + 2, currentY + 3, accent_bar_w, box_h - 6, CFG::Menu_Accent_Primary);

	// Text
	H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), static_cast<int>(x) + accent_bar_w + 4, currentY + padding_y, Color_t{ 255, 255, 255, 255 }, POS_DEFAULT, welcomeText.c_str());
}

void CMiscVisuals::AddBulletTracer(const Vec3& start, const Vec3& end, Color_t color)
{
	m_BulletTracers.push_back({ start, end, CFG::Visuals_Beams_LifeTime, CFG::Visuals_Beams_LifeTime, color });
}

void CMiscVisuals::DrawBulletTracers()
{
	if (!CFG::Visuals_Beams_Active)
	{
		m_BulletTracers.clear();
		return;
	}

	auto it = m_BulletTracers.begin();
	while (it != m_BulletTracers.end())
	{
		it->m_flLifeTime -= I::GlobalVars->frametime;
		if (it->m_flLifeTime <= 0.0f)
		{
			it = m_BulletTracers.erase(it);
			continue;
		}

		float flProgress = 1.0f - (it->m_flLifeTime / it->m_flMaxLifeTime);
		float flAlphaScale = 1.0f;
		if (flProgress < 0.15f)
		{
			flAlphaScale = flProgress / 0.15f;
		}
		else
		{
			flAlphaScale = 1.0f - ((flProgress - 0.15f) / 0.85f);
		}
		flAlphaScale = std::clamp(flAlphaScale, 0.0f, 1.0f);

		Color_t clr = it->m_Color;
		clr.a = static_cast<byte>(static_cast<float>(clr.a) * flAlphaScale);

		// Project 3D points to 2D with near clipping plane handling!
		const matrix3x4_t &w2s = H::Draw->GetWorldToProjection().As3x4();

		float wStart = w2s[3][0] * it->m_vStart[0] + w2s[3][1] * it->m_vStart[1] + w2s[3][2] * it->m_vStart[2] + w2s[3][3];
		float wEnd = w2s[3][0] * it->m_vEnd[0] + w2s[3][1] * it->m_vEnd[1] + w2s[3][2] * it->m_vEnd[2] + w2s[3][3];

		const float flNearClip = 0.01f;

		Vec3 vClippedStart = it->m_vStart;
		Vec3 vClippedEnd = it->m_vEnd;

		bool bShouldDraw = true;

		if (wStart < flNearClip && wEnd < flNearClip)
		{
			bShouldDraw = false;
		}
		else if (wStart < flNearClip)
		{
			float t = (flNearClip - wStart) / (wEnd - wStart);
			vClippedStart = it->m_vStart + (it->m_vEnd - it->m_vStart) * t;
		}
		else if (wEnd < flNearClip)
		{
			float t = (flNearClip - wEnd) / (wStart - wEnd);
			vClippedEnd = it->m_vEnd + (it->m_vStart - it->m_vEnd) * t;
		}

		if (bShouldDraw)
		{
			Vec3 vStartScreen = {};
			Vec3 vEndScreen = {};
			if (H::Draw->W2S(vClippedStart, vStartScreen) && H::Draw->W2S(vClippedEnd, vEndScreen))
			{
				H::Draw->Line(static_cast<int>(vStartScreen.x), static_cast<int>(vStartScreen.y),
				              static_cast<int>(vEndScreen.x), static_cast<int>(vEndScreen.y), clr);
			}
		}

		++it;
	}
}

void CMiscVisuals::AddHitmarker(const Vec3& pos, Color_t color)
{
	m_Hitmarkers.push_back({ pos, CFG::Visuals_Hitmarker_LifeTime, CFG::Visuals_Hitmarker_LifeTime, color });
}

void CMiscVisuals::DrawHitmarkers()
{
	if (!CFG::Visuals_Hitmarker_Active)
	{
		m_Hitmarkers.clear();
		return;
	}

	auto it = m_Hitmarkers.begin();
	while (it != m_Hitmarkers.end())
	{
		it->m_flLifeTime -= I::GlobalVars->frametime;
		if (it->m_flLifeTime <= 0.0f)
		{
			it = m_Hitmarkers.erase(it);
			continue;
		}

		float flAlphaScale = std::clamp(it->m_flLifeTime / it->m_flMaxLifeTime, 0.0f, 1.0f);
		Color_t clr = it->m_Color;
		clr.a = static_cast<byte>(static_cast<float>(clr.a) * flAlphaScale);

		Vec3 screenPos = {};
		if (H::Draw->W2S(it->m_vPos, screenPos))
		{
			int x = static_cast<int>(screenPos.x);
			int y = static_cast<int>(screenPos.y);

			const int iSize = 8;
			const int iGap = 3;

			auto DrawThickLineWithOutline = [&](int x1, int y1, int x2, int y2, Color_t color)
			{
				Color_t outlineClr = { 0, 0, 0, color.a };
				
				// Draw outline slightly offset around the 2px core
				H::Draw->Line(x1 - 1, y1, x2 - 1, y2, outlineClr);
				H::Draw->Line(x1 + 2, y1, x2 + 2, y2, outlineClr);
				
				H::Draw->Line(x1, y1 - 1, x2, y2 - 1, outlineClr);
				H::Draw->Line(x1 + 1, y1 - 1, x2 + 1, y2 - 1, outlineClr);
				
				H::Draw->Line(x1, y1 + 1, x2, y2 + 1, outlineClr);
				H::Draw->Line(x1 + 1, y1 + 1, x2 + 1, y2 + 1, outlineClr);

				// Draw 2px core
				H::Draw->Line(x1, y1, x2, y2, color);
				H::Draw->Line(x1 + 1, y1, x2 + 1, y2, color);
			};

			// Top-Left Arm
			DrawThickLineWithOutline(x - iSize, y - iSize, x - iGap, y - iGap, clr);
			// Top-Right Arm
			DrawThickLineWithOutline(x + iSize, y - iSize, x + iGap, y - iGap, clr);
			// Bottom-Left Arm
			DrawThickLineWithOutline(x - iSize, y + iSize, x - iGap, y + iGap, clr);
			// Bottom-Right Arm
			DrawThickLineWithOutline(x + iSize, y + iSize, x + iGap, y + iGap, clr);
		}

		++it;
	}
}
