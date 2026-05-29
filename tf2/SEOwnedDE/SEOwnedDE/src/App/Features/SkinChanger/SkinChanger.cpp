#include "SkinChanger.h"

#include <array>
#include <format>
#include <nlohmann/json.hpp>

MAKE_SIGNATURE(GetItemSchema, "client.dll", "48 83 EC ? E8 ? ? ? ? 48 83 C0 ? 48 83 C4 ? C3 CC CC CC", 0x0);
MAKE_SIGNATURE(CEconItemSchema_GetAttributeDefinition, "client.dll", "89 54 24 ? 53 48 83 EC ? 48 8B D9 48 8D 54 24 ? 48 81 C1 ? ? ? ? E8 ? ? ? ? 8B D0 3B 83 ? ? ? ? 73 ? 8B 83 ? ? ? ? 83 F8 ? 74 ? 3B D0 7F ? 48 81 C3 ? ? ? ? 44 8B C2 83 FA ? 74 ? 48 8B 03 8B CA", 0x0);
MAKE_SIGNATURE(CAttributeList_SetRuntimeAttributeValue, "client.dll", "48 89 5C 24 10 55 56 57 48 8B EC 48 83 EC 50 44", 0x0);

#include <fnv1a.h>

#define HashCase(val) case FNV1A::HashConst(#val): return attributes::val

uint16_t attributes::StringToAttribute(std::string str)
{
	FNV1A_t hash = FNV1A::Hash(str.c_str());

	switch (hash)
	{
		HashCase(paintkit_proto_def_index);
		HashCase(custom_paintkit_seed_lo);
		HashCase(custom_paintkit_seed_hi);
		HashCase(has_team_color_paintkit);
		HashCase(set_item_texture_wear);
		HashCase(weapon_allow_inspect);
		HashCase(set_attached_particle_static);
		HashCase(set_attached_particle);
		HashCase(is_festivized);
		HashCase(is_australium_item);
		HashCase(loot_rarity);
		HashCase(item_style_override);
		HashCase(set_turn_to_gold);
		HashCase(killstreak_tier);
		HashCase(killstreak_effect);
		HashCase(killstreak_idleeffect);
		HashCase(halloween_pumpkin_explosions);
		HashCase(halloween_green_flames);
		HashCase(halloween_voice_modulation);
		HashCase(add_jingle_to_footsteps);
		HashCase(set_custom_buildmenu);
		default:
			return 0;
	}
}

float IntToStupidFloat(int desiredValue)
{
	return *reinterpret_cast<float*>(&desiredValue);
}

int StupidFloatToInt(float desiredValue)
{
	return *reinterpret_cast<int*>(&desiredValue);
}

class CEconItemAttribute
{
public:
	void* pad = 0;
	unsigned int m_iAttributeDefinitionIndex;
	union
	{
		int m_iRawValue32;
		float m_flValue;
	};
	int m_nRefundableCurrency = 0;

	inline CEconItemAttribute(uint16_t iAttributeDefinitionIndex, float flValue)
	{
		m_iAttributeDefinitionIndex = iAttributeDefinitionIndex;
		m_flValue = flValue;
	}
};

class CAttributeList
{
public:
	void* pad;
	CUtlVector<CEconItemAttribute> m_Attributes;
	void* m_pManager;

	inline void AddAttribute(int iIndex, float flValue)
	{
		if (m_Attributes.Count() > 14)
			return;

		CEconItemAttribute attr(iIndex, flValue);

		m_Attributes.AddToTail(attr);
	}

	using GetItemSchemaFN = void* (__fastcall*)();
	using GetAttributeDefinitionFN = void* (__fastcall*)(void*, int);
	using SetRuntimeAttributeValueFN = void(__fastcall*)(CAttributeList*, void*, float);

	void SetAttribute(int index, float value)
	{
		auto schema = reinterpret_cast<GetItemSchemaFN>(Signatures::GetItemSchema.Get())();

		auto attributeDefinition = reinterpret_cast<GetAttributeDefinitionFN>(Signatures::CEconItemSchema_GetAttributeDefinition.Get())(schema, index);
		if (!attributeDefinition)
			return;

		reinterpret_cast<SetRuntimeAttributeValueFN>(Signatures::CAttributeList_SetRuntimeAttributeValue.Get())(this, attributeDefinition, value);
	}
};

#define Redirect(from, to) case from: { nWeaponIndex = to; break; }

void CSkinChanger::RedirectIndex(int& nWeaponIndex)
{
	switch (nWeaponIndex)
	{
		Redirect(Soldier_m_RocketLauncher, Soldier_m_RocketLauncherR);
		Redirect(Scout_m_Scattergun, Scout_m_ScattergunR);
		Redirect(Pyro_m_FlameThrower, Pyro_m_FlameThrowerR);
		Redirect(Demoman_m_GrenadeLauncher, Demoman_m_GrenadeLauncherR);
		Redirect(Demoman_s_StickybombLauncher, Demoman_s_StickybombLauncherR);
		Redirect(Heavy_m_Minigun, Heavy_m_MinigunR);
		Redirect(Engi_t_Wrench, Engi_t_WrenchR);
		Redirect(Medic_s_MediGun, Medic_s_MediGunR);
		Redirect(Sniper_m_SniperRifle, Sniper_m_SniperRifleR);
		Redirect(Sniper_s_SMG, Sniper_s_SMGR);
		Redirect(Spy_t_Knife, Spy_t_KnifeR);
		Redirect(Spy_m_Revolver, Spy_m_RevolverR);
		Redirect(Engi_s_EngineersPistol, Engi_s_PistolR);
		Redirect(Soldier_s_SoldiersShotgun, Soldier_s_ShotgunR);
		Redirect(Pyro_s_PyrosShotgun, Pyro_s_ShotgunR);
		Redirect(Heavy_s_HeavysShotgun, Heavy_s_ShotgunR);
		Redirect(Engi_m_EngineersShotgun, Engi_m_ShotgunR);
		Redirect(Scout_t_Bat, Scout_t_BatR);
		Redirect(Soldier_t_Shovel, Soldier_t_ShovelR);
		Redirect(Pyro_t_FireAxe, Pyro_t_FireAxeR);
		Redirect(Demoman_t_Bottle, Demoman_t_BottleR);
		Redirect(Medic_t_Bonesaw, Medic_t_BonesawR);
		Redirect(Sniper_t_Kukri, Sniper_t_KukriR);
		default: break;
	}
}

void CSkinChanger::ApplySkin(C_TFWeaponBase* pWeapon)
{
	if (!pWeapon)
		return;

	int& nWeaponIndex = pWeapon->m_iItemDefinitionIndex();
	RedirectIndex(nWeaponIndex);

	static int nOffset = NetVars::GetNetVar("CEconEntity", "m_AttributeList");
	auto attributeList = reinterpret_cast<CAttributeList*>(reinterpret_cast<std::uintptr_t>(pWeapon) + nOffset);
	if (!attributeList)
		return;

	auto PreFilledAttributeCount = [&](int index) -> int
	{
		switch (index)
		{
			case Sniper_m_TheBazaarBargain:
			case Sniper_m_SniperRifle:
			case Sniper_m_SniperRifleR:
				return 1;

			default: return 0;
		}
	};

	if (attributeList->m_Attributes.Count() > PreFilledAttributeCount(m_nCurrentWeaponIndex))
		return;

	if (m_Skins.find(nWeaponIndex) == m_Skins.end())
		return;

	const auto& vecAttributes = m_Skins[nWeaponIndex].m_Attributes;
	if (vecAttributes.empty())
		return;

	for (const auto& attribute : vecAttributes)
		attributeList->SetAttribute(attribute.attributeIndex, attribute.attributeValue);
}

void CSkinChanger::ApplySkins()
{
	if (!m_bInitialSkinLoad)
	{
		Load();
		m_bInitialSkinLoad = true;
	}

	const auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
		return;

	if (m_bForceFullUpdate)
	{
		I::ClientState->m_nDeltaTick = -1;
		m_bForceFullUpdate = false;
	}

	const auto pWeapon = pLocal->m_hActiveWeapon().Get();
	if (!pWeapon)
		return;

	int& nWeaponIndex = pWeapon->As<C_TFWeaponBase>()->m_iItemDefinitionIndex();
	RedirectIndex(nWeaponIndex);

	m_nCurrentWeaponIndex = nWeaponIndex;

	for (int i = 0; i < 48; i++)
	{
		auto pWpn = pLocal->GetWeaponFromSlot(i);
		if (!pWpn)
			continue;

		ApplySkin(pWpn);
	}
}

void CSkinChanger::SetAttribute(int index, std::string attributeStr, float value)
{
	if (index == -1)
		return;

	uint16_t attributeIndex = attributes::StringToAttribute(attributeStr);

	if (attributeIndex == attributes::paintkit_proto_def_index)
		value = IntToStupidFloat(static_cast<int>(value));

	if (attributeIndex == attributes::is_australium_item || attributeIndex == attributes::is_festivized)
		value = IntToStupidFloat(static_cast<int>(value));

	if (m_Skins.find(index) == m_Skins.end())
		m_Skins[index] = SkinInfo();

	bool bFound = false;

	for (auto& attribute : m_Skins[index].m_Attributes)
	{
		if (attribute.attributeIndex == attributeIndex)
		{
			attribute.attributeValue = value;

			bFound = true;
			break;
		}
	}

	if (!bFound)
		m_Skins[index].m_Attributes.push_back({ attributeIndex, value });

	m_bForceFullUpdate = true;
}

void CSkinChanger::RemoveAttribute(int index, std::string attributeStr)
{
	if (m_Skins.find(index) == m_Skins.end())
		return;

	auto& attributes = m_Skins[index].m_Attributes;

	uint16_t attributeIndex = attributes::StringToAttribute(attributeStr);

	for (auto it = attributes.begin(); it != attributes.end(); ++it)
	{
		if (it->attributeIndex == attributeIndex)
		{
			attributes.erase(it);
			m_bForceFullUpdate = true;

			return;
		}
	}
}

void CSkinChanger::Save(const std::filesystem::path& path)
{
	std::filesystem::path skinPath;
	if (path.empty())
	{
		skinPath = "skins.json";
	}
	else
	{
		// Derive skins path from config path: "configname.json" -> "configname_skins.json"
		skinPath = path.parent_path() / (path.stem().string() + "_skins.json");
	}

	std::ofstream file(skinPath);
	if (!file.good())
		return;

	nlohmann::json j;

	for (const auto& skin : m_Skins)
	{
		int index = skin.first;
		if (index == -1)
			continue;

		const auto& vecAttributes = skin.second.m_Attributes;
		std::string strIndex = std::to_string(index);

		for (const auto& attribute : vecAttributes)
		{
			j[strIndex][std::to_string(attribute.attributeIndex)] = attribute.attributeValue;
		}
	}

	file << j.dump(4);

	file.close();
}

void CSkinChanger::Load(const std::filesystem::path& path)
{
	std::filesystem::path skinPath;
	if (path.empty())
	{
		skinPath = "skins.json";
	}
	else
	{
		skinPath = path.parent_path() / (path.stem().string() + "_skins.json");
	}

	std::ifstream file(skinPath);
	if (!file.good())
		return;

	m_Skins.clear();

	nlohmann::json j = nlohmann::json::parse(file);

	for (auto it = j.begin(); it != j.end(); ++it)
	{
		int index = std::stoi(it.key());
		if (index == -1)
			continue;

		const auto& vecAttributes = it.value();

		for (auto it2 = vecAttributes.begin(); it2 != vecAttributes.end(); ++it2)
		{
			int attributeIndex = std::stoi(it2.key());
			float attributeValue = it2.value();

			m_Skins[index].m_Attributes.push_back({ static_cast<uint16_t>(attributeIndex), attributeValue });
		}
	}

	file.close();

	m_bForceFullUpdate = true;
}
