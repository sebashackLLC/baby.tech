#include "MovementRecorder.h"
#include "../CFG.h"
#include <filesystem>
#include <fstream>
#include "../../../Utils/Storage/Storage.h"

void CMovementRecorder::RunReplay(CUserCmd* pCmd)
{
	if (!CFG::MovementRecorder_Active)
	{
		Clear();
		return;
	}

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
	{
		m_bRecording = false;
		m_bReplaying = false;
		return;
	}

	bool bSpectating = pLocal->deadflag() || pLocal->m_iObserverMode() != OBS_MODE_NONE;
	if (bSpectating)
	{
		if (m_bReplaying)
		{
			I::Input->ActivateMouse();
			m_bReplaying = false;
		}
		return;
	}

	// Handle Replaying state
	if (CFG::MovementRecorder_Replay_Key && H::Input->IsDown(CFG::MovementRecorder_Replay_Key))
	{
		if (m_bWaitingForReplayKeyRelease)
			return;

		if (!m_bReplaying)
		{
			// Dynamic recording auto-loading based on nearest starting position!
			std::string bestRecName = "";
			float bestDist = 24.0f; // Must be within 24.0f units

			for (const auto& recInfo : m_MapRecordings)
			{
				float dist = pLocal->m_vecOrigin().DistTo(recInfo.startOrigin);
				if (dist < bestDist)
				{
					bestDist = dist;
					bestRecName = recInfo.name;
				}
			}

			if (!bestRecName.empty())
			{
				LoadRecording(bestRecName);
			}

			if (m_Records.empty())
				return;

			// Check distance to start position
			float flDist = pLocal->m_vecOrigin().DistTo(m_Records[0].origin);
			if (flDist < 24.0f)
			{
				m_bReplaying = true;
				m_nReplayTick = 0;
				I::Input->DeactivateMouse();

				// Teleport exactly to the initial recorded state
				pLocal->SetAbsOrigin(m_Records[0].origin);
				pLocal->SetAbsVelocity(m_Records[0].velocity);
				pLocal->m_vecVelocity() = m_Records[0].velocity;
			}
			else
			{
				return; // Not close enough
			}
		}

		if (m_bReplaying)
		{
			if (m_nReplayTick < m_Records.size())
			{
				const auto& rec = m_Records[m_nReplayTick];
				pCmd->viewangles = rec.viewangles;
				pCmd->forwardmove = rec.forwardmove;
				pCmd->sidemove = rec.sidemove;
				pCmd->upmove = rec.upmove;
				pCmd->buttons = rec.buttons;
				pCmd->impulse = rec.impulse;
				pCmd->weaponselect = rec.weaponselect;
				pCmd->weaponsubtype = rec.weaponsubtype;
				pCmd->mousedx = rec.mousedx;
				pCmd->mousedy = rec.mousedy;

				QAngle angles = rec.viewangles;
				I::EngineClient->SetViewAngles(angles);

				// Snap position and velocity to guarantee exact playback path
				pLocal->SetAbsOrigin(rec.origin);
				pLocal->SetAbsVelocity(rec.velocity);
				pLocal->m_vecVelocity() = rec.velocity;

				// Sync local player eye angles for perfect client-side prediction alignment
				pLocal->m_angEyeAnglesX() = rec.viewangles.x;
				pLocal->m_angEyeAnglesY() = rec.viewangles.y;

				m_nReplayTick++;
			}
			else
			{
				I::Input->ActivateMouse();
				m_bReplaying = false; // Finished replaying
				m_bWaitingForReplayKeyRelease = true; // Wait for key release before replaying again
			}
		}
	}
	else
	{
		if (m_bReplaying)
		{
			I::Input->ActivateMouse();
		}
		m_bReplaying = false;
		m_bWaitingForReplayKeyRelease = false; // Reset release guard
	}
}

void CMovementRecorder::RunRecord(CUserCmd* pCmd)
{
	if (!CFG::MovementRecorder_Active)
		return;

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
	{
		StopRecordingAndSave();
		return;
	}

	bool bSpectating = pLocal->deadflag() || pLocal->m_iObserverMode() != OBS_MODE_NONE;
	if (bSpectating)
	{
		return;
	}

	// Handle Recording state
	if (CFG::MovementRecorder_Record_Key && H::Input->IsDown(CFG::MovementRecorder_Record_Key))
	{
		m_bReplaying = false;

		if (!m_bRecording)
		{
			m_Records.clear();
			m_bRecording = true;
			m_strSelectedRecording = "";
			CFG::MovementRecorder_Selected_Recording = "";
		}

		MoveRecord_t record;
		record.origin = pLocal->m_vecOrigin();
		record.velocity = pLocal->m_vecVelocity();
		record.viewangles = pCmd->viewangles;
		record.forwardmove = pCmd->forwardmove;
		record.sidemove = pCmd->sidemove;
		record.upmove = pCmd->upmove;
		record.buttons = pCmd->buttons;
		record.impulse = pCmd->impulse;
		record.weaponselect = pCmd->weaponselect;
		record.weaponsubtype = pCmd->weaponsubtype;
		record.mousedx = pCmd->mousedx;
		record.mousedy = pCmd->mousedy;

		m_Records.push_back(record);
	}
	else
	{
		StopRecordingAndSave();
	}
}

void CMovementRecorder::Draw()
{
	if (!CFG::MovementRecorder_Active)
		return;

	// Keep config and loaded recording in sync!
	if (m_strSelectedRecording != CFG::MovementRecorder_Selected_Recording)
	{
		if (!CFG::MovementRecorder_Selected_Recording.empty())
		{
			LoadRecording(CFG::MovementRecorder_Selected_Recording);
		}
		else
		{
			Clear();
		}
	}

	// Dynamic throttled scanning
	RefreshRecordings();

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
		return;

	Color_t clr = CFG::Color_MovementRecorder_Start;

	// 1. Draw Sleek Bounding Nameplate Boxes for ALL map recordings simultaneously!
	for (const auto& recInfo : m_MapRecordings)
	{
		Vec3 screenPos;
		if (H::Draw->W2S(recInfo.startOrigin + Vec3{0, 0, 40.0f}, screenPos))
		{
			bool bIsSelected = (m_strSelectedRecording == recInfo.name);
			Color_t boxClr = bIsSelected ? clr : Color_t{ 150, 150, 150, 255 }; // Highlight selected!

			std::string label = recInfo.name + " [" + std::to_string(recInfo.ticksCount) + " T]";

			int textW = 0, textH = 0;
			I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Indicator).m_dwFont, Utils::ConvertUtf8ToWide(label).c_str(), textW, textH);

			int boxW = textW + 16;
			int boxH = textH + 8;
			int boxX = static_cast<int>(screenPos.x) - (boxW / 2);
			int boxY = static_cast<int>(screenPos.y) - (boxH / 2);

			H::Draw->Rect(boxX, boxY, boxW, boxH, Color_t{ 20, 20, 20, 220 });
			H::Draw->OutlinedRect(boxX - 1, boxY - 1, boxW + 2, boxH + 2, Color_t{ 0, 0, 0, 255 });
			H::Draw->OutlinedRect(boxX, boxY, boxW, boxH, boxClr);

			H::Draw->String(H::Fonts->Get(EFonts::Indicator), screenPos.x, screenPos.y, Color_t{ 255, 255, 255, 255 }, POS_CENTERXY, label.c_str());
		}
	}

	// 2. Draw temporary "START POSITION" nameplate if we are currently recording and not saved yet
	if (m_bRecording && !m_Records.empty())
	{
		Vec3 screenPos;
		if (H::Draw->W2S(m_Records[0].origin + Vec3{0, 0, 40.0f}, screenPos))
		{
			int textW = 0, textH = 0;
			I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Indicator).m_dwFont, L"START POSITION", textW, textH);

			int boxW = textW + 16;
			int boxH = textH + 8;
			int boxX = static_cast<int>(screenPos.x) - (boxW / 2);
			int boxY = static_cast<int>(screenPos.y) - (boxH / 2);

			H::Draw->Rect(boxX, boxY, boxW, boxH, Color_t{ 20, 20, 20, 220 });
			H::Draw->OutlinedRect(boxX - 1, boxY - 1, boxW + 2, boxH + 2, Color_t{ 0, 0, 0, 255 });
			H::Draw->OutlinedRect(boxX, boxY, boxW, boxH, clr);

			H::Draw->String(H::Fonts->Get(EFonts::Indicator), screenPos.x, screenPos.y, Color_t{ 255, 255, 255, 255 }, POS_CENTERXY, "START POSITION");
		}
	}

	// 3. Draw Recorded Path (only when actually replaying!)
	if (m_bReplaying && m_Records.size() > 1)
	{
		for (size_t i = 0; i < m_Records.size() - 1; i++)
		{
			Vec3 scrStart, scrEnd;
			if (H::Draw->W2S(m_Records[i].origin, scrStart) && H::Draw->W2S(m_Records[i + 1].origin, scrEnd))
			{
				H::Draw->Line(scrStart.x, scrStart.y, scrEnd.x, scrEnd.y, clr);
			}
		}
	}

	// 3. Draw On-Screen Status Text
	int screenW = H::Draw->GetScreenW();
	int screenH = H::Draw->GetScreenH();
	int x = 20;
	int y = screenH / 2 - 50;

	CFont font = H::Fonts->Get(EFonts::Indicator);

	// Diagnostic status overlay
	H::Draw->String(font, x, y - 20, Color_t{ 255, 255, 255, 255 }, POS_DEFAULT, "Active: %s | Config: %s | Ticks: %d", 
		m_strSelectedRecording.empty() ? "None" : m_strSelectedRecording.c_str(), 
		CFG::MovementRecorder_Selected_Recording.empty() ? "None" : CFG::MovementRecorder_Selected_Recording.c_str(), 
		m_Records.size());

	if (m_bRecording)
	{
		H::Draw->String(font, x, y, Color_t{ 255, 0, 0, 255 }, POS_DEFAULT, "Movement Recorder: RECORDING (%d ticks)", m_Records.size());
	}
	else if (m_bReplaying)
	{
		H::Draw->String(font, x, y, Color_t{ 0, 255, 0, 255 }, POS_DEFAULT, "Movement Recorder: REPLAYING (%d / %d ticks)", m_nReplayTick, m_Records.size());
	}
	else if (!m_MapRecordings.empty())
	{
		const ActiveRecordingInfo_t* pClosest = nullptr;
		float bestDist = 999999.0f;

		for (const auto& recInfo : m_MapRecordings)
		{
			float dist = pLocal->m_vecOrigin().DistTo(recInfo.startOrigin);
			if (dist < bestDist)
			{
				bestDist = dist;
				pClosest = &recInfo;
			}
		}

		if (pClosest)
		{
			if (bestDist < 24.0f)
			{
				H::Draw->String(font, x, y, Color_t{ 0, 255, 120, 255 }, POS_DEFAULT, "Movement Recorder: Ready! Hold replay key to replay '%s'.", pClosest->name.c_str());
			}
			else
			{
				H::Draw->String(font, x, y, Color_t{ 255, 200, 0, 255 }, POS_DEFAULT, "Movement Recorder: Go to '%s' start! (Distance: %.1f units)", pClosest->name.c_str(), bestDist);
			}
		}
	}
}

void CMovementRecorder::RunSpectator()
{
	if (!CFG::MovementRecorder_Active)
		return;

	auto pLocal = H::Entities->GetLocal();
	if (!pLocal)
		return;

	// We only record spectated players if we are dead or spectating
	bool bSpectating = pLocal->deadflag() || pLocal->m_iObserverMode() != OBS_MODE_NONE;
	if (!bSpectating)
		return;

	auto pTarget = I::ClientEntityList->GetClientEntityFromHandle(pLocal->m_hObserverTarget());
	if (!pTarget || pTarget->GetClassId() != ETFClassIds::CTFPlayer)
		return;

	auto pRecordTarget = pTarget->As<C_TFPlayer>();
	if (pRecordTarget->deadflag())
		return;

	// Handle Recording state for spectated target
	if (CFG::MovementRecorder_Record_Key && H::Input->IsDown(CFG::MovementRecorder_Record_Key))
	{
		m_bReplaying = false;

		if (!m_bRecording)
		{
			m_Records.clear();
			m_bRecording = true;
			m_flPrevLastFireTime = -1.0f;
			m_nPrevMuzzleFlashParity = -1;
			m_nPrevNewSequenceParity = -1;
			m_nPrevResetEventsParity = -1;
			m_nAttackTicksRemaining = 0;
			m_strSelectedRecording = "";
			CFG::MovementRecorder_Selected_Recording = "";
		}

		MoveRecord_t record;
		record.origin = pRecordTarget->m_vecOrigin();
		record.velocity = pRecordTarget->m_vecVelocity();
		record.viewangles = pRecordTarget->GetEyeAngles();
		// Calculate forwardmove and sidemove by projecting spectator target's velocity onto their eye angles!
		Vec3 vForward, vRight, vUp;
		Math::AngleVectors(record.viewangles, &vForward, &vRight, &vUp);
		
		vForward.z = 0.0f;
		vRight.z = 0.0f;
		vForward.NormalizeInPlace();
		vRight.NormalizeInPlace();
		
		float flForwardMove = record.velocity.Dot(vForward);
		float flSideMove = record.velocity.Dot(vRight);
		
		record.forwardmove = std::clamp(flForwardMove, -450.0f, 450.0f);
		record.sidemove = std::clamp(flSideMove, -450.0f, 450.0f);
		record.upmove = 0.0f;
		bool bIsAttacking = (pRecordTarget->m_nButtons() & IN_ATTACK) != 0;

		// 1. Check weapon last fire time (highly reliable networked netvar!)
		auto pWeapon = pRecordTarget->m_hActiveWeapon().Get() ? pRecordTarget->m_hActiveWeapon().Get()->As<C_TFWeaponBase>() : nullptr;
		if (pWeapon)
		{
			float flLastFireTime = pWeapon->m_flLastFireTime();
			if (flLastFireTime != m_flPrevLastFireTime && m_flPrevLastFireTime != -1.0f)
			{
				bIsAttacking = true;
			}
			m_flPrevLastFireTime = flLastFireTime;
		}

		// 2. Check muzzle flash parity (fires on gunshots)
		int nMuzzleFlashParity = pRecordTarget->m_nMuzzleFlashParity();
		if (nMuzzleFlashParity != m_nPrevMuzzleFlashParity && m_nPrevMuzzleFlashParity != -1)
		{
			bIsAttacking = true;
		}
		m_nPrevMuzzleFlashParity = nMuzzleFlashParity;

		// 3. Check new sequence parity (fires on melee swings / sequence changes)
		int nNewSequenceParity = pRecordTarget->m_nNewSequenceParity();
		if (nNewSequenceParity != m_nPrevNewSequenceParity && m_nPrevNewSequenceParity != -1)
		{
			bIsAttacking = true;
		}
		m_nPrevNewSequenceParity = nNewSequenceParity;

		// 4. Check reset events parity (fires on other animation events)
		int nResetEventsParity = pRecordTarget->m_nResetEventsParity();
		if (nResetEventsParity != m_nPrevResetEventsParity && m_nPrevResetEventsParity != -1)
		{
			bIsAttacking = true;
		}
		m_nPrevResetEventsParity = nResetEventsParity;

		if (bIsAttacking)
		{
			m_nAttackTicksRemaining = 12; // Keep attack button active for 12 ticks (~180ms) to guarantee reliable firing
		}

		record.buttons = pRecordTarget->m_nButtons();
		if (m_nAttackTicksRemaining > 0)
		{
			record.buttons |= IN_ATTACK;
			m_nAttackTicksRemaining--;
		}
		record.impulse = 0;
		record.weaponselect = 0;
		record.weaponsubtype = 0;
		record.mousedx = 0;
		record.mousedy = 0;

		m_Records.push_back(record);
	}
	else
	{
		StopRecordingAndSave();
	}
}

std::string CMovementRecorder::GetCurrentMapName()
{
	std::string levelName = I::EngineClient->GetLevelName();
	if (levelName.empty())
		return "unknown";

	// Strip path
	size_t lastSlash = levelName.find_last_of("\\/");
	if (lastSlash != std::string::npos)
		levelName = levelName.substr(lastSlash + 1);

	// Strip extension
	size_t dot = levelName.find_last_of(".");
	if (dot != std::string::npos)
		levelName = levelName.substr(0, dot);

	return levelName;
}

void CMovementRecorder::RefreshRecordings(bool bForceRescan)
{
	static float flLastRefreshTime = 0.0f;
	float flCurrentTime = I::EngineClient->Time();
	if (!bForceRescan && flCurrentTime - flLastRefreshTime < 1.0f && !m_RecordingsList.empty())
		return;

	flLastRefreshTime = flCurrentTime;

	m_RecordingsList.clear();
	m_MapRecordings.clear();

	auto dir = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName();
	if (std::filesystem::exists(dir))
	{
		for (const auto& entry : std::filesystem::directory_iterator(dir))
		{
			if (entry.is_regular_file() && entry.path().extension() == ".bin")
			{
				std::string name = entry.path().stem().string();
				m_RecordingsList.push_back(name);

				// Read just the very first packet's origin
				std::ifstream file(entry.path(), std::ios::binary);
				if (file.is_open())
				{
					size_t size = 0;
					file.read(reinterpret_cast<char*>(&size), sizeof(size));
					if (size > 0)
					{
						MoveRecord_t firstRecord;
						file.read(reinterpret_cast<char*>(&firstRecord), sizeof(MoveRecord_t));
						
						ActiveRecordingInfo_t info;
						info.name = name;
						info.startOrigin = firstRecord.origin;
						info.ticksCount = size;
						m_MapRecordings.push_back(info);
					}
					file.close();
				}
			}
		}
	}
}

void CMovementRecorder::StopRecordingAndSave()
{
	if (!m_bRecording)
		return;

	m_bRecording = false;

	if (!m_Records.empty())
	{
		int num = 1;
		std::string name;
		while (true)
		{
			name = "New Recording " + std::to_string(num);
			auto path = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (name + ".bin");
			if (!std::filesystem::exists(path))
				break;
			num++;
		}
		SaveRecording(name);
		LoadRecording(name);
	}
}

void CMovementRecorder::SaveRecording(const std::string& name)
{
	if (m_Records.empty())
		return;

	auto path = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (name + ".bin");
	std::filesystem::create_directories(path.parent_path());

	std::ofstream file(path, std::ios::binary);
	if (!file.is_open())
		return;

	size_t size = m_Records.size();
	file.write(reinterpret_cast<const char*>(&size), sizeof(size));
	file.write(reinterpret_cast<const char*>(m_Records.data()), size * sizeof(MoveRecord_t));
	file.close();

	RefreshRecordings(true);
}

void CMovementRecorder::LoadRecording(const std::string& name)
{
	auto path = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (name + ".bin");
	std::ifstream file(path, std::ios::binary);
	if (!file.is_open())
	{
		m_strSelectedRecording = "";
		m_Records.clear();
		CFG::MovementRecorder_Selected_Recording = "";
		return;
	}

	size_t size = 0;
	file.read(reinterpret_cast<char*>(&size), sizeof(size));
	m_Records.resize(size);
	if (size > 0)
	{
		file.read(reinterpret_cast<char*>(m_Records.data()), size * sizeof(MoveRecord_t));
	}
	file.close();
	
	m_strSelectedRecording = name;
	CFG::MovementRecorder_Selected_Recording = name;
}

void CMovementRecorder::DeleteRecording(const std::string& name)
{
	auto path = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (name + ".bin");
	std::filesystem::remove(path);
	
	if (m_strSelectedRecording == name)
	{
		m_strSelectedRecording = "";
		m_Records.clear();
		CFG::MovementRecorder_Selected_Recording = "";
	}
	
	RefreshRecordings(true);
}

void CMovementRecorder::RenameRecording(const std::string& oldName, const std::string& newName)
{
	auto oldPath = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (oldName + ".bin");
	auto newPath = U::Storage->GetWorkFolder() / "MovementRecords" / GetCurrentMapName() / (newName + ".bin");
	if (std::filesystem::exists(oldPath))
	{
		std::filesystem::rename(oldPath, newPath);
		if (m_strSelectedRecording == oldName)
		{
			m_strSelectedRecording = newName;
			CFG::MovementRecorder_Selected_Recording = newName;
		}
		RefreshRecordings(true);
	}
}
