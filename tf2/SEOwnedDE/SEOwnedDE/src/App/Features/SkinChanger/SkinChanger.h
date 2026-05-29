#pragma once

#include "../../../SDK/SDK.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <array>
#include <fstream>
#include <iostream>

namespace attributes
{
	constexpr uint16_t paintkit_proto_def_index = 834;
	constexpr uint16_t custom_paintkit_seed_lo = 866;
	constexpr uint16_t custom_paintkit_seed_hi = 867;
	constexpr uint16_t has_team_color_paintkit = 745;
	constexpr uint16_t set_item_texture_wear = 725;
	constexpr uint16_t weapon_allow_inspect = 731;
	constexpr uint16_t set_attached_particle_static = 370;
	constexpr uint16_t set_attached_particle = 134;
	constexpr uint16_t is_festivized = 2053;
	constexpr uint16_t is_australium_item = 2027;
	constexpr uint16_t loot_rarity = 2022;
	constexpr uint16_t item_style_override = 542;
	constexpr uint16_t set_turn_to_gold = 150;
	constexpr uint16_t killstreak_tier = 2025;
	constexpr uint16_t killstreak_effect = 2013;
	constexpr uint16_t killstreak_idleeffect = 2014;
	constexpr uint16_t halloween_pumpkin_explosions = 1007;
	constexpr uint16_t halloween_green_flames = 1008;
	constexpr uint16_t halloween_voice_modulation = 1006;
	constexpr uint16_t add_jingle_to_footsteps = 364;
	constexpr uint16_t set_custom_buildmenu = 295;

	uint16_t StringToAttribute(std::string str);
}

namespace weapon_unusual_effects
{
	constexpr int weapon_unusual_hot = 701;
	constexpr int weapon_unusual_isotope = 702;
	constexpr int weapon_unusual_cool = 703;
	constexpr int weapon_unusual_energyorb = 704;
}

float IntToStupidFloat(int desiredValue);
int StupidFloatToInt(float desiredValue);

struct Attribute
{
	uint16_t attributeIndex;
	float attributeValue;
};

struct SkinInfo
{
	std::vector<Attribute> m_Attributes;
};

class CSkinChanger
{
	std::unordered_map<int, SkinInfo> m_Skins = {};
	bool m_bForceFullUpdate = false;
	int m_nCurrentWeaponIndex = -1;
	bool m_bInitialSkinLoad = false;

public:
	void RedirectIndex(int& weaponIndex);
	void ApplySkin(C_TFWeaponBase* pWeapon);
	void ApplySkins();

	int GetWeaponIndex() const { return m_nCurrentWeaponIndex; }

	void SetAttribute(int index, std::string attributeStr, float value);
	void RemoveAttribute(int index, std::string attributeStr);
	inline const SkinInfo& GetSkinInfo(int index)
	{
		if (m_Skins.find(index) == m_Skins.end())
		{
			static SkinInfo empty = {};
			return empty;
		}

		return m_Skins[index];
	}

	void Save(const std::filesystem::path& path = {});
	void Load(const std::filesystem::path& path = {});
};

inline CSkinChanger g_SkinChanger;
