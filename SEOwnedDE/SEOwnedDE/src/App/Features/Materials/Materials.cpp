#include "Materials.h"

#include "../CFG.h"
#include "../VisualUtils/VisualUtils.h"
#include "../LagRecords/LagRecords.h"
#include "../SpyCamera/SpyCamera.h"
#include "../Players/Players.h"

void SetModelStencilForOutlines(C_BaseEntity* pEntity)
{
	IMatRenderContext* pRenderContext = I::MaterialSystem->GetRenderContext();

	if (!pRenderContext)
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	auto IsEntGoingToBeGlowed = [&]()
	{
		if (pEntity->GetClassId() == ETFClassIds::CTFPlayer)
		{
			if (!CFG::Outlines_Players_Active)
				return false;

			const auto pPlayer = pEntity->As<C_TFPlayer>();

			const bool bIsLocal = pPlayer == pLocal;
			const bool bIsFriend = pPlayer->IsPlayerOnSteamFriendsList();

			if (CFG::Outlines_Players_Ignore_Local && bIsLocal)
				return false;

			if (CFG::Outlines_Players_Ignore_Friends && bIsFriend)
				return false;

			if (!bIsLocal && !bIsFriend)
			{
				if (CFG::Outlines_Players_Ignore_Teammates && pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
				{
					if (CFG::Outlines_Players_Show_Teammate_Medics)
					{
						if (pPlayer->m_iClass() != TF_CLASS_MEDIC)
							return false;
					}
					else
					{
						return false;
					}
				}

				if (CFG::Outlines_Players_Ignore_Enemies && pPlayer->m_iTeamNum() != pLocal->m_iTeamNum())
					return false;
			}
		}

		if (pEntity->GetClassId() == ETFClassIds::CObjectSentrygun
			|| pEntity->GetClassId() == ETFClassIds::CObjectDispenser
			|| pEntity->GetClassId() == ETFClassIds::CObjectTeleporter)
		{
			if (!CFG::Outlines_Buildings_Active)
				return false;

			auto pBuilding = pEntity->As<C_BaseObject>();

			if (pBuilding->m_bPlacing())
				return false;

			bool bIsLocal = F::VisualUtils->IsEntityOwnedBy(pBuilding, pLocal);

			if (CFG::Outlines_Buildings_Ignore_Local && bIsLocal)
				return false;

			if (!bIsLocal)
			{
				if (CFG::Outlines_Buildings_Ignore_Teammates && pBuilding->m_iTeamNum() == pLocal->m_iTeamNum())
				{
					if (CFG::Outlines_Buildings_Show_Teammate_Dispensers)
					{
						if (pBuilding->GetClassId() != ETFClassIds::CObjectDispenser)
							return false;
					}

					else
					{
						return false;
					}
				}

				if (CFG::Outlines_Buildings_Ignore_Enemies && pBuilding->m_iTeamNum() != pLocal->m_iTeamNum())
					return false;
			}
		}

		//fuck rest

		return true;
	};

	if (!IsEntGoingToBeGlowed())
	{
		pRenderContext->SetStencilEnable(false);
	}

	else
	{
		ShaderStencilState_t state = {};
		state.m_bEnable = true;
		state.m_nReferenceValue = 1;
		state.m_CompareFunc = STENCILCOMPARISONFUNCTION_ALWAYS;
		state.m_PassOp = STENCILOPERATION_REPLACE;
		state.m_FailOp = STENCILOPERATION_KEEP;
		state.m_ZFailOp = STENCILOPERATION_REPLACE;
		state.SetStencilState(pRenderContext);
	}
}

void CMaterials::Initialize()
{
	static ConVar* mat_hdr_level = I::CVar->FindVar("mat_hdr_level");

	if (!m_pFlat)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$dummy", "dummy");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "vgui/white_additive");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.4999 0.5 1]");
		kv->SetString("$cloakPassEnabled", "1");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		if (const auto proxies = kv->FindKey("Proxies", true)) { proxies->FindKey("invis", true); }

		m_pFlat = I::MaterialSystem->CreateMaterial("seo_material_flat", kv);
	}

	if (!m_pShaded)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.1 0.5 2]");
		kv->SetString("$cloakPassEnabled", "1");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		if (const auto proxies = kv->FindKey("Proxies", true)) { proxies->FindKey("invis", true); }

		m_pShaded = I::MaterialSystem->CreateMaterial("seo_material_shaded", kv);
	}

	if (!m_pGlossy)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$envmap", "cubemaps/cubemap_sheen002");
		kv->SetString("$envmapfresnel", "1");
		kv->SetString("$phong", "1");
		kv->SetString("$phongfresnelranges", "[0 1 2]");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0 0.1 1]");
		kv->SetString("$cloakPassEnabled", "1");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		if (const auto proxies = kv->FindKey("Proxies", true)) { proxies->FindKey("invis", true); }

		m_pGlossy = I::MaterialSystem->CreateMaterial("seo_material_glossy", kv);
	}

	if (!m_pGlow)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$envmap", "effects/saxxy_gold");
		//kv->SetString("$envmap", "skybox/sky_dustbowl_01");
		kv->SetString("$envmapfresnel", "1");
		kv->SetString("$phong", "1");
		kv->SetString("$phongfresnelranges", mat_hdr_level->GetInt() > 1 ? "[0 0.05 0.1]" : "[0 1 2]");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.4999 0.5 0]");
		kv->SetString("$envmaptint", "[0 0 0]");
		kv->SetString("$selfillumtint", "[0.03 0.03 0.03]");
		kv->SetString("$cloakPassEnabled", "1");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		if (const auto proxies = kv->FindKey("Proxies", true)) { proxies->FindKey("invis", true); }

		m_pGlow = I::MaterialSystem->CreateMaterial("seo_material_glow", kv);
		m_pGlowEnvmapTint = m_pGlow->FindVar("$envmaptint", nullptr);
		m_pGlowSelfillumTint = m_pGlow->FindVar("$selfillumtint", nullptr);
	}

	if (!m_pPlastic)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "models/player/shared/ice_player");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$phong", "1");
		kv->SetString("$phongexponent", "10");
		kv->SetString("$phongboost", "1");
		kv->SetString("$phongfresnelranges", "[0 0 0]");
		kv->SetString("$basemapalphaphongmask", "1");
		kv->SetString("$phongwarptexture", "models/player/shared/ice_player_warp");
		kv->SetString("$cloakPassEnabled", "1");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		if (const auto proxies = kv->FindKey("Proxies", true)) { proxies->FindKey("invis", true); }

		m_pPlastic = I::MaterialSystem->CreateMaterial("seo_material_plastic", kv);
	}

	if (!m_pFlatNoInvis)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "vgui/white_additive");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.4999 0.5 1]");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");

		m_pFlatNoInvis = I::MaterialSystem->CreateMaterial("seo_material_flat_no_invis", kv);
	}

	if (!m_pShadedNoInvis)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.1 0.5 2]");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");

		m_pShadedNoInvis = I::MaterialSystem->CreateMaterial("seo_material_shaded_no_invis", kv);
	}

	if (!m_pFlatInvis)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "vgui/white_additive");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.4999 0.5 1]");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		kv->SetString("$ignorez", "1");

		m_pFlatInvis = I::MaterialSystem->CreateMaterial("seo_material_flat_invis", kv);
	}

	if (!m_pShadedInvis)
	{
		auto* kv = new KeyValues("VertexLitGeneric");
		kv->SetString("$basetexture", "vgui/white_additive");
		kv->SetString("$bumpmap", "models/player/shared/shared_normal");
		kv->SetString("$selfillum", "1");
		kv->SetString("$selfillumFresnel", "1");
		kv->SetString("$selfillumFresnelMinMaxExp", "[0.1 0.5 2]");
		kv->SetString("$nodecal", "1");
		kv->SetString("$model", "1");
		kv->SetString("$ignorez", "1");

		m_pShadedInvis = I::MaterialSystem->CreateMaterial("seo_material_shaded_invis", kv);
	}
}

void CMaterials::DrawEntity(C_BaseEntity* pEntity)
{
	SetModelStencilForOutlines(pEntity);

	m_bRendering = true;

	const float flOldInvisibility = pEntity->GetClassId() == ETFClassIds::CTFPlayer ? pEntity->As<C_TFPlayer>()->m_flInvisibility() : -1.0f;

	if (flOldInvisibility > 0.99f)
	{
		pEntity->As<C_TFPlayer>()->m_flInvisibility() = 0.0f;
		I::RenderView->SetBlend(0.0f);
	}

	pEntity->DrawModel(STUDIO_RENDER);

	if (flOldInvisibility > 0.99f)
	{
		pEntity->As<C_TFPlayer>()->m_flInvisibility() = flOldInvisibility;
		I::RenderView->SetBlend(1.0f);
	}

	m_mapDrawnEntities[pEntity] = true;

	m_bRendering = false;
}

void CMaterials::RunLagRecords()
{
	const auto pRenderContext = I::MaterialSystem->GetRenderContext();

	if (!pRenderContext || !CFG::Materials_Players_Active || CFG::Materials_Players_Ignore_LagRecords)
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	const auto pWeapon = H::Entities->GetWeapon();

	if (!pWeapon)
		return;

	const auto weaponType = H::AimUtils->GetWeaponType(pWeapon);

	if (weaponType == EWeaponType::HITSCAN)
	{
		const auto vars = CFG::GetAimbotSettings(pLocal->m_iClass());
		if (!vars.Active
			|| !vars.Hitscan_Active
			|| !vars.Target_Players
			|| !vars.Hitscan_Target_LagRecords)
			return;
	}
	else if (weaponType == EWeaponType::MELEE)
	{
		const auto vars = CFG::GetAimbotSettings(pLocal->m_iClass());
		if (!vars.Active
			|| !vars.Melee_Active
			|| !vars.Target_Players
			|| !vars.Melee_Target_LagRecords)
			return;
	}
	else
	{
		return;
	}

	m_bRenderingOriginalMat = false;

	I::RenderView->SetColorModulation(CFG::Color_LagRecords);

	I::ModelRender->ForcedMaterialOverride(CFG::Materials_Players_LagRecords_Style == 0 ? m_pFlatNoInvis : m_pShadedNoInvis);

	if (CFG::Materials_Players_No_Depth)
		pRenderContext->DepthRange(0.0f, 0.2f);

	float flAlpha = ColorUtils::ToFloat(CFG::Color_LagRecords.a);

	for (const auto pEntity : H::Entities->GetGroup(EEntGroup::PLAYERS_ENEMIES))
	{
		if (!pEntity)
			continue;

		const auto pPlayer = pEntity->As<C_TFPlayer>();

		if (pPlayer->deadflag())
			continue;

		int nRecords = 0;

		if (!F::LagRecords->HasRecords(pPlayer, &nRecords))
			continue;

		if (nRecords <= 0)
			continue;

		if (CFG::Materials_Players_LagRecords_Style == 0)
		{
			for (int n = 1; n < nRecords; n += 3)
			{
				const auto pRecord = F::LagRecords->GetRecord(pPlayer, n, true);

				if (!pRecord || !F::VisualUtils->IsOnScreenNoEntity(pLocal, pRecord->AbsOrigin) || !F::LagRecords->DiffersFromCurrent(pRecord))
					continue;

				I::RenderView->SetBlend(Math::RemapValClamped(static_cast<float>(n), 1.0f, static_cast<float>(nRecords), 0.25f, 0.04f) * flAlpha);

				F::LagRecordMatrixHelper->Set(pRecord);
				m_bRendering = true;
				const float flOldInvisibility = pPlayer->m_flInvisibility();
				pPlayer->m_flInvisibility() = 0.0f;
				pPlayer->DrawModel(STUDIO_RENDER | STUDIO_NOSHADOWS);
				pPlayer->m_flInvisibility() = flOldInvisibility;
				m_bRendering = false;
				F::LagRecordMatrixHelper->Restore();
			}
		}
		else
		{
			const auto pRecord = F::LagRecords->GetRecord(pPlayer, nRecords - 1, true);

			if (!pRecord || !F::VisualUtils->IsOnScreenNoEntity(pLocal, pRecord->AbsOrigin) || !F::LagRecords->DiffersFromCurrent(pRecord))
				continue;

			I::RenderView->SetBlend(flAlpha);

			F::LagRecordMatrixHelper->Set(pRecord);
			m_bRendering = true;
			const float flOldInvisibility = pPlayer->m_flInvisibility();
			pPlayer->m_flInvisibility() = 0.0f;
			pPlayer->DrawModel(STUDIO_RENDER | STUDIO_NOSHADOWS);
			pPlayer->m_flInvisibility() = flOldInvisibility;
			m_bRendering = false;
			F::LagRecordMatrixHelper->Restore();
		}
	}

	I::ModelRender->ForcedMaterialOverride(nullptr);

	if (CFG::Materials_Players_No_Depth)
		pRenderContext->DepthRange(0.0f, 1.0f);

	I::RenderView->SetBlend(1.0f);
}

void CMaterials::Run()
{
	Initialize();

	if (!m_mapDrawnEntities.empty())
		m_mapDrawnEntities.clear();

	if (!CFG::Materials_Active || I::EngineVGui->IsGameUIVisible() || F::SpyCamera->IsRendering())
		return;

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	const auto pRenderContext = I::MaterialSystem->GetRenderContext();

	if (!pRenderContext)
		return;

	const auto pLocal = H::Entities->GetLocal();

	if (!pLocal)
		return;

	m_pGlowSelfillumTint->SetVecValue(0.03f, 0.03f, 0.03f);

	RunLagRecords();
	RunFakeChams();
	RunHitChams();

	auto GetMaterial = [&](int nIndex) -> IMaterial* {
		//don't forget to change me if more materials are added!
		m_bRenderingOriginalMat = nIndex == 0 || nIndex > 5;

		switch (nIndex)
		{
		case 0: return nullptr;
		case 1: return m_pFlat;
		case 2: return m_pShaded;
		case 3: return m_pGlossy;
		case 4: return m_pGlow;
		case 5: return m_pPlastic;
		default: return nullptr;
		}
	};

	if (CFG::Materials_Players_Active)
	{
		I::RenderView->SetColorModulation(1.0f, 1.0f, 1.0f);

		const auto pMaterial = GetMaterial(CFG::Materials_Players_Material);

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(pMaterial);

		if (CFG::Materials_Players_Alpha < 1.0f)
			I::RenderView->SetBlend(CFG::Materials_Players_Alpha);

		for (const auto pEntity : H::Entities->GetGroup(EEntGroup::PLAYERS_ALL))
		{
			if (!pEntity)
				continue;

			const auto pPlayer = pEntity->As<C_TFPlayer>();

			if (pPlayer->deadflag())
				continue;

			const bool bIsLocal = pPlayer == pLocal;
			const bool bIsFriend = pPlayer->IsPlayerOnSteamFriendsList();

			if (CFG::Materials_Players_Ignore_Local && bIsLocal)
				continue;

			if (CFG::Materials_Players_Ignore_Friends && bIsFriend)
				continue;

			if (!bIsLocal)
			{
				if (!bIsFriend)
				{
					if (CFG::Materials_Players_Ignore_Teammates && pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
					{
						if (CFG::Materials_Players_Show_Teammate_Medics)
						{
							if (pPlayer->m_iClass() != TF_CLASS_MEDIC)
								continue;
						}

						else
						{
							continue;
						}
					}

					if (CFG::Materials_Players_Ignore_Enemies && pPlayer->m_iTeamNum() != pLocal->m_iTeamNum())
						continue;
				}
			}

			if (!F::VisualUtils->IsOnScreen(pLocal, pPlayer))
				continue;

			const auto entColor = F::VisualUtils->GetEntityColor(pLocal, pPlayer);

			if (CFG::Materials_Players_XQZ)
			{
				IMaterial* pInvisMat = m_pFlatInvis;
				if (CFG::Materials_Players_Material == 2 || CFG::Materials_Players_Material == 3 || CFG::Materials_Players_Material == 4 || CFG::Materials_Players_Material == 5)
				{
					pInvisMat = m_pShadedInvis;
				}

				I::ModelRender->ForcedMaterialOverride(pInvisMat);
				
				PlayerPriority pi = {};
				bool bIsCheater = pPlayer != pLocal && F::Players->GetInfo(pPlayer->entindex(), pi) && pi.Cheater;

				I::RenderView->SetColorModulation(bIsCheater ? CFG::Color_Cheater : CFG::Color_Materials_Players_Invis);
				
				DrawEntity(pPlayer);

				C_BaseEntity* pAttach = pPlayer->FirstMoveChild();
				for (int n = 0; n < 32; n++)
				{
					if (!pAttach) break;
					if (pAttach->ShouldDraw()) DrawEntity(pAttach);
					pAttach = pAttach->NextMovePeer();
				}

				I::ModelRender->ForcedMaterialOverride(pMaterial);
				
				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(entColor);
					
				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(entColor.r), ColorUtils::ToFloat(entColor.g), ColorUtils::ToFloat(entColor.b));

				DrawEntity(pPlayer);

				pAttach = pPlayer->FirstMoveChild();
				for (int n = 0; n < 32; n++)
				{
					if (!pAttach) break;
					if (pAttach->ShouldDraw()) DrawEntity(pAttach);
					pAttach = pAttach->NextMovePeer();
				}
			}
			else
			{
				if (CFG::Materials_Players_No_Depth)
					pRenderContext->DepthRange(0.0f, 0.2f);
				else
					pRenderContext->DepthRange(0.0f, 1.0f);

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(entColor);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(entColor.r), ColorUtils::ToFloat(entColor.g), ColorUtils::ToFloat(entColor.b));

				DrawEntity(pPlayer);

				C_BaseEntity* pAttach = pPlayer->FirstMoveChild();
				for (int n = 0; n < 32; n++)
				{
					if (!pAttach) break;
					if (pAttach->ShouldDraw()) DrawEntity(pAttach);
					pAttach = pAttach->NextMovePeer();
				}
			}
		}

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(nullptr);

		if (CFG::Materials_Players_Alpha < 1.0f)
			I::RenderView->SetBlend(1.0f);

		if (CFG::Materials_Players_No_Depth)
			pRenderContext->DepthRange(0.0f, 1.0f);
	}

	if (CFG::Materials_Buildings_Active)
	{
		I::RenderView->SetColorModulation(1.0f, 1.0f, 1.0f);

		const auto pMaterial = GetMaterial(CFG::Materials_Buildings_Material);

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(pMaterial);

		if (CFG::Materials_Buildings_Alpha < 1.0f)
			I::RenderView->SetBlend(CFG::Materials_Buildings_Alpha);

		if (CFG::Materials_Buildings_No_Depth)
			pRenderContext->DepthRange(0.0f, 0.2f);

		for (const auto pEntity : H::Entities->GetGroup(EEntGroup::BUILDINGS_ALL))
		{
			if (!pEntity)
				continue;

			const auto pBuilding = pEntity->As<C_BaseObject>();

			if (pBuilding->m_bPlacing())
				continue;

			const bool bIsLocal = F::VisualUtils->IsEntityOwnedBy(pBuilding, pLocal);

			if (CFG::Materials_Buildings_Ignore_Local && bIsLocal)
				continue;

			if (!bIsLocal)
			{
				if (CFG::Materials_Buildings_Ignore_Teammates && pBuilding->m_iTeamNum() == pLocal->m_iTeamNum())
				{
					if (CFG::Materials_Buildings_Show_Teammate_Dispensers)
					{
						if (pBuilding->GetClassId() != ETFClassIds::CObjectDispenser)
							continue;
					}

					else
					{
						continue;
					}
				}

				if (CFG::Materials_Buildings_Ignore_Enemies && pBuilding->m_iTeamNum() != pLocal->m_iTeamNum())
					continue;
			}

			if (!F::VisualUtils->IsOnScreen(pLocal, pBuilding))
				continue;

			const auto entColor = F::VisualUtils->GetEntityColor(pLocal, pBuilding);

			if (pMaterial && pMaterial != m_pGlow)
				I::RenderView->SetColorModulation(entColor);

			if (pMaterial == m_pGlow)
				m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(entColor.r), ColorUtils::ToFloat(entColor.g), ColorUtils::ToFloat(entColor.b));

			DrawEntity(pBuilding);
		}

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(nullptr);

		if (CFG::Materials_Buildings_Alpha < 1.0f)
			I::RenderView->SetBlend(1.0f);

		if (CFG::Materials_Buildings_No_Depth)
			pRenderContext->DepthRange(0.0f, 1.0f);
	}

	if (CFG::Materials_World_Active)
	{
		I::RenderView->SetColorModulation(1.0f, 1.0f, 1.0f);

		const auto pMaterial = GetMaterial(CFG::Materials_World_Material);

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(pMaterial);

		if (CFG::Materials_World_Alpha < 1.0f)
			I::RenderView->SetBlend(CFG::Materials_World_Alpha);

		if (CFG::Materials_World_No_Depth)
			pRenderContext->DepthRange(0.0f, 0.2f);

		if (!CFG::Materials_World_Ignore_HealthPacks)
		{
			const auto color = CFG::Color_HealthPack;

			for (const auto pEntity : H::Entities->GetGroup(EEntGroup::HEALTHPACKS))
			{
				if (!pEntity || !F::VisualUtils->IsOnScreen(pLocal, pEntity))
					continue;

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(color);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(color.r), ColorUtils::ToFloat(color.g), ColorUtils::ToFloat(color.b));

				DrawEntity(pEntity);
			}
		}

		if (!CFG::Materials_World_Ignore_AmmoPacks)
		{
			const auto color = CFG::Color_AmmoPack;

			for (const auto pEntity : H::Entities->GetGroup(EEntGroup::AMMOPACKS))
			{
				if (!pEntity || !F::VisualUtils->IsOnScreen(pLocal, pEntity))
					continue;

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(color);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(color.r), ColorUtils::ToFloat(color.g), ColorUtils::ToFloat(color.b));

				DrawEntity(pEntity);
			}
		}

		if (!CFG::Materials_World_Ignore_Halloween_Gift)
		{
			const auto color = CFG::Color_Halloween_Gift;

			for (const auto pEntity : H::Entities->GetGroup(EEntGroup::HALLOWEEN_GIFT))
			{
				if (!pEntity || !pEntity->ShouldDraw() || !F::VisualUtils->IsOnScreen(pLocal, pEntity))
					continue;

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(color);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(color.r), ColorUtils::ToFloat(color.g), ColorUtils::ToFloat(color.b));

				DrawEntity(pEntity);
			}
		}

		if (!CFG::Materials_World_Ignore_MVM_Money)
		{
			const auto color = CFG::Color_MVM_Money;

			for (const auto pEntity : H::Entities->GetGroup(EEntGroup::MVM_MONEY))
			{
				if (!pEntity || !pEntity->ShouldDraw() || !F::VisualUtils->IsOnScreen(pLocal, pEntity))
					continue;

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(color);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(color.r), ColorUtils::ToFloat(color.g), ColorUtils::ToFloat(color.b));

				DrawEntity(pEntity);
			}
		}

		const bool bIgnoringAllProjectiles = CFG::Materials_World_Ignore_LocalProjectiles
			&& CFG::Materials_World_Ignore_EnemyProjectiles
			&& CFG::Materials_World_Ignore_TeammateProjectiles;

		if (!bIgnoringAllProjectiles)
		{
			for (const auto pEntity : H::Entities->GetGroup(EEntGroup::PROJECTILES_ALL))
			{
				if (!pEntity || !pEntity->ShouldDraw())
					continue;

				const bool bIsLocal = F::VisualUtils->IsEntityOwnedBy(pEntity, pLocal);

				if (CFG::Materials_World_Ignore_LocalProjectiles && bIsLocal)
					continue;

				if (!bIsLocal)
				{
					if (CFG::Materials_World_Ignore_EnemyProjectiles && pEntity->m_iTeamNum() != pLocal->m_iTeamNum())
						continue;

					if (CFG::Materials_World_Ignore_TeammateProjectiles && pEntity->m_iTeamNum() == pLocal->m_iTeamNum())
						continue;
				}

				if (!F::VisualUtils->IsOnScreen(pLocal, pEntity))
					continue;

				const auto color = F::VisualUtils->GetEntityColor(pLocal, pEntity);

				if (pMaterial && pMaterial != m_pGlow)
					I::RenderView->SetColorModulation(color);

				if (pMaterial == m_pGlow)
					m_pGlowEnvmapTint->SetVecValue(ColorUtils::ToFloat(color.r), ColorUtils::ToFloat(color.g), ColorUtils::ToFloat(color.b));

				DrawEntity(pEntity);
			}
		}

		if (pMaterial)
			I::ModelRender->ForcedMaterialOverride(nullptr);

		if (CFG::Materials_World_Alpha < 1.0f)
			I::RenderView->SetBlend(1.0f);

		if (CFG::Materials_World_No_Depth)
			pRenderContext->DepthRange(0.0f, 1.0f);
	}
}

void CMaterials::CleanUp()
{
	m_bCleaningUp = true;

	if (m_pFlat)
	{
		m_pFlat->DecrementReferenceCount();
		m_pFlat->DeleteIfUnreferenced();
		m_pFlat = nullptr;
	}

	if (m_pShaded)
	{
		m_pShaded->DecrementReferenceCount();
		m_pShaded->DeleteIfUnreferenced();
		m_pShaded = nullptr;
	}

	if (m_pGlossy)
	{
		m_pGlossy->DecrementReferenceCount();
		m_pGlossy->DeleteIfUnreferenced();
		m_pGlossy = nullptr;
	}

	if (m_pGlow)
	{
		m_pGlow->DecrementReferenceCount();
		m_pGlow->DeleteIfUnreferenced();
		m_pGlow = nullptr;
		m_pGlowEnvmapTint = nullptr;
		m_pGlowSelfillumTint = nullptr;
	}

	if (m_pPlastic)
	{
		m_pPlastic->DecrementReferenceCount();
		m_pPlastic->DeleteIfUnreferenced();
		m_pPlastic = nullptr;
	}

	if (m_pFlatNoInvis)
	{
		m_pFlatNoInvis->DecrementReferenceCount();
		m_pFlatNoInvis->DeleteIfUnreferenced();
		m_pFlatNoInvis = nullptr;
	}

	if (m_pShadedNoInvis)
	{
		m_pShadedNoInvis->DecrementReferenceCount();
		m_pShadedNoInvis->DeleteIfUnreferenced();
		m_pShadedNoInvis = nullptr;
	}

	if (m_pFlatInvis)
	{
		m_pFlatInvis->DecrementReferenceCount();
		m_pFlatInvis->DeleteIfUnreferenced();
		m_pFlatInvis = nullptr;
	}

	if (m_pShadedInvis)
	{
		m_pShadedInvis->DecrementReferenceCount();
		m_pShadedInvis->DeleteIfUnreferenced();
		m_pShadedInvis = nullptr;
	}

	m_bCleaningUp = false;
}

void CMaterials::RunFakeChams()
{
	if (!CFG::AntiAim_Active || !CFG::Materials_Fake_Chams || !G::bFakeBonesValid || !CFG::Materials_Active || I::EngineVGui->IsGameUIVisible() || F::SpyCamera->IsRendering())
		return;

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
		return;

	const auto pLocal = H::Entities->GetLocal();
	if (!pLocal || pLocal->deadflag() || pLocal->IsUbered() || pLocal->InCond(TF_COND_HALLOWEEN_GHOST_MODE))
		return;

	auto GetMaterial = [&](int nIndex) -> IMaterial* {
		switch (nIndex)
		{
		case 0: return nullptr;
		case 1: return m_pFlat;
		case 2: return m_pShaded;
		case 3: return m_pGlossy;

		case 4: return m_pGlow;
		case 5: return m_pPlastic;
		default: return nullptr;
		}
	};
	const auto pMaterial = GetMaterial(CFG::Materials_Fake_Chams_Material);
	if (!pMaterial)
		return;

	I::RenderView->SetColorModulation(CFG::Color_Fake_Chams);
	I::ModelRender->ForcedMaterialOverride(pMaterial);
	I::RenderView->SetBlend(CFG::Materials_Fake_Chams_Alpha);

	const auto pCachedBoneData = pLocal->GetCachedBoneData();
	if (pCachedBoneData)
	{
		matrix3x4_t aRealMatrix[128];
		memcpy(aRealMatrix, pCachedBoneData->Base(), sizeof(matrix3x4_t) * pCachedBoneData->Count());

		memcpy(pCachedBoneData->Base(), G::FakeBoneMatrix, sizeof(matrix3x4_t) * std::min(128, pCachedBoneData->Count()));

		m_bRendering = true;
		const float flOldInvisibility = pLocal->m_flInvisibility();
		pLocal->m_flInvisibility() = 0.0f;

		pLocal->DrawModel(STUDIO_RENDER | STUDIO_NOSHADOWS);

		pLocal->m_flInvisibility() = flOldInvisibility;
		m_bRendering = false;

		memcpy(pCachedBoneData->Base(), aRealMatrix, sizeof(matrix3x4_t) * pCachedBoneData->Count());
	}

	I::ModelRender->ForcedMaterialOverride(nullptr);
	I::RenderView->SetBlend(1.0f);
}

void CMaterials::AddHitCham(C_TFPlayer* pPlayer)
{
	if (!CFG::Materials_HitChams_Active || !pPlayer)
		return;

	const auto pCachedBoneData = pPlayer->GetCachedBoneData();
	if (!pCachedBoneData)
		return;

	HitCham_t cham = {};
	cham.entindex = pPlayer->entindex();
	cham.flTime = I::GlobalVars->curtime;
	cham.nBones = std::min(128, pCachedBoneData->Count());
	std::memcpy(cham.BoneMatrix, pCachedBoneData->Base(), sizeof(matrix3x4_t) * cham.nBones);
	cham.vAbsOrigin = pPlayer->GetAbsOrigin();
	cham.vAbsAngles = pPlayer->GetAbsAngles();
	cham.pModel = pPlayer->GetModel();
	cham.nSkin = pPlayer->m_nSkin();
	cham.nBody = pPlayer->m_nBody();
	cham.nHitboxSet = pPlayer->m_nHitboxSet();
	cham.instance = pPlayer->GetModelInstance();

	m_vecHitChams.push_back(cham);
	
	// Keep a limit on the number of hit chams to prevent excessive memory/performance issues
	if (m_vecHitChams.size() > 32)
	{
		m_vecHitChams.erase(m_vecHitChams.begin());
	}
}

void CMaterials::RunHitChams()
{
	if (!CFG::Materials_HitChams_Active || !CFG::Materials_Active || I::EngineVGui->IsGameUIVisible() || F::SpyCamera->IsRendering())
	{
		if (!m_vecHitChams.empty())
			m_vecHitChams.clear();
		return;
	}

	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
		return;

	const auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
		return;

	const float curTime = I::GlobalVars->curtime;
	const float duration = std::max(0.1f, CFG::Materials_HitChams_Duration);

	// Remove expired ones
	std::erase_if(m_vecHitChams, [&](const HitCham_t& c) {
		return curTime - c.flTime > duration;
	});

	if (m_vecHitChams.empty())
		return;

	auto GetMaterial = [&](int nIndex) -> IMaterial* {
		switch (nIndex)
		{
		case 0: return m_pFlatNoInvis;
		case 1: return m_pShadedNoInvis;
		case 2: return m_pGlossy;
		case 3: return m_pGlow;
		case 4: return m_pPlastic;
		default: return m_pFlatNoInvis;
		}
	};

	IMaterial* pMaterial = GetMaterial(CFG::Materials_HitChams_Style);
	if (!pMaterial)
		return;

	I::RenderView->SetColorModulation(CFG::Color_HitChams);
	I::ModelRender->ForcedMaterialOverride(pMaterial);

	for (const auto& cham : m_vecHitChams)
	{
		const float elapsed = curTime - cham.flTime;
		const float alphaPerc = 1.0f - (elapsed / duration);
		if (alphaPerc <= 0.0f)
			continue;

		if (!cham.pModel)
			continue;

		// Try to find the original player entity to use as renderable, fallback to local player if dormant/nullptr
		IClientRenderable* pRenderable = nullptr;
		const auto pPlayer = I::ClientEntityList->GetClientEntity(cham.entindex)->As<C_TFPlayer>();
		if (pPlayer && !pPlayer->IsDormant())
		{
			pRenderable = pPlayer;
		}
		else
		{
			pRenderable = pLocal;
		}

		I::RenderView->SetBlend(alphaPerc * ColorUtils::ToFloat(CFG::Color_HitChams.a));

		matrix3x4_t modelToWorld = {};
		Math::AngleMatrix(cham.vAbsAngles, modelToWorld);
		modelToWorld[0][3] = cham.vAbsOrigin.x;
		modelToWorld[1][3] = cham.vAbsOrigin.y;
		modelToWorld[2][3] = cham.vAbsOrigin.z;

		ModelRenderInfo_t info = {};
		info.origin = cham.vAbsOrigin;
		info.angles = cham.vAbsAngles;
		info.pRenderable = pRenderable;
		info.pModel = cham.pModel;
		info.pModelToWorld = &modelToWorld;
		info.flags = STUDIO_RENDER | STUDIO_NOSHADOWS;
		info.entity_index = cham.entindex;
		info.skin = cham.nSkin;
		info.body = cham.nBody;
		info.hitboxset = cham.nHitboxSet;
		info.instance = cham.instance;

		DrawModelState_t state;
		matrix3x4_t* pBoneToWorldOut = nullptr;

		m_bRendering = true;
		if (I::ModelRender->DrawModelSetup(info, &state, nullptr, &pBoneToWorldOut))
		{
			I::ModelRender->DrawModelExecute(state, info, const_cast<matrix3x4_t*>(cham.BoneMatrix));
		}
		m_bRendering = false;
	}

	I::ModelRender->ForcedMaterialOverride(nullptr);
	I::RenderView->SetBlend(1.0f);
}
