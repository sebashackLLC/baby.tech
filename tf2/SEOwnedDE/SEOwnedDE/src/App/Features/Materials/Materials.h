#pragma once

#include "../../../SDK/SDK.h"

struct HitCham_t
{
	int entindex = 0;
	float flTime = 0.0f;
	matrix3x4_t BoneMatrix[128] = {};
	int nBones = 0;
	Vec3 vAbsOrigin = {};
	Vec3 vAbsAngles = {};
	const model_t* pModel = nullptr;
	int nSkin = 0;
	int nBody = 0;
	int nHitboxSet = 0;
	ModelInstanceHandle_t instance = MODEL_INSTANCE_INVALID;
};

class CMaterials
{
	void Initialize();

	std::map<C_BaseEntity*, bool> m_mapDrawnEntities = {};
	bool m_bRendering = false;
	bool m_bRenderingOriginalMat = false;
	bool m_bCleaningUp = false;

	std::vector<HitCham_t> m_vecHitChams = {};

	void DrawEntity(C_BaseEntity* pEntity);
	void RunLagRecords();
	void RunFakeChams();
	void RunHitChams();

public:
	void AddHitCham(C_TFPlayer* pPlayer);
	IMaterial* m_pFlat = nullptr;
	IMaterial* m_pShaded = nullptr;
	IMaterial* m_pGlossy = nullptr;
	IMaterial* m_pGlow = nullptr;
	IMaterial* m_pPlastic = nullptr;
	IMaterialVar* m_pGlowEnvmapTint = nullptr;
	IMaterialVar* m_pGlowSelfillumTint = nullptr;
	IMaterial* m_pFlatNoInvis = nullptr;
	IMaterial* m_pShadedNoInvis = nullptr;
	IMaterial* m_pFlatInvis = nullptr;
	IMaterial* m_pShadedInvis = nullptr;

	void Run();
	void CleanUp();

	bool HasDrawn(C_BaseEntity* pEntity)
	{
		return m_mapDrawnEntities.contains(pEntity);
	}

	bool IsRendering()
	{
		return m_bRendering;
	}

	bool IsRenderingOriginalMat()
	{
		return m_bRenderingOriginalMat;
	}

	bool IsUsedMaterial(const IMaterial* pMaterial)
	{
		return pMaterial == m_pFlat
			|| pMaterial == m_pShaded
			|| pMaterial == m_pGlossy
			|| pMaterial == m_pGlow
			|| pMaterial == m_pPlastic
			|| pMaterial == m_pFlatNoInvis
			|| pMaterial == m_pShadedNoInvis;
	}

	bool IsCleaningUp() { return m_bCleaningUp; }
};

MAKE_SINGLETON_SCOPED(CMaterials, Materials, F);
