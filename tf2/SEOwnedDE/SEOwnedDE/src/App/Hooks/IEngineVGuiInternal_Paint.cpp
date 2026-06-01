#include "../../SDK/SDK.h"

#include "../Features/Menu/Menu.h"
#include "../Features/ESP/ESP.h"
#include "../Features/MiscVisuals/MiscVisuals.h"
#include "../Features/SpyCamera/SpyCamera.h"
#include "../Features/SpyWarning/SpyWarning.h"
#include "../Features/SeedPred/SeedPred.h"
#include "../Features/MovementRecorder/MovementRecorder.h"

MAKE_HOOK(IEngineVGuiInternal_Paint, Memory::GetVFunc(I::EngineVGui, 14), void, __fastcall,
	void *ecx, int mode)
{
	CALL_ORIGINAL(ecx, mode);

	if (mode & PAINT_UIPANELS)
	{
		H::Input->Update();

		H::Draw->UpdateW2SMatrix();

		I::MatSystemSurface->StartDrawing();
		{
			if (I::EngineClient->IsInGame() && I::EngineClient->IsConnected())
			{
				F::ESP->Run();
				F::MiscVisuals->DrawBulletTracers();
				F::MiscVisuals->DrawHitmarkers();
				F::MiscVisuals->ShiftBar();
				F::MiscVisuals->AimbotFOVCircle();
				F::MiscVisuals->InfoPanels();
				F::MiscVisuals->CowboyPanels();
				F::SpyCamera->Run();
				F::SpyWarning->Run();
				F::SeedPred->Paint();
				F::MovementRecorder->Draw();
			}
			F::MiscVisuals->ShowWelcomeNotification();
			F::MiscVisuals->DrawDamageNotifications();
			F::Menu->DrawSplash();
			F::Menu->Run();
		}
		I::MatSystemSurface->FinishDrawing();
	}
}
