#include "../../SDK/SDK.h"

#include "../Features/SpyCamera/SpyCamera.h"
#include "../Features/CFG.h"

MAKE_HOOK(CViewRender_RenderView, Memory::GetVFunc(I::ViewRender, 6), void, __fastcall,
	void* ecx, const CViewSetup& view, int nClearFlags, int whatToDraw)
{
	if (CFG::Visuals_Bloom)
	{
		CViewSetup& nonConstView = const_cast<CViewSetup&>(view);
		nonConstView.m_bDoBloomAndToneMapping = true;

		static auto mat_force_bloom = I::CVar->FindVar("mat_force_bloom");
		if (mat_force_bloom)
			mat_force_bloom->SetValue(1);

		static auto mat_bloomscale = I::CVar->FindVar("mat_bloomscale");
		if (mat_bloomscale)
			mat_bloomscale->SetValue(CFG::Visuals_Bloom_Scale);

		static auto mat_bloom_scalefactor_scalar = I::CVar->FindVar("mat_bloom_scalefactor_scalar");
		if (mat_bloom_scalefactor_scalar)
			mat_bloom_scalefactor_scalar->SetValue(CFG::Visuals_Bloom_Scale);

		static auto mat_postprocess_enable = I::CVar->FindVar("mat_postprocess_enable");
		if (mat_postprocess_enable)
			mat_postprocess_enable->SetValue(1);

		static auto mat_hdr_tonemapscale = I::CVar->FindVar("mat_hdr_tonemapscale");
		if (mat_hdr_tonemapscale)
			mat_hdr_tonemapscale->SetValue(1.0f);

		static auto mat_autoexposure_max = I::CVar->FindVar("mat_autoexposure_max");
		if (mat_autoexposure_max)
			mat_autoexposure_max->SetValue(1.0f);

		static auto mat_autoexposure_min = I::CVar->FindVar("mat_autoexposure_min");
		if (mat_autoexposure_min)
			mat_autoexposure_min->SetValue(1.0f);
	}
	else
	{
		static auto mat_force_bloom = I::CVar->FindVar("mat_force_bloom");
		if (mat_force_bloom)
			mat_force_bloom->SetValue(0);
	}
	if (CFG::Visuals_MotionBlur)
	{
		static auto mat_motion_blur_enabled = I::CVar->FindVar("mat_motion_blur_enabled");
		if (mat_motion_blur_enabled)
			mat_motion_blur_enabled->SetValue(1);

		static auto mat_motion_blur_strength = I::CVar->FindVar("mat_motion_blur_strength");
		if (mat_motion_blur_strength)
			mat_motion_blur_strength->SetValue(CFG::Visuals_MotionBlur_Strength);

		static auto mat_motion_blur_forward_enabled = I::CVar->FindVar("mat_motion_blur_forward_enabled");
		if (mat_motion_blur_forward_enabled)
			mat_motion_blur_forward_enabled->SetValue(1);
	}
	else
	{
		static auto mat_motion_blur_enabled = I::CVar->FindVar("mat_motion_blur_enabled");
		if (mat_motion_blur_enabled)
			mat_motion_blur_enabled->SetValue(0);
	}

	CALL_ORIGINAL(ecx, view, nClearFlags, whatToDraw);

	F::SpyCamera->UpdateViewSetup(view);
}
