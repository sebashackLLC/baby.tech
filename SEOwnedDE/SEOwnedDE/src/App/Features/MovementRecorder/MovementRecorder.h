#pragma once

#include "../../../SDK/SDK.h"
#include "../CFG.h"

struct MoveRecord_t
{
	Vec3 origin = {};
	Vec3 velocity = {};
	Vec3 viewangles = {};
	float forwardmove = 0.0f;
	float sidemove = 0.0f;
	float upmove = 0.0f;
	int buttons = 0;
	unsigned char impulse = 0;
	int weaponselect = 0;
	int weaponsubtype = 0;
	short mousedx = 0;
	short mousedy = 0;
};

struct ActiveRecordingInfo_t
{
	std::string name;
	Vec3 startOrigin = {};
	size_t ticksCount = 0;
};

class CMovementRecorder
{
	bool m_bRecording = false;
	bool m_bReplaying = false;
	bool m_bWaitingForReplayKeyRelease = false;
	size_t m_nReplayTick = 0;
	std::vector<MoveRecord_t> m_Records = {};
	
	int m_nLastAmmo = -1;
	EHANDLE m_hLastWeapon = {};
	float m_flPrevLastFireTime = -1.0f;
	int m_nPrevMuzzleFlashParity = -1;
	int m_nPrevNewSequenceParity = -1;
	int m_nPrevResetEventsParity = -1;
	int m_nAttackTicksRemaining = 0;

public:
	std::string m_strSelectedRecording = "";
	std::vector<std::string> m_RecordingsList = {};
	std::vector<ActiveRecordingInfo_t> m_MapRecordings = {};

	std::string GetCurrentMapName();
	void RefreshRecordings(bool bForceRescan = false);
	void StopRecordingAndSave();
	void SaveRecording(const std::string& name);
	void LoadRecording(const std::string& name);
	void DeleteRecording(const std::string& name);
	void RenameRecording(const std::string& oldName, const std::string& newName);

	void RunReplay(CUserCmd* pCmd);
	void RunRecord(CUserCmd* pCmd);
	void RunSpectator();
	void Draw();
	
	bool IsRecording() const { return m_bRecording; }
	bool IsReplaying() const { return m_bReplaying; }
	size_t GetRecordCount() const { return m_Records.size(); }
	size_t GetReplayTick() const { return m_nReplayTick; }
	void Clear() {
		if (m_bReplaying) {
			I::Input->ActivateMouse();
		}
		m_Records.clear();
		m_bRecording = false;
		m_bReplaying = false;
		m_bWaitingForReplayKeyRelease = false;
		m_nReplayTick = 0;
		m_nLastAmmo = -1;
		m_hLastWeapon = {};
		m_flPrevLastFireTime = -1.0f;
		m_nPrevMuzzleFlashParity = -1;
		m_nPrevNewSequenceParity = -1;
		m_nPrevResetEventsParity = -1;
		m_nAttackTicksRemaining = 0;
		CFG::MovementRecorder_Selected_Recording = "";
		m_strSelectedRecording = "";
	}
};

MAKE_SINGLETON_SCOPED(CMovementRecorder, MovementRecorder, F);
