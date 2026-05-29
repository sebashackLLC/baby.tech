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

	struct BulletTracer_t
	{
		Vec3 m_vStart;
		Vec3 m_vEnd;
		float m_flLifeTime;
		float m_flMaxLifeTime;
		Color_t m_Color;
	};
	std::vector<BulletTracer_t> m_BulletTracers;
	void AddBulletTracer(const Vec3& start, const Vec3& end, Color_t color);
	void DrawBulletTracers();

	struct Hitmarker_t
	{
		Vec3 m_vPos;
		float m_flLifeTime;
		float m_flMaxLifeTime;
		Color_t m_Color;
	};
	std::vector<Hitmarker_t> m_Hitmarkers;
	void AddHitmarker(const Vec3& pos, Color_t color);
	void DrawHitmarkers();

	Vec3 m_vLastShotImpactPos = {};
	float m_flLastShotImpactTime = 0.0f;
};

MAKE_SINGLETON_SCOPED(CMiscVisuals, MiscVisuals, F);
