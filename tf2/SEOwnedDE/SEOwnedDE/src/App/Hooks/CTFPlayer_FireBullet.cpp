#include "../../SDK/SDK.h"

#include "../Features/CFG.h"
#include "../Features/MiscVisuals/MiscVisuals.h"

MAKE_SIGNATURE(CTFPlayer_FireBullet, "client.dll", "48 89 74 24 ? 55 57 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? F3 41 0F 10 58", 0x0);

MAKE_HOOK(CTFPlayer_FireBullet, Signatures::CTFPlayer_FireBullet.Get(), void, __fastcall,
	C_TFPlayer* ecx, C_TFWeaponBase* pWpn, FireBulletsInfo_t& info, bool bDoEffects, int nDamageType, int nCustomDamageType)
{
	if (auto pLocal = H::Entities->GetLocal())
	{
		if (ecx == pLocal)
		{
			if (CFG::Visuals_Tracer_Type)
			{
				if (nDamageType & DMG_CRITICAL)
				{
					nDamageType &= ~DMG_CRITICAL;
				}

				info.m_iTracerFreq = 1;
			}

			if (CFG::Visuals_Beams_Active)
			{
				info.m_iTracerFreq = 0;

				Vec3 vStart = {};
				Vec3 vEnd = {};

				if (auto pWeapon = pLocal->m_hActiveWeapon().Get())
				{
					Vec3 angles = {};

					if (auto pAttachEnt = pWpn->GetAppropriateWorldOrViewModel())
						pAttachEnt->GetAttachment(pWeapon->LookupAttachment("muzzle"), vStart, angles);
				}

				trace_t trace = {};
				CTraceFilterHitscan filter = {};
				H::AimUtils->Trace(info.m_vecSrc, info.m_vecSrc + (info.m_vecDirShooting * info.m_flDistance), (MASK_SHOT | CONTENTS_GRATE), &filter, &trace);

				vEnd = trace.endpos;

				if (trace.m_pEnt && trace.m_pEnt->GetClassId() == ETFClassIds::CTFPlayer && trace.m_pEnt->m_iTeamNum() != pLocal->m_iTeamNum())
				{
					F::MiscVisuals->m_vLastShotImpactPos = trace.endpos;
					F::MiscVisuals->m_flLastShotImpactTime = I::GlobalVars->curtime;
				}

				if (vStart.IsZero())
					vStart = info.m_vecSrc;

				F::MiscVisuals->AddBulletTracer(vStart, vEnd, CFG::Color_Beams);
			}
		}
	}

	CALL_ORIGINAL(ecx, pWpn, info, bDoEffects, nDamageType, nCustomDamageType);
}
