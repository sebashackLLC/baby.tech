#pragma once

#include "../../../SDK/SDK.h"

class CMiscVisuals
{
public:
	void AimbotFOVCircle();
	void ViewModelSway();
	void DetailProps();
	void ShiftBar();

	void SniperLines();
	void ProjectileArc();

	void CustomFOV(CViewSetup* pSetup);
	void Thirdperson(CViewSetup* pSetup);
	void InfoPanels();
	void RijinPanels();
	void CowboyPanels();

	struct ScreenNotification_t
	{
		std::string text;
		float spawnTime = 0.0f;
		float duration = 3.5f;
	};

	std::vector<ScreenNotification_t> m_DamageNotifications;
	void AddDamageNotification(const std::string& text);
	void DrawDamageNotifications();

	bool m_bWelcomeShown = false;
	void ShowWelcomeNotification();
};

MAKE_SINGLETON_SCOPED(CMiscVisuals, MiscVisuals, F);
