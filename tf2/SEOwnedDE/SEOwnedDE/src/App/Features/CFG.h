#pragma once

#include "../../Utils/Config/Config.h"

namespace CFG
{
#pragma region Aimbot

	CFGVAR(Aimbot_Active, true);
	CFGVAR(Aimbot_AutoShoot, true);
	CFGVAR(Aimbot_Key, 0);
	CFGVAR(Aimbot_Target_Players, true);
	CFGVAR(Aimbot_Target_Buildings, true);
	CFGVAR(Aimbot_Ignore_Friends, true);
	CFGVAR(Aimbot_Ignore_Invisible, false);
	CFGVAR(Aimbot_Ignore_Invulnerable, true);
	CFGVAR(Aimbot_Ignore_Taunting, false);

	CFGVAR(Aimbot_Hitscan_Active, true);
	CFGVAR(Aimbot_Hitscan_Target_LagRecords, true);
	CFGVAR(Aimbot_Hitscan_Target_Stickies, true);
	CFGVAR(Aimbot_Hitscan_Aim_Type, 1); //0 Normal 1 Silent 2 Smooth
	CFGVAR(Aimbot_Hitscan_Sort, 0); //0 FOV 1 Distance
	CFGVAR(Aimbot_Hitscan_Hitbox, 2); //0 Head 1 Body 2 Auto
	CFGVAR(Aimbot_Hitscan_FOV, 45.0f);
	CFGVAR(Aimbot_Hitscan_Smoothing, 5.0f);
	CFGVAR(Aimbot_Hitscan_Scan_Head, true);
	CFGVAR(Aimbot_Hitscan_Scan_Body, true);
	CFGVAR(Aimbot_Hitscan_Scan_Arms, false);
	CFGVAR(Aimbot_Hitscan_Scan_Legs, false);
	CFGVAR(Aimbot_Hitscan_Scan_Buildings, true);
	CFGVAR(Aimbot_Hitscan_Advanced_Smooth_AutoShoot, true);
	CFGVAR(Aimbot_Hitscan_Auto_Scope, false);
	CFGVAR(Aimbot_Hitscan_Wait_For_Headshot, true);
	CFGVAR(Aimbot_Hitscan_Wait_For_Charge, false);
	CFGVAR(Aimbot_Hitscan_Minigun_TapFire, false);

	CFGVAR(Aimbot_Projectile_Active, true);
	CFGVAR(Aimbot_Projectile_NoSpread, true);
	CFGVAR(Aimbot_Projectile_Auto_Double_Donk, true);
	CFGVAR(Aimbot_Projectile_Advanced_Head_Aim, true);
	CFGVAR(Aimbot_Projectile_Ground_Strafe_Prediction, true);
	CFGVAR(Aimbot_Projectile_Air_Strafe_Prediction, true);
	CFGVAR(Aimbot_Projectile_BBOX_Multipoint, true);
	CFGVAR(Aimbot_Projectile_Rocket_Splash, 2); //0 Disabled 1 Enabled 2 Preferred
	CFGVAR(Aimbot_Projectile_Aim_Type, 1); //0 Normal 1 Silent
	CFGVAR(Aimbot_Projectile_Sort, 0); //0 FOV 1 Distance
	CFGVAR(Aimbot_Projectile_Aim_Position, 3); //0 Feet 1 Body 2 Head 3 Auto
	CFGVAR(Aimbot_Projectile_Aim_Prediction_Method, 0); //0 Full Acceleration 1 Current Velocity
	CFGVAR(Aimbot_Projectile_FOV, 45.0f);
	CFGVAR(Aimbot_Projectile_Max_Simulation_Time, 1.5f);
	CFGVAR(Aimbot_Projectile_Max_Processing_Targets, 1);
	CFGVAR(Aimbot_Projectile_AutoCharge, false);

	CFGVAR(Aimbot_Melee_Active, true);
	CFGVAR(Aimbot_Melee_Always_Active, false);
	CFGVAR(Aimbot_Melee_Target_LagRecords, true);
	CFGVAR(Aimbot_Melee_Aim_Type, 1); //0 Normal 1 Silent 2 Smooth
	CFGVAR(Aimbot_Melee_Sort, 1); //0 FOV 1 Distance
	CFGVAR(Aimbot_Melee_FOV, 45.0f);
	CFGVAR(Aimbot_Melee_Smoothing, 5.0f);
	CFGVAR(Aimbot_Melee_Predict_Swing, true);
	CFGVAR(Aimbot_Melee_Predict_Swing_Amount, 0.18f);
	CFGVAR(Aimbot_Melee_Walk_To_Target, false);
	CFGVAR(Aimbot_Melee_Whip_Teammates, true);

#define DEFINE_AIMBOT_CLASS_VARS(className) \
	CFGVAR(Aimbot_##className##_Active, true); \
	CFGVAR(Aimbot_##className##_AutoShoot, true); \
	CFGVAR(Aimbot_##className##_Key, 0); \
	CFGVAR(Aimbot_##className##_Target_Players, true); \
	CFGVAR(Aimbot_##className##_Target_Buildings, true); \
	CFGVAR(Aimbot_##className##_Ignore_Friends, true); \
	CFGVAR(Aimbot_##className##_Ignore_Invisible, false); \
	CFGVAR(Aimbot_##className##_Ignore_Invulnerable, true); \
	CFGVAR(Aimbot_##className##_Ignore_Taunting, false); \
	CFGVAR(Aimbot_##className##_Hitscan_Active, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Target_LagRecords, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Target_Stickies, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Aim_Type, 1); \
	CFGVAR(Aimbot_##className##_Hitscan_Sort, 0); \
	CFGVAR(Aimbot_##className##_Hitscan_Hitbox, 2); \
	CFGVAR(Aimbot_##className##_Hitscan_FOV, 45.0f); \
	CFGVAR(Aimbot_##className##_Hitscan_Smoothing, 5.0f); \
	CFGVAR(Aimbot_##className##_Hitscan_Scan_Head, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Scan_Body, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Scan_Arms, false); \
	CFGVAR(Aimbot_##className##_Hitscan_Scan_Legs, false); \
	CFGVAR(Aimbot_##className##_Hitscan_Scan_Buildings, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Advanced_Smooth_AutoShoot, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Auto_Scope, false); \
	CFGVAR(Aimbot_##className##_Hitscan_Wait_For_Headshot, true); \
	CFGVAR(Aimbot_##className##_Hitscan_Wait_For_Charge, false); \
	CFGVAR(Aimbot_##className##_Hitscan_Minigun_TapFire, false); \
	CFGVAR(Aimbot_##className##_Projectile_Active, true); \
	CFGVAR(Aimbot_##className##_Projectile_NoSpread, true); \
	CFGVAR(Aimbot_##className##_Projectile_Auto_Double_Donk, true); \
	CFGVAR(Aimbot_##className##_Projectile_Advanced_Head_Aim, true); \
	CFGVAR(Aimbot_##className##_Projectile_Ground_Strafe_Prediction, true); \
	CFGVAR(Aimbot_##className##_Projectile_Air_Strafe_Prediction, true); \
	CFGVAR(Aimbot_##className##_Projectile_BBOX_Multipoint, true); \
	CFGVAR(Aimbot_##className##_Projectile_Rocket_Splash, 2); \
	CFGVAR(Aimbot_##className##_Projectile_Aim_Type, 1); \
	CFGVAR(Aimbot_##className##_Projectile_Sort, 0); \
	CFGVAR(Aimbot_##className##_Projectile_Aim_Position, 3); \
	CFGVAR(Aimbot_##className##_Projectile_Aim_Prediction_Method, 0); \
	CFGVAR(Aimbot_##className##_Projectile_FOV, 45.0f); \
	CFGVAR(Aimbot_##className##_Projectile_Max_Simulation_Time, 1.5f); \
	CFGVAR(Aimbot_##className##_Projectile_Max_Processing_Targets, 1); \
	CFGVAR(Aimbot_##className##_Projectile_AutoCharge, false); \
	CFGVAR(Aimbot_##className##_Melee_Active, true); \
	CFGVAR(Aimbot_##className##_Melee_Always_Active, false); \
	CFGVAR(Aimbot_##className##_Melee_Target_LagRecords, true); \
	CFGVAR(Aimbot_##className##_Melee_Aim_Type, 1); \
	CFGVAR(Aimbot_##className##_Melee_Sort, 1); \
	CFGVAR(Aimbot_##className##_Melee_FOV, 45.0f); \
	CFGVAR(Aimbot_##className##_Melee_Smoothing, 5.0f); \
	CFGVAR(Aimbot_##className##_Melee_Predict_Swing, true); \
	CFGVAR(Aimbot_##className##_Melee_Predict_Swing_Amount, 0.18f); \
	CFGVAR(Aimbot_##className##_Melee_Walk_To_Target, false); \
	CFGVAR(Aimbot_##className##_Melee_Whip_Teammates, true);

	DEFINE_AIMBOT_CLASS_VARS(Scout)
	DEFINE_AIMBOT_CLASS_VARS(Sniper)
	DEFINE_AIMBOT_CLASS_VARS(Soldier)
	DEFINE_AIMBOT_CLASS_VARS(Demoman)
	DEFINE_AIMBOT_CLASS_VARS(Medic)
	DEFINE_AIMBOT_CLASS_VARS(Heavy)
	DEFINE_AIMBOT_CLASS_VARS(Pyro)
	DEFINE_AIMBOT_CLASS_VARS(Spy)
	DEFINE_AIMBOT_CLASS_VARS(Engineer)

	CFGVAR(Aimbot_Medic_Healthbot_Active, false);
	CFGVAR(Aimbot_Medic_Healthbot_Prefer_Friends, false);
	CFGVAR(Aimbot_Medic_Healthbot_Next_Target_Delay, 0.0f);
	CFGVAR(Aimbot_Medic_Healthbot_Uber_Sharing, false);
	CFGVAR(Aimbot_Medic_Healthbot_Uber_Sharing_Time, 1.0f);

#undef DEFINE_AIMBOT_CLASS_VARS

#pragma endregion

#pragma region Triggerbot

	CFGVAR(Triggerbot_Active, true);
	CFGVAR(Triggerbot_Key, 0);

	CFGVAR(Triggerbot_AutoBackstab_Active, true);
	CFGVAR(Triggerbot_AutoBackstab_Knife_If_Lethal, true);
	CFGVAR(Triggerbot_AutoBacktab_Mode, 1); //0 Legit 1 Rage
	CFGVAR(Triggerbot_AutoBacktab_Aim_Mode, 1); //0 Normal 1 Silent
	CFGVAR(Triggerbot_AutoBackstab_Ignore_Friends, true);
	CFGVAR(Triggerbot_AutoBackstab_Ignore_Invisible, false);
	CFGVAR(Triggerbot_AutoBackstab_Ignore_Invulnerable, true);

	CFGVAR(Triggerbot_AutoDetonate_Active, true);
	CFGVAR(Triggerbot_AutoDetonate_Target_Players, true);
	CFGVAR(Triggerbot_AutoDetonate_Target_Buildings, true);
	CFGVAR(Triggerbot_AutoDetonate_Ignore_Friends, true);
	CFGVAR(Triggerbot_AutoDetonate_Ignore_Invisible, false);
	CFGVAR(Triggerbot_AutoDetonate_Ignore_Invulnerable, false);

	CFGVAR(Triggerbot_AutoAirblast_Active, true);
	CFGVAR(Triggerbot_AutoAirblast_Aim_Assist, true);
	CFGVAR(Triggerbot_AutoAirblast_Mode, 1); //0 Legit 1 Rage
	CFGVAR(Triggerbot_AutoAirblast_Aim_Mode, 1); //0 Normal 1 Silent
	CFGVAR(Triggerbot_AutoAirblast_Ignore_Rocket, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_SentryRocket, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_Jar, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_JarGas, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_JarMilk, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_Arrow, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_Flare, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_Cleaver, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_HealingBolt, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_PipebombProjectile, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_BallOfFire, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_EnergyRing, false);
	CFGVAR(Triggerbot_AutoAirblast_Ignore_EnergyBall, false);

#define DEFINE_TRIGGERBOT_CLASS_VARS(className) \
	CFGVAR(Triggerbot_##className##_Active, true); \
	CFGVAR(Triggerbot_##className##_Key, 0); \
	CFGVAR(Triggerbot_##className##_AutoBackstab_Active, true); \
	CFGVAR(Triggerbot_##className##_AutoBackstab_Knife_If_Lethal, true); \
	CFGVAR(Triggerbot_##className##_AutoBacktab_Mode, 1); \
	CFGVAR(Triggerbot_##className##_AutoBacktab_Aim_Mode, 1); \
	CFGVAR(Triggerbot_##className##_AutoBackstab_Ignore_Friends, true); \
	CFGVAR(Triggerbot_##className##_AutoBackstab_Ignore_Invisible, false); \
	CFGVAR(Triggerbot_##className##_AutoBackstab_Ignore_Invulnerable, true); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Active, true); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Target_Players, true); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Target_Buildings, true); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Ignore_Friends, true); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Ignore_Invisible, false); \
	CFGVAR(Triggerbot_##className##_AutoDetonate_Ignore_Invulnerable, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Active, true); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Aim_Assist, true); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Mode, 1); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Aim_Mode, 1); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_Rocket, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_SentryRocket, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_Jar, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_JarGas, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_JarMilk, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_Arrow, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_Flare, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_Cleaver, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_HealingBolt, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_PipebombProjectile, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_BallOfFire, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_EnergyRing, false); \
	CFGVAR(Triggerbot_##className##_AutoAirblast_Ignore_EnergyBall, false);

	DEFINE_TRIGGERBOT_CLASS_VARS(Scout)
	DEFINE_TRIGGERBOT_CLASS_VARS(Sniper)
	DEFINE_TRIGGERBOT_CLASS_VARS(Soldier)
	DEFINE_TRIGGERBOT_CLASS_VARS(Demoman)
	DEFINE_TRIGGERBOT_CLASS_VARS(Medic)
	DEFINE_TRIGGERBOT_CLASS_VARS(Heavy)
	DEFINE_TRIGGERBOT_CLASS_VARS(Pyro)
	DEFINE_TRIGGERBOT_CLASS_VARS(Spy)
	DEFINE_TRIGGERBOT_CLASS_VARS(Engineer)

#undef DEFINE_TRIGGERBOT_CLASS_VARS

#pragma endregion

#pragma region Aimbot & Triggerbot Dynamic Settings Structs

	struct AimbotSettings {
		bool& Active;
		bool& AutoShoot;
		int& Key;
		bool& Target_Players;
		bool& Target_Buildings;
		bool& Ignore_Friends;
		bool& Ignore_Invisible;
		bool& Ignore_Invulnerable;
		bool& Ignore_Taunting;

		bool& Hitscan_Active;
		bool& Hitscan_Target_LagRecords;
		bool& Hitscan_Target_Stickies;
		int& Hitscan_Aim_Type;
		int& Hitscan_Sort;
		int& Hitscan_Hitbox;
		float& Hitscan_FOV;
		float& Hitscan_Smoothing;
		bool& Hitscan_Scan_Head;
		bool& Hitscan_Scan_Body;
		bool& Hitscan_Scan_Arms;
		bool& Hitscan_Scan_Legs;
		bool& Hitscan_Scan_Buildings;
		bool& Hitscan_Advanced_Smooth_AutoShoot;
		bool& Hitscan_Auto_Scope;
		bool& Hitscan_Wait_For_Headshot;
		bool& Hitscan_Wait_For_Charge;
		bool& Hitscan_Minigun_TapFire;

		bool& Projectile_Active;
		bool& Projectile_NoSpread;
		bool& Projectile_Auto_Double_Donk;
		bool& Projectile_Advanced_Head_Aim;
		bool& Projectile_Ground_Strafe_Prediction;
		bool& Projectile_Air_Strafe_Prediction;
		bool& Projectile_BBOX_Multipoint;
		int& Projectile_Rocket_Splash;
		int& Projectile_Aim_Type;
		int& Projectile_Sort;
		int& Projectile_Aim_Position;
		int& Projectile_Aim_Prediction_Method;
		float& Projectile_FOV;
		float& Projectile_Max_Simulation_Time;
		int& Projectile_Max_Processing_Targets;
		bool& Projectile_AutoCharge;

		bool& Melee_Active;
		bool& Melee_Always_Active;
		bool& Melee_Target_LagRecords;
		int& Melee_Aim_Type;
		int& Melee_Sort;
		float& Melee_FOV;
		float& Melee_Smoothing;
		bool& Melee_Predict_Swing;
		float& Melee_Predict_Swing_Amount;
		bool& Melee_Walk_To_Target;
		bool& Melee_Whip_Teammates;
	};

	struct TriggerbotSettings {
		bool& Active;
		int& Key;

		bool& AutoBackstab_Active;
		bool& AutoBackstab_Knife_If_Lethal;
		int& AutoBacktab_Mode;
		int& AutoBacktab_Aim_Mode;
		bool& AutoBackstab_Ignore_Friends;
		bool& AutoBackstab_Ignore_Invisible;
		bool& AutoBackstab_Ignore_Invulnerable;

		bool& AutoDetonate_Active;
		bool& AutoDetonate_Target_Players;
		bool& AutoDetonate_Target_Buildings;
		bool& AutoDetonate_Ignore_Friends;
		bool& AutoDetonate_Ignore_Invisible;
		bool& AutoDetonate_Ignore_Invulnerable;

		bool& AutoAirblast_Active;
		bool& AutoAirblast_Aim_Assist;
		int& AutoAirblast_Mode;
		int& AutoAirblast_Aim_Mode;
		bool& AutoAirblast_Ignore_Rocket;
		bool& AutoAirblast_Ignore_SentryRocket;
		bool& AutoAirblast_Ignore_Jar;
		bool& AutoAirblast_Ignore_JarGas;
		bool& AutoAirblast_Ignore_JarMilk;
		bool& AutoAirblast_Ignore_Arrow;
		bool& AutoAirblast_Ignore_Flare;
		bool& AutoAirblast_Ignore_Cleaver;
		bool& AutoAirblast_Ignore_HealingBolt;
		bool& AutoAirblast_Ignore_PipebombProjectile;
		bool& AutoAirblast_Ignore_BallOfFire;
		bool& AutoAirblast_Ignore_EnergyRing;
		bool& AutoAirblast_Ignore_EnergyBall;
	};

	inline AimbotSettings GetAimbotSettings(int iClass) {
		switch (iClass) {
			case 1: // TF_CLASS_SCOUT
				return { Aimbot_Scout_Active, Aimbot_Scout_AutoShoot, Aimbot_Scout_Key, Aimbot_Scout_Target_Players, Aimbot_Scout_Target_Buildings, Aimbot_Scout_Ignore_Friends, Aimbot_Scout_Ignore_Invisible, Aimbot_Scout_Ignore_Invulnerable, Aimbot_Scout_Ignore_Taunting, Aimbot_Scout_Hitscan_Active, Aimbot_Scout_Hitscan_Target_LagRecords, Aimbot_Scout_Hitscan_Target_Stickies, Aimbot_Scout_Hitscan_Aim_Type, Aimbot_Scout_Hitscan_Sort, Aimbot_Scout_Hitscan_Hitbox, Aimbot_Scout_Hitscan_FOV, Aimbot_Scout_Hitscan_Smoothing, Aimbot_Scout_Hitscan_Scan_Head, Aimbot_Scout_Hitscan_Scan_Body, Aimbot_Scout_Hitscan_Scan_Arms, Aimbot_Scout_Hitscan_Scan_Legs, Aimbot_Scout_Hitscan_Scan_Buildings, Aimbot_Scout_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Scout_Hitscan_Auto_Scope, Aimbot_Scout_Hitscan_Wait_For_Headshot, Aimbot_Scout_Hitscan_Wait_For_Charge, Aimbot_Scout_Hitscan_Minigun_TapFire, Aimbot_Scout_Projectile_Active, Aimbot_Scout_Projectile_NoSpread, Aimbot_Scout_Projectile_Auto_Double_Donk, Aimbot_Scout_Projectile_Advanced_Head_Aim, Aimbot_Scout_Projectile_Ground_Strafe_Prediction, Aimbot_Scout_Projectile_Air_Strafe_Prediction, Aimbot_Scout_Projectile_BBOX_Multipoint, Aimbot_Scout_Projectile_Rocket_Splash, Aimbot_Scout_Projectile_Aim_Type, Aimbot_Scout_Projectile_Sort, Aimbot_Scout_Projectile_Aim_Position, Aimbot_Scout_Projectile_Aim_Prediction_Method, Aimbot_Scout_Projectile_FOV, Aimbot_Scout_Projectile_Max_Simulation_Time, Aimbot_Scout_Projectile_Max_Processing_Targets, Aimbot_Scout_Projectile_AutoCharge, Aimbot_Scout_Melee_Active, Aimbot_Scout_Melee_Always_Active, Aimbot_Scout_Melee_Target_LagRecords, Aimbot_Scout_Melee_Aim_Type, Aimbot_Scout_Melee_Sort, Aimbot_Scout_Melee_FOV, Aimbot_Scout_Melee_Smoothing, Aimbot_Scout_Melee_Predict_Swing, Aimbot_Scout_Melee_Predict_Swing_Amount, Aimbot_Scout_Melee_Walk_To_Target, Aimbot_Scout_Melee_Whip_Teammates };
			case 2: // TF_CLASS_SNIPER
				return { Aimbot_Sniper_Active, Aimbot_Sniper_AutoShoot, Aimbot_Sniper_Key, Aimbot_Sniper_Target_Players, Aimbot_Sniper_Target_Buildings, Aimbot_Sniper_Ignore_Friends, Aimbot_Sniper_Ignore_Invisible, Aimbot_Sniper_Ignore_Invulnerable, Aimbot_Sniper_Ignore_Taunting, Aimbot_Sniper_Hitscan_Active, Aimbot_Sniper_Hitscan_Target_LagRecords, Aimbot_Sniper_Hitscan_Target_Stickies, Aimbot_Sniper_Hitscan_Aim_Type, Aimbot_Sniper_Hitscan_Sort, Aimbot_Sniper_Hitscan_Hitbox, Aimbot_Sniper_Hitscan_FOV, Aimbot_Sniper_Hitscan_Smoothing, Aimbot_Sniper_Hitscan_Scan_Head, Aimbot_Sniper_Hitscan_Scan_Body, Aimbot_Sniper_Hitscan_Scan_Arms, Aimbot_Sniper_Hitscan_Scan_Legs, Aimbot_Sniper_Hitscan_Scan_Buildings, Aimbot_Sniper_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Sniper_Hitscan_Auto_Scope, Aimbot_Sniper_Hitscan_Wait_For_Headshot, Aimbot_Sniper_Hitscan_Wait_For_Charge, Aimbot_Sniper_Hitscan_Minigun_TapFire, Aimbot_Sniper_Projectile_Active, Aimbot_Sniper_Projectile_NoSpread, Aimbot_Sniper_Projectile_Auto_Double_Donk, Aimbot_Sniper_Projectile_Advanced_Head_Aim, Aimbot_Sniper_Projectile_Ground_Strafe_Prediction, Aimbot_Sniper_Projectile_Air_Strafe_Prediction, Aimbot_Sniper_Projectile_BBOX_Multipoint, Aimbot_Sniper_Projectile_Rocket_Splash, Aimbot_Sniper_Projectile_Aim_Type, Aimbot_Sniper_Projectile_Sort, Aimbot_Sniper_Projectile_Aim_Position, Aimbot_Sniper_Projectile_Aim_Prediction_Method, Aimbot_Sniper_Projectile_FOV, Aimbot_Sniper_Projectile_Max_Simulation_Time, Aimbot_Sniper_Projectile_Max_Processing_Targets, Aimbot_Sniper_Projectile_AutoCharge, Aimbot_Sniper_Melee_Active, Aimbot_Sniper_Melee_Always_Active, Aimbot_Sniper_Melee_Target_LagRecords, Aimbot_Sniper_Melee_Aim_Type, Aimbot_Sniper_Melee_Sort, Aimbot_Sniper_Melee_FOV, Aimbot_Sniper_Melee_Smoothing, Aimbot_Sniper_Melee_Predict_Swing, Aimbot_Sniper_Melee_Predict_Swing_Amount, Aimbot_Sniper_Melee_Walk_To_Target, Aimbot_Sniper_Melee_Whip_Teammates };
			case 3: // TF_CLASS_SOLDIER
				return { Aimbot_Soldier_Active, Aimbot_Soldier_AutoShoot, Aimbot_Soldier_Key, Aimbot_Soldier_Target_Players, Aimbot_Soldier_Target_Buildings, Aimbot_Soldier_Ignore_Friends, Aimbot_Soldier_Ignore_Invisible, Aimbot_Soldier_Ignore_Invulnerable, Aimbot_Soldier_Ignore_Taunting, Aimbot_Soldier_Hitscan_Active, Aimbot_Soldier_Hitscan_Target_LagRecords, Aimbot_Soldier_Hitscan_Target_Stickies, Aimbot_Soldier_Hitscan_Aim_Type, Aimbot_Soldier_Hitscan_Sort, Aimbot_Soldier_Hitscan_Hitbox, Aimbot_Soldier_Hitscan_FOV, Aimbot_Soldier_Hitscan_Smoothing, Aimbot_Soldier_Hitscan_Scan_Head, Aimbot_Soldier_Hitscan_Scan_Body, Aimbot_Soldier_Hitscan_Scan_Arms, Aimbot_Soldier_Hitscan_Scan_Legs, Aimbot_Soldier_Hitscan_Scan_Buildings, Aimbot_Soldier_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Soldier_Hitscan_Auto_Scope, Aimbot_Soldier_Hitscan_Wait_For_Headshot, Aimbot_Soldier_Hitscan_Wait_For_Charge, Aimbot_Soldier_Hitscan_Minigun_TapFire, Aimbot_Soldier_Projectile_Active, Aimbot_Soldier_Projectile_NoSpread, Aimbot_Soldier_Projectile_Auto_Double_Donk, Aimbot_Soldier_Projectile_Advanced_Head_Aim, Aimbot_Soldier_Projectile_Ground_Strafe_Prediction, Aimbot_Soldier_Projectile_Air_Strafe_Prediction, Aimbot_Soldier_Projectile_BBOX_Multipoint, Aimbot_Soldier_Projectile_Rocket_Splash, Aimbot_Soldier_Projectile_Aim_Type, Aimbot_Soldier_Projectile_Sort, Aimbot_Soldier_Projectile_Aim_Position, Aimbot_Soldier_Projectile_Aim_Prediction_Method, Aimbot_Soldier_Projectile_FOV, Aimbot_Soldier_Projectile_Max_Simulation_Time, Aimbot_Soldier_Projectile_Max_Processing_Targets, Aimbot_Soldier_Projectile_AutoCharge, Aimbot_Soldier_Melee_Active, Aimbot_Soldier_Melee_Always_Active, Aimbot_Soldier_Melee_Target_LagRecords, Aimbot_Soldier_Melee_Aim_Type, Aimbot_Soldier_Melee_Sort, Aimbot_Soldier_Melee_FOV, Aimbot_Soldier_Melee_Smoothing, Aimbot_Soldier_Melee_Predict_Swing, Aimbot_Soldier_Melee_Predict_Swing_Amount, Aimbot_Soldier_Melee_Walk_To_Target, Aimbot_Soldier_Melee_Whip_Teammates };
			case 4: // TF_CLASS_DEMOMAN
				return { Aimbot_Demoman_Active, Aimbot_Demoman_AutoShoot, Aimbot_Demoman_Key, Aimbot_Demoman_Target_Players, Aimbot_Demoman_Target_Buildings, Aimbot_Demoman_Ignore_Friends, Aimbot_Demoman_Ignore_Invisible, Aimbot_Demoman_Ignore_Invulnerable, Aimbot_Demoman_Ignore_Taunting, Aimbot_Demoman_Hitscan_Active, Aimbot_Demoman_Hitscan_Target_LagRecords, Aimbot_Demoman_Hitscan_Target_Stickies, Aimbot_Demoman_Hitscan_Aim_Type, Aimbot_Demoman_Hitscan_Sort, Aimbot_Demoman_Hitscan_Hitbox, Aimbot_Demoman_Hitscan_FOV, Aimbot_Demoman_Hitscan_Smoothing, Aimbot_Demoman_Hitscan_Scan_Head, Aimbot_Demoman_Hitscan_Scan_Body, Aimbot_Demoman_Hitscan_Scan_Arms, Aimbot_Demoman_Hitscan_Scan_Legs, Aimbot_Demoman_Hitscan_Scan_Buildings, Aimbot_Demoman_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Demoman_Hitscan_Auto_Scope, Aimbot_Demoman_Hitscan_Wait_For_Headshot, Aimbot_Demoman_Hitscan_Wait_For_Charge, Aimbot_Demoman_Hitscan_Minigun_TapFire, Aimbot_Demoman_Projectile_Active, Aimbot_Demoman_Projectile_NoSpread, Aimbot_Demoman_Projectile_Auto_Double_Donk, Aimbot_Demoman_Projectile_Advanced_Head_Aim, Aimbot_Demoman_Projectile_Ground_Strafe_Prediction, Aimbot_Demoman_Projectile_Air_Strafe_Prediction, Aimbot_Demoman_Projectile_BBOX_Multipoint, Aimbot_Demoman_Projectile_Rocket_Splash, Aimbot_Demoman_Projectile_Aim_Type, Aimbot_Demoman_Projectile_Sort, Aimbot_Demoman_Projectile_Aim_Position, Aimbot_Demoman_Projectile_Aim_Prediction_Method, Aimbot_Demoman_Projectile_FOV, Aimbot_Demoman_Projectile_Max_Simulation_Time, Aimbot_Demoman_Projectile_Max_Processing_Targets, Aimbot_Demoman_Projectile_AutoCharge, Aimbot_Demoman_Melee_Active, Aimbot_Demoman_Melee_Always_Active, Aimbot_Demoman_Melee_Target_LagRecords, Aimbot_Demoman_Melee_Aim_Type, Aimbot_Demoman_Melee_Sort, Aimbot_Demoman_Melee_FOV, Aimbot_Demoman_Melee_Smoothing, Aimbot_Demoman_Melee_Predict_Swing, Aimbot_Demoman_Melee_Predict_Swing_Amount, Aimbot_Demoman_Melee_Walk_To_Target, Aimbot_Demoman_Melee_Whip_Teammates };
			case 5: // TF_CLASS_MEDIC
				return { Aimbot_Medic_Active, Aimbot_Medic_AutoShoot, Aimbot_Medic_Key, Aimbot_Medic_Target_Players, Aimbot_Medic_Target_Buildings, Aimbot_Medic_Ignore_Friends, Aimbot_Medic_Ignore_Invisible, Aimbot_Medic_Ignore_Invulnerable, Aimbot_Medic_Ignore_Taunting, Aimbot_Medic_Hitscan_Active, Aimbot_Medic_Hitscan_Target_LagRecords, Aimbot_Medic_Hitscan_Target_Stickies, Aimbot_Medic_Hitscan_Aim_Type, Aimbot_Medic_Hitscan_Sort, Aimbot_Medic_Hitscan_Hitbox, Aimbot_Medic_Hitscan_FOV, Aimbot_Medic_Hitscan_Smoothing, Aimbot_Medic_Hitscan_Scan_Head, Aimbot_Medic_Hitscan_Scan_Body, Aimbot_Medic_Hitscan_Scan_Arms, Aimbot_Medic_Hitscan_Scan_Legs, Aimbot_Medic_Hitscan_Scan_Buildings, Aimbot_Medic_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Medic_Hitscan_Auto_Scope, Aimbot_Medic_Hitscan_Wait_For_Headshot, Aimbot_Medic_Hitscan_Wait_For_Charge, Aimbot_Medic_Hitscan_Minigun_TapFire, Aimbot_Medic_Projectile_Active, Aimbot_Medic_Projectile_NoSpread, Aimbot_Medic_Projectile_Auto_Double_Donk, Aimbot_Medic_Projectile_Advanced_Head_Aim, Aimbot_Medic_Projectile_Ground_Strafe_Prediction, Aimbot_Medic_Projectile_Air_Strafe_Prediction, Aimbot_Medic_Projectile_BBOX_Multipoint, Aimbot_Medic_Projectile_Rocket_Splash, Aimbot_Medic_Projectile_Aim_Type, Aimbot_Medic_Projectile_Sort, Aimbot_Medic_Projectile_Aim_Position, Aimbot_Medic_Projectile_Aim_Prediction_Method, Aimbot_Medic_Projectile_FOV, Aimbot_Medic_Projectile_Max_Simulation_Time, Aimbot_Medic_Projectile_Max_Processing_Targets, Aimbot_Medic_Projectile_AutoCharge, Aimbot_Medic_Melee_Active, Aimbot_Medic_Melee_Always_Active, Aimbot_Medic_Melee_Target_LagRecords, Aimbot_Medic_Melee_Aim_Type, Aimbot_Medic_Melee_Sort, Aimbot_Medic_Melee_FOV, Aimbot_Medic_Melee_Smoothing, Aimbot_Medic_Melee_Predict_Swing, Aimbot_Medic_Melee_Predict_Swing_Amount, Aimbot_Medic_Melee_Walk_To_Target, Aimbot_Medic_Melee_Whip_Teammates };
			case 6: // TF_CLASS_HEAVYWEAPONS
				return { Aimbot_Heavy_Active, Aimbot_Heavy_AutoShoot, Aimbot_Heavy_Key, Aimbot_Heavy_Target_Players, Aimbot_Heavy_Target_Buildings, Aimbot_Heavy_Ignore_Friends, Aimbot_Heavy_Ignore_Invisible, Aimbot_Heavy_Ignore_Invulnerable, Aimbot_Heavy_Ignore_Taunting, Aimbot_Heavy_Hitscan_Active, Aimbot_Heavy_Hitscan_Target_LagRecords, Aimbot_Heavy_Hitscan_Target_Stickies, Aimbot_Heavy_Hitscan_Aim_Type, Aimbot_Heavy_Hitscan_Sort, Aimbot_Heavy_Hitscan_Hitbox, Aimbot_Heavy_Hitscan_FOV, Aimbot_Heavy_Hitscan_Smoothing, Aimbot_Heavy_Hitscan_Scan_Head, Aimbot_Heavy_Hitscan_Scan_Body, Aimbot_Heavy_Hitscan_Scan_Arms, Aimbot_Heavy_Hitscan_Scan_Legs, Aimbot_Heavy_Hitscan_Scan_Buildings, Aimbot_Heavy_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Heavy_Hitscan_Auto_Scope, Aimbot_Heavy_Hitscan_Wait_For_Headshot, Aimbot_Heavy_Hitscan_Wait_For_Charge, Aimbot_Heavy_Hitscan_Minigun_TapFire, Aimbot_Heavy_Projectile_Active, Aimbot_Heavy_Projectile_NoSpread, Aimbot_Heavy_Projectile_Auto_Double_Donk, Aimbot_Heavy_Projectile_Advanced_Head_Aim, Aimbot_Heavy_Projectile_Ground_Strafe_Prediction, Aimbot_Heavy_Projectile_Air_Strafe_Prediction, Aimbot_Heavy_Projectile_BBOX_Multipoint, Aimbot_Heavy_Projectile_Rocket_Splash, Aimbot_Heavy_Projectile_Aim_Type, Aimbot_Heavy_Projectile_Sort, Aimbot_Heavy_Projectile_Aim_Position, Aimbot_Heavy_Projectile_Aim_Prediction_Method, Aimbot_Heavy_Projectile_FOV, Aimbot_Heavy_Projectile_Max_Simulation_Time, Aimbot_Heavy_Projectile_Max_Processing_Targets, Aimbot_Heavy_Projectile_AutoCharge, Aimbot_Heavy_Melee_Active, Aimbot_Heavy_Melee_Always_Active, Aimbot_Heavy_Melee_Target_LagRecords, Aimbot_Heavy_Melee_Aim_Type, Aimbot_Heavy_Melee_Sort, Aimbot_Heavy_Melee_FOV, Aimbot_Heavy_Melee_Smoothing, Aimbot_Heavy_Melee_Predict_Swing, Aimbot_Heavy_Melee_Predict_Swing_Amount, Aimbot_Heavy_Melee_Walk_To_Target, Aimbot_Heavy_Melee_Whip_Teammates };
			case 7: // TF_CLASS_PYRO
				return { Aimbot_Pyro_Active, Aimbot_Pyro_AutoShoot, Aimbot_Pyro_Key, Aimbot_Pyro_Target_Players, Aimbot_Pyro_Target_Buildings, Aimbot_Pyro_Ignore_Friends, Aimbot_Pyro_Ignore_Invisible, Aimbot_Pyro_Ignore_Invulnerable, Aimbot_Pyro_Ignore_Taunting, Aimbot_Pyro_Hitscan_Active, Aimbot_Pyro_Hitscan_Target_LagRecords, Aimbot_Pyro_Hitscan_Target_Stickies, Aimbot_Pyro_Hitscan_Aim_Type, Aimbot_Pyro_Hitscan_Sort, Aimbot_Pyro_Hitscan_Hitbox, Aimbot_Pyro_Hitscan_FOV, Aimbot_Pyro_Hitscan_Smoothing, Aimbot_Pyro_Hitscan_Scan_Head, Aimbot_Pyro_Hitscan_Scan_Body, Aimbot_Pyro_Hitscan_Scan_Arms, Aimbot_Pyro_Hitscan_Scan_Legs, Aimbot_Pyro_Hitscan_Scan_Buildings, Aimbot_Pyro_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Pyro_Hitscan_Auto_Scope, Aimbot_Pyro_Hitscan_Wait_For_Headshot, Aimbot_Pyro_Hitscan_Wait_For_Charge, Aimbot_Pyro_Hitscan_Minigun_TapFire, Aimbot_Pyro_Projectile_Active, Aimbot_Pyro_Projectile_NoSpread, Aimbot_Pyro_Projectile_Auto_Double_Donk, Aimbot_Pyro_Projectile_Advanced_Head_Aim, Aimbot_Pyro_Projectile_Ground_Strafe_Prediction, Aimbot_Pyro_Projectile_Air_Strafe_Prediction, Aimbot_Pyro_Projectile_BBOX_Multipoint, Aimbot_Pyro_Projectile_Rocket_Splash, Aimbot_Pyro_Projectile_Aim_Type, Aimbot_Pyro_Projectile_Sort, Aimbot_Pyro_Projectile_Aim_Position, Aimbot_Pyro_Projectile_Aim_Prediction_Method, Aimbot_Pyro_Projectile_FOV, Aimbot_Pyro_Projectile_Max_Simulation_Time, Aimbot_Pyro_Projectile_Max_Processing_Targets, Aimbot_Pyro_Projectile_AutoCharge, Aimbot_Pyro_Melee_Active, Aimbot_Pyro_Melee_Always_Active, Aimbot_Pyro_Melee_Target_LagRecords, Aimbot_Pyro_Melee_Aim_Type, Aimbot_Pyro_Melee_Sort, Aimbot_Pyro_Melee_FOV, Aimbot_Pyro_Melee_Smoothing, Aimbot_Pyro_Melee_Predict_Swing, Aimbot_Pyro_Melee_Predict_Swing_Amount, Aimbot_Pyro_Melee_Walk_To_Target, Aimbot_Pyro_Melee_Whip_Teammates };
			case 8: // TF_CLASS_SPY
				return { Aimbot_Spy_Active, Aimbot_Spy_AutoShoot, Aimbot_Spy_Key, Aimbot_Spy_Target_Players, Aimbot_Spy_Target_Buildings, Aimbot_Spy_Ignore_Friends, Aimbot_Spy_Ignore_Invisible, Aimbot_Spy_Ignore_Invulnerable, Aimbot_Spy_Ignore_Taunting, Aimbot_Spy_Hitscan_Active, Aimbot_Spy_Hitscan_Target_LagRecords, Aimbot_Spy_Hitscan_Target_Stickies, Aimbot_Spy_Hitscan_Aim_Type, Aimbot_Spy_Hitscan_Sort, Aimbot_Spy_Hitscan_Hitbox, Aimbot_Spy_Hitscan_FOV, Aimbot_Spy_Hitscan_Smoothing, Aimbot_Spy_Hitscan_Scan_Head, Aimbot_Spy_Hitscan_Scan_Body, Aimbot_Spy_Hitscan_Scan_Arms, Aimbot_Spy_Hitscan_Scan_Legs, Aimbot_Spy_Hitscan_Scan_Buildings, Aimbot_Spy_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Spy_Hitscan_Auto_Scope, Aimbot_Spy_Hitscan_Wait_For_Headshot, Aimbot_Spy_Hitscan_Wait_For_Charge, Aimbot_Spy_Hitscan_Minigun_TapFire, Aimbot_Spy_Projectile_Active, Aimbot_Spy_Projectile_NoSpread, Aimbot_Spy_Projectile_Auto_Double_Donk, Aimbot_Spy_Projectile_Advanced_Head_Aim, Aimbot_Spy_Projectile_Ground_Strafe_Prediction, Aimbot_Spy_Projectile_Air_Strafe_Prediction, Aimbot_Spy_Projectile_BBOX_Multipoint, Aimbot_Spy_Projectile_Rocket_Splash, Aimbot_Spy_Projectile_Aim_Type, Aimbot_Spy_Projectile_Sort, Aimbot_Spy_Projectile_Aim_Position, Aimbot_Spy_Projectile_Aim_Prediction_Method, Aimbot_Spy_Projectile_FOV, Aimbot_Spy_Projectile_Max_Simulation_Time, Aimbot_Spy_Projectile_Max_Processing_Targets, Aimbot_Spy_Projectile_AutoCharge, Aimbot_Spy_Melee_Active, Aimbot_Spy_Melee_Always_Active, Aimbot_Spy_Melee_Target_LagRecords, Aimbot_Spy_Melee_Aim_Type, Aimbot_Spy_Melee_Sort, Aimbot_Spy_Melee_FOV, Aimbot_Spy_Melee_Smoothing, Aimbot_Spy_Melee_Predict_Swing, Aimbot_Spy_Melee_Predict_Swing_Amount, Aimbot_Spy_Melee_Walk_To_Target, Aimbot_Spy_Melee_Whip_Teammates };
			case 9: // TF_CLASS_ENGINEER
				return { Aimbot_Engineer_Active, Aimbot_Engineer_AutoShoot, Aimbot_Engineer_Key, Aimbot_Engineer_Target_Players, Aimbot_Engineer_Target_Buildings, Aimbot_Engineer_Ignore_Friends, Aimbot_Engineer_Ignore_Invisible, Aimbot_Engineer_Ignore_Invulnerable, Aimbot_Engineer_Ignore_Taunting, Aimbot_Engineer_Hitscan_Active, Aimbot_Engineer_Hitscan_Target_LagRecords, Aimbot_Engineer_Hitscan_Target_Stickies, Aimbot_Engineer_Hitscan_Aim_Type, Aimbot_Engineer_Hitscan_Sort, Aimbot_Engineer_Hitscan_Hitbox, Aimbot_Engineer_Hitscan_FOV, Aimbot_Engineer_Hitscan_Smoothing, Aimbot_Engineer_Hitscan_Scan_Head, Aimbot_Engineer_Hitscan_Scan_Body, Aimbot_Engineer_Hitscan_Scan_Arms, Aimbot_Engineer_Hitscan_Scan_Legs, Aimbot_Engineer_Hitscan_Scan_Buildings, Aimbot_Engineer_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Engineer_Hitscan_Auto_Scope, Aimbot_Engineer_Hitscan_Wait_For_Headshot, Aimbot_Engineer_Hitscan_Wait_For_Charge, Aimbot_Engineer_Hitscan_Minigun_TapFire, Aimbot_Engineer_Projectile_Active, Aimbot_Engineer_Projectile_NoSpread, Aimbot_Engineer_Projectile_Auto_Double_Donk, Aimbot_Engineer_Projectile_Advanced_Head_Aim, Aimbot_Engineer_Projectile_Ground_Strafe_Prediction, Aimbot_Engineer_Projectile_Air_Strafe_Prediction, Aimbot_Engineer_Projectile_BBOX_Multipoint, Aimbot_Engineer_Projectile_Rocket_Splash, Aimbot_Engineer_Projectile_Aim_Type, Aimbot_Engineer_Projectile_Sort, Aimbot_Engineer_Projectile_Aim_Position, Aimbot_Engineer_Projectile_Aim_Prediction_Method, Aimbot_Engineer_Projectile_FOV, Aimbot_Engineer_Projectile_Max_Simulation_Time, Aimbot_Engineer_Projectile_Max_Processing_Targets, Aimbot_Engineer_Projectile_AutoCharge, Aimbot_Engineer_Melee_Active, Aimbot_Engineer_Melee_Always_Active, Aimbot_Engineer_Melee_Target_LagRecords, Aimbot_Engineer_Melee_Aim_Type, Aimbot_Engineer_Melee_Sort, Aimbot_Engineer_Melee_FOV, Aimbot_Engineer_Melee_Smoothing, Aimbot_Engineer_Melee_Predict_Swing, Aimbot_Engineer_Melee_Predict_Swing_Amount, Aimbot_Engineer_Melee_Walk_To_Target, Aimbot_Engineer_Melee_Whip_Teammates };
			default:
				return { Aimbot_Active, Aimbot_AutoShoot, Aimbot_Key, Aimbot_Target_Players, Aimbot_Target_Buildings, Aimbot_Ignore_Friends, Aimbot_Ignore_Invisible, Aimbot_Ignore_Invulnerable, Aimbot_Ignore_Taunting, Aimbot_Hitscan_Active, Aimbot_Hitscan_Target_LagRecords, Aimbot_Hitscan_Target_Stickies, Aimbot_Hitscan_Aim_Type, Aimbot_Hitscan_Sort, Aimbot_Hitscan_Hitbox, Aimbot_Hitscan_FOV, Aimbot_Hitscan_Smoothing, Aimbot_Hitscan_Scan_Head, Aimbot_Hitscan_Scan_Body, Aimbot_Hitscan_Scan_Arms, Aimbot_Hitscan_Scan_Legs, Aimbot_Hitscan_Scan_Buildings, Aimbot_Hitscan_Advanced_Smooth_AutoShoot, Aimbot_Hitscan_Auto_Scope, Aimbot_Hitscan_Wait_For_Headshot, Aimbot_Hitscan_Wait_For_Charge, Aimbot_Hitscan_Minigun_TapFire, Aimbot_Projectile_Active, Aimbot_Projectile_NoSpread, Aimbot_Projectile_Auto_Double_Donk, Aimbot_Projectile_Advanced_Head_Aim, Aimbot_Projectile_Ground_Strafe_Prediction, Aimbot_Projectile_Air_Strafe_Prediction, Aimbot_Projectile_BBOX_Multipoint, Aimbot_Projectile_Rocket_Splash, Aimbot_Projectile_Aim_Type, Aimbot_Projectile_Sort, Aimbot_Projectile_Aim_Position, Aimbot_Projectile_Aim_Prediction_Method, Aimbot_Projectile_FOV, Aimbot_Projectile_Max_Simulation_Time, Aimbot_Projectile_Max_Processing_Targets, Aimbot_Projectile_AutoCharge, Aimbot_Melee_Active, Aimbot_Melee_Always_Active, Aimbot_Melee_Target_LagRecords, Aimbot_Melee_Aim_Type, Aimbot_Melee_Sort, Aimbot_Melee_FOV, Aimbot_Melee_Smoothing, Aimbot_Melee_Predict_Swing, Aimbot_Melee_Predict_Swing_Amount, Aimbot_Melee_Walk_To_Target, Aimbot_Melee_Whip_Teammates };
		}
	}

	inline TriggerbotSettings GetTriggerbotSettings(int iClass) {
		switch (iClass) {
			case 1: // TF_CLASS_SCOUT
				return { Triggerbot_Scout_Active, Triggerbot_Scout_Key, Triggerbot_Scout_AutoBackstab_Active, Triggerbot_Scout_AutoBackstab_Knife_If_Lethal, Triggerbot_Scout_AutoBacktab_Mode, Triggerbot_Scout_AutoBacktab_Aim_Mode, Triggerbot_Scout_AutoBackstab_Ignore_Friends, Triggerbot_Scout_AutoBackstab_Ignore_Invisible, Triggerbot_Scout_AutoBackstab_Ignore_Invulnerable, Triggerbot_Scout_AutoDetonate_Active, Triggerbot_Scout_AutoDetonate_Target_Players, Triggerbot_Scout_AutoDetonate_Target_Buildings, Triggerbot_Scout_AutoDetonate_Ignore_Friends, Triggerbot_Scout_AutoDetonate_Ignore_Invisible, Triggerbot_Scout_AutoDetonate_Ignore_Invulnerable, Triggerbot_Scout_AutoAirblast_Active, Triggerbot_Scout_AutoAirblast_Aim_Assist, Triggerbot_Scout_AutoAirblast_Mode, Triggerbot_Scout_AutoAirblast_Aim_Mode, Triggerbot_Scout_AutoAirblast_Ignore_Rocket, Triggerbot_Scout_AutoAirblast_Ignore_SentryRocket, Triggerbot_Scout_AutoAirblast_Ignore_Jar, Triggerbot_Scout_AutoAirblast_Ignore_JarGas, Triggerbot_Scout_AutoAirblast_Ignore_JarMilk, Triggerbot_Scout_AutoAirblast_Ignore_Arrow, Triggerbot_Scout_AutoAirblast_Ignore_Flare, Triggerbot_Scout_AutoAirblast_Ignore_Cleaver, Triggerbot_Scout_AutoAirblast_Ignore_HealingBolt, Triggerbot_Scout_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Scout_AutoAirblast_Ignore_BallOfFire, Triggerbot_Scout_AutoAirblast_Ignore_EnergyRing, Triggerbot_Scout_AutoAirblast_Ignore_EnergyBall };
			case 2: // TF_CLASS_SNIPER
				return { Triggerbot_Sniper_Active, Triggerbot_Sniper_Key, Triggerbot_Sniper_AutoBackstab_Active, Triggerbot_Sniper_AutoBackstab_Knife_If_Lethal, Triggerbot_Sniper_AutoBacktab_Mode, Triggerbot_Sniper_AutoBacktab_Aim_Mode, Triggerbot_Sniper_AutoBackstab_Ignore_Friends, Triggerbot_Sniper_AutoBackstab_Ignore_Invisible, Triggerbot_Sniper_AutoBackstab_Ignore_Invulnerable, Triggerbot_Sniper_AutoDetonate_Active, Triggerbot_Sniper_AutoDetonate_Target_Players, Triggerbot_Sniper_AutoDetonate_Target_Buildings, Triggerbot_Sniper_AutoDetonate_Ignore_Friends, Triggerbot_Sniper_AutoDetonate_Ignore_Invisible, Triggerbot_Sniper_AutoDetonate_Ignore_Invulnerable, Triggerbot_Sniper_AutoAirblast_Active, Triggerbot_Sniper_AutoAirblast_Aim_Assist, Triggerbot_Sniper_AutoAirblast_Mode, Triggerbot_Sniper_AutoAirblast_Aim_Mode, Triggerbot_Sniper_AutoAirblast_Ignore_Rocket, Triggerbot_Sniper_AutoAirblast_Ignore_SentryRocket, Triggerbot_Sniper_AutoAirblast_Ignore_Jar, Triggerbot_Sniper_AutoAirblast_Ignore_JarGas, Triggerbot_Sniper_AutoAirblast_Ignore_JarMilk, Triggerbot_Sniper_AutoAirblast_Ignore_Arrow, Triggerbot_Sniper_AutoAirblast_Ignore_Flare, Triggerbot_Sniper_AutoAirblast_Ignore_Cleaver, Triggerbot_Sniper_AutoAirblast_Ignore_HealingBolt, Triggerbot_Sniper_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Sniper_AutoAirblast_Ignore_BallOfFire, Triggerbot_Sniper_AutoAirblast_Ignore_EnergyRing, Triggerbot_Sniper_AutoAirblast_Ignore_EnergyBall };
			case 3: // TF_CLASS_SOLDIER
				return { Triggerbot_Soldier_Active, Triggerbot_Soldier_Key, Triggerbot_Soldier_AutoBackstab_Active, Triggerbot_Soldier_AutoBackstab_Knife_If_Lethal, Triggerbot_Soldier_AutoBacktab_Mode, Triggerbot_Soldier_AutoBacktab_Aim_Mode, Triggerbot_Soldier_AutoBackstab_Ignore_Friends, Triggerbot_Soldier_AutoBackstab_Ignore_Invisible, Triggerbot_Soldier_AutoBackstab_Ignore_Invulnerable, Triggerbot_Soldier_AutoDetonate_Active, Triggerbot_Soldier_AutoDetonate_Target_Players, Triggerbot_Soldier_AutoDetonate_Target_Buildings, Triggerbot_Soldier_AutoDetonate_Ignore_Friends, Triggerbot_Soldier_AutoDetonate_Ignore_Invisible, Triggerbot_Soldier_AutoDetonate_Ignore_Invulnerable, Triggerbot_Soldier_AutoAirblast_Active, Triggerbot_Soldier_AutoAirblast_Aim_Assist, Triggerbot_Soldier_AutoAirblast_Mode, Triggerbot_Soldier_AutoAirblast_Aim_Mode, Triggerbot_Soldier_AutoAirblast_Ignore_Rocket, Triggerbot_Soldier_AutoAirblast_Ignore_SentryRocket, Triggerbot_Soldier_AutoAirblast_Ignore_Jar, Triggerbot_Soldier_AutoAirblast_Ignore_JarGas, Triggerbot_Soldier_AutoAirblast_Ignore_JarMilk, Triggerbot_Soldier_AutoAirblast_Ignore_Arrow, Triggerbot_Soldier_AutoAirblast_Ignore_Flare, Triggerbot_Soldier_AutoAirblast_Ignore_Cleaver, Triggerbot_Soldier_AutoAirblast_Ignore_HealingBolt, Triggerbot_Soldier_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Soldier_AutoAirblast_Ignore_BallOfFire, Triggerbot_Soldier_AutoAirblast_Ignore_EnergyRing, Triggerbot_Soldier_AutoAirblast_Ignore_EnergyBall };
			case 4: // TF_CLASS_DEMOMAN
				return { Triggerbot_Demoman_Active, Triggerbot_Demoman_Key, Triggerbot_Demoman_AutoBackstab_Active, Triggerbot_Demoman_AutoBackstab_Knife_If_Lethal, Triggerbot_Demoman_AutoBacktab_Mode, Triggerbot_Demoman_AutoBacktab_Aim_Mode, Triggerbot_Demoman_AutoBackstab_Ignore_Friends, Triggerbot_Demoman_AutoBackstab_Ignore_Invisible, Triggerbot_Demoman_AutoBackstab_Ignore_Invulnerable, Triggerbot_Demoman_AutoDetonate_Active, Triggerbot_Demoman_AutoDetonate_Target_Players, Triggerbot_Demoman_AutoDetonate_Target_Buildings, Triggerbot_Demoman_AutoDetonate_Ignore_Friends, Triggerbot_Demoman_AutoDetonate_Ignore_Invisible, Triggerbot_Demoman_AutoDetonate_Ignore_Invulnerable, Triggerbot_Demoman_AutoAirblast_Active, Triggerbot_Demoman_AutoAirblast_Aim_Assist, Triggerbot_Demoman_AutoAirblast_Mode, Triggerbot_Demoman_AutoAirblast_Aim_Mode, Triggerbot_Demoman_AutoAirblast_Ignore_Rocket, Triggerbot_Demoman_AutoAirblast_Ignore_SentryRocket, Triggerbot_Demoman_AutoAirblast_Ignore_Jar, Triggerbot_Demoman_AutoAirblast_Ignore_JarGas, Triggerbot_Demoman_AutoAirblast_Ignore_JarMilk, Triggerbot_Demoman_AutoAirblast_Ignore_Arrow, Triggerbot_Demoman_AutoAirblast_Ignore_Flare, Triggerbot_Demoman_AutoAirblast_Ignore_Cleaver, Triggerbot_Demoman_AutoAirblast_Ignore_HealingBolt, Triggerbot_Demoman_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Demoman_AutoAirblast_Ignore_BallOfFire, Triggerbot_Demoman_AutoAirblast_Ignore_EnergyRing, Triggerbot_Demoman_AutoAirblast_Ignore_EnergyBall };
			case 5: // TF_CLASS_MEDIC
				return { Triggerbot_Medic_Active, Triggerbot_Medic_Key, Triggerbot_Medic_AutoBackstab_Active, Triggerbot_Medic_AutoBackstab_Knife_If_Lethal, Triggerbot_Medic_AutoBacktab_Mode, Triggerbot_Medic_AutoBacktab_Aim_Mode, Triggerbot_Medic_AutoBackstab_Ignore_Friends, Triggerbot_Medic_AutoBackstab_Ignore_Invisible, Triggerbot_Medic_AutoBackstab_Ignore_Invulnerable, Triggerbot_Medic_AutoDetonate_Active, Triggerbot_Medic_AutoDetonate_Target_Players, Triggerbot_Medic_AutoDetonate_Target_Buildings, Triggerbot_Medic_AutoDetonate_Ignore_Friends, Triggerbot_Medic_AutoDetonate_Ignore_Invisible, Triggerbot_Medic_AutoDetonate_Ignore_Invulnerable, Triggerbot_Medic_AutoAirblast_Active, Triggerbot_Medic_AutoAirblast_Aim_Assist, Triggerbot_Medic_AutoAirblast_Mode, Triggerbot_Medic_AutoAirblast_Aim_Mode, Triggerbot_Medic_AutoAirblast_Ignore_Rocket, Triggerbot_Medic_AutoAirblast_Ignore_SentryRocket, Triggerbot_Medic_AutoAirblast_Ignore_Jar, Triggerbot_Medic_AutoAirblast_Ignore_JarGas, Triggerbot_Medic_AutoAirblast_Ignore_JarMilk, Triggerbot_Medic_AutoAirblast_Ignore_Arrow, Triggerbot_Medic_AutoAirblast_Ignore_Flare, Triggerbot_Medic_AutoAirblast_Ignore_Cleaver, Triggerbot_Medic_AutoAirblast_Ignore_HealingBolt, Triggerbot_Medic_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Medic_AutoAirblast_Ignore_BallOfFire, Triggerbot_Medic_AutoAirblast_Ignore_EnergyRing, Triggerbot_Medic_AutoAirblast_Ignore_EnergyBall };
			case 6: // TF_CLASS_HEAVYWEAPONS
				return { Triggerbot_Heavy_Active, Triggerbot_Heavy_Key, Triggerbot_Heavy_AutoBackstab_Active, Triggerbot_Heavy_AutoBackstab_Knife_If_Lethal, Triggerbot_Heavy_AutoBacktab_Mode, Triggerbot_Heavy_AutoBacktab_Aim_Mode, Triggerbot_Heavy_AutoBackstab_Ignore_Friends, Triggerbot_Heavy_AutoBackstab_Ignore_Invisible, Triggerbot_Heavy_AutoBackstab_Ignore_Invulnerable, Triggerbot_Heavy_AutoDetonate_Active, Triggerbot_Heavy_AutoDetonate_Target_Players, Triggerbot_Heavy_AutoDetonate_Target_Buildings, Triggerbot_Heavy_AutoDetonate_Ignore_Friends, Triggerbot_Heavy_AutoDetonate_Ignore_Invisible, Triggerbot_Heavy_AutoDetonate_Ignore_Invulnerable, Triggerbot_Heavy_AutoAirblast_Active, Triggerbot_Heavy_AutoAirblast_Aim_Assist, Triggerbot_Heavy_AutoAirblast_Mode, Triggerbot_Heavy_AutoAirblast_Aim_Mode, Triggerbot_Heavy_AutoAirblast_Ignore_Rocket, Triggerbot_Heavy_AutoAirblast_Ignore_SentryRocket, Triggerbot_Heavy_AutoAirblast_Ignore_Jar, Triggerbot_Heavy_AutoAirblast_Ignore_JarGas, Triggerbot_Heavy_AutoAirblast_Ignore_JarMilk, Triggerbot_Heavy_AutoAirblast_Ignore_Arrow, Triggerbot_Heavy_AutoAirblast_Ignore_Flare, Triggerbot_Heavy_AutoAirblast_Ignore_Cleaver, Triggerbot_Heavy_AutoAirblast_Ignore_HealingBolt, Triggerbot_Heavy_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Heavy_AutoAirblast_Ignore_BallOfFire, Triggerbot_Heavy_AutoAirblast_Ignore_EnergyRing, Triggerbot_Heavy_AutoAirblast_Ignore_EnergyBall };
			case 7: // TF_CLASS_PYRO
				return { Triggerbot_Pyro_Active, Triggerbot_Pyro_Key, Triggerbot_Pyro_AutoBackstab_Active, Triggerbot_Pyro_AutoBackstab_Knife_If_Lethal, Triggerbot_Pyro_AutoBacktab_Mode, Triggerbot_Pyro_AutoBacktab_Aim_Mode, Triggerbot_Pyro_AutoBackstab_Ignore_Friends, Triggerbot_Pyro_AutoBackstab_Ignore_Invisible, Triggerbot_Pyro_AutoBackstab_Ignore_Invulnerable, Triggerbot_Pyro_AutoDetonate_Active, Triggerbot_Pyro_AutoDetonate_Target_Players, Triggerbot_Pyro_AutoDetonate_Target_Buildings, Triggerbot_Pyro_AutoDetonate_Ignore_Friends, Triggerbot_Pyro_AutoDetonate_Ignore_Invisible, Triggerbot_Pyro_AutoDetonate_Ignore_Invulnerable, Triggerbot_Pyro_AutoAirblast_Active, Triggerbot_Pyro_AutoAirblast_Aim_Assist, Triggerbot_Pyro_AutoAirblast_Mode, Triggerbot_Pyro_AutoAirblast_Aim_Mode, Triggerbot_Pyro_AutoAirblast_Ignore_Rocket, Triggerbot_Pyro_AutoAirblast_Ignore_SentryRocket, Triggerbot_Pyro_AutoAirblast_Ignore_Jar, Triggerbot_Pyro_AutoAirblast_Ignore_JarGas, Triggerbot_Pyro_AutoAirblast_Ignore_JarMilk, Triggerbot_Pyro_AutoAirblast_Ignore_Arrow, Triggerbot_Pyro_AutoAirblast_Ignore_Flare, Triggerbot_Pyro_AutoAirblast_Ignore_Cleaver, Triggerbot_Pyro_AutoAirblast_Ignore_HealingBolt, Triggerbot_Pyro_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Pyro_AutoAirblast_Ignore_BallOfFire, Triggerbot_Pyro_AutoAirblast_Ignore_EnergyRing, Triggerbot_Pyro_AutoAirblast_Ignore_EnergyBall };
			case 8: // TF_CLASS_SPY
				return { Triggerbot_Spy_Active, Triggerbot_Spy_Key, Triggerbot_Spy_AutoBackstab_Active, Triggerbot_Spy_AutoBackstab_Knife_If_Lethal, Triggerbot_Spy_AutoBacktab_Mode, Triggerbot_Spy_AutoBacktab_Aim_Mode, Triggerbot_Spy_AutoBackstab_Ignore_Friends, Triggerbot_Spy_AutoBackstab_Ignore_Invisible, Triggerbot_Spy_AutoBackstab_Ignore_Invulnerable, Triggerbot_Spy_AutoDetonate_Active, Triggerbot_Spy_AutoDetonate_Target_Players, Triggerbot_Spy_AutoDetonate_Target_Buildings, Triggerbot_Spy_AutoDetonate_Ignore_Friends, Triggerbot_Spy_AutoDetonate_Ignore_Invisible, Triggerbot_Spy_AutoDetonate_Ignore_Invulnerable, Triggerbot_Spy_AutoAirblast_Active, Triggerbot_Spy_AutoAirblast_Aim_Assist, Triggerbot_Spy_AutoAirblast_Mode, Triggerbot_Spy_AutoAirblast_Aim_Mode, Triggerbot_Spy_AutoAirblast_Ignore_Rocket, Triggerbot_Spy_AutoAirblast_Ignore_SentryRocket, Triggerbot_Spy_AutoAirblast_Ignore_Jar, Triggerbot_Spy_AutoAirblast_Ignore_JarGas, Triggerbot_Spy_AutoAirblast_Ignore_JarMilk, Triggerbot_Spy_AutoAirblast_Ignore_Arrow, Triggerbot_Spy_AutoAirblast_Ignore_Flare, Triggerbot_Spy_AutoAirblast_Ignore_Cleaver, Triggerbot_Spy_AutoAirblast_Ignore_HealingBolt, Triggerbot_Spy_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Spy_AutoAirblast_Ignore_BallOfFire, Triggerbot_Spy_AutoAirblast_Ignore_EnergyRing, Triggerbot_Spy_AutoAirblast_Ignore_EnergyBall };
			case 9: // TF_CLASS_ENGINEER
				return { Triggerbot_Engineer_Active, Triggerbot_Engineer_Key, Triggerbot_Engineer_AutoBackstab_Active, Triggerbot_Engineer_AutoBackstab_Knife_If_Lethal, Triggerbot_Engineer_AutoBacktab_Mode, Triggerbot_Engineer_AutoBacktab_Aim_Mode, Triggerbot_Engineer_AutoBackstab_Ignore_Friends, Triggerbot_Engineer_AutoBackstab_Ignore_Invisible, Triggerbot_Engineer_AutoBackstab_Ignore_Invulnerable, Triggerbot_Engineer_AutoDetonate_Active, Triggerbot_Engineer_AutoDetonate_Target_Players, Triggerbot_Engineer_AutoDetonate_Target_Buildings, Triggerbot_Engineer_AutoDetonate_Ignore_Friends, Triggerbot_Engineer_AutoDetonate_Ignore_Invisible, Triggerbot_Engineer_AutoDetonate_Ignore_Invulnerable, Triggerbot_Engineer_AutoAirblast_Active, Triggerbot_Engineer_AutoAirblast_Aim_Assist, Triggerbot_Engineer_AutoAirblast_Mode, Triggerbot_Engineer_AutoAirblast_Aim_Mode, Triggerbot_Engineer_AutoAirblast_Ignore_Rocket, Triggerbot_Engineer_AutoAirblast_Ignore_SentryRocket, Triggerbot_Engineer_AutoAirblast_Ignore_Jar, Triggerbot_Engineer_AutoAirblast_Ignore_JarGas, Triggerbot_Engineer_AutoAirblast_Ignore_JarMilk, Triggerbot_Engineer_AutoAirblast_Ignore_Arrow, Triggerbot_Engineer_AutoAirblast_Ignore_Flare, Triggerbot_Engineer_AutoAirblast_Ignore_Cleaver, Triggerbot_Engineer_AutoAirblast_Ignore_HealingBolt, Triggerbot_Engineer_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_Engineer_AutoAirblast_Ignore_BallOfFire, Triggerbot_Engineer_AutoAirblast_Ignore_EnergyRing, Triggerbot_Engineer_AutoAirblast_Ignore_EnergyBall };
			default:
				return { Triggerbot_Active, Triggerbot_Key, Triggerbot_AutoBackstab_Active, Triggerbot_AutoBackstab_Knife_If_Lethal, Triggerbot_AutoBacktab_Mode, Triggerbot_AutoBacktab_Aim_Mode, Triggerbot_AutoBackstab_Ignore_Friends, Triggerbot_AutoBackstab_Ignore_Invisible, Triggerbot_AutoBackstab_Ignore_Invulnerable, Triggerbot_AutoDetonate_Active, Triggerbot_AutoDetonate_Target_Players, Triggerbot_AutoDetonate_Target_Buildings, Triggerbot_AutoDetonate_Ignore_Friends, Triggerbot_AutoDetonate_Ignore_Invisible, Triggerbot_AutoDetonate_Ignore_Invulnerable, Triggerbot_AutoAirblast_Active, Triggerbot_AutoAirblast_Aim_Assist, Triggerbot_AutoAirblast_Mode, Triggerbot_AutoAirblast_Aim_Mode, Triggerbot_AutoAirblast_Ignore_Rocket, Triggerbot_AutoAirblast_Ignore_SentryRocket, Triggerbot_AutoAirblast_Ignore_Jar, Triggerbot_AutoAirblast_Ignore_JarGas, Triggerbot_AutoAirblast_Ignore_JarMilk, Triggerbot_AutoAirblast_Ignore_Arrow, Triggerbot_AutoAirblast_Ignore_Flare, Triggerbot_AutoAirblast_Ignore_Cleaver, Triggerbot_AutoAirblast_Ignore_HealingBolt, Triggerbot_AutoAirblast_Ignore_PipebombProjectile, Triggerbot_AutoAirblast_Ignore_BallOfFire, Triggerbot_AutoAirblast_Ignore_EnergyRing, Triggerbot_AutoAirblast_Ignore_EnergyBall };
		}
	}

#pragma region AutoVaccinator

	CFGVAR(AutoVaccinator_Active, true);
	CFGVAR(AutoVaccinator_Pop, 0); //0 everyone 1 friends only

#pragma endregion

#pragma region LegitBot

	CFGVAR(LegitBot_Triggerbot_Key, 0);

#define DEFINE_LEGITBOT_CLASS_VARS(className) \
	CFGVAR(LegitBot_##className##_Active, false); \
	CFGVAR(LegitBot_##className##_Hitbox, 0); \
	CFGVAR(LegitBot_##className##_FOV, 10.0f); \
	CFGVAR(LegitBot_##className##_ReactionTime, 0.0f); \
	CFGVAR(LegitBot_##className##_Smoothing_X, 10.0f); \
	CFGVAR(LegitBot_##className##_Smoothing_Y, 10.0f); \
	CFGVAR(LegitBot_##className##_Jitter, 0.0f); \
	CFGVAR(LegitBot_##className##_AutoShoot, false); \
	CFGVAR(LegitBot_##className##_IgnoreInvisible, false); \
	CFGVAR(LegitBot_##className##_Triggerbot, false); \
	CFGVAR(LegitBot_##className##_Triggerbot_Delay, 0.0f); \
	CFGVAR(LegitBot_##className##_Backtrack, false); \
	CFGVAR(LegitBot_##className##_Backtrack_Time, 200.0f); \
	CFGVAR(LegitBot_##className##_AutoCharge, false);

	DEFINE_LEGITBOT_CLASS_VARS(Scout)
	DEFINE_LEGITBOT_CLASS_VARS(Sniper)
	DEFINE_LEGITBOT_CLASS_VARS(Soldier)
	DEFINE_LEGITBOT_CLASS_VARS(Demoman)
	DEFINE_LEGITBOT_CLASS_VARS(Medic)
	DEFINE_LEGITBOT_CLASS_VARS(Heavy)
	DEFINE_LEGITBOT_CLASS_VARS(Pyro)
	DEFINE_LEGITBOT_CLASS_VARS(Spy)
	DEFINE_LEGITBOT_CLASS_VARS(Engineer)

#undef DEFINE_LEGITBOT_CLASS_VARS

#pragma endregion

#pragma region ESP

	CFGVAR(ESP_Active, true);
	CFGVAR(ESP_Tracer_From, 1); //0 Top 1 Center 2 Bottom
	CFGVAR(ESP_Tracer_To, 2); //0 Top 1 Center 2 Bottom
	CFGVAR(ESP_Text_Color, 1); //0 Default 1 White

	CFGVAR(ESP_Players_Active, true);
	CFGVAR(ESP_Players_Alpha, 0.7f);
	CFGVAR(ESP_Players_Bones_Color, 1); //0 Default 1 White
	CFGVAR(ESP_Players_Arrows_Radius, 100.0f);
	CFGVAR(ESP_Players_Arrows_Max_Distance, 500.0f);
	CFGVAR(ESP_Players_Ignore_Local, false);
	CFGVAR(ESP_Players_Ignore_Friends, false);
	CFGVAR(ESP_Players_Ignore_Enemies, false);
	CFGVAR(ESP_Players_Ignore_Teammates, true);
	CFGVAR(ESP_Players_Ignore_Invisible, false);
	CFGVAR(ESP_Players_Show_Teammate_Medics, true);
	CFGVAR(ESP_Players_Name, true);
	CFGVAR(ESP_Players_Class, false);
	CFGVAR(ESP_Players_Class_Icon, false);
	CFGVAR(ESP_Players_Health, false);
	CFGVAR(ESP_Players_HealthBar, true);
	CFGVAR(ESP_Players_HealthBar_Custom, false);
	CFGVAR(ESP_Players_Uber, false);
	CFGVAR(ESP_Players_UberBar, true);
	CFGVAR(ESP_Players_Box, false);
	CFGVAR(ESP_Players_Tracer, false);
	CFGVAR(ESP_Cheaters_Tracer, false);
	CFGVAR(ESP_Players_Bones, false);
	CFGVAR(ESP_Players_Arrows, true);
	CFGVAR(ESP_Players_Conds, true);
	CFGVAR(ESP_Players_Sniper_Lines, true);

	CFGVAR(ESP_Buildings_Active, true);
	CFGVAR(ESP_Buildings_Alpha, 0.7f);
	CFGVAR(ESP_Buildings_Ignore_Local, false);
	CFGVAR(ESP_Buildings_Ignore_Enemies, false);
	CFGVAR(ESP_Buildings_Ignore_Teammates, true);
	CFGVAR(ESP_Buildings_Show_Teammate_Dispensers, true);
	CFGVAR(ESP_Buildings_Name, true);
	CFGVAR(ESP_Buildings_Health, false);
	CFGVAR(ESP_Buildings_HealthBar, true);
	CFGVAR(ESP_Buildings_Level, false);
	CFGVAR(ESP_Buildings_LevelBar, false);
	CFGVAR(ESP_Buildings_Box, false);
	CFGVAR(ESP_Buildings_Tracer, false);
	CFGVAR(ESP_Buildings_Conds, true);

	CFGVAR(ESP_World_Active, false);
	CFGVAR(ESP_World_Alpha, 1.0f);
	CFGVAR(ESP_World_Ignore_HealthPacks, false);
	CFGVAR(ESP_World_Ignore_AmmoPacks, false);
	CFGVAR(ESP_World_Ignore_LocalProjectiles, false);
	CFGVAR(ESP_World_Ignore_EnemyProjectiles, false);
	CFGVAR(ESP_World_Ignore_TeammateProjectiles, true);
	CFGVAR(ESP_World_Ignore_Halloween_Gift, false);
	CFGVAR(ESP_World_Ignore_MVM_Money, false);
	CFGVAR(ESP_World_Name, true);
	CFGVAR(ESP_World_Box, false);
	CFGVAR(ESP_World_Tracer, false);

#pragma endregion


#pragma region Materials

	CFGVAR(Materials_Active, true);

	CFGVAR(Materials_Players_Active, true);
	CFGVAR(Materials_Players_No_Depth, false);
	CFGVAR(Materials_Players_XQZ, false);
	CFGVAR(Color_Materials_Players_Invis, (Color_t{0, 255, 255, 255}));
	CFGVAR(Materials_Players_Alpha, 1.0f);
	CFGVAR(Materials_Players_Material, 0); //0 Original 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_Players_Ignore_Local, false);
	CFGVAR(Materials_Players_Ignore_Friends, false);
	CFGVAR(Materials_Players_Ignore_Enemies, false);
	CFGVAR(Materials_Players_Ignore_Teammates, true);
	CFGVAR(Materials_Players_Ignore_LagRecords, false);
	CFGVAR(Materials_Players_Show_Teammate_Medics, false);
	CFGVAR(Materials_Players_LagRecords_Style, 1); //0 All 1 Last Only
	CFGVAR(Color_LagRecords, (Color_t{255, 255, 255, 255}));

	CFGVAR(Materials_Buildings_Active, false);
	CFGVAR(Materials_Buildings_No_Depth, false);
	CFGVAR(Materials_Buildings_Alpha, 1.0f);
	CFGVAR(Materials_Buildings_Material, 2); //0 Original 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_Buildings_Ignore_Local, false);
	CFGVAR(Materials_Buildings_Ignore_Enemies, false);
	CFGVAR(Materials_Buildings_Ignore_Teammates, false);
	CFGVAR(Materials_Buildings_Show_Teammate_Dispensers, false);

	CFGVAR(Materials_World_Active, false);
	CFGVAR(Materials_World_No_Depth, false);
	CFGVAR(Materials_World_Alpha, 1.0f);
	CFGVAR(Materials_World_Material, 2); //0 Original 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_World_Ignore_HealthPacks, false);
	CFGVAR(Materials_World_Ignore_AmmoPacks, false);
	CFGVAR(Materials_World_Ignore_LocalProjectiles, false);
	CFGVAR(Materials_World_Ignore_EnemyProjectiles, false);
	CFGVAR(Materials_World_Ignore_TeammateProjectiles, false);
	CFGVAR(Materials_World_Ignore_Halloween_Gift, false);
	CFGVAR(Materials_World_Ignore_MVM_Money, false);

	CFGVAR(Materials_ViewModel_Active, false);
	CFGVAR(Materials_ViewModel_Hands_Material, 0); //0 Original 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_ViewModel_Hands_Alpha, 1.0f);
	CFGVAR(Materials_ViewModel_Weapon_Material, 0); //0 None 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_ViewModel_Weapon_Alpha, 1.0f);

	CFGVAR(Materials_Fake_Chams, false);
	CFGVAR(Materials_Fake_Chams_Material, 1); //0 None 1 Flat 2 Shaded 3 Glossy 4 Glow 5 Plastic
	CFGVAR(Materials_Fake_Chams_Alpha, 0.5f);

	CFGVAR(Materials_HitChams_Active, false);
	CFGVAR(Materials_HitChams_Style, 0); //0 Flat 1 Shaded 2 Glossy 3 Glow
	CFGVAR(Materials_HitChams_Duration, 2.0f);

#pragma endregion

#pragma region Outlines

	CFGVAR(Outlines_Active, true);
	CFGVAR(Outlines_Style, 1); //0 Bloom 1 Crisp 2 Cartoony 3 Cartoony Alt
	CFGVAR(Outlines_Bloom_Amount, 5);

	CFGVAR(Outlines_Players_Active, true);
	CFGVAR(Outlines_Players_Alpha, 1.0f);
	CFGVAR(Outlines_Players_Ignore_Local, false);
	CFGVAR(Outlines_Players_Ignore_Friends, false);
	CFGVAR(Outlines_Players_Ignore_Enemies, false);
	CFGVAR(Outlines_Players_Ignore_Teammates, true);
	CFGVAR(Outlines_Players_Show_Teammate_Medics, true);

	CFGVAR(Outlines_Buildings_Active, true);
	CFGVAR(Outlines_Buildings_Alpha, 1.0f);
	CFGVAR(Outlines_Buildings_Ignore_Local, false);
	CFGVAR(Outlines_Buildings_Ignore_Enemies, false);
	CFGVAR(Outlines_Buildings_Ignore_Teammates, true);
	CFGVAR(Outlines_Buildings_Show_Teammate_Dispensers, true);

	CFGVAR(Outlines_World_Active, true);
	CFGVAR(Outlines_World_Alpha, 1.0f);
	CFGVAR(Outlines_World_Ignore_HealthPacks, false);
	CFGVAR(Outlines_World_Ignore_AmmoPacks, false);
	CFGVAR(Outlines_World_Ignore_LocalProjectiles, false);
	CFGVAR(Outlines_World_Ignore_EnemyProjectiles, false);
	CFGVAR(Outlines_World_Ignore_TeammateProjectiles, true);
	CFGVAR(Outlines_World_Ignore_Halloween_Gift, false);
	CFGVAR(Outlines_World_Ignore_MVM_Money, false);

#pragma endregion

#pragma region OtherVisuals

	CFGVAR(Visuals_Custom_AspectRatio, 0.0f);
	CFGVAR(Visuals_Aimbot_FOV_Circle, true);
	CFGVAR(Visuals_Aimbot_FOV_Circle_Alpha, 0.03f);
	CFGVAR(Visuals_Draw_Projectile_Arc, false);
	CFGVAR(Visuals_Draw_Movement_Path_Style, 2); //0 Disabled 1 Line 2 Dashed Line 3 Alt Line
	CFGVAR(Visuals_Draw_Projectile_Arc_Color_Mode, 0); //0 Custom 1 Rainbow
	CFGVAR(Visuals_FOV_Override, 120.0f);
	CFGVAR(Visuals_Remove_Scope, true);
	CFGVAR(Visuals_Remove_Zoom, true);
	CFGVAR(Visuals_Remove_Punch, true);
	CFGVAR(Visuals_Remove_Screen_Overlay, true);
	CFGVAR(Visuals_Remove_Screen_Shake, true);
	CFGVAR(Visuals_Remove_Screen_Fade, true);
	CFGVAR(Visuals_Removals_Mode, 0); //0 Everyone 1 Local Only
	CFGVAR(Visuals_Reveal_Scoreboard, true);
	CFGVAR(Visuals_Tracer_Type, 0); //0 Default 1 C.A.P.P.E.R 2 Machina (White) 3 Machina (Team) 4 Big Nasty 5 Short Circuit 6 Mrasmus Zap 7 Random 8 Random (No Merasmus Zap) 9 Crit (Team) 10 Machina Laser (Team) 11 Heavy Laser 12 Tether 13 Teleport

	CFGVAR(Visuals_ViewModel_Active, true);
	CFGVAR(Visuals_ViewModel_Sway, true);
	CFGVAR(Visuals_ViewModel_Sway_Scale, 0.1f);
	CFGVAR(Visuals_ViewModel_Offset_Forward, 0.0f);
	CFGVAR(Visuals_ViewModel_Offset_Right, 0.0f);
	CFGVAR(Visuals_ViewModel_Offset_Up, 0.0f);

	CFGVAR(Visuals_Flat_Textures, false);
	CFGVAR(Visuals_Remove_Fog, true);
	CFGVAR(Visuals_Remove_Sky_Fog, true);
	CFGVAR(Visuals_Night_Mode, 50.0f);
	CFGVAR(Visuals_World_Modulation_Mode, 0); //0 Night 1 Custom Colors
	CFGVAR(Visuals_World_Modulation_No_Sky_Change, false);
	CFGVAR(Visuals_Distance_Prop_Alpha, false);

	CFGVAR(Visuals_Bloom, false);
	CFGVAR(Visuals_Bloom_Scale, 0.5f);

	CFGVAR(Visuals_MotionBlur, false);
	CFGVAR(Visuals_MotionBlur_Strength, 1.0f);

	CFGVAR(Visuals_Thirdperson_Active, false);
	CFGVAR(Visuals_Thirdperson_Key, 0);
	CFGVAR(Visuals_Thirdperson_Offset_Forward, 150.0f);
	CFGVAR(Visuals_Thirdperson_Offset_Right, 0.0f);
	CFGVAR(Visuals_Thirdperson_Offset_Up, 0.0f);


	CFGVAR(Visuals_Ragdolls_Active, false);
	CFGVAR(Visuals_Ragdolls_No_Gib, false);
	CFGVAR(Visuals_Ragdolls_No_Death_Anim, false);
	CFGVAR(Visuals_Ragdolls_Effect, 0); //0 Default 1 Burning 2 Electrocuted 3 Ash 4 Gold 5 Ice 6 Dissolve 7 Random
	CFGVAR(Visuals_Ragdolls_Force_Mult, 1.0f);

	CFGVAR(Visuals_Paint_Active, false);
	CFGVAR(Visuals_Paint_Key, 0);
	CFGVAR(Visuals_Paint_Erase_Key, 0);
	CFGVAR(Visuals_Paint_LifeTime, 2.0f);
	CFGVAR(Visuals_Paint_Bloom_Amount, 7);

	CFGVAR(Visuals_Disable_Detail_Props, false);
	CFGVAR(Visuals_Disable_Ragdolls, false);
	CFGVAR(Visuals_Disable_Wearables, false);
	CFGVAR(Visuals_Disable_Post_Processing, true);
	CFGVAR(Visuals_Disable_Dropped_Weapons, false);
	CFGVAR(Visuals_Simple_Models, false);
	CFGVAR(Visuals_Particles_Mode, 0); //0 Original 1 Custom Color 2 Rainbow
	CFGVAR(Visuals_Particles_Rainbow_Rate, 3.0f);

	CFGVAR(Visuals_Beams_Active, false);
	CFGVAR(Visuals_Beams_Model, 0);
	CFGVAR(Visuals_Beams_LifeTime, 2.0f);

	CFGVAR(Visuals_Hitmarker_Active, false);
	CFGVAR(Visuals_Hitmarker_LifeTime, 1.0f);
	CFGVAR(Visuals_Beams_Width, 2.0f);
	CFGVAR(Visuals_Beams_EndWidth, 2.0f);
	CFGVAR(Visuals_Beams_FadeLength, 10.0f);
	CFGVAR(Visuals_Beams_Amplitude, 0.2f);
	CFGVAR(Visuals_Beams_Speed, 0.0f);
	CFGVAR(Visuals_Beams_Flag_FBEAM_FADEIN, false);
	CFGVAR(Visuals_Beams_Flag_FBEAM_FADEOUT, false);
	CFGVAR(Visuals_Beams_Flag_FBEAM_SINENOISE, false);
	CFGVAR(Visuals_Beams_Flag_FBEAM_SOLID, false);
	CFGVAR(Visuals_Beams_Flag_FBEAM_SHADEIN, false);
	CFGVAR(Visuals_Beams_Flag_FBEAM_SHADEOUT, false);

	CFGVAR(Visuals_SpyCamera_Active, false);
	CFGVAR(Visuals_SpyCamera_Background_Alpha, 0.9f);
	CFGVAR(Visuals_SpyCamera_Pos_X, 750);
	CFGVAR(Visuals_SpyCamera_Pos_Y, 20);
	CFGVAR(Visuals_SpyCamera_Pos_W, 400);
	CFGVAR(Visuals_SpyCamera_Pos_H, 250);
	CFGVAR(Visuals_SpyCamera_FOV, 90.0f);

	CFGVAR(Viuals_SpyWarning_Active, true);
	CFGVAR(Viuals_SpyWarning_Announce, false);
	CFGVAR(Viuals_SpyWarning_Ignore_Cloaked, false);
	CFGVAR(Viuals_SpyWarning_Ignore_Friends, false);
	CFGVAR(Viuals_SpyWarning_Ignore_Invisible, false);


	CFGVAR(Visuals_Custom_Skybox_Texture_Name, std::string({ "" }));

	CFGVAR(Visuals_Chat_Teammate_Votes, true);
	CFGVAR(Visuals_Chat_Enemy_Votes, false);
	CFGVAR(Visuals_Chat_Player_List_Info, true);
	CFGVAR(Visuals_Chat_Name_Tags, true);
	CFGVAR(Visuals_Damage_Notifications, true);

#pragma endregion

#pragma region Misc

	CFGVAR(Misc_Bunnyhop, true);
	CFGVAR(Misc_Choke_On_Bhop, false);
	CFGVAR(Misc_Taunt_Slide, false);
	CFGVAR(Misc_Taunt_Slide_Control, false);
	CFGVAR(Misc_Taunt_Spin_Key, 0);
	CFGVAR(Misc_Taunt_Spin_Speed, 12.0f);
	CFGVAR(Misc_Taunt_Spin_Sine, false);
	CFGVAR_NOSAVE(Misc_Accuracy_Improvements, true);
	CFGVAR(Misc_Pure_Bypass, true);
	CFGVAR(Misc_NoiseMaker_Spam, false);
	CFGVAR(Misc_No_Push, true);
	CFGVAR(Misc_MVM_Giant_Weapon_Sounds, false);
	CFGVAR(Misc_Fake_Taunt, false);
	CFGVAR(Misc_Ping_Reducer, true);
	CFGVAR(Misc_Pred_Error_Jitter_Fix, true);
	CFGVAR(Misc_SetupBones_Optimization, true);
	CFGVAR(Misc_ComputeLightingOrigin_Fix, true);
	CFGVAR(Misc_Equip_Region_Unlock, true);
	CFGVAR(Misc_Fast_Stop, false);
	CFGVAR(Misc_Auto_Strafe, false);
	CFGVAR(Misc_Auto_Strafe_Turn_Scale, 0.5f);
	CFGVAR(Misc_Prevent_Server_Angle_Change, false);
	CFGVAR(Misc_Edge_Jump_Key, 0);
	CFGVAR(Misc_Auto_Rocket_Jump_Key, 0);
	CFGVAR(Misc_Auto_Air_Pogo_Key, 0);
	CFGVAR(Misc_Auto_Disguise, false);
	CFGVAR(Misc_Auto_Medigun_Key, 0);
	CFGVAR(Misc_Movement_Lock_Key, 0);
	CFGVAR(Misc_Clean_Screenshot, true);

	CFGVAR(Misc_MVM_Instant_Respawn_Key, 0);
	CFGVAR(Misc_MVM_Instant_Revive, false);

	CFGVAR(MovementRecorder_Active, false);
	CFGVAR(MovementRecorder_Record_Key, 0);
	CFGVAR(MovementRecorder_Replay_Key, 0);
	CFGVAR(Color_MovementRecorder_Start, Color_t({ 0, 255, 120, 255 }));
	CFGVAR(MovementRecorder_Selected_Recording, std::string(""));

	CFGVAR(Exploits_Shifting_Recharge_Key, 0);

	CFGVAR(Exploits_RapidFire_Key, 0);
	CFGVAR(Exploits_RapidFire_Ticks, 22);
	CFGVAR(Exploits_RapidFire_Min_Ticks_Target_Same, 3);
	CFGVAR(Exploits_RapidFire_Antiwarp, true);
	CFGVAR(Exploits_Warp_Key, 0);
	CFGVAR(Exploits_Warp_Mode, 0); //0 Slow 1 Full
	CFGVAR(Exploits_Warp_Exploit, 0); //0 None 1 Fake Peek 2 0 Velocity
	CFGVAR(Exploits_Shifting_Draw_Indicator, true);
	CFGVAR(Exploits_Shifting_Indicator_Style, 0); //0 Rectangle 1 Circle

	CFGVAR(Exploits_Crits_Force_Crit_Key, 0);
	CFGVAR(Exploits_Crits_Force_Crit_Key_Melee, 0);
	CFGVAR(Exploits_Crits_Skip_Random_Crits, true);

	CFGVAR(Exploits_SeedPred_Active, true);
	CFGVAR(Exploits_SeedPred_DrawIndicator, true);

	CFGVAR(Misc_Chat_Medieval, false);
	CFGVAR(Misc_Chat_Owoify, false);
	CFGVAR(Misc_Chat_Spammer, false);
	CFGVAR(Misc_Chat_Spammer_Source, 0);
	CFGVAR(Misc_Chat_Spammer_Interval, 3.0f);

	CFGVAR(Misc_Ateris_Mode, false);
	CFGVAR(Misc_Ateris_SeedPred_X, 4);
	CFGVAR(Misc_Ateris_SeedPred_Y, 200);
	CFGVAR(Misc_Ateris_Latency_X, 4);
	CFGVAR(Misc_Ateris_Latency_Y, 250);
	CFGVAR(Misc_Ateris_Spectators_X, 4);
	CFGVAR(Misc_Ateris_Spectators_Y, 340);
	CFGVAR(Misc_Ateris_Doubletap_X, 4);
	CFGVAR(Misc_Ateris_Doubletap_Y, 150);
	CFGVAR(Misc_Ateris_Keybinds_X, 4);
	CFGVAR(Misc_Ateris_Keybinds_Y, 430);

	CFGVAR(Misc_Rijin_Mode, false);
	CFGVAR(Misc_Rijin_Crithack_X, 100);
	CFGVAR(Misc_Rijin_Crithack_Y, 100);
	CFGVAR(Misc_Rijin_Doubletap_X, 100);
	CFGVAR(Misc_Rijin_Doubletap_Y, 200);

	CFGVAR(Misc_Cowboy_Mode, false);
	CFGVAR(Misc_Cowboy_Crithack_X, 100);
	CFGVAR(Misc_Cowboy_Crithack_Y, 300);


	CFGVAR(Resolver_Active, false);

#pragma region AntiAim

	CFGVAR(AntiAim_Active, false);
	CFGVAR(AntiAim_On_Key, false);
	CFGVAR(AntiAim_Key, 0);

	// Pitch: 0=Off 1=Up 2=Down 3=Zero 4=Jitter
	CFGVAR(AntiAim_Pitch, 0);
	CFGVAR(AntiAim_Pitch_Disabled, false);

	// Yaw: 0=Off 1=Backwards 2=Left 3=Right 4=Spin 5=Jitter 6=Static
	CFGVAR(AntiAim_Yaw, 0);
	// Real yaw method: 0=Backwards 1=Left 2=Right 3=Spin 4=Jitter 5=Static
	CFGVAR(AntiAim_Yaw_Real, 0);
	// Fake yaw method: 0=Mirror 1=Left 2=Right 3=Spin 4=Jitter 5=Static
	CFGVAR(AntiAim_Yaw_Fake, 0);
	CFGVAR(AntiAim_Yaw_Real_Offset, 180.f);
	CFGVAR(AntiAim_Yaw_Fake_Offset, 0.f);
	CFGVAR(AntiAim_Spin_Speed, 20.f);

	// Fake duck
	CFGVAR(AntiAim_FakeDuck, false);
	CFGVAR(AntiAim_FakeDuck_Key, 0);

#pragma endregion

#pragma region Colors

	CFGVAR(Color_Local, Color_t({ 43, 203, 186, 255 }));
	CFGVAR(Color_Friend, Color_t({ 38, 222, 129, 255 }));
	CFGVAR(Color_Enemy, Color_t({ 250, 170, 10, 255 }));
	CFGVAR(Color_Teammate, Color_t({ 252, 92, 101, 255 }));
	CFGVAR(Color_Target, Color_t({ 200, 200, 200, 255 }));
	CFGVAR(Color_Invulnerable, Color_t({ 165, 94, 234, 255 }));
	CFGVAR(Color_Invisible, Color_t({ 209, 216, 224, 255 }));
	CFGVAR(Color_Cheater, Color_t({ 214, 48, 49, 255 }));
	CFGVAR(Color_RetardLegit, Color_t({ 48, 218, 70, 255 }));
	CFGVAR(Color_OverHeal, Color_t({ 69, 170, 242, 255 }));
	CFGVAR(Color_Uber, Color_t({ 224, 86, 253, 255 }));
	CFGVAR(Color_Conds, Color_t({ 249, 202, 36, 255 }));
	CFGVAR(Color_HealthPack, Color_t({ 46, 204, 113, 255 }));
	CFGVAR(Color_AmmoPack, Color_t({ 200, 200, 200, 255 }));
	CFGVAR(Color_Beams, Color_t({ 200, 200, 200, 255 }));
	CFGVAR(Color_Hitmarker, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Halloween_Gift, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Fake_Chams, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_HitChams, Color_t({ 255, 0, 255, 255 }));
	CFGVAR(Color_MVM_Money, Color_t({ 0, 200, 20, 255 }));
	CFGVAR(Color_Particles, Color_t({ 0, 255, 0, 255 }));
	CFGVAR(Color_World, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Sky, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Props, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Hands, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Hands_Sheen, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Weapon, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Weapon_Sheen, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_Projectile_Arc, Color_t({ 255, 255, 255, 255 }));
	CFGVAR(Color_ESP_HealthBar, Color_t({ 0, 255, 0, 255 }));
	
	CFGVAR_NOSAVE(Color_ESP_Text, Color_t({ 200, 200, 200, 255 }));
	CFGVAR_NOSAVE(Color_ESP_Outline, Color_t({ 10, 10, 10, 255 }));

#pragma endregion

#pragma region Menu

	CFGVAR_NOSAVE(Menu_Pos_X, 500);
	CFGVAR_NOSAVE(Menu_Pos_Y, 200);
	CFGVAR_NOSAVE(Menu_Width, 580);
	CFGVAR_NOSAVE(Menu_Height, 580);
	CFGVAR_NOSAVE(Menu_Drag_Bar_Height, 15);

	CFGVAR_NOSAVE(Menu_Spacing_X, 5);
	CFGVAR_NOSAVE(Menu_Spacing_Y, 5);

	CFGVAR_NOSAVE(Menu_Tab_Button_Width, 60);
	CFGVAR_NOSAVE(Menu_Tab_Button_Height, 18);

	CFGVAR_NOSAVE(Menu_CheckBox_Width, 10);
	CFGVAR_NOSAVE(Menu_CheckBox_Height, 10);

	CFGVAR_NOSAVE(Menu_Slider_Width, 100);
	CFGVAR_NOSAVE(Menu_Slider_Height, 6);

	CFGVAR_NOSAVE(Menu_InputKey_Width, 60);
	CFGVAR_NOSAVE(Menu_InputKey_Height, 14);

	CFGVAR_NOSAVE(Menu_InputText_Width, 150);
	CFGVAR_NOSAVE(Menu_InputText_Height, 30);

	CFGVAR_NOSAVE(Menu_Select_Width, 120);
	CFGVAR_NOSAVE(Menu_Select_Height, 14);

	CFGVAR_NOSAVE(Menu_ColorPicker_Preview_Width, 10);
	CFGVAR_NOSAVE(Menu_ColorPicker_Preview_Height, 10);

	CFGVAR(Menu_Text, Color_t({ 240, 240, 240, 255 }));
	CFGVAR(Menu_Text_Active, Color_t({ 220, 220, 220, 255 }));
	CFGVAR(Menu_Text_Inactive, Color_t({ 160, 160, 160, 255 }));
	CFGVAR(Menu_Text_Disabled, Color_t({ 100, 100, 100, 255 }));

	CFGVAR(Menu_Accent_Primary, Color_t({ 9, 132, 227, 255 }));
	CFGVAR(Menu_Accent_Secondary, Color_t({ 9, 132, 227, 255 }));
	CFGVAR(Menu_Background, Color_t({ 12, 12, 12, 255 }));

	CFGVAR(Menu_Snow, false);

#pragma endregion
}