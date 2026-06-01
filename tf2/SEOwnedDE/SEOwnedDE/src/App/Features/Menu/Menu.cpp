#include "Menu.h"

#include "LateRenderer/LateRenderer.h"

#include "../CFG.h"
#include "../VisualUtils/VisualUtils.h"
#include "../Players/Players.h"
#include "../SkinChanger/SkinChanger.h"
#include "../MovementRecorder/MovementRecorder.h"
#include <shellapi.h>
#include <algorithm>
#include <chrono>

#define multiselect(label, unique, ...) static std::vector<std::pair<const char *, bool &>> unique##multiselect = __VA_ARGS__; \
SelectMulti(label, unique##multiselect)

void CMenu::Drag(int &x, int &y, int w, int h, int offset_y)
{
	static POINT delta = {};
	static bool drag = false;
	static bool move = false;

	static bool held = false;

	if (!m_bMenuOpenTarget)
	{
		drag = false;
		move = false;
		held = false;
		return;
	}

	if (!H::Input->IsPressed(VK_LBUTTON) && !H::Input->IsHeld(VK_LBUTTON))
		held = false;

	int mousex = H::Input->GetMouseX();
	int mousey = H::Input->GetMouseY();

	if ((mousex > x && mousex < x + w && mousey > y - offset_y && mousey < y - offset_y + h) && (held || H::Input->IsPressed(VK_LBUTTON)))
	{
		held = true;
		drag = true;

		if (!move)
		{
			delta.x = mousex - x;
			delta.y = mousey - y;
			move = true;
		}
	}

	if (drag)
	{
		x = mousex - delta.x;
		y = mousey - delta.y;
	}

	if (!held)
	{
		drag = false;
		move = false;
	}
}

bool CMenu::IsHovered(int x, int y, int w, int h, void *pVar, bool bStrict)
{
	if (!m_bMenuOpenTarget)
		return false;

	//this is pretty ok to use but like.. it can have annoying visual bugs with clicks..
	/*if (H::Input->IsHeld(VK_LBUTTON))
		return false;*/

	if (pVar == nullptr)
	{
		for (const auto &State : m_mapStates)
		{
			if (State.second)
				return false;
		}
	}

	else
	{
		for (const auto &State : m_mapStates)
		{
			if (State.second && State.first != pVar)
				return false;
		}
	}

	int mx = H::Input->GetMouseX();
	int my = H::Input->GetMouseY();

	if (bStrict)
	{
		bool bLeft = mx >= x;
		bool bRight = mx <= x + w;
		bool bTop = my >= y;
		bool bBottom = my <= y + h;

		return bLeft && bRight && bTop && bBottom;
	}

	else
	{
		bool bLeft = mx > x;
		bool bRight = mx < x + w;
		bool bTop = my > y;
		bool bBottom = my < y + h;

		return bLeft && bRight && bTop && bBottom;
	}
}

bool CMenu::IsHoveredSimple(int x, int y, int w, int h)
{
	if (!m_bMenuOpenTarget)
		return false;

	int mx = H::Input->GetMouseX();
	int my = H::Input->GetMouseY();

	bool bLeft = mx >= x;
	bool bRight = mx <= x + w;
	bool bTop = my >= y;
	bool bBottom = my <= y + h;

	return bLeft && bRight && bTop && bBottom;
}

static int g_nGroupBoxCount = 0;
static int g_nGroupBoxActiveIndex = 0;
static std::map<int, int> g_mapGroupBoxHeights;

void CMenu::GroupBoxStart(const char *szLabel, int nWidth)
{
	m_nCursorY += CFG::Menu_Spacing_Y * 2;

	int x = m_nCursorX;
	int y = m_nCursorY;

	std::string label_str = szLabel;
	for (auto &c : label_str) {
		if (c >= 'A' && c <= 'Z')
			c = c - 'A' + 'a';
	}

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + 2, y,
		Color_t{ 180, 180, 180, 255 },
		POS_DEFAULT,
		label_str.c_str()
	);

	m_nLastGroupBoxY = y + H::Fonts->Get(EFonts::Menu).m_nTall + 4;
	m_nLastGroupBoxW = nWidth;

	int current_index = g_nGroupBoxCount++;
	g_nGroupBoxActiveIndex = current_index;

	int h_cached = 100;
	auto it = g_mapGroupBoxHeights.find(current_index);
	if (it != g_mapGroupBoxHeights.end())
	{
		h_cached = it->second;
	}

	// Draw solid background that is lighter than the menu background (pop card effect!)
	H::Draw->Rect(
		x,
		m_nLastGroupBoxY,
		nWidth,
		h_cached,
		Color_t{ 18, 18, 18, 255 }
	);

	m_nCursorX += CFG::Menu_Spacing_X * 2;
	m_nCursorY = m_nLastGroupBoxY + CFG::Menu_Spacing_Y * 2;
}

void CMenu::GroupBoxEnd()
{
	m_nCursorX -= (CFG::Menu_Spacing_X * 2);
	m_nCursorY += 4;

	int actual_height = m_nCursorY - m_nLastGroupBoxY;
	g_mapGroupBoxHeights[g_nGroupBoxActiveIndex] = actual_height;

	H::Draw->OutlinedRect(
		m_nCursorX,
		m_nLastGroupBoxY,
		m_nLastGroupBoxW,
		actual_height,
		Color_t{ 30, 30, 30, 255 }
	);

	H::Draw->Line(
		m_nCursorX,
		m_nLastGroupBoxY,
		m_nCursorX + m_nLastGroupBoxW,
		m_nLastGroupBoxY,
		CFG::Menu_Accent_Primary
	);

	m_nCursorY += CFG::Menu_Spacing_Y * 2;
}

bool CMenu::CheckBox(const char *szLabel, bool &bVar)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_CheckBox_Width;
	int h = CFG::Menu_CheckBox_Height;

	int w_with_text = [&]() -> int {
		int w_out = 0, h_out = 0;
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(szLabel).c_str(), w_out, h_out);
		return w + w_out + 1;
	}();

	bool bHovered = IsHovered(x, y, w_with_text, h, &bVar);

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed) {
		bCallback = m_bClickConsumed = true;
		bVar = !bVar;
	}

	H::Draw->OutlinedRect(x - 1, y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, y, w, h, Color_t{ 45, 45, 45, 255 });

	if (bVar)
	{
		H::Draw->Rect(x + 1, y + 1, w - 2, h - 2, CFG::Menu_Accent_Primary);
		H::Draw->Rect(x + 1, y + 1, w - 2, (h - 2) / 2, Color_t{ 255, 255, 255, 40 });
	}
	else
	{
		H::Draw->Rect(x + 1, y + 1, w - 2, h - 2, Color_t{ 25, 25, 25, 255 });
	}

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + w + CFG::Menu_Spacing_X,
		y + (h / 2),
		(bHovered) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_CENTERY,
		szLabel
	);

	m_nCursorY += h + CFG::Menu_Spacing_Y;

	return bCallback;
}

bool CMenu::SliderFloat(const char *szLabel, float &flVar, float flMin, float flMax, float flStep, const char *szFormat)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_Slider_Width;
	int h = CFG::Menu_Slider_Height;

	int nTextH = H::Fonts->Get(EFonts::Menu).m_nTall;

	bool bHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h, &flVar, true);

	bool bAcceptsInput = [&]() -> bool
	{
		for (const auto &State : m_mapStates)
		{
			if (State.second && State.first != &flVar)
				return false;
		}

		return true;
	}();

	if (!m_bClickConsumed && bAcceptsInput)
	{
		if (H::Input->IsPressed(VK_RBUTTON))
		{
			if (bHovered)
			{
				bool bLeftSideHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w / 2, h, &flVar, true);

				if (bLeftSideHovered)
					flVar -= flStep;

				else flVar += flStep;
			}
		}

		if (H::Input->IsPressed(VK_LBUTTON))
		{
			if (bHovered) {
				m_bClickConsumed = true;
				m_mapStates[&flVar] = true;
			}
		}

		else
		{
			if (!H::Input->IsHeld(VK_LBUTTON))
				m_mapStates[&flVar] = false;
		}
	}

	if (m_mapStates[&flVar])
	{
		flVar = Math::RemapValClamped(
			static_cast<float>(H::Input->GetMouseX()),
			static_cast<float>(x), static_cast<float>(x + w),
			flMin, flMax
		);
	}

	if (flVar < 0.0f)
		flVar = flVar - fmodf((flVar - flStep / 2.0f), flStep) - flStep / 2.0f;

	else flVar = flVar - fmodf((flVar + flStep / 2.0f), flStep) + flStep / 2.0f;

	flVar = static_cast<float>(static_cast<int>(flVar * 100.0f + 0.5f)) / 100.0f;
	flVar = std::clamp(flVar, flMin, flMax);

	int nFillWidth = static_cast<int>(Math::RemapValClamped(
		flVar,
		flMin, flMax,
		0.0f, static_cast<float>(w)
	));

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x, y,
		(bHovered || m_mapStates[&flVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		szLabel
	);

	int bar_y = y + (nTextH + CFG::Menu_Spacing_Y);
	H::Draw->OutlinedRect(x - 1, bar_y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, bar_y, w, h, Color_t{ 45, 45, 45, 255 });
	H::Draw->Rect(x + 1, bar_y + 1, w - 2, h - 2, Color_t{ 25, 25, 25, 255 });

	if (nFillWidth > 0)
	{
		int finalFillW = std::clamp(nFillWidth, 0, w - 2);
		H::Draw->Rect(x + 1, bar_y + 1, finalFillW, h - 2, CFG::Menu_Accent_Primary);
		H::Draw->Rect(x + 1, bar_y + 1, finalFillW, (h - 2) / 2, Color_t{ 255, 255, 255, 40 });
	}

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + (w + CFG::Menu_Spacing_X),
		y + (nTextH - 1),
		(bHovered || m_mapStates[&flVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		szFormat, flVar
	);

	m_nCursorY += h + nTextH + CFG::Menu_Spacing_Y + CFG::Menu_Spacing_Y + 2;

	return bCallback;
}

bool CMenu::SliderInt(const char *szLabel, int &nVar, int nMin, int nMax, int nStep)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_Slider_Width;
	int h = CFG::Menu_Slider_Height;

	int nTextH = H::Fonts->Get(EFonts::Menu).m_nTall;

	bool bHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h, &nVar, true);

	bool bAcceptsInput = [&]() -> bool
	{
		for (const auto &State : m_mapStates)
		{
			if (State.second && State.first != &nVar)
				return false;
		}

		return true;
	}();

	if (!m_bClickConsumed && bAcceptsInput)
	{
		if (H::Input->IsPressed(VK_RBUTTON))
		{
			if (bHovered)
			{
				bool bLeftSideHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w / 2, h, &nVar, true);

				if (bLeftSideHovered)
					nVar -= nStep;

				else nVar += nStep;
			}
		}

		if (H::Input->IsPressed(VK_LBUTTON))
		{
			if (bHovered) {
				m_bClickConsumed = true;
				m_mapStates[&nVar] = true;
			}
		}

		else
		{
			if (!H::Input->IsHeld(VK_LBUTTON))
				m_mapStates[&nVar] = false;
		}
	}

	if (m_mapStates[&nVar])
	{
		nVar = static_cast<int>(Math::RemapValClamped(
			static_cast<float>(H::Input->GetMouseX()),
			static_cast<float>(x), static_cast<float>(x + w),
			static_cast<float>(nMin), static_cast<float>(nMax)
		));
	}

	if (nVar < 0)
		nVar = nVar - (nVar - nStep / 2) % nStep - nStep / 2;

	else nVar = nVar - (nVar + nStep / 2) % nStep + nStep / 2;

	nVar = std::clamp(nVar, nMin, nMax);

	int nFillWidth = static_cast<int>(Math::RemapValClamped(
		static_cast<float>(nVar),
		static_cast<float>(nMin), static_cast<float>(nMax),
		0.0f, static_cast<float>(w)
	));

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x, y,
		(bHovered || m_mapStates[&nVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		szLabel
	);

	int bar_y = y + (nTextH + CFG::Menu_Spacing_Y);
	H::Draw->OutlinedRect(x - 1, bar_y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, bar_y, w, h, Color_t{ 45, 45, 45, 255 });
	H::Draw->Rect(x + 1, bar_y + 1, w - 2, h - 2, Color_t{ 25, 25, 25, 255 });

	if (nFillWidth > 0)
	{
		int finalFillW = std::clamp(nFillWidth, 0, w - 2);
		H::Draw->Rect(x + 1, bar_y + 1, finalFillW, h - 2, CFG::Menu_Accent_Primary);
		H::Draw->Rect(x + 1, bar_y + 1, finalFillW, (h - 2) / 2, Color_t{ 255, 255, 255, 40 });
	}

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + (w + CFG::Menu_Spacing_X),
		y + (nTextH - 1),
		(bHovered || m_mapStates[&nVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		"%d", nVar
	);

	m_nCursorY += h + nTextH + CFG::Menu_Spacing_Y + CFG::Menu_Spacing_Y + 2;

	return bCallback;
}

bool CMenu::InputKey(const char *szLabel, int &nKeyOut)
{
	auto VK2STR = [&](const short key) -> std::string
	{
		switch (key)
		{
			case VK_LBUTTON: return "LButton";
			case VK_RBUTTON: return "RButton";
			case VK_MBUTTON: return "MButton";
			case VK_XBUTTON1: return "XButton1";
			case VK_XBUTTON2: return "XButton2";
			case VK_NUMPAD0: return "NumPad0";
			case VK_NUMPAD1: return "NumPad1";
			case VK_NUMPAD2: return "NumPad2";
			case VK_NUMPAD3: return "NumPad3";
			case VK_NUMPAD4: return "NumPad4";
			case VK_NUMPAD5: return "NumPad5";
			case VK_NUMPAD6: return "NumPad6";
			case VK_NUMPAD7: return "NumPad7";
			case VK_NUMPAD8: return "NumPad8";
			case VK_NUMPAD9: return "NumPad9";
			case VK_MENU: return "Alt";
			case VK_CAPITAL: return "Caps Lock";
			case 0x0: return "None";
			default: break;
		}

		CHAR output[16] = { "\0" };

		if (const int result = GetKeyNameTextA(MapVirtualKeyW(key, MAPVK_VK_TO_VSC) << 16, output, 16))
			return output;

		return "VK2STR_FAILED";
	};

	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_InputKey_Width;
	int h = CFG::Menu_InputKey_Height;

	int w_with_text = [&]() -> int {
		int w_out = 0, h_out = 0;
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(szLabel).c_str(), w_out, h_out);
		return w + w_out + 1;
	}();

	bool bHovered = IsHovered(x, y, w_with_text, h, &nKeyOut);
	bool bActive = m_mapStates[&nKeyOut] || bHovered;

	if (!m_mapStates[&nKeyOut] && bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed)
		m_mapStates[&nKeyOut] = m_bClickConsumed = true;

	m_bInKeybind = false;
	if (m_mapStates[&nKeyOut])
	{
		m_bInKeybind = true;

		for (int n = 0; n < 256; n++)
		{
			bool bMouse = (n > 0x0 && n < 0x7);
			bool bLetter = (n > L'A' - 1 && n < L'Z' + 1);
			bool bAllowed = (n == VK_LSHIFT || n == VK_RSHIFT || n == VK_SHIFT || n == VK_ESCAPE || n == VK_INSERT || n == VK_F3 || n == VK_MENU || n == VK_CAPITAL || n == VK_SPACE || n == VK_CONTROL);
			bool bNumPad = n > (VK_NUMPAD0 - 1) && n < (VK_NUMPAD9)+1;

			if (bMouse || bLetter || bAllowed || bNumPad)
			{
				if (H::Input->IsPressed(n))
				{
					if (n == VK_INSERT || n == VK_F3) {
						m_mapStates[&nKeyOut] = false;
						break;
					}

					else if (n == VK_ESCAPE) {
						nKeyOut = 0x0;
						m_mapStates[&nKeyOut] = false;
						break;
					}

					else
					{
						if (n == VK_LBUTTON)
						{
							if (m_bClickConsumed)
								continue;

							m_bClickConsumed = true;
						}

						nKeyOut = n;
						m_mapStates[&nKeyOut] = false;
					}

					break;
				}
			}
		}
	}

	Color_t key_bg = bActive ? Color_t{ 25, 25, 25, 255 } : Color_t{ 15, 15, 15, 255 };
	Color_t key_border = bActive ? CFG::Menu_Accent_Primary : Color_t{ 45, 45, 45, 255 };

	H::Draw->Rect(x, y, w, h, key_bg);
	H::Draw->OutlinedRect(x, y, w, h, key_border);

	if (m_mapStates[&nKeyOut])
	{
		H::Draw->String(
			H::Fonts->Get(EFonts::Menu),
			x + (w / 2),
			y + (h / 2),
			bActive ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
			POS_CENTERXY,
			"...");
	}

	else
	{
		H::Draw->String(
			H::Fonts->Get(EFonts::Menu),
			x + (w / 2),
			y + (h / 2),
			bActive ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
			POS_CENTERXY,
			VK2STR(nKeyOut).c_str());
	}

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + (w + CFG::Menu_Spacing_X),
		y + (h / 2),
		bActive ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_CENTERY,
		szLabel);

	m_nCursorY += h + CFG::Menu_Spacing_Y;

	return bCallback;
}

bool CMenu::Button(const char *szLabel, bool bActive, int nCustomWidth)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = 0;
	int h = 0;

	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(szLabel).c_str(), w, h);

	if (!w || !h)
		return false;

	if (nCustomWidth > 0)
		w = nCustomWidth;

	w += CFG::Menu_Spacing_X * 2;
	h += CFG::Menu_Spacing_Y - 1;

	bool bHovered = IsHovered(x, y, w, h, nullptr);

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed)
		bCallback = m_bClickConsumed = true;

	bool bIsTopTab = (y >= CFG::Menu_Pos_Y && y < CFG::Menu_Pos_Y + 32);

	if (bIsTopTab)
	{
		// Top tab button (squared, premium styling with a bottom indicator line)
		Color_t txt_color = bActive ? Color_t{ 255, 255, 255, 255 } : (bHovered ? Color_t{ 180, 180, 180, 255 } : Color_t{ 115, 115, 115, 255 });
		
		if (bActive)
		{
			// Flat indicator at the bottom edge of the top bar
			H::Draw->Rect(x, CFG::Menu_Pos_Y + 30, w, 2, CFG::Menu_Accent_Primary);
		}

		H::Draw->String(
			H::Fonts->Get(EFonts::Menu),
			x + (w / 2), y + (h / 2) - 1,
			txt_color,
			POS_CENTERXY, szLabel
		);

		m_nCursorY += h + CFG::Menu_Spacing_Y;
		m_nLastButtonW = w;
		return bCallback;
	}

	// Gamesense-style normal page/subtab button
	H::Draw->OutlinedRect(x - 1, y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, y, w, h, Color_t{ 45, 45, 45, 255 });

	Color_t btn_bg = bHovered ? Color_t{ 30, 30, 30, 255 } : Color_t{ 20, 20, 20, 255 };
	H::Draw->Rect(x + 1, y + 1, w - 2, h - 2, btn_bg);
	H::Draw->Line(x + 1, y + 1, x + w - 2, y + 1, Color_t{ 255, 255, 255, 12 });

	Color_t txt_color = (bHovered || bActive) ? Color_t{ 255, 255, 255, 255 } : Color_t{ 200, 200, 200, 255 };
	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + (w / 2), y + (h / 2) - 1,
		txt_color,
		POS_CENTERXY, szLabel
	);

	m_nCursorY += h + CFG::Menu_Spacing_Y;
	m_nLastButtonW = w;

	return bCallback;
}

#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

static int LoadPNGTexture(const wchar_t* szFilePath)
{
	using namespace Gdiplus;
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	int textureId = 0;
	Bitmap* bitmap = Bitmap::FromFile(szFilePath);
	if (bitmap)
	{
		if (bitmap->GetLastStatus() == Ok)
		{
			unsigned int width = bitmap->GetWidth();
			unsigned int height = bitmap->GetHeight();
			BitmapData bitmapData;
			Rect rect(0, 0, width, height);

			if (bitmap->LockBits(&rect, ImageLockModeRead, PixelFormat32bppARGB, &bitmapData) == Ok)
			{
				textureId = I::MatSystemSurface->CreateNewTextureID(true);
				I::MatSystemSurface->DrawSetTextureRGBAEx(textureId, static_cast<const unsigned char*>(bitmapData.Scan0), width, height, IMAGE_FORMAT_BGRA8888);
				bitmap->UnlockBits(&bitmapData);
			}
		}
		delete bitmap;
	}

	GdiplusShutdown(gdiplusToken);
	return textureId;
}

bool CMenu::TabButton(const wchar_t *icon, const char *label, bool bActive)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int h = 32; // Fixed topbar height

	static int nRageTexture = LoadPNGTexture(L"c:\\Users\\imina\\Documents\\GitHub\\baby.tech\\SEOwnedDE\\rage.png");
	static int nLegitTexture = LoadPNGTexture(L"c:\\Users\\imina\\Documents\\GitHub\\baby.tech\\SEOwnedDE\\legit.png");
	static int nVisualsTexture = LoadPNGTexture(L"c:\\Users\\imina\\Documents\\GitHub\\baby.tech\\SEOwnedDE\\visuals.png");
	static int nMiscTexture = LoadPNGTexture(L"c:\\Users\\imina\\Documents\\GitHub\\baby.tech\\SEOwnedDE\\misc.png");

	int pngTextureId = 0;
	if (strcmp(label, "Rage") == 0) pngTextureId = nRageTexture;
	else if (strcmp(label, "Legit") == 0) pngTextureId = nLegitTexture;
	else if (strcmp(label, "Visuals") == 0) pngTextureId = nVisualsTexture;
	else if (strcmp(label, "Misc") == 0) pngTextureId = nMiscTexture;

	int w_text = 0, h_text = 0;
	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(label).c_str(), w_text, h_text);
	
	int w_icon = 0, h_icon = 0;
	if (pngTextureId != 0)
	{
		w_icon = 14;
		h_icon = 14;
	}
	else
	{
		bool bAltFont = (icon && (icon[0] == L'\u2620' || icon[0] == L'\u2694'));
		auto &iconFont = H::Fonts->Get(bAltFont ? EFonts::MenuIconsAlt : EFonts::MenuIcons);
		I::MatSystemSurface->GetTextSize(iconFont.m_dwFont, icon, w_icon, h_icon);
	}

	int w = w_icon + 6 + w_text + CFG::Menu_Spacing_X * 2;

	bool bHovered = IsHovered(x, y, w, h, nullptr);

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed)
		bCallback = m_bClickConsumed = true;

	Color_t txt_color = bActive ? Color_t{ 255, 255, 255, 255 } : (bHovered ? Color_t{ 180, 180, 180, 255 } : Color_t{ 115, 115, 115, 255 });
	Color_t icon_color = bActive ? CFG::Menu_Accent_Primary : (bHovered ? Color_t{ 180, 180, 180, 255 } : Color_t{ 115, 115, 115, 255 });

	if (bActive)
	{
		// Flat indicator at the bottom edge of the top bar
		H::Draw->Rect(x, CFG::Menu_Pos_Y + 30, w, 2, CFG::Menu_Accent_Primary);
	}

	int content_x = x + CFG::Menu_Spacing_X;
	int text_y = y + (h - h_text) / 2;
	int icon_y = y + (h - h_icon) / 2;

	// Draw icon
	if (pngTextureId != 0)
	{
		I::MatSystemSurface->DrawSetTexture(pngTextureId);
		I::MatSystemSurface->DrawSetColor(icon_color.r, icon_color.g, icon_color.b, static_cast<int>(icon_color.a * m_flAlpha));
		I::MatSystemSurface->DrawTexturedRect(content_x, icon_y - 1, content_x + w_icon, icon_y - 1 + h_icon);
	}
	else
	{
		bool bAltFont = (icon && (icon[0] == L'\u2620' || icon[0] == L'\u2694'));
		auto &iconFont = H::Fonts->Get(bAltFont ? EFonts::MenuIconsAlt : EFonts::MenuIcons);
		H::Draw->String(
			iconFont,
			content_x, icon_y - 1,
			icon_color,
			POS_DEFAULT, icon
		);
	}

	// Draw text
	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		content_x + w_icon + 6, text_y - 1,
		txt_color,
		POS_DEFAULT, label
	);

	m_nLastButtonW = w;
	return bCallback;
}

bool CMenu::playerListButton(const wchar_t *label, int nCustomWidth, Color_t clr, bool center_txt)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = nCustomWidth;
	int h = H::Fonts->Get(EFonts::Menu).m_nTall;

	w += CFG::Menu_Spacing_X * 2;
	h += CFG::Menu_Spacing_Y - 1;

	bool bHovered = IsHovered(x, y, w, h, nullptr);

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed)
		bCallback = m_bClickConsumed = true;

	// Gamesense-style playerlist button
	H::Draw->OutlinedRect(x - 1, y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, y, w, h, Color_t{ 45, 45, 45, 255 });

	Color_t btn_bg = bHovered ? Color_t{ 30, 30, 30, 255 } : Color_t{ 20, 20, 20, 255 };
	H::Draw->Rect(x + 1, y + 1, w - 2, h - 2, btn_bg);
	H::Draw->Line(x + 1, y + 1, x + w - 2, y + 1, Color_t{ 255, 255, 255, 12 });

	H::Draw->StartClipping(x, y, w, h);

	if (center_txt)
	{
		H::Draw->String
		(
			H::Fonts->Get(EFonts::Menu),
			x + (w / 2), y + (h / 2) - 1,
			clr,
			POS_CENTERXY, label
		);
	}
	else
	{
		H::Draw->String
		(
			H::Fonts->Get(EFonts::Menu),
			x + CFG::Menu_Spacing_X + 2, y + (h / 2) - 1,
			clr,
			POS_CENTERY, label
		);
	}

	H::Draw->EndClipping();

	m_nCursorY += h + CFG::Menu_Spacing_Y;
	m_nLastButtonW = w;

	return bCallback;
}

bool CMenu::InputText(const char *szLabel, const char *szLabel2, std::string &strOutput)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = 0;
	int h = 0;

	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(szLabel).c_str(), w, h);

	if (!w || !h)
		return false;

	w += CFG::Menu_Spacing_X * 2;
	h += CFG::Menu_Spacing_Y - 1;

	bool bHovered = IsHovered(x, y, w, h, nullptr);

	Color_t clr = CFG::Menu_Accent_Primary;
	Color_t clr_dim = { clr.r, clr.g, clr.b, bHovered ? static_cast<byte>(50) : static_cast<byte>(0) };

	if (!m_mapStates[&strOutput])
	{
		H::Draw->Rect(x, y, w, h, clr_dim);
		H::Draw->OutlinedRect(x, y, w, h, clr);
		H::Draw->String(
			H::Fonts->Get(EFonts::Menu),
			x + (w / 2), y + (h / 2) - 1,
			bHovered ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
			POS_CENTERXY, szLabel
		);
	}

	bool bCanOpen = [&]() -> bool
	{
		for (const auto &State : m_mapStates)
		{
			if (State.second && State.first != &strOutput)
				return false;
		}

		return true;
	}();

	static std::string strTemp = {};

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && bCanOpen) {
		m_bClickConsumed = m_mapStates[&strOutput] = true;
		strTemp.clear();
	}

	if (H::Input->IsPressed(VK_ESCAPE) || H::Input->IsPressed(VK_INSERT) || H::Input->IsPressed(VK_F3)) {
		m_mapStates[&strOutput] = false;
		strTemp.clear();
	}

	m_bWantTextInput = false;
	if (m_mapStates[&strOutput])
	{
		m_bWantTextInput = true;

		y += CFG::Menu_Spacing_Y;

		int w = CFG::Menu_InputText_Width;
		int h = CFG::Menu_InputText_Height;

		H::LateRender->Rect(x, y, w, h, CFG::Menu_Background);
		H::LateRender->OutlinedRect(x, y, w, h, clr);
		H::LateRender->String(
			H::Fonts->Get(EFonts::Menu),
			x + CFG::Menu_Spacing_X,
			y + (CFG::Menu_Spacing_Y * 3),
			CFG::Menu_Text_Inactive,
			POS_CENTERY, szLabel2, {}
		);

		if (strTemp.length() < 15)
		{
			for (int n = 0; n < 256; n++)
			{
				if ((n > 'A' - 1 && n < 'Z' + 1) && H::Input->IsPressedAndHeld(n))
				{
					char ch = 0;

					if ((GetKeyState(VK_CAPITAL) & 1) || H::Input->IsHeld(VK_SHIFT))
						ch = static_cast<char>(n);

					else ch = static_cast<char>(std::tolower(n));

					strTemp += ch;
				}
			}
		}

		if (strTemp.length() > 0)
		{
			if (H::Input->IsPressedAndHeld(VK_BACK))
				strTemp.erase(strTemp.end() - 1);
		}

		if (H::Input->IsPressed(VK_RETURN)) {
			bCallback = strTemp.length() > 0;
			strOutput = std::string(strTemp.begin(), strTemp.end());
			m_mapStates[&strOutput] = false;
			strTemp.clear();
		}

		H::LateRender->String(
			H::Fonts->Get(EFonts::Menu),
			x + CFG::Menu_Spacing_X,
			y + (h - H::Fonts->Get(EFonts::Menu).m_nTall) + CFG::Menu_Spacing_Y,
			CFG::Menu_Text_Active,
			POS_CENTERY, strTemp.c_str(), {}
		);
	}

	m_nCursorY += h + CFG::Menu_Spacing_Y;

	m_nLastButtonW = w;

	return bCallback;
}

bool CMenu::SelectSingle(const char *szLabel, int &nVar, const std::vector<std::pair<const char *, int>> &vecSelects)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_Select_Width;
	int h = CFG::Menu_Select_Height;

	int nTextH = H::Fonts->Get(EFonts::Menu).m_nTall;

	bool bHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h, &nVar);
	bool bActive = bHovered || m_mapStates[&nVar];

	if (!m_bClickConsumed && bHovered && H::Input->IsPressed(VK_LBUTTON)) {
		m_mapStates[&nVar] = !m_mapStates[&nVar];
		m_bClickConsumed = true;
	}

	auto pszCurSelected = [&]() -> const char *
	{
		for (const auto &Select : vecSelects)
		{
			if (Select.second == nVar)
				return Select.first;
		}

		return "Unknown";
	}();

	int select_y = y + (nTextH + CFG::Menu_Spacing_Y);
	H::Draw->OutlinedRect(x - 1, select_y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, select_y, w, h, Color_t{ 45, 45, 45, 255 });
	H::Draw->Rect(x + 1, select_y + 1, w - 2, h - 2, Color_t{ 25, 25, 25, 255 });
	H::Draw->Line(x + 1, select_y + 1, x + w - 2, select_y + 1, Color_t{ 255, 255, 255, 12 });

	int arrow_x = x + w - 12;
	int arrow_y = select_y + (h / 2);
	H::Draw->Line(arrow_x, arrow_y - 1, arrow_x + 3, arrow_y + 2, Color_t{ 150, 150, 150, 255 });
	H::Draw->Line(arrow_x + 3, arrow_y + 2, arrow_x + 6, arrow_y - 1, Color_t{ 150, 150, 150, 255 });

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + CFG::Menu_Spacing_X + 2, select_y + (h / 2),
		bActive ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_CENTERY,
		pszCurSelected
	);

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x, y,
		(bHovered || m_mapStates[&nVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		szLabel
	);

	if (m_mapStates[&nVar])
	{
		bool bSelectRegionHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h * static_cast<int>(vecSelects.size()), &nVar);

		if (H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && !bSelectRegionHovered) {
			m_bClickConsumed = true;
			m_mapStates[&nVar] = false;
		}
	}

	if (m_mapStates[&nVar])
	{
		H::LateRender->OutlinedRect(x - 1, y + (nTextH + CFG::Menu_Spacing_Y) - 1, w + 2, h * static_cast<int>(vecSelects.size()) + 2, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h * static_cast<int>(vecSelects.size()), Color_t{ 45, 45, 45, 255 });

		int real_n{ 0 };

		for (int n = 0; n < static_cast<int>(vecSelects.size()); n++)
		{
			const auto &Select = vecSelects[n];

			if (Select.second == nVar)
			{
				continue;
			}

			int nSelectY = (y + h + (nTextH + CFG::Menu_Spacing_Y)) + (h * real_n);
			bool bSelectHovered = IsHovered(x, nSelectY, w, h, &nVar);

			Color_t opt_bg = bSelectHovered ? Color_t{ 30, 30, 30, 255 } : Color_t{ 20, 20, 20, 255 };
			H::LateRender->Rect(x + 1, nSelectY + 1, w - 2, h - 2, opt_bg);

			H::LateRender->String(
				H::Fonts->Get(EFonts::Menu),
				x + CFG::Menu_Spacing_X + 2, nSelectY + (h / 2),
				bSelectHovered ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
				POS_CENTERY,
				Select.first, {}
			);

			if (H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && bSelectHovered) {
				nVar = Select.second;
				m_mapStates[&nVar] = false;
				m_bClickConsumed = true;
				break;
			}

			real_n++;
		}
	}

	m_nCursorY += h + nTextH + CFG::Menu_Spacing_Y + CFG::Menu_Spacing_Y;

	return bCallback;
}

bool CMenu::SelectMulti(const char *szLabel, std::vector<std::pair<const char *, bool &>> &vecSelects)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_Select_Width;
	int h = CFG::Menu_Select_Height;

	int nTextH = H::Fonts->Get(EFonts::Menu).m_nTall;

	bool bHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h, &vecSelects);
	bool bActive = bHovered || m_mapStates[&vecSelects];

	if (!m_bClickConsumed && bHovered && H::Input->IsPressed(VK_LBUTTON)) {
		m_mapStates[&vecSelects] = !m_mapStates[&vecSelects];
		m_bClickConsumed = true;
	}

	int select_y = y + (nTextH + CFG::Menu_Spacing_Y);
	H::Draw->OutlinedRect(x - 1, select_y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, select_y, w, h, Color_t{ 45, 45, 45, 255 });
	H::Draw->Rect(x + 1, select_y + 1, w - 2, h - 2, Color_t{ 25, 25, 25, 255 });
	H::Draw->Line(x + 1, select_y + 1, x + w - 2, select_y + 1, Color_t{ 255, 255, 255, 12 });

	int arrow_x = x + w - 12;
	int arrow_y = select_y + (h / 2);
	H::Draw->Line(arrow_x, arrow_y - 1, arrow_x + 3, arrow_y + 2, Color_t{ 150, 150, 150, 255 });
	H::Draw->Line(arrow_x + 3, arrow_y + 2, arrow_x + 6, arrow_y - 1, Color_t{ 150, 150, 150, 255 });

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x, y,
		(bHovered || m_mapStates[&vecSelects]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_DEFAULT,
		szLabel
	);

	std::string strSelected = {};

	for (const auto &Select : vecSelects)
	{
		if (Select.second)
		{
			if (!strSelected.empty())
				strSelected += ", ";

			strSelected += Select.first;
		}
	}

	I::MatSystemSurface->DisableClipping(false);
	I::MatSystemSurface->SetClippingRect(x, select_y, x + (w - 16), select_y + h);

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + CFG::Menu_Spacing_X + 2, select_y + (h / 2),
		bActive ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_CENTERY,
		strSelected.empty() ? "None" : strSelected.c_str()
	);

	I::MatSystemSurface->DisableClipping(true);

	if (m_mapStates[&vecSelects])
	{
		bool bSelectRegionHovered = IsHovered(x, y + (nTextH + CFG::Menu_Spacing_Y), w, h * static_cast<int>(vecSelects.size() + 1), &vecSelects);

		if (H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && !bSelectRegionHovered) {
			m_bClickConsumed = true;
			m_mapStates[&vecSelects] = false;
		}
	}

	if (m_mapStates[&vecSelects])
	{
		H::LateRender->OutlinedRect(x - 1, select_y - 1, w + 2, h * static_cast<int>(vecSelects.size() + 1) + 2, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(x, select_y, w, h * static_cast<int>(vecSelects.size() + 1), Color_t{ 45, 45, 45, 255 });

		for (int n = 0; n < static_cast<int>(vecSelects.size()); n++)
		{
			const auto &Select = vecSelects[n];

			int nSelectY = (select_y + h) + (h * n);
			bool bSelectHovered = IsHovered(x, nSelectY, w, h, &vecSelects);

			Color_t opt_bg = bSelectHovered ? Color_t{ 30, 30, 30, 255 } : Color_t{ 20, 20, 20, 255 };
			H::LateRender->Rect(x + 1, nSelectY + 1, w - 2, h - 2, opt_bg);

			static int nYesWidth = []() -> int {
				int w = 0, h = 0;
				I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide("Yess").c_str(), w, h);
				return w;
			}();

			H::LateRender->String(
				H::Fonts->Get(EFonts::Menu),
				x + CFG::Menu_Spacing_X + 2, nSelectY + (h / 2),
				Select.second ? CFG::Menu_Accent_Primary : (bSelectHovered ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive),
				POS_CENTERY,
				Select.first, { x, nSelectY, w - nYesWidth, nTextH }
			);

			H::LateRender->String(
				H::Fonts->Get(EFonts::Menu),
				x + w - CFG::Menu_Spacing_X - 12, nSelectY + (h / 2),
				Select.second ? CFG::Menu_Accent_Primary : (bSelectHovered ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive),
				POS_CENTERY,
				Select.second ? "Yes" : "No", {}
			);

			if (H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && bSelectHovered) {
				Select.second = !Select.second;
				m_bClickConsumed = true;
			}
		}
	}

	m_nCursorY += h + nTextH + CFG::Menu_Spacing_Y + CFG::Menu_Spacing_Y;

	return bCallback;
}

static std::string GetClipboardText()
{
	if (!OpenClipboard(nullptr))
		return "";

	HANDLE hData = GetClipboardData(CF_TEXT);
	if (hData == nullptr)
	{
		CloseClipboard();
		return "";
	}

	char* pszText = static_cast<char*>(GlobalLock(hData));
	if (pszText == nullptr)
	{
		CloseClipboard();
		return "";
	}

	std::string text(pszText);

	GlobalUnlock(hData);
	CloseClipboard();

	return text;
}

static void SetClipboardText(const std::string& text)
{
	if (!OpenClipboard(nullptr))
		return;

	EmptyClipboard();

	HGLOBAL hGlobals = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
	if (hGlobals == nullptr)
	{
		CloseClipboard();
		return;
	}

	char* pszText = static_cast<char*>(GlobalLock(hGlobals));
	if (pszText != nullptr)
	{
		memcpy(pszText, text.c_str(), text.size() + 1);
		GlobalUnlock(hGlobals);
		SetClipboardData(CF_TEXT, hGlobals);
	}

	CloseClipboard();
}

static bool ParseHexColor(std::string str, Color_t& outColor)
{
	if (!str.empty() && str[0] == '#') {
		str = str.substr(1);
	}
	str.erase(0, str.find_first_not_of(" \t\r\n"));
	str.erase(str.find_last_not_of(" \t\r\n") + 1);

	if (str.size() != 6 && str.size() != 8) {
		return false;
	}

	for (char c : str) {
		if (!isxdigit(static_cast<unsigned char>(c))) {
			return false;
		}
	}

	unsigned int rVal = 0, gVal = 0, bVal = 0, aVal = 255;
	if (str.size() == 6) {
		sscanf_s(str.c_str(), "%02x%02x%02x", &rVal, &gVal, &bVal);
	} else if (str.size() == 8) {
		sscanf_s(str.c_str(), "%02x%02x%02x%02x", &rVal, &gVal, &bVal, &aVal);
	}

	outColor.r = static_cast<unsigned char>(rVal);
	outColor.g = static_cast<unsigned char>(gVal);
	outColor.b = static_cast<unsigned char>(bVal);
	outColor.a = static_cast<unsigned char>(aVal);
	return true;
}

static void RGBtoHSV(float r, float g, float b, float& h, float& s, float& v)
{
	float minVal = std::min({ r, g, b });
	float maxVal = std::max({ r, g, b });
	v = maxVal;
	float delta = maxVal - minVal;
	if (maxVal > 0.0f) {
		s = delta / maxVal;
	} else {
		s = 0.0f;
		h = 0.0f;
		return;
	}
	if (delta > 0.0f) {
		if (r >= maxVal) {
			h = (g - b) / delta;
		} else if (g >= maxVal) {
			h = 2.0f + (b - r) / delta;
		} else {
			h = 4.0f + (r - g) / delta;
		}
		h /= 6.0f;
		if (h < 0.0f) {
			h += 1.0f;
		}
	} else {
		h = 0.0f;
	}
}

static Color_t HSVtoRGB(float h, float s, float v, unsigned char alpha)
{
	float r = 0, g = 0, b = 0;
	if (s == 0.0f) {
		r = g = b = v;
	} else {
		float h_scaled = h * 6.0f;
		int i = static_cast<int>(floor(h_scaled)) % 6;
		float f = h_scaled - floor(h_scaled);
		float p = v * (1.0f - s);
		float q = v * (1.0f - s * f);
		float t = v * (1.0f - s * (1.0f - f));
		switch (i) {
			case 0: r = v; g = t; b = p; break;
			case 1: r = q; g = v; b = p; break;
			case 2: r = p; g = v; b = t; break;
			case 3: r = p; g = q; b = v; break;
			case 4: r = t; g = p; b = v; break;
			case 5: r = v; g = p; b = q; break;
		}
	}
	return Color_t{
		static_cast<unsigned char>(r * 255.0f),
		static_cast<unsigned char>(g * 255.0f),
		static_cast<unsigned char>(b * 255.0f),
		alpha
	};
}

bool CMenu::ColorPicker(const char *szLabel, Color_t &colVar)
{
	bool bCallback = false;

	int x = m_nCursorX;
	int y = m_nCursorY;
	int w = CFG::Menu_ColorPicker_Preview_Width;
	int h = CFG::Menu_ColorPicker_Preview_Height;

	int w_with_text = [&]() -> int {
		int w_out = 0, h_out = 0;
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(szLabel).c_str(), w_out, h_out);
		return w + w_out + 1;
	}();

	bool bHovered = IsHovered(x, y, w_with_text, h, &colVar);

	if (bHovered && H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed) {
		m_mapStates[&colVar] = !m_mapStates[&colVar];
		m_bClickConsumed = true;
	}

	if (H::Input->IsPressed(VK_ESCAPE) || H::Input->IsPressed(VK_INSERT) || H::Input->IsPressed(VK_F3))
		m_mapStates[&colVar] = false;

	H::Draw->OutlinedRect(x - 1, y - 1, w + 2, h + 2, Color_t{ 0, 0, 0, 255 });
	H::Draw->OutlinedRect(x, y, w, h, Color_t{ 45, 45, 45, 255 });
	H::Draw->Rect(x + 1, y + 1, w - 2, h - 2, colVar);

	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		x + w + CFG::Menu_Spacing_X,
		y + (h / 2),
		(bHovered || m_mapStates[&colVar]) ? CFG::Menu_Text_Active : CFG::Menu_Text_Inactive,
		POS_CENTERY, szLabel
	);

	if (m_mapStates[&colVar])
	{
		int picker_x = x;
		int picker_y = m_nCursorY + h + CFG::Menu_Spacing_Y;

		enum class EPickerDrag { NONE, SV, HUE, ALPHA };
		static EPickerDrag s_dragMode = EPickerDrag::NONE;
		static float s_flHue = -1.0f;
		static void* s_pLastVar = nullptr;
		static Color_t s_clipboardColor = { 255, 255, 255, 255 };

		if (s_pLastVar != &colVar || s_flHue < 0.0f) {
			s_pLastVar = &colVar;
			float hTemp = 0.f, sTemp = 0.f, vTemp = 0.f;
			RGBtoHSV(static_cast<float>(colVar.r) / 255.0f, static_cast<float>(colVar.g) / 255.0f, static_cast<float>(colVar.b) / 255.0f, hTemp, sTemp, vTemp);
			s_flHue = hTemp;
		}

		float curHue = s_flHue;
		float curSat = 0.0f, curVal = 0.0f;
		RGBtoHSV(static_cast<float>(colVar.r) / 255.0f, static_cast<float>(colVar.g) / 255.0f, static_cast<float>(colVar.b) / 255.0f, curHue, curSat, curVal);

		bool bHoveredPopup = IsHovered(picker_x, picker_y, 200, 190, &colVar);

		if (H::Input->IsPressed(VK_LBUTTON) && !m_bClickConsumed && !bHoveredPopup && !bHovered) {
			m_mapStates[&colVar] = false;
		}

		bool bLButtonHeld = H::Input->IsHeld(VK_LBUTTON);
		bool bLButtonPressed = H::Input->IsPressed(VK_LBUTTON);
		int mx = H::Input->GetMouseX();
		int my = H::Input->GetMouseY();

		if (!bLButtonHeld && !bLButtonPressed) {
			s_dragMode = EPickerDrag::NONE;
		}

		if (s_dragMode == EPickerDrag::NONE && bLButtonPressed && !m_bClickConsumed)
		{
			if (mx >= picker_x + 5 && mx < picker_x + 155 && my >= picker_y + 5 && my < picker_y + 155) {
				s_dragMode = EPickerDrag::SV;
				m_bClickConsumed = true;
			}
			else if (mx >= picker_x + 162 && mx < picker_x + 172 && my >= picker_y + 5 && my < picker_y + 155) {
				s_dragMode = EPickerDrag::HUE;
				m_bClickConsumed = true;
			}
			else if (mx >= picker_x + 180 && mx < picker_x + 190 && my >= picker_y + 5 && my < picker_y + 155) {
				s_dragMode = EPickerDrag::ALPHA;
				m_bClickConsumed = true;
			}
			else if (mx >= picker_x + 5 && mx < picker_x + 75 && my >= picker_y + 160 && my < picker_y + 180) {
				s_clipboardColor = colVar;
				std::string hexStr = "#" + colVar.toHexStr();
				SetClipboardText(hexStr);
				m_bClickConsumed = true;
			}
			else if (mx >= picker_x + 85 && mx < picker_x + 155 && my >= picker_y + 160 && my < picker_y + 180) {
				std::string clipStr = GetClipboardText();
				Color_t parsedColor = {};
				if (ParseHexColor(clipStr, parsedColor)) {
					colVar = parsedColor;
					s_clipboardColor = parsedColor;
				} else {
					colVar = s_clipboardColor;
				}
				s_pLastVar = nullptr;
				m_bClickConsumed = true;
				bCallback = true;
			}
		}

		if (s_dragMode == EPickerDrag::HUE)
		{
			float deltaY = static_cast<float>(my - (picker_y + 5)) / 150.0f;
			deltaY = std::clamp(deltaY, 0.0f, 1.0f);
			s_flHue = deltaY;
			colVar = HSVtoRGB(s_flHue, curSat, curVal, colVar.a);
			bCallback = true;
		}
		else if (s_dragMode == EPickerDrag::ALPHA)
		{
			float deltaY = static_cast<float>(my - (picker_y + 5)) / 150.0f;
			deltaY = std::clamp(deltaY, 0.0f, 1.0f);
			colVar.a = static_cast<unsigned char>((1.0f - deltaY) * 255.0f);
			bCallback = true;
		}
		else if (s_dragMode == EPickerDrag::SV)
		{
			float deltaX = static_cast<float>(mx - (picker_x + 5)) / 150.0f;
			float deltaY = static_cast<float>(my - (picker_y + 5)) / 150.0f;
			deltaX = std::clamp(deltaX, 0.0f, 1.0f);
			deltaY = std::clamp(deltaY, 0.0f, 1.0f);
			colVar = HSVtoRGB(s_flHue, deltaX, 1.0f - deltaY, colVar.a);
			bCallback = true;
		}

		H::LateRender->OutlinedRect(picker_x - 1, picker_y - 1, 202, 192, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(picker_x, picker_y, 200, 190, Color_t{ 45, 45, 45, 255 });
		H::LateRender->Rect(picker_x + 1, picker_y + 1, 198, 188, Color_t{ 15, 15, 15, 255 });

		H::LateRender->OutlinedRect(picker_x + 4, picker_y + 4, 152, 152, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(picker_x + 5, picker_y + 5, 150, 150, Color_t{ 45, 45, 45, 255 });

		Color_t baseColor = HSVtoRGB(s_flHue, 1.0f, 1.0f, 255);
		H::LateRender->GradientRect(picker_x + 5, picker_y + 5, 150, 150, Color_t{ 255, 255, 255, 255 }, baseColor, true);
		H::LateRender->GradientRect(picker_x + 5, picker_y + 5, 150, 150, Color_t{ 0, 0, 0, 0 }, Color_t{ 0, 0, 0, 255 }, false);

		int cx = picker_x + 5 + static_cast<int>(curSat * 150.0f);
		int cy = picker_y + 5 + static_cast<int>((1.0f - curVal) * 150.0f);
		H::LateRender->OutlinedRect(cx - 2, cy - 2, 5, 5, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(cx - 1, cy - 1, 3, 3, Color_t{ 255, 255, 255, 255 });

		int hx = picker_x + 162;
		int hy = picker_y + 5;
		H::LateRender->OutlinedRect(hx - 1, hy - 1, 12, 152, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(hx, hy, 10, 150, Color_t{ 45, 45, 45, 255 });
		H::LateRender->GradientRect(hx + 1, hy + 1, 8, 25, Color_t{ 255, 0, 0, 255 }, Color_t{ 255, 255, 0, 255 }, false);
		H::LateRender->GradientRect(hx + 1, hy + 26, 8, 25, Color_t{ 255, 255, 0, 255 }, Color_t{ 0, 255, 0, 255 }, false);
		H::LateRender->GradientRect(hx + 1, hy + 51, 8, 25, Color_t{ 0, 255, 0, 255 }, Color_t{ 0, 255, 255, 255 }, false);
		H::LateRender->GradientRect(hx + 1, hy + 76, 8, 25, Color_t{ 0, 255, 255, 255 }, Color_t{ 0, 0, 255, 255 }, false);
		H::LateRender->GradientRect(hx + 1, hy + 101, 8, 25, Color_t{ 0, 0, 255, 255 }, Color_t{ 255, 0, 255, 255 }, false);
		H::LateRender->GradientRect(hx + 1, hy + 126, 8, 25, Color_t{ 255, 0, 255, 255 }, Color_t{ 255, 0, 0, 255 }, false);

		int hiy = picker_y + 5 + static_cast<int>(s_flHue * 150.0f);
		H::LateRender->Rect(hx - 1, hiy - 1, 12, 3, Color_t{ 0, 0, 0, 255 });
		H::LateRender->Rect(hx, hiy, 10, 1, Color_t{ 255, 255, 255, 255 });

		int ax = picker_x + 180;
		int ay = picker_y + 5;
		H::LateRender->OutlinedRect(ax - 1, ay - 1, 12, 152, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(ax, ay, 10, 150, Color_t{ 45, 45, 45, 255 });
		H::LateRender->Rect(ax + 1, ay + 1, 8, 148, Color_t{ 20, 20, 20, 255 });

		Color_t solidColor = HSVtoRGB(s_flHue, curSat, curVal, 255);
		Color_t transparentColor = HSVtoRGB(s_flHue, curSat, curVal, 0);
		H::LateRender->GradientRect(ax + 1, ay + 1, 8, 148, solidColor, transparentColor, false);

		int aiy = picker_y + 5 + static_cast<int>((1.0f - (static_cast<float>(colVar.a) / 255.0f)) * 150.0f);
		H::LateRender->Rect(ax - 1, aiy - 1, 12, 3, Color_t{ 0, 0, 0, 255 });
		H::LateRender->Rect(ax, aiy, 10, 1, Color_t{ 255, 255, 255, 255 });

		bool bHoverCopy = mx >= picker_x + 5 && mx < picker_x + 75 && my >= picker_y + 160 && my < picker_y + 180;
		H::LateRender->OutlinedRect(picker_x + 4, picker_y + 159, 72, 22, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(picker_x + 5, picker_y + 160, 70, 20, Color_t{ 45, 45, 45, 255 });
		H::LateRender->Rect(picker_x + 6, picker_y + 161, 68, 18, bHoverCopy ? Color_t{ 35, 35, 35, 255 } : Color_t{ 25, 25, 25, 255 });
		H::LateRender->Line(picker_x + 6, picker_y + 161, picker_x + 73, picker_y + 161, Color_t{ 255, 255, 255, 12 });
		H::LateRender->String(H::Fonts->Get(EFonts::Menu), picker_x + 40, picker_y + 170, Color_t{ 220, 220, 220, 255 }, POS_CENTERXY, "Copy");

		bool bHoverPaste = mx >= picker_x + 85 && mx < picker_x + 155 && my >= picker_y + 160 && my < picker_y + 180;
		H::LateRender->OutlinedRect(picker_x + 84, picker_y + 159, 72, 22, Color_t{ 0, 0, 0, 255 });
		H::LateRender->OutlinedRect(picker_x + 85, picker_y + 160, 70, 20, Color_t{ 45, 45, 45, 255 });
		H::LateRender->Rect(picker_x + 86, picker_y + 161, 68, 18, bHoverPaste ? Color_t{ 35, 35, 35, 255 } : Color_t{ 25, 25, 25, 255 });
		H::LateRender->Line(picker_x + 86, picker_y + 161, picker_x + 153, picker_y + 161, Color_t{ 255, 255, 255, 12 });
		H::LateRender->String(H::Fonts->Get(EFonts::Menu), picker_x + 120, picker_y + 170, Color_t{ 220, 220, 220, 255 }, POS_CENTERXY, "Paste");
	}

	m_nCursorY += h + CFG::Menu_Spacing_Y;

	return bCallback;
}

void CMenu::MainWindow()
{
	g_nGroupBoxCount = 0;

	Drag(
		CFG::Menu_Pos_X,
		CFG::Menu_Pos_Y,
		CFG::Menu_Width,
		CFG::Menu_Drag_Bar_Height,
		0
	);

	m_bMenuWindowHovered = IsHoveredSimple(
		CFG::Menu_Pos_X,
		CFG::Menu_Pos_Y,
		CFG::Menu_Width,
		CFG::Menu_Height
	);

	int main_x = CFG::Menu_Pos_X;
	int main_y = CFG::Menu_Pos_Y;
	int main_w = CFG::Menu_Width;
	int main_h = CFG::Menu_Height;

	// Background
	H::Draw->Rect(
		main_x,
		main_y,
		main_w,
		main_h,
		Color_t{ 15, 15, 15, 255 }
	);

	// Inner black border
	H::Draw->OutlinedRect(
		main_x,
		main_y,
		main_w,
		main_h,
		Color_t{ 0, 0, 0, 255 }
	);

	// Tab topbar background & bottom edge line (completely squared and modern)
	int topbar_h = 32;
	H::Draw->Rect(main_x + 1, main_y + 1, main_w - 2, topbar_h, Color_t{ 10, 10, 10, 255 });
	H::Draw->Line(main_x + 1, main_y + topbar_h, main_x + main_w - 2, main_y + topbar_h, Color_t{ 25, 25, 25, 255 });

	// Double/Triple Outlining (Slide Padding Outlining)
	H::Draw->OutlinedRect(main_x - 1, main_y - 1, main_w + 2, main_h + 2, Color_t{ 12, 12, 12, 255 });
	H::Draw->OutlinedRect(main_x - 2, main_y - 2, main_w + 4, main_h + 4, Color_t{ 45, 45, 45, 255 });
	H::Draw->OutlinedRect(main_x - 3, main_y - 3, main_w + 6, main_h + 6, Color_t{ 45, 45, 45, 255 });
	H::Draw->OutlinedRect(main_x - 4, main_y - 4, main_w + 8, main_h + 8, Color_t{ 45, 45, 45, 255 });
	H::Draw->OutlinedRect(main_x - 5, main_y - 5, main_w + 10, main_h + 10, Color_t{ 12, 12, 12, 255 });

	// Draw the baby.tech logo on the left of the topbar
	int logo_x = main_x + 12;
	int logo_y = main_y + (topbar_h - H::Fonts->Get(EFonts::Menu).m_nTall) / 2 + 1;
	
	// Draw "baby" in clean white
	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		logo_x, logo_y,
		Color_t{ 255, 255, 255, 255 },
		POS_DEFAULT,
		"baby"
	);

	// Get width of "baby" to offset ".tech"
	int baby_w = 0, baby_h = 0;
	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, L"baby", baby_w, baby_h);

	// Draw ".tech" in menu accent primary color
	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		logo_x + baby_w, logo_y,
		CFG::Menu_Accent_Primary,
		POS_DEFAULT,
		".tech"
	);

	// Get width of ".tech" to offset the username suffix
	int tech_w = 0, tech_h = 0;
	I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, L".tech", tech_w, tech_h);

	// Fetch username from shared memory / file
	static std::string staticUserName = "";
	if (staticUserName.empty())
	{
		static HANDLE hMapPersistent = nullptr;
		HANDLE hMapFile = OpenFileMappingA(FILE_MAP_READ, FALSE, "Local\\BabyUserSharedMemory");
		if (hMapFile != nullptr)
		{
			char* pBuf = (char*)MapViewOfFile(hMapFile, FILE_MAP_READ, 0, 0, 256);
			if (pBuf != nullptr)
			{
				staticUserName = pBuf;
				UnmapViewOfFile(pBuf);
			}
			hMapPersistent = hMapFile; // Keep open to preserve memory allocation
		}
		if (staticUserName.empty())
		{
			char tempPath[MAX_PATH];
			if (GetTempPathA(MAX_PATH, tempPath) > 0)
			{
				char userFilePath[MAX_PATH];
				sprintf_s(userFilePath, "%sbaby_user.txt", tempPath);
				
				FILE* f = nullptr;
				if (fopen_s(&f, userFilePath, "r") == 0 && f != nullptr)
				{
					char buf[128] = { 0 };
					if (fgets(buf, sizeof(buf), f) != nullptr)
					{
						size_t len = strlen(buf);
						while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
						{
							buf[len - 1] = '\0';
							len--;
						}
						staticUserName = buf;
					}
					fclose(f);
				}
			}
		}
		if (staticUserName.empty())
		{
			staticUserName = "unknown";
		}
	}

	std::string userSuffix = " - " + staticUserName;

	// Draw " - <username>" in clean white
	H::Draw->String(
		H::Fonts->Get(EFonts::Menu),
		logo_x + baby_w + tech_w, logo_y,
		Color_t{ 255, 255, 255, 255 },
		POS_DEFAULT,
		userSuffix.c_str()
	);

	int total_tabs_width = 0;
	const char* main_tabs[] = { "Rage", "Legit", "Visuals", "Misc", "Configs" };
	const wchar_t* main_tab_icons[] = { L"\u2694", L"\uEA18", L"\uE7B3", L"\uE713", L"\uE105" };
	for (int i = 0; i < 5; i++)
	{
		int w_text = 0, h_text = 0;
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(main_tabs[i]).c_str(), w_text, h_text);
		int w_icon = 0, h_icon = 0;
		bool bAlt = (main_tab_icons[i][0] == L'\u2694');
		I::MatSystemSurface->GetTextSize(H::Fonts->Get(bAlt ? EFonts::MenuIconsAlt : EFonts::MenuIcons).m_dwFont, main_tab_icons[i], w_icon, h_icon);
		total_tabs_width += w_icon + 6 + w_text + CFG::Menu_Spacing_X * 2;
		if (i < 4)
			total_tabs_width += CFG::Menu_Spacing_X * 2;
	}

	m_nCursorX = main_x + (main_w - total_tabs_width) / 2;
	m_nCursorY = main_y; // Center is handled by TabButton internally

	enum class EMainTabs { RAGE, LEGIT, VISUALS, MISC, CONFIGS };
	static EMainTabs MainTab = EMainTabs::RAGE;

	enum class EMiscTabs { GENERAL, MOVEMENT, EXPLOITS, PLAYERS, SKINS, RECORDER, THEME };
	static EMiscTabs MiscTab = EMiscTabs::GENERAL;

	// Slide Animations
	static float s_flContentSlideProgress = 1.0f;
	static EMainTabs s_PrevMainTab = MainTab;

	if (MainTab != s_PrevMainTab)
	{
		s_flContentSlideProgress = 0.0f;
		s_PrevMainTab = MainTab;
	}

	float flAnimSpeed = 12.0f * I::GlobalVars->frametime;
	s_flContentSlideProgress += (1.0f - s_flContentSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
	if (s_flContentSlideProgress > 0.999f)
		s_flContentSlideProgress = 1.0f;

	int nContentOffsetX = static_cast<int>((1.0f - s_flContentSlideProgress) * 40.0f);

	static float s_flCurrentTabX = -1.0f;
	static float s_flCurrentTabW = 0.0f;
	float flTargetTabX = 0.0f;
	float flTargetTabW = 0.0f;

	int tab_anchor_y = m_nCursorY;

	// Rage Tab
	if (MainTab == EMainTabs::RAGE) flTargetTabX = static_cast<float>(m_nCursorX);
	if (TabButton(L"\u2620", "Rage", MainTab == EMainTabs::RAGE))
		MainTab = EMainTabs::RAGE;
	if (MainTab == EMainTabs::RAGE) flTargetTabW = static_cast<float>(m_nLastButtonW);

	m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X * 2;
	m_nCursorY = tab_anchor_y;

	// Legit Tab
	if (MainTab == EMainTabs::LEGIT) flTargetTabX = static_cast<float>(m_nCursorX);
	if (TabButton(L"\uEA18", "Legit", MainTab == EMainTabs::LEGIT))
		MainTab = EMainTabs::LEGIT;
	if (MainTab == EMainTabs::LEGIT) flTargetTabW = static_cast<float>(m_nLastButtonW);

	m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X * 2;
	m_nCursorY = tab_anchor_y;

	// Visuals Tab
	if (MainTab == EMainTabs::VISUALS) flTargetTabX = static_cast<float>(m_nCursorX);
	if (TabButton(L"\uE7B3", "Visuals", MainTab == EMainTabs::VISUALS))
		MainTab = EMainTabs::VISUALS;
	if (MainTab == EMainTabs::VISUALS) flTargetTabW = static_cast<float>(m_nLastButtonW);

	m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X * 2;
	m_nCursorY = tab_anchor_y;

	// Misc Tab
	if (MainTab == EMainTabs::MISC) flTargetTabX = static_cast<float>(m_nCursorX);
	if (TabButton(L"\uE713", "Misc", MainTab == EMainTabs::MISC))
		MainTab = EMainTabs::MISC;
	if (MainTab == EMainTabs::MISC) flTargetTabW = static_cast<float>(m_nLastButtonW);

	m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X * 2;
	m_nCursorY = tab_anchor_y;

	// Configs Tab
	if (MainTab == EMainTabs::CONFIGS) flTargetTabX = static_cast<float>(m_nCursorX);
	if (TabButton(L"\uE105", "Configs", MainTab == EMainTabs::CONFIGS))
		MainTab = EMainTabs::CONFIGS;
	if (MainTab == EMainTabs::CONFIGS) flTargetTabW = static_cast<float>(m_nLastButtonW);

	// Smoothly interpolate the sliding bottom indicator
	if (s_flCurrentTabX < 0.0f)
	{
		s_flCurrentTabX = flTargetTabX;
		s_flCurrentTabW = flTargetTabW;
	}
	else
	{
		s_flCurrentTabX += (flTargetTabX - s_flCurrentTabX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		s_flCurrentTabW += (flTargetTabW - s_flCurrentTabW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
	}

	// Draw the sliding accent line at the bottom of the top bar
	H::Draw->Rect(
		static_cast<int>(s_flCurrentTabX),
		CFG::Menu_Pos_Y + 30,
		static_cast<int>(s_flCurrentTabW),
		2,
		CFG::Menu_Accent_Primary
	);

	m_nCursorX = main_x + CFG::Menu_Spacing_X * 3 + nContentOffsetX;
	m_nCursorY = main_y + topbar_h + CFG::Menu_Spacing_Y * 2;

	if (MainTab == EMainTabs::RAGE)
	{
		enum class ERageTabs { AIMBOT, TRIGGERBOT, HVH };
		static ERageTabs RageTab = ERageTabs::AIMBOT;

		int anchor_x = m_nCursorX;
		int anchor_y = m_nCursorY;

		static float s_flRageTabCurrentX = -1.0f;
		static float s_flRageTabCurrentW = 0.0f;
		float flRageTabTargetX = 0.0f;
		float flRageTabTargetW = 0.0f;

		// Content Slide Animation for Rage Subtabs
		static float s_flRageSlideProgress = 1.0f;
		static ERageTabs s_PrevRageTab = RageTab;

		if (RageTab != s_PrevRageTab)
		{
			s_flRageSlideProgress = 0.0f;
			s_PrevRageTab = RageTab;
		}

		s_flRageSlideProgress += (1.0f - s_flRageSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		if (s_flRageSlideProgress > 0.999f)
			s_flRageSlideProgress = 1.0f;

		int nRageContentOffsetX = static_cast<int>((1.0f - s_flRageSlideProgress) * 30.0f);

		// Aimbot Tab
		if (RageTab == ERageTabs::AIMBOT) flRageTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Aimbot", RageTab == ERageTabs::AIMBOT))
			RageTab = ERageTabs::AIMBOT;
		if (RageTab == ERageTabs::AIMBOT) flRageTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Triggerbot Tab
		if (RageTab == ERageTabs::TRIGGERBOT) flRageTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Triggerbot", RageTab == ERageTabs::TRIGGERBOT))
			RageTab = ERageTabs::TRIGGERBOT;
		if (RageTab == ERageTabs::TRIGGERBOT) flRageTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Anti-Aim Tab
		if (RageTab == ERageTabs::HVH) flRageTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Anti-Aim", RageTab == ERageTabs::HVH))
			RageTab = ERageTabs::HVH;
		if (RageTab == ERageTabs::HVH) flRageTabTargetW = static_cast<float>(m_nLastButtonW);

		H::Draw->Line(
			anchor_x - CFG::Menu_Spacing_X,
			m_nCursorY,
			CFG::Menu_Pos_X + CFG::Menu_Width - 1,
			m_nCursorY,
			Color_t{ 25, 25, 25, 255 } // Sharp dark divider line
		);

		if (s_flRageTabCurrentX < 0.0f)
		{
			s_flRageTabCurrentX = flRageTabTargetX;
			s_flRageTabCurrentW = flRageTabTargetW;
		}
		else
		{
			s_flRageTabCurrentX += (flRageTabTargetX - s_flRageTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			s_flRageTabCurrentW += (flRageTabTargetW - s_flRageTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		}

		H::Draw->Line(
			static_cast<int>(s_flRageTabCurrentX),
			m_nCursorY,
			static_cast<int>(s_flRageTabCurrentX + s_flRageTabCurrentW),
			m_nCursorY,
			CFG::Menu_Accent_Primary
		);

		m_nCursorX = anchor_x + CFG::Menu_Spacing_X + nRageContentOffsetX;
		m_nCursorY += CFG::Menu_Spacing_Y;

		if (RageTab == ERageTabs::AIMBOT)
		{
			// Draw class selector buttons below Aimbot/Triggerbot tabs
			int class_anchor_x = m_nCursorX;
			int class_anchor_y = m_nCursorY;
			static int nSelectedClass = 0;
			const char* classes[] = { "Scout", "Sniper", "Soldier", "Demo", "Medic", "Heavy", "Pyro", "Spy", "Engi" };

			static float s_flAimbotClassTabCurrentX = -1.0f;
			static float s_flAimbotClassTabCurrentW = 0.0f;
			float flAimbotClassTabTargetX = 0.0f;
			float flAimbotClassTabTargetW = 0.0f;

			static float s_flAimbotClassSlideProgress = 1.0f;
			static int s_nPrevAimbotClass = nSelectedClass;

			if (nSelectedClass != s_nPrevAimbotClass)
			{
				s_flAimbotClassSlideProgress = 0.0f;
				s_nPrevAimbotClass = nSelectedClass;
			}

			s_flAimbotClassSlideProgress += (1.0f - s_flAimbotClassSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			if (s_flAimbotClassSlideProgress > 0.999f)
				s_flAimbotClassSlideProgress = 1.0f;

			int nAimbotClassContentOffsetX = static_cast<int>((1.0f - s_flAimbotClassSlideProgress) * 20.0f);

			for (int i = 0; i < 9; i++)
			{
				m_nCursorY = class_anchor_y;
				if (nSelectedClass == i) flAimbotClassTabTargetX = static_cast<float>(m_nCursorX);
				if (Button(classes[i], nSelectedClass == i))
					nSelectedClass = i;
				if (nSelectedClass == i) flAimbotClassTabTargetW = static_cast<float>(m_nLastButtonW);
				m_nCursorX += m_nLastButtonW + 5;
			}

			H::Draw->Line(
				class_anchor_x - 5,
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				CFG::Menu_Pos_X + CFG::Menu_Width - 1,
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				Color_t{ 25, 25, 25, 255 }
			);

			if (s_flAimbotClassTabCurrentX < 0.0f)
			{
				s_flAimbotClassTabCurrentX = flAimbotClassTabTargetX;
				s_flAimbotClassTabCurrentW = flAimbotClassTabTargetW;
			}
			else
			{
				s_flAimbotClassTabCurrentX += (flAimbotClassTabTargetX - s_flAimbotClassTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
				s_flAimbotClassTabCurrentW += (flAimbotClassTabTargetW - s_flAimbotClassTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			}

			H::Draw->Line(
				static_cast<int>(s_flAimbotClassTabCurrentX),
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				static_cast<int>(s_flAimbotClassTabCurrentX + s_flAimbotClassTabCurrentW),
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				CFG::Menu_Accent_Primary
			);

			m_nCursorX = class_anchor_x + nAimbotClassContentOffsetX;
			m_nCursorY = class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 10;

			anchor_y = m_nCursorY;

#define SHOW_AIMBOT_CONTROLS(className, isSoldier, isSniper, isHeavy, isDemo) \
			GroupBoxStart("Global", 150); \
			{ \
				CheckBox("Active", CFG::Aimbot_##className##_Active); \
				CheckBox("Auto Shoot", CFG::Aimbot_##className##_AutoShoot); \
				InputKey("Key", CFG::Aimbot_##className##_Key); \
				CheckBox("Disable Backtrack Rendering", CFG::Materials_Players_Ignore_LagRecords); \
				multiselect("Targets", AimbotTargets, { \
					{ "Players", CFG::Aimbot_##className##_Target_Players }, \
					{ "Buildings", CFG::Aimbot_##className##_Target_Buildings } \
					}); \
				multiselect("Ignore", AimbotIgnores, { \
					{ "Friends", CFG::Aimbot_##className##_Ignore_Friends }, \
					{ "Invisible", CFG::Aimbot_##className##_Ignore_Invisible }, \
					{ "Invulnerable", CFG::Aimbot_##className##_Ignore_Invulnerable }, \
					{ "Taunting", CFG::Aimbot_##className##_Ignore_Taunting } \
					}); \
			} \
			GroupBoxEnd(); \
			GroupBoxStart("Melee", 150); \
			{ \
				CheckBox("Active", CFG::Aimbot_##className##_Melee_Active); \
				CheckBox("Always Active", CFG::Aimbot_##className##_Melee_Always_Active); \
				CheckBox("Target Lag Records", CFG::Aimbot_##className##_Melee_Target_LagRecords); \
				CheckBox("Predict Swing", CFG::Aimbot_##className##_Melee_Predict_Swing); \
				CheckBox("Walk To Target", CFG::Aimbot_##className##_Melee_Walk_To_Target); \
				if constexpr (isSoldier) { \
					CheckBox("Whip Teammates", CFG::Aimbot_##className##_Melee_Whip_Teammates); \
				} \
				SelectSingle("Aim Type", CFG::Aimbot_##className##_Melee_Aim_Type, { \
					{ "Normal", 0 }, \
					{ "Silent", 1 }, \
					{ "Smooth", 2 } \
					}); \
				SelectSingle("Sort", CFG::Aimbot_##className##_Melee_Sort, { \
					{ "FOV", 0 }, \
					{ "Distance", 1 } \
					}); \
				SliderFloat("FOV", CFG::Aimbot_##className##_Melee_FOV, 1.0f, 180.0f, 1.0f, "%.0f"); \
				SliderFloat("Smoothing", CFG::Aimbot_##className##_Melee_Smoothing, 0.0f, 20.0f, 0.5f, "%.1f"); \
				SliderFloat("Predict Swing Time", CFG::Aimbot_##className##_Melee_Predict_Swing_Amount, 0.1f, 0.2f, 0.01f, "%.2f"); \
			} \
			GroupBoxEnd(); \
			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2); \
			m_nCursorY = anchor_y; \
			GroupBoxStart("Hitscan", 150); \
			{ \
				CheckBox("Active", CFG::Aimbot_##className##_Hitscan_Active); \
				CheckBox("Target Lag Records", CFG::Aimbot_##className##_Hitscan_Target_LagRecords); \
				CheckBox("Target Stickies", CFG::Aimbot_##className##_Hitscan_Target_Stickies); \
				CheckBox("Smooth Auto Shoot", CFG::Aimbot_##className##_Hitscan_Advanced_Smooth_AutoShoot); \
				if constexpr (isSniper) { \
					CheckBox("Auto Scope", CFG::Aimbot_##className##_Hitscan_Auto_Scope); \
					CheckBox("Wait For Headshot", CFG::Aimbot_##className##_Hitscan_Wait_For_Headshot); \
					CheckBox("Wait For Charge", CFG::Aimbot_##className##_Hitscan_Wait_For_Charge); \
				} \
				if constexpr (isHeavy) { \
					CheckBox("Minigun Tapfire", CFG::Aimbot_##className##_Hitscan_Minigun_TapFire); \
				} \
				SelectSingle("Aim Type", CFG::Aimbot_##className##_Hitscan_Aim_Type, { \
					{ "Normal", 0 }, \
					{ "Silent", 1 }, \
					{ "Smooth", 2 } \
				}); \
				SelectSingle("Hitbox", CFG::Aimbot_##className##_Hitscan_Hitbox, { \
					{ "Head", 0 }, \
					{ "Body", 1 }, \
					{ "Auto", 2 } \
					}); \
				SelectSingle("Sort", CFG::Aimbot_##className##_Hitscan_Sort, { \
					{ "FOV", 0 }, \
					{ "Distance", 1 } \
					}); \
				multiselect("Scan", HitscanScan, { \
					{ "Head", CFG::Aimbot_##className##_Hitscan_Scan_Head }, \
					{ "Body", CFG::Aimbot_##className##_Hitscan_Scan_Body }, \
					{ "Arms", CFG::Aimbot_##className##_Hitscan_Scan_Arms }, \
					{ "Legs", CFG::Aimbot_##className##_Hitscan_Scan_Legs }, \
					{ "Buildings", CFG::Aimbot_##className##_Hitscan_Scan_Buildings } \
					}); \
				SliderFloat("FOV", CFG::Aimbot_##className##_Hitscan_FOV, 1.0f, 180.0f, 1.0f, "%.0f"); \
				SliderFloat("Smoothing", CFG::Aimbot_##className##_Hitscan_Smoothing, 0.0f, 20.0f, 0.5f, "%.1f"); \
			} \
			GroupBoxEnd(); \
			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2); \
			m_nCursorY = anchor_y; \
			GroupBoxStart("Projectile", 150); \
			{ \
				CheckBox("Active", CFG::Aimbot_##className##_Projectile_Active); \
				CheckBox("No Spread", CFG::Aimbot_##className##_Projectile_NoSpread); \
				if constexpr (isDemo) { \
					CheckBox("Auto Double Donk", CFG::Aimbot_##className##_Projectile_Auto_Double_Donk); \
				} \
				CheckBox("Advanced Head Aim", CFG::Aimbot_##className##_Projectile_Advanced_Head_Aim); \
				CheckBox("Ground Strafe Prediction", CFG::Aimbot_##className##_Projectile_Ground_Strafe_Prediction); \
				CheckBox("Air Strafe Prediction", CFG::Aimbot_##className##_Projectile_Air_Strafe_Prediction); \
				CheckBox("BBOX Multipoint", CFG::Aimbot_##className##_Projectile_BBOX_Multipoint); \
				if constexpr (isSniper || isDemo) { \
					CheckBox("Auto Charge", CFG::Aimbot_##className##_Projectile_AutoCharge); \
				} \
				if constexpr (isSoldier || isDemo) { \
					SelectSingle(isSoldier ? "Rocket Splash" : "Splash Aimbot", CFG::Aimbot_##className##_Projectile_Rocket_Splash, \
					{ \
						{ "Disabled", 0 }, \
						{ "Enabled", 1 }, \
						{ "Preferred", 2 } \
					}); \
				} \
				SelectSingle("Aim Type", CFG::Aimbot_##className##_Projectile_Aim_Type, { \
					{ "Normal", 0 }, \
					{ "Silent", 1 } \
					}); \
				SelectSingle("Aim Position", CFG::Aimbot_##className##_Projectile_Aim_Position, { \
					{ "Feet", 0 }, \
					{ "Body", 1 }, \
					{ "Head", 2 }, \
					{ "Auto", 3 } \
					}); \
				SelectSingle("Sort", CFG::Aimbot_##className##_Projectile_Sort, { \
					{ "FOV", 0 }, \
					{ "Distance", 1 } \
					}); \
				SelectSingle("Prediction Method", CFG::Aimbot_##className##_Projectile_Aim_Prediction_Method, { \
					{ "Full Acceleration", 0 }, \
					{ "Current Velocity", 1 } \
				}); \
				SliderFloat("FOV", CFG::Aimbot_##className##_Projectile_FOV, 1.0f, 180.0f, 1.0f, "%.0f"); \
				SliderFloat("Max Simulation Time", CFG::Aimbot_##className##_Projectile_Max_Simulation_Time, 1.0f, 5.0f, 0.5f, "%.1fs"); \
				SliderInt("Max Targets", CFG::Aimbot_##className##_Projectile_Max_Processing_Targets, 1, 6, 1); \
			} \
			GroupBoxEnd();

			switch (nSelectedClass)
			{
				case 0: SHOW_AIMBOT_CONTROLS(Scout, false, false, false, false); break;
				case 1: SHOW_AIMBOT_CONTROLS(Sniper, false, true, false, false); break;
				case 2: SHOW_AIMBOT_CONTROLS(Soldier, true, false, false, false); break;
				case 3: SHOW_AIMBOT_CONTROLS(Demoman, false, false, false, true); break;
				case 4:
				{
					SHOW_AIMBOT_CONTROLS(Medic, false, false, false, false);
					m_nCursorX = class_anchor_x + 156;
					m_nCursorY = anchor_y + 355;
					GroupBoxStart("Medigun Healthbot", 150);
					{
						CheckBox("Active", CFG::Aimbot_Medic_Healthbot_Active);
						CheckBox("Prefer Friends", CFG::Aimbot_Medic_Healthbot_Prefer_Friends);
						CheckBox("Uber Sharing", CFG::Aimbot_Medic_Healthbot_Uber_Sharing);
						SliderFloat("Next Target Delay", CFG::Aimbot_Medic_Healthbot_Next_Target_Delay, 0.0f, 3.0f, 0.1f, "%.1fs");
						SliderFloat("Uber Sharing Time", CFG::Aimbot_Medic_Healthbot_Uber_Sharing_Time, 0.1f, 3.0f, 0.1f, "%.1fs");
					}
					GroupBoxEnd();
					break;
				}
				case 5: SHOW_AIMBOT_CONTROLS(Heavy, false, false, true, false); break;
				case 6: SHOW_AIMBOT_CONTROLS(Pyro, false, false, false, false); break;
				case 7: SHOW_AIMBOT_CONTROLS(Spy, false, false, false, false); break;
				case 8: SHOW_AIMBOT_CONTROLS(Engineer, false, false, false, false); break;
			}

#undef SHOW_AIMBOT_CONTROLS
		}

		if (RageTab == ERageTabs::TRIGGERBOT)
		{
			// Draw class selector buttons below Aimbot/Triggerbot tabs
			int class_anchor_x = m_nCursorX;
			int class_anchor_y = m_nCursorY;
			static int nSelectedClass = 0;
			const char* classes[] = { "Scout", "Sniper", "Soldier", "Demo", "Medic", "Heavy", "Pyro", "Spy", "Engi" };

			static float s_flTriggerbotClassTabCurrentX = -1.0f;
			static float s_flTriggerbotClassTabCurrentW = 0.0f;
			float flTriggerbotClassTabTargetX = 0.0f;
			float flTriggerbotClassTabTargetW = 0.0f;

			static float s_flTriggerbotClassSlideProgress = 1.0f;
			static int s_nPrevTriggerbotClass = nSelectedClass;

			if (nSelectedClass != s_nPrevTriggerbotClass)
			{
				s_flTriggerbotClassSlideProgress = 0.0f;
				s_nPrevTriggerbotClass = nSelectedClass;
			}

			s_flTriggerbotClassSlideProgress += (1.0f - s_flTriggerbotClassSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			if (s_flTriggerbotClassSlideProgress > 0.999f)
				s_flTriggerbotClassSlideProgress = 1.0f;

			int nTriggerbotClassContentOffsetX = static_cast<int>((1.0f - s_flTriggerbotClassSlideProgress) * 20.0f);

			for (int i = 0; i < 9; i++)
			{
				m_nCursorY = class_anchor_y;
				if (nSelectedClass == i) flTriggerbotClassTabTargetX = static_cast<float>(m_nCursorX);
				if (Button(classes[i], nSelectedClass == i))
					nSelectedClass = i;
				if (nSelectedClass == i) flTriggerbotClassTabTargetW = static_cast<float>(m_nLastButtonW);
				m_nCursorX += m_nLastButtonW + 5;
			}

			H::Draw->Line(
				class_anchor_x - 5,
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				CFG::Menu_Pos_X + CFG::Menu_Width - 1,
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				Color_t{ 25, 25, 25, 255 }
			);

			if (s_flTriggerbotClassTabCurrentX < 0.0f)
			{
				s_flTriggerbotClassTabCurrentX = flTriggerbotClassTabTargetX;
				s_flTriggerbotClassTabCurrentW = flTriggerbotClassTabTargetW;
			}
			else
			{
				s_flTriggerbotClassTabCurrentX += (flTriggerbotClassTabTargetX - s_flTriggerbotClassTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
				s_flTriggerbotClassTabCurrentW += (flTriggerbotClassTabTargetW - s_flTriggerbotClassTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			}

			H::Draw->Line(
				static_cast<int>(s_flTriggerbotClassTabCurrentX),
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				static_cast<int>(s_flTriggerbotClassTabCurrentX + s_flTriggerbotClassTabCurrentW),
				class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
				CFG::Menu_Accent_Primary
			);

			m_nCursorX = class_anchor_x + nTriggerbotClassContentOffsetX;
			m_nCursorY = class_anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 10;

			anchor_y = m_nCursorY;

#define SHOW_TRIGGERBOT_CONTROLS(className, isPyro, isDemo, isSpy) \
			GroupBoxStart("Global", 150); \
			{ \
				CheckBox("Active", CFG::Triggerbot_##className##_Active); \
				InputKey("Key", CFG::Triggerbot_##className##_Key); \
			} \
			GroupBoxEnd(); \
			if constexpr (isPyro) { \
				m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2); \
				m_nCursorY = anchor_y; \
				GroupBoxStart("Auto Airblast", 150); \
				{ \
					CheckBox("Active", CFG::Triggerbot_##className##_AutoAirblast_Active); \
					CheckBox("Aim Assist", CFG::Triggerbot_##className##_AutoAirblast_Aim_Assist); \
					SelectSingle("Mode", CFG::Triggerbot_##className##_AutoAirblast_Mode, \
					{ \
						{ "Legit", 0 }, \
						{ "Rage", 1 } \
					}); \
					SelectSingle("Aim Mode", CFG::Triggerbot_##className##_AutoAirblast_Aim_Mode, \
					{ \
						{ "Normal", 0 }, \
						{ "Silent", 1 } \
					}); \
					multiselect("Ignore", TriggerbotAirblastIgnore, \
					{ \
						{ "Rocket", CFG::Triggerbot_##className##_AutoAirblast_Ignore_Rocket }, \
						{ "Sentry Rocket", CFG::Triggerbot_##className##_AutoAirblast_Ignore_SentryRocket }, \
						{ "Jarate", CFG::Triggerbot_##className##_AutoAirblast_Ignore_Jar }, \
						{ "Gas", CFG::Triggerbot_##className##_AutoAirblast_Ignore_JarGas }, \
						{ "Milk", CFG::Triggerbot_##className##_AutoAirblast_Ignore_JarMilk }, \
						{ "Arrow", CFG::Triggerbot_##className##_AutoAirblast_Ignore_Arrow }, \
						{ "Flare", CFG::Triggerbot_##className##_AutoAirblast_Ignore_Flare }, \
						{ "Cleaver", CFG::Triggerbot_##className##_AutoAirblast_Ignore_Cleaver }, \
						{ "Healing Bolt", CFG::Triggerbot_##className##_AutoAirblast_Ignore_HealingBolt }, \
						{ "Pipebomb", CFG::Triggerbot_##className##_AutoAirblast_Ignore_PipebombProjectile }, \
						{ "Ball of Fire", CFG::Triggerbot_##className##_AutoAirblast_Ignore_BallOfFire }, \
						{ "Energy Ring", CFG::Triggerbot_##className##_AutoAirblast_Ignore_EnergyRing }, \
						{ "Energy Ball", CFG::Triggerbot_##className##_AutoAirblast_Ignore_EnergyBall }, \
					}); \
				} \
				GroupBoxEnd(); \
			} \
			if constexpr (isPyro || isDemo) { \
				m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2); \
				m_nCursorY = anchor_y; \
				GroupBoxStart("Auto Detonate", 150); \
				{ \
					CheckBox("Active", CFG::Triggerbot_##className##_AutoDetonate_Active); \
					multiselect("Targets", DetonateTargets, { \
						{ "Players", CFG::Triggerbot_##className##_AutoDetonate_Target_Players }, \
						{ "Buildings", CFG::Triggerbot_##className##_AutoDetonate_Target_Buildings } \
						}); \
					multiselect("Ignore", DetonateIgnores, { \
						{ "Friends", CFG::Triggerbot_##className##_AutoDetonate_Ignore_Friends }, \
						{ "Invisible", CFG::Triggerbot_##className##_AutoDetonate_Ignore_Invisible }, \
						{ "Invulnerable", CFG::Triggerbot_##className##_AutoDetonate_Ignore_Invulnerable } \
						}); \
				} \
				GroupBoxEnd(); \
			} \
			if constexpr (isSpy) { \
				m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2); \
				m_nCursorY = anchor_y; \
				GroupBoxStart("Auto Backstab", 150); \
				{ \
					CheckBox("Active", CFG::Triggerbot_##className##_AutoBackstab_Active); \
					CheckBox("Knife If Lethal", CFG::Triggerbot_##className##_AutoBackstab_Knife_If_Lethal); \
					SelectSingle("Mode", CFG::Triggerbot_##className##_AutoBacktab_Mode, \
					{ \
						{ "Legit", 0 }, \
						{ "Rage", 1 } \
					}); \
					SelectSingle("Aim Mode", CFG::Triggerbot_##className##_AutoBacktab_Aim_Mode, \
					{ \
						{ "Normal", 0 }, \
						{ "Silent", 1 } \
					}); \
					multiselect("Ignore", AutoBackstabIgnores, \
					{ \
						{ "Friends", CFG::Triggerbot_##className##_AutoBackstab_Ignore_Friends }, \
						{ "Invisible", CFG::Triggerbot_##className##_AutoBackstab_Ignore_Invisible }, \
						{ "Invulnerable", CFG::Triggerbot_##className##_AutoBackstab_Ignore_Invulnerable } \
					}); \
				} \
				GroupBoxEnd(); \
			}

			switch (nSelectedClass)
			{
				case 0: SHOW_TRIGGERBOT_CONTROLS(Scout, false, false, false); break;
				case 1: SHOW_TRIGGERBOT_CONTROLS(Sniper, false, false, false); break;
				case 2: SHOW_TRIGGERBOT_CONTROLS(Soldier, false, false, false); break;
				case 3: SHOW_TRIGGERBOT_CONTROLS(Demoman, false, true, false); break;
				case 4: SHOW_TRIGGERBOT_CONTROLS(Medic, false, false, false); break;
				case 5: SHOW_TRIGGERBOT_CONTROLS(Heavy, false, false, false); break;
				case 6: SHOW_TRIGGERBOT_CONTROLS(Pyro, true, true, false); break;
				case 7: SHOW_TRIGGERBOT_CONTROLS(Spy, false, false, true); break;
				case 8: SHOW_TRIGGERBOT_CONTROLS(Engineer, false, false, false); break;
			}

#undef SHOW_TRIGGERBOT_CONTROLS
		}

		if (RageTab == ERageTabs::HVH)
		{
			int anchor_y_hvh = m_nCursorY;

			GroupBoxStart("Anti-Aim", 165);
			{
				CheckBox("Active", CFG::AntiAim_Active);
				CheckBox("Use Key", CFG::AntiAim_On_Key);
				if (CFG::AntiAim_On_Key)
					InputKey("Key", CFG::AntiAim_Key);
			}
			GroupBoxEnd();

			GroupBoxStart("Pitch", 165);
			{
				CheckBox("Disable Pitch", CFG::AntiAim_Pitch_Disabled);
				if (!CFG::AntiAim_Pitch_Disabled)
				{
					SelectSingle("Pitch", CFG::AntiAim_Pitch, {
						{ "Off",    0 },
						{ "Up",     1 },
						{ "Down",   2 },
						{ "Zero",   3 },
						{ "Jitter", 4 }
					});
				}
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y_hvh;

			GroupBoxStart("Yaw (Real)", 165);
			{
				SelectSingle("Method", CFG::AntiAim_Yaw_Real, {
					{ "Backwards", 0 },
					{ "Left",      1 },
					{ "Right",     2 },
					{ "Spin",      3 },
					{ "Jitter",    4 },
					{ "Static",    5 }
				});
				if (CFG::AntiAim_Yaw_Real == 3)
					SliderFloat("Spin Speed", CFG::AntiAim_Spin_Speed, 1.f, 90.f, 1.f, "%.0f");
				if (CFG::AntiAim_Yaw_Real == 5)
					SliderFloat("Offset##real", CFG::AntiAim_Yaw_Real_Offset, -180.f, 180.f, 1.f, "%.0f");
			}
			GroupBoxEnd();

			GroupBoxStart("Yaw (Fake)", 165);
			{
				SelectSingle("Method##fake", CFG::AntiAim_Yaw_Fake, {
					{ "Mirror",    0 },
					{ "Left",      1 },
					{ "Right",     2 },
					{ "Spin",      3 },
					{ "Jitter",    4 },
					{ "Static",    5 }
				});
				if (CFG::AntiAim_Yaw_Fake == 5)
					SliderFloat("Offset##fake", CFG::AntiAim_Yaw_Fake_Offset, -180.f, 180.f, 1.f, "%.0f");
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y_hvh;

			GroupBoxStart("Fake Duck", 165);
			{
				CheckBox("Enable", CFG::AntiAim_FakeDuck);
				if (CFG::AntiAim_FakeDuck)
					InputKey("Key##fd", CFG::AntiAim_FakeDuck_Key);
			}
			GroupBoxEnd();
		}
	}

	if (MainTab == EMainTabs::VISUALS)
	{
		enum class EVisualsTabs { ESP, MATERIALS, OUTLINES, LOCAL_VIEW, EFFECTS, UTILITY };
		static EVisualsTabs VisualsTab = EVisualsTabs::ESP;

		int anchor_x = m_nCursorX;
		int anchor_y = m_nCursorY;

		static float s_flVisualsTabCurrentX = -1.0f;
		static float s_flVisualsTabCurrentW = 0.0f;
		float flVisualsTabTargetX = 0.0f;
		float flVisualsTabTargetW = 0.0f;

		// Content Slide Animation for Visuals Subtabs
		static float s_flVisualsSlideProgress = 1.0f;
		static EVisualsTabs s_PrevVisualsTab = VisualsTab;

		if (VisualsTab != s_PrevVisualsTab)
		{
			s_flVisualsSlideProgress = 0.0f;
			s_PrevVisualsTab = VisualsTab;
		}

		s_flVisualsSlideProgress += (1.0f - s_flVisualsSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		if (s_flVisualsSlideProgress > 0.999f)
			s_flVisualsSlideProgress = 1.0f;

		int nVisualsContentOffsetX = static_cast<int>((1.0f - s_flVisualsSlideProgress) * 30.0f);

		// ESP Tab
		if (VisualsTab == EVisualsTabs::ESP) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("ESP", VisualsTab == EVisualsTabs::ESP))
			VisualsTab = EVisualsTabs::ESP;
		if (VisualsTab == EVisualsTabs::ESP) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Materials Tab
		if (VisualsTab == EVisualsTabs::MATERIALS) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Materials", VisualsTab == EVisualsTabs::MATERIALS))
			VisualsTab = EVisualsTabs::MATERIALS;
		if (VisualsTab == EVisualsTabs::MATERIALS) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Outlines Tab
		if (VisualsTab == EVisualsTabs::OUTLINES) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Outlines", VisualsTab == EVisualsTabs::OUTLINES))
			VisualsTab = EVisualsTabs::OUTLINES;
		if (VisualsTab == EVisualsTabs::OUTLINES) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Local / View Tab
		if (VisualsTab == EVisualsTabs::LOCAL_VIEW) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Local / View", VisualsTab == EVisualsTabs::LOCAL_VIEW))
			VisualsTab = EVisualsTabs::LOCAL_VIEW;
		if (VisualsTab == EVisualsTabs::LOCAL_VIEW) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Effects Tab
		if (VisualsTab == EVisualsTabs::EFFECTS) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Effects", VisualsTab == EVisualsTabs::EFFECTS))
			VisualsTab = EVisualsTabs::EFFECTS;
		if (VisualsTab == EVisualsTabs::EFFECTS) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = anchor_y;

		// Utility Tab
		if (VisualsTab == EVisualsTabs::UTILITY) flVisualsTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Utility", VisualsTab == EVisualsTabs::UTILITY))
			VisualsTab = EVisualsTabs::UTILITY;
		if (VisualsTab == EVisualsTabs::UTILITY) flVisualsTabTargetW = static_cast<float>(m_nLastButtonW);

		H::Draw->Line(
			anchor_x - CFG::Menu_Spacing_X,
			m_nCursorY,
			CFG::Menu_Pos_X + CFG::Menu_Width - 1,
			m_nCursorY,
			Color_t{ 25, 25, 25, 255 } // Sharp dark divider line
		);

		if (s_flVisualsTabCurrentX < 0.0f)
		{
			s_flVisualsTabCurrentX = flVisualsTabTargetX;
			s_flVisualsTabCurrentW = flVisualsTabTargetW;
		}
		else
		{
			s_flVisualsTabCurrentX += (flVisualsTabTargetX - s_flVisualsTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			s_flVisualsTabCurrentW += (flVisualsTabTargetW - s_flVisualsTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		}

		H::Draw->Line(
			static_cast<int>(s_flVisualsTabCurrentX),
			m_nCursorY,
			static_cast<int>(s_flVisualsTabCurrentX + s_flVisualsTabCurrentW),
			m_nCursorY,
			CFG::Menu_Accent_Primary
		);

		m_nCursorX = anchor_x + CFG::Menu_Spacing_X + nVisualsContentOffsetX;
		m_nCursorY += CFG::Menu_Spacing_Y;

		if (VisualsTab == EVisualsTabs::ESP)
		{
			anchor_y = m_nCursorY;

			GroupBoxStart("Global", 150);
			{
				CheckBox("Active", CFG::ESP_Active);
				SelectSingle("Tracer From", CFG::ESP_Tracer_From, { { "Top", 0 }, { "Center", 1 }, { "Bottom", 2 } });
				SelectSingle("Tracer To", CFG::ESP_Tracer_To, { { "Top", 0 }, { "Center", 1 }, { "Bottom", 2 } });
				SelectSingle("Text Color", CFG::ESP_Text_Color, { { "Default", 0 }, { "White", 1 } });
			}
			GroupBoxEnd();

			GroupBoxStart("World", 150);
			{
				CheckBox("Active", CFG::ESP_World_Active);
				SliderFloat("Alpha", CFG::ESP_World_Alpha, 0.1f, 1.0f, 0.1f, "%.1f");

				multiselect("Ignore", WorldIgnore, {
					{ "Health Packs", CFG::ESP_World_Ignore_HealthPacks },
					{ "Ammo Packs", CFG::ESP_World_Ignore_AmmoPacks },
					{ "Local Projectiles", CFG::ESP_World_Ignore_LocalProjectiles },
					{ "Enemy Projectiles", CFG::ESP_World_Ignore_EnemyProjectiles },
					{ "Teammate Projectiles", CFG::ESP_World_Ignore_TeammateProjectiles },
					{ "Halloween Gifts", CFG::ESP_World_Ignore_Halloween_Gift },
					{ "MVM Money", CFG::ESP_World_Ignore_MVM_Money }
				});

				multiselect("Draw", WorldDraw, {
					{ "Name", CFG::ESP_World_Name },
					{ "Box", CFG::ESP_World_Box },
					{ "Tracer", CFG::ESP_World_Tracer }
				});

				ColorPicker("Health Pack", CFG::Color_HealthPack);
				ColorPicker("Ammo Pack", CFG::Color_AmmoPack);
				ColorPicker("Halloween Gift", CFG::Color_Halloween_Gift);
				ColorPicker("MVM Money", CFG::Color_MVM_Money);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Players", 150);
			{
				CheckBox("Active", CFG::ESP_Players_Active);
				SliderFloat("Alpha", CFG::ESP_Players_Alpha, 0.1f, 1.0f, 0.1f, "%.1f");
				SliderFloat("Arrow Radius", CFG::ESP_Players_Arrows_Radius, 50.0f, 400.0f, 50.0f, "%.0f");
				SliderFloat("Arrow Max Distance", CFG::ESP_Players_Arrows_Max_Distance, 100.0f, 1000.0f, 100.0f, "%.0f");
				SelectSingle("Bones Color", CFG::ESP_Players_Bones_Color, { { "Default", 0 }, { "White", 1 } });

				multiselect("Ignore", PlayerIgnore, {
					{ "Local", CFG::ESP_Players_Ignore_Local },
					{ "Friends", CFG::ESP_Players_Ignore_Friends },
					{ "Enemies", CFG::ESP_Players_Ignore_Enemies },
					{ "Teammates", CFG::ESP_Players_Ignore_Teammates },
					{ "Invisible", CFG::ESP_Players_Ignore_Invisible }
					});

				multiselect("Draw", PlayerDraw, {
					{ "Name", CFG::ESP_Players_Name },
					{ "Class", CFG::ESP_Players_Class },
					{ "Class Icon", CFG::ESP_Players_Class_Icon },
					{ "Health", CFG::ESP_Players_Health },
					{ "Health Bar", CFG::ESP_Players_HealthBar },
					{ "Uber", CFG::ESP_Players_Uber },
					{ "Uber Bar", CFG::ESP_Players_UberBar },
					{ "Box", CFG::ESP_Players_Box },
					{ "Tracer", CFG::ESP_Players_Tracer },
					{ "Cheater Tracer", CFG::ESP_Cheaters_Tracer },
					{ "Bones", CFG::ESP_Players_Bones },
					{ "Arrows", CFG::ESP_Players_Arrows },
					{ "Conds", CFG::ESP_Players_Conds },
					{ "Sniper Lines", CFG::ESP_Players_Sniper_Lines }
					});

				CheckBox("Show Team Medics", CFG::ESP_Players_Show_Teammate_Medics);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Buildings", 150);
			{
				CheckBox("Active", CFG::ESP_Buildings_Active);
				SliderFloat("Alpha", CFG::ESP_Buildings_Alpha, 0.1f, 1.0f, 0.1f, "%.1f");

				multiselect("Ignore", BuildingIgnore, {
					{ "Local", CFG::ESP_Buildings_Ignore_Local },
					{ "Enemies", CFG::ESP_Buildings_Ignore_Enemies },
					{ "Teammates", CFG::ESP_Buildings_Ignore_Teammates }
					});

				multiselect("Draw", BuildingDraw, {
					{ "Name", CFG::ESP_Buildings_Name },
					{ "Health", CFG::ESP_Buildings_Health },
					{ "Health Bar", CFG::ESP_Buildings_HealthBar },
					{ "Level", CFG::ESP_Buildings_Level },
					{ "Level Bar", CFG::ESP_Buildings_LevelBar },
					{ "Box", CFG::ESP_Buildings_Box },
					{ "Tracer", CFG::ESP_Buildings_Tracer },
					{ "Conds", CFG::ESP_Buildings_Conds }
					});

				CheckBox("Show Team Dispensers", CFG::ESP_Buildings_Show_Teammate_Dispensers);
			}
			GroupBoxEnd();

			GroupBoxStart("Player Colors", 150);
			{
				ColorPicker("Local", CFG::Color_Local);
				ColorPicker("Friend", CFG::Color_Friend);
				ColorPicker("Enemy", CFG::Color_Enemy);
				ColorPicker("Teammate", CFG::Color_Teammate);
				ColorPicker("Target", CFG::Color_Target);
				ColorPicker("Invulnerable", CFG::Color_Invulnerable);
				ColorPicker("Cheater", CFG::Color_Cheater);
				ColorPicker("Retard Legit", CFG::Color_RetardLegit);
				ColorPicker("Invisible", CFG::Color_Invisible);
				ColorPicker("Over Heal", CFG::Color_OverHeal);
				ColorPicker("Uber", CFG::Color_Uber);
				ColorPicker("Conds", CFG::Color_Conds);
				CheckBox("Custom Health Bar Color", CFG::ESP_Players_HealthBar_Custom);
				ColorPicker("Health Bar", CFG::Color_ESP_HealthBar);
			}
			GroupBoxEnd();
		}


		if (VisualsTab == EVisualsTabs::MATERIALS)
		{
			anchor_x = m_nCursorX;
			anchor_y = m_nCursorY;

			GroupBoxStart("Global", 150);
			{
				CheckBox("Active", CFG::Materials_Active);
			}
			GroupBoxEnd();

			GroupBoxStart("World", 150);
			{
				CheckBox("Active", CFG::Materials_World_Active);
				CheckBox("No Depth", CFG::Materials_World_No_Depth);
				SliderFloat("Alpha", CFG::Materials_World_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Material", CFG::Materials_World_Material, {
					{ "Original", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
					});

				multiselect("Ignore", WorldIgnore, {
					{ "Health Packs", CFG::Materials_World_Ignore_HealthPacks },
					{ "Ammo Packs", CFG::Materials_World_Ignore_AmmoPacks },
					{ "Local Projectiles", CFG::Materials_World_Ignore_LocalProjectiles },
					{ "Enemy Projectiles", CFG::Materials_World_Ignore_EnemyProjectiles },
					{ "Teammate Projectiles", CFG::Materials_World_Ignore_TeammateProjectiles },
					{ "Halloween Gifts", CFG::Materials_World_Ignore_Halloween_Gift },
					{ "MVM Money", CFG::Materials_World_Ignore_MVM_Money }
					});
			}
			GroupBoxEnd();

			GroupBoxStart("View Model", 150);
			{
				CheckBox("Active", CFG::Materials_ViewModel_Active);

				SliderFloat("Hands Alpha", CFG::Materials_ViewModel_Hands_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Hands Material", CFG::Materials_ViewModel_Hands_Material, {
					{ "Original", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
				});

				SliderFloat("Weapon Alpha", CFG::Materials_ViewModel_Weapon_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Weapon Material", CFG::Materials_ViewModel_Weapon_Material, {
					{ "Original", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
				});

				ColorPicker("Hands Color", CFG::Color_Hands);
				ColorPicker("Hands Sheen", CFG::Color_Hands_Sheen);
				ColorPicker("Weapon Color", CFG::Color_Weapon);
				ColorPicker("Weapon Sheen", CFG::Color_Weapon_Sheen);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Players", 150);
			{
				CheckBox("Active", CFG::Materials_Players_Active);
				CheckBox("No Depth", CFG::Materials_Players_No_Depth);
				CheckBox("XQZ Chams", CFG::Materials_Players_XQZ);
				ColorPicker("Invis Color", CFG::Color_Materials_Players_Invis);
				SliderFloat("Alpha", CFG::Materials_Players_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Material", CFG::Materials_Players_Material, {
					{ "Original", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
					});

				SelectSingle("Lag Records Style", CFG::Materials_Players_LagRecords_Style, {
					{ "All", 0 },
					{ "Last Only", 1 }
					});
				ColorPicker("Lag Records Color", CFG::Color_LagRecords);

				multiselect("Ignore", PlayerIgnore, {
					{ "Local", CFG::Materials_Players_Ignore_Local },
					{ "Friends", CFG::Materials_Players_Ignore_Friends },
					{ "Enemies", CFG::Materials_Players_Ignore_Enemies },
					{ "Teammates", CFG::Materials_Players_Ignore_Teammates },
					{ "Lag Records", CFG::Materials_Players_Ignore_LagRecords }
					});

				CheckBox("Show Team Medics", CFG::Materials_Players_Show_Teammate_Medics);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Fake Chams", 150);
			{
				CheckBox("Active", CFG::Materials_Fake_Chams);
				SliderFloat("Alpha", CFG::Materials_Fake_Chams_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Material", CFG::Materials_Fake_Chams_Material, {
					{ "None", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
				});
			}
			GroupBoxEnd();

			GroupBoxStart("Hit Chams", 150);
			{
				CheckBox("Active", CFG::Materials_HitChams_Active);
				SliderFloat("Duration", CFG::Materials_HitChams_Duration, 0.5f, 5.0f, 0.5f, "%.1fs");

				SelectSingle("Style", CFG::Materials_HitChams_Style, {
					{ "Flat", 0 },
					{ "Shaded", 1 },
					{ "Glossy", 2 },
					{ "Glow", 3 },
					{ "Plastic", 4 }
				});
				ColorPicker("Color", CFG::Color_HitChams);
			}
			GroupBoxEnd();

			GroupBoxStart("Buildings", 150);
			{
				CheckBox("Active", CFG::Materials_Buildings_Active);
				CheckBox("No Depth", CFG::Materials_Buildings_No_Depth);
				SliderFloat("Alpha", CFG::Materials_Buildings_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				SelectSingle("Material", CFG::Materials_Buildings_Material, {
					{ "Original", 0 },
					{ "Flat", 1 },
					{ "Shaded", 2 },
					{ "Glossy", 3 },
					{ "Glow", 4 },
					{ "Plastic", 5 }
					});

				multiselect("Ignore", BuildingIgnore, {
					{ "Local", CFG::Materials_Buildings_Ignore_Local },
					{ "Enemies", CFG::Materials_Buildings_Ignore_Enemies },
					{ "Teammates", CFG::Materials_Buildings_Ignore_Teammates }
					});

				CheckBox("Show Team Dispensers", CFG::Materials_Buildings_Show_Teammate_Dispensers);
			}
			GroupBoxEnd();
		}

		if (VisualsTab == EVisualsTabs::OUTLINES)
		{
			anchor_x = m_nCursorX;
			anchor_y = m_nCursorY;

			GroupBoxStart("Global", 150);
			{
				CheckBox("Active", CFG::Outlines_Active);

				SelectSingle("Style", CFG::Outlines_Style, {
					{ "Bloom", 0 },
					{ "Crisp", 1 },
					{ "Cartoony", 2 },
					{ "Cartoony Alt", 3 }
				});

				SliderInt("Bloom Amount", CFG::Outlines_Bloom_Amount, 1, 10, 1);
			}
			GroupBoxEnd();

			GroupBoxStart("World", 150);
			{
				CheckBox("Active", CFG::Outlines_World_Active);
				SliderFloat("Alpha", CFG::Outlines_World_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				multiselect("Ignore", WorldIgnore, {
					{ "Health Packs", CFG::Outlines_World_Ignore_HealthPacks },
					{ "Ammo Packs", CFG::Outlines_World_Ignore_AmmoPacks },
					{ "Local Projectiles", CFG::Outlines_World_Ignore_LocalProjectiles },
					{ "Enemy Projectiles", CFG::Outlines_World_Ignore_EnemyProjectiles },
					{ "Teammate Projectiles", CFG::Outlines_World_Ignore_TeammateProjectiles },
					{ "Halloween Gifts", CFG::Outlines_World_Ignore_Halloween_Gift },
					{ "MVM Money", CFG::Outlines_World_Ignore_MVM_Money }
					});
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Players", 150);
			{
				CheckBox("Active", CFG::Outlines_Players_Active);
				SliderFloat("Alpha", CFG::Outlines_Players_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				multiselect("Ignore", PlayerIgnore, {
					{ "Local", CFG::Outlines_Players_Ignore_Local },
					{ "Friends", CFG::Outlines_Players_Ignore_Friends },
					{ "Enemies", CFG::Outlines_Players_Ignore_Enemies },
					{ "Teammates", CFG::Outlines_Players_Ignore_Teammates }
					});

				CheckBox("Show Team Medics", CFG::Outlines_Players_Show_Teammate_Medics);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Buildings", 150);
			{
				CheckBox("Active", CFG::Outlines_Buildings_Active);
				SliderFloat("Alpha", CFG::Outlines_Buildings_Alpha, 0.0f, 1.0f, 0.1f, "%.1f");

				multiselect("Ignore", BuildingIgnore, {
					{ "Local", CFG::Outlines_Buildings_Ignore_Local },
					{ "Enemies", CFG::Outlines_Buildings_Ignore_Enemies },
					{ "Teammates", CFG::Outlines_Buildings_Ignore_Teammates }
					});

				CheckBox("Show Team Dispensers", CFG::Outlines_Buildings_Show_Teammate_Dispensers);
			}
			GroupBoxEnd();
		}

		if (VisualsTab == EVisualsTabs::LOCAL_VIEW)
		{
			anchor_x = m_nCursorX;
			anchor_y = m_nCursorY;

			// Column 1
			GroupBoxStart("Local", 150);
			{
				CheckBox("Aimbot FOV Circle", CFG::Visuals_Aimbot_FOV_Circle);
				SliderFloat("FOV Circle Alpha", CFG::Visuals_Aimbot_FOV_Circle_Alpha, 0.01f, 1.0f, 0.01f, "%.2f");
				CheckBox("Draw Projectile Arc", CFG::Visuals_Draw_Projectile_Arc);
				ColorPicker("Projectile Arc Color", CFG::Color_Projectile_Arc);
				CheckBox("Reveal Scoreboard", CFG::Visuals_Reveal_Scoreboard);
				CheckBox("Clean Screenshot", CFG::Misc_Clean_Screenshot);
				SliderFloat("FOV Override", CFG::Visuals_FOV_Override, 70.0f, 170.0f, 1.0f, "%.0f");
				if (SliderFloat("Aspect Ratio", CFG::Visuals_Custom_AspectRatio, 0.0f, 3.0f, 0.05f, "%.2f"))
				{
					if (const auto r_aspectratio = I::CVar->FindVar("r_aspectratio"))
					{
						r_aspectratio->SetValue(CFG::Visuals_Custom_AspectRatio);
					}
				}

				multiselect("Removals", LocalRemovals, {
					{ "Scope", CFG::Visuals_Remove_Scope },
					{ "Zoom", CFG::Visuals_Remove_Zoom },
					{ "Punch", CFG::Visuals_Remove_Punch },
					{ "Screen Overlay", CFG::Visuals_Remove_Screen_Overlay },
					{ "Screen Shake", CFG::Visuals_Remove_Screen_Shake },
					{ "Screen Fade", CFG::Visuals_Remove_Screen_Fade }
				});

				SelectSingle("Removals Mode", CFG::Visuals_Removals_Mode, {
					{ "Everyone", 0 },
					{ "Local Only", 1 }
					});

				SelectSingle("Tracer Effect", CFG::Visuals_Tracer_Type, {
					{ "Default", 0 },
					{ "C.A.P.P.E.R", 1 },
					{ "Machina (White)", 2 },
					{ "Machina (Team)", 3 },
					{ "Big Nasty", 4 },
					{ "Short Circuit", 5 },
					{ "Mrasmus Zap", 6 },
					{ "Crit Tracer (Team)", 9 },
					{ "Machina Laser (Team)", 10 },
					{ "Heavy Laser Beam", 11 },
					{ "Tether Beam", 12 },
					{ "Teleport Trail", 13 },
					{ "Random", 7 },
					{ "Random (No Zap)", 8 }
					});

				SelectSingle("Projectile Arc Color Mode", CFG::Visuals_Draw_Projectile_Arc_Color_Mode,
				{
					{ "Custom", 0 },
					{ "Rainbow", 1 }
				});

				SelectSingle("Movement Path Style", CFG::Visuals_Draw_Movement_Path_Style,
				{
					{ "Disabled", 0 },
					{ "Line", 1 },
					{ "Dashed Line", 2 },
					{ "Alt Line", 3 }
				});
			}
			GroupBoxEnd();

			// Column 2
			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("View Model", 150);
			{
				CheckBox("Active", CFG::Visuals_ViewModel_Active);
				CheckBox("Sway", CFG::Visuals_ViewModel_Sway);
				SliderFloat("Sway Scale", CFG::Visuals_ViewModel_Sway_Scale, 0.1f, 1.0f, 0.1f, "%.1f");
				SliderFloat("Offset Forward", CFG::Visuals_ViewModel_Offset_Forward, -50.00f, 50.0f, 1.0f, "%.0f");
				SliderFloat("Offset Right", CFG::Visuals_ViewModel_Offset_Right, -50.0f, 50.0f, 1.0f, "%.0f");
				SliderFloat("Offset Up", CFG::Visuals_ViewModel_Offset_Up, -50.0f, 50.0f, 1.0f, "%.0f");
			}
			GroupBoxEnd();

			GroupBoxStart("Thirdperson", 150);
			{
				CheckBox("Active", CFG::Visuals_Thirdperson_Active);
				InputKey("Toggle Key", CFG::Visuals_Thirdperson_Key);
				SliderFloat("Offset Forward", CFG::Visuals_Thirdperson_Offset_Forward, 10.0f, 200.0f, 1.0f, "%.0f");
				SliderFloat("Offset Right", CFG::Visuals_Thirdperson_Offset_Right, -50.0f, 50.0f, 1.0f, "%.0f");
				SliderFloat("Offset Up", CFG::Visuals_Thirdperson_Offset_Up, -50.0f, 50.0f, 1.0f, "%.0f");
			}
			GroupBoxEnd();

			// Column 3
			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Spy Camera", 150);
			{
				CheckBox("Active", CFG::Visuals_SpyCamera_Active);
				SliderFloat("Background Alpha", CFG::Visuals_SpyCamera_Background_Alpha, 0.1f, 1.0f, 0.1f, "%.1f");
				SliderInt("Camera Width", CFG::Visuals_SpyCamera_Pos_W, 100, 600, 10);
				SliderInt("Camera Height", CFG::Visuals_SpyCamera_Pos_H, 100, 600, 10);
				SliderFloat("Camera FOV", CFG::Visuals_SpyCamera_FOV, 70.0f, 170.0f, 1.0f, "%.0f");
			}
			GroupBoxEnd();

			GroupBoxStart("Paint", 150);
			{
				CheckBox("Active", CFG::Visuals_Paint_Active);
				InputKey("Key", CFG::Visuals_Paint_Key);
				InputKey("Erase Key", CFG::Visuals_Paint_Erase_Key);
				const char *pszFmt = CFG::Visuals_Paint_LifeTime <= 0.0f ? "inf" : "%.0fs";
				SliderFloat("Life Time", CFG::Visuals_Paint_LifeTime, 0.0f, 10.0f, 1.0f, pszFmt);
				SliderInt("Bloom Amount", CFG::Visuals_Paint_Bloom_Amount, 3, 10, 1);
			}
			GroupBoxEnd();
		}

		if (VisualsTab == EVisualsTabs::EFFECTS)
		{
			anchor_x = m_nCursorX;
			anchor_y = m_nCursorY;

			// Column 1
			GroupBoxStart("World", 150);
			{
				CheckBox("Flat Textures", CFG::Visuals_Flat_Textures);
				CheckBox("Disable Fog", CFG::Visuals_Remove_Fog);
				CheckBox("Disable Sky Fog", CFG::Visuals_Remove_Sky_Fog);
				CheckBox("Distance Prop Alpha", CFG::Visuals_Distance_Prop_Alpha);
				CheckBox("Don't Modulate Sky", CFG::Visuals_World_Modulation_No_Sky_Change);

				SelectSingle("World Modulation Mode", CFG::Visuals_World_Modulation_Mode,
				{
					{ "Night Mode", 0 },
					{ "Custom Color", 1 }
				});

				SliderFloat("Night Mode", CFG::Visuals_Night_Mode, 0.0f, 100.0f, 1.0f, "%.0f");

				SelectSingle("Particles Mode", CFG::Visuals_Particles_Mode, {
					{ "Original", 0 },
					{ "Custom Color", 1 },
					{ "Rainbow", 2 }
				});

				SliderFloat("Particles Rainbow Rate", CFG::Visuals_Particles_Rainbow_Rate, 1.0f, 10.0f, 1.0f, "%.0f");

				ColorPicker("Particles", CFG::Color_Particles);
				ColorPicker("World Modulation", CFG::Color_World);
				ColorPicker("Sky Modulation", CFG::Color_Sky);
				ColorPicker("Prop Modulation", CFG::Color_Props);
			}
			GroupBoxEnd();

			GroupBoxStart("Post Processing", 150);
			{
				CheckBox("Bloom", CFG::Visuals_Bloom);
				SliderFloat("Bloom Scale", CFG::Visuals_Bloom_Scale, 0.1f, 5.0f, 0.1f, "%.1f");
				CheckBox("Motion Blur", CFG::Visuals_MotionBlur);
				SliderFloat("Blur Strength", CFG::Visuals_MotionBlur_Strength, 0.1f, 3.0f, 0.1f, "%.1f");
			}
			GroupBoxEnd();

			// Column 2
			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Ragdolls", 150);
			{
				CheckBox("Active", CFG::Visuals_Ragdolls_Active);
				CheckBox("No Gib", CFG::Visuals_Ragdolls_No_Gib);
				CheckBox("No Death Animation", CFG::Visuals_Ragdolls_No_Death_Anim);

				SelectSingle("Effect", CFG::Visuals_Ragdolls_Effect, {
					{ "Default", 0 },
					{ "Burning", 1 },
					{ "Electrocuted", 2 },
					{ "Ash", 3 },
					{ "Gold", 4 },
					{ "Ice", 5 },
					{ "Dissolve", 6 },
					{ "Random", 7 }
					});

				SliderFloat("Force Multiplier", CFG::Visuals_Ragdolls_Force_Mult, 0.0f, 5.0f, 1.0f, "%.0f");
			}
			GroupBoxEnd();

			GroupBoxStart("Beams", 150);
			{
				CheckBox("Active", CFG::Visuals_Beams_Active);
				SliderFloat("Life Time", CFG::Visuals_Beams_LifeTime, 0.1f, 5.0f, 0.1f, "%.1fs");

				ColorPicker("Beams Color", CFG::Color_Beams);
			}
			GroupBoxEnd();

			GroupBoxStart("3D Hitmarkers", 150);
			{
				CheckBox("Active", CFG::Visuals_Hitmarker_Active);
				SliderFloat("Life Time", CFG::Visuals_Hitmarker_LifeTime, 0.1f, 5.0f, 0.1f, "%.1fs");

				ColorPicker("Hitmarker Color", CFG::Color_Hitmarker);
			}
			GroupBoxEnd();
		}

		if (VisualsTab == EVisualsTabs::UTILITY)
		{
			anchor_x = m_nCursorX;
			anchor_y = m_nCursorY;

			GroupBoxStart("Performance", 150);
			{
				CheckBox("Disable Detail Props", CFG::Visuals_Disable_Detail_Props);
				CheckBox("Disable Ragdolls", CFG::Visuals_Disable_Ragdolls);
				CheckBox("Disable Wearables", CFG::Visuals_Disable_Wearables);
				CheckBox("Disable Post Processing", CFG::Visuals_Disable_Post_Processing);
				CheckBox("Disable Dropped Weapons", CFG::Visuals_Disable_Dropped_Weapons);
				CheckBox("Use Simple Models", CFG::Visuals_Simple_Models);
			}
			GroupBoxEnd();

			GroupBoxStart("Chat", 150);
			{
				CheckBox("Teammate Votes", CFG::Visuals_Chat_Teammate_Votes);
				CheckBox("Enemy Votes", CFG::Visuals_Chat_Enemy_Votes);
				CheckBox("Player List Info", CFG::Visuals_Chat_Player_List_Info);
				CheckBox("Name Tags", CFG::Visuals_Chat_Name_Tags);
				CheckBox("Damage Notifications", CFG::Visuals_Damage_Notifications);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Spy Warning", 150);
			{
				CheckBox("Active", CFG::Viuals_SpyWarning_Active);
				CheckBox("Announce", CFG::Viuals_SpyWarning_Announce);

				multiselect("Ignore", SpyWarningIgnore, {
					{ "Cloaked", CFG::Viuals_SpyWarning_Ignore_Cloaked },
					{ "Friends", CFG::Viuals_SpyWarning_Ignore_Friends },
					{ "Invisible", CFG::Viuals_SpyWarning_Ignore_Invisible }
				});
			}
			GroupBoxEnd();
		}


	}

	if (MainTab == EMainTabs::LEGIT)
	{
		m_nCursorX += CFG::Menu_Spacing_X;

		int anchor_x = m_nCursorX;
		int anchor_y = m_nCursorY;

		// Class sub-tabs
		static int nSelectedClass = 0;
		const char* classes[] = { "Scout", "Sniper", "Soldier", "Demo", "Medic", "Heavy", "Pyro", "Spy", "Engi" };

		static float s_flLegitbotClassTabCurrentX = -1.0f;
		static float s_flLegitbotClassTabCurrentW = 0.0f;
		float flLegitbotClassTabTargetX = 0.0f;
		float flLegitbotClassTabTargetW = 0.0f;

		static float s_flLegitbotClassSlideProgress = 1.0f;
		static int s_nPrevLegitbotClass = nSelectedClass;

		if (nSelectedClass != s_nPrevLegitbotClass)
		{
			s_flLegitbotClassSlideProgress = 0.0f;
			s_nPrevLegitbotClass = nSelectedClass;
		}

		s_flLegitbotClassSlideProgress += (1.0f - s_flLegitbotClassSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		if (s_flLegitbotClassSlideProgress > 0.999f)
			s_flLegitbotClassSlideProgress = 1.0f;

		int nLegitbotClassContentOffsetX = static_cast<int>((1.0f - s_flLegitbotClassSlideProgress) * 20.0f);
		
		for (int i = 0; i < 9; i++)
		{
			m_nCursorY = anchor_y;
			if (nSelectedClass == i) flLegitbotClassTabTargetX = static_cast<float>(m_nCursorX);
			if (Button(classes[i], nSelectedClass == i))
				nSelectedClass = i;
			if (nSelectedClass == i) flLegitbotClassTabTargetW = static_cast<float>(m_nLastButtonW);
			m_nCursorX += m_nLastButtonW + 5;
		}

		H::Draw->Line(
			anchor_x - 5,
			anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
			CFG::Menu_Pos_X + CFG::Menu_Width - 1,
			anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
			Color_t{ 25, 25, 25, 255 }
		);

		if (s_flLegitbotClassTabCurrentX < 0.0f)
		{
			s_flLegitbotClassTabCurrentX = flLegitbotClassTabTargetX;
			s_flLegitbotClassTabCurrentW = flLegitbotClassTabTargetW;
		}
		else
		{
			s_flLegitbotClassTabCurrentX += (flLegitbotClassTabTargetX - s_flLegitbotClassTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			s_flLegitbotClassTabCurrentW += (flLegitbotClassTabTargetW - s_flLegitbotClassTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		}

		H::Draw->Line(
			static_cast<int>(s_flLegitbotClassTabCurrentX),
			anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
			static_cast<int>(s_flLegitbotClassTabCurrentX + s_flLegitbotClassTabCurrentW),
			anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 5,
			CFG::Menu_Accent_Primary
		);
		
		m_nCursorX = anchor_x + nLegitbotClassContentOffsetX;
		m_nCursorY = anchor_y + H::Fonts->Get(EFonts::Menu).m_nTall + 10;
		
		int content_y = m_nCursorY;

#define SHOW_LEGITBOT_AIM_CONTROLS(className, isSniperOrDemo) \
			CheckBox("Active", CFG::LegitBot_##className##_Active); \
			SelectSingle("Hitbox", CFG::LegitBot_##className##_Hitbox, { { "Head", 0 }, { "Body", 1 }, { "Auto", 2 } }); \
			SliderFloat("Field of View", CFG::LegitBot_##className##_FOV, 1.0f, 30.0f, 0.5f, "%.1f"); \
			SliderFloat("Reaction Time", CFG::LegitBot_##className##_ReactionTime, 0.0f, 1.0f, 0.05f, "%.2fs"); \
			SliderFloat("Smoothing X", CFG::LegitBot_##className##_Smoothing_X, 1.0f, 50.0f, 0.5f, "%.1f"); \
			SliderFloat("Smoothing Y", CFG::LegitBot_##className##_Smoothing_Y, 1.0f, 50.0f, 0.5f, "%.1f"); \
			SliderFloat("Jitter", CFG::LegitBot_##className##_Jitter, 0.0f, 5.0f, 0.1f, "%.1f"); \
			CheckBox("Auto Shoot", CFG::LegitBot_##className##_AutoShoot); \
			CheckBox("Ignore Invisible", CFG::LegitBot_##className##_IgnoreInvisible); \
			CheckBox("Backtrack", CFG::LegitBot_##className##_Backtrack); \
			SliderFloat("Backtrack Time", CFG::LegitBot_##className##_Backtrack_Time, 0.0f, 700.0f, 10.0f, "%.0fms"); \
			if constexpr (isSniperOrDemo) { \
				CheckBox("Auto Charge", CFG::LegitBot_##className##_AutoCharge); \
			}

#define SHOW_LEGITBOT_TRIGGER_CONTROLS(className) \
			CheckBox("Active", CFG::LegitBot_##className##_Triggerbot); \
			SliderFloat("Delay", CFG::LegitBot_##className##_Triggerbot_Delay, 0.0f, 1.0f, 0.05f, "%.2fs");

		GroupBoxStart("Aimbot", 150);
		{
			switch (nSelectedClass)
			{
				case 0: SHOW_LEGITBOT_AIM_CONTROLS(Scout, false); break;
				case 1: SHOW_LEGITBOT_AIM_CONTROLS(Sniper, true); break;
				case 2: SHOW_LEGITBOT_AIM_CONTROLS(Soldier, false); break;
				case 3: SHOW_LEGITBOT_AIM_CONTROLS(Demoman, true); break;
				case 4: SHOW_LEGITBOT_AIM_CONTROLS(Medic, false); break;
				case 5: SHOW_LEGITBOT_AIM_CONTROLS(Heavy, false); break;
				case 6: SHOW_LEGITBOT_AIM_CONTROLS(Pyro, false); break;
				case 7: SHOW_LEGITBOT_AIM_CONTROLS(Spy, false); break;
				case 8: SHOW_LEGITBOT_AIM_CONTROLS(Engineer, false); break;
			}
		}
		GroupBoxEnd();

		m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
		m_nCursorY = content_y;

		GroupBoxStart("Triggerbot", 150);
		{
			InputKey("Key", CFG::LegitBot_Triggerbot_Key);
			
			switch (nSelectedClass)
			{
				case 0: SHOW_LEGITBOT_TRIGGER_CONTROLS(Scout); break;
				case 1: SHOW_LEGITBOT_TRIGGER_CONTROLS(Sniper); break;
				case 2: SHOW_LEGITBOT_TRIGGER_CONTROLS(Soldier); break;
				case 3: SHOW_LEGITBOT_TRIGGER_CONTROLS(Demoman); break;
				case 4: SHOW_LEGITBOT_TRIGGER_CONTROLS(Medic); break;
				case 5: SHOW_LEGITBOT_TRIGGER_CONTROLS(Heavy); break;
				case 6: SHOW_LEGITBOT_TRIGGER_CONTROLS(Pyro); break;
				case 7: SHOW_LEGITBOT_TRIGGER_CONTROLS(Spy); break;
				case 8: SHOW_LEGITBOT_TRIGGER_CONTROLS(Engineer); break;
			}
		}
		GroupBoxEnd();

#undef SHOW_LEGITBOT_AIM_CONTROLS
#undef SHOW_LEGITBOT_TRIGGER_CONTROLS
	}

	if (MainTab == EMainTabs::MISC)
	{
		int sub_anchor_x = m_nCursorX;
		int sub_anchor_y = m_nCursorY;

		static float s_flMiscTabCurrentX = -1.0f;
		static float s_flMiscTabCurrentW = 0.0f;
		float flMiscTabTargetX = 0.0f;
		float flMiscTabTargetW = 0.0f;

		// Content Slide Animation for Misc Subtabs
		static float s_flMiscSlideProgress = 1.0f;
		static EMiscTabs s_PrevMiscTab = MiscTab;

		if (MiscTab != s_PrevMiscTab)
		{
			s_flMiscSlideProgress = 0.0f;
			s_PrevMiscTab = MiscTab;
		}

		s_flMiscSlideProgress += (1.0f - s_flMiscSlideProgress) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		if (s_flMiscSlideProgress > 0.999f)
			s_flMiscSlideProgress = 1.0f;

		int nMiscContentOffsetX = static_cast<int>((1.0f - s_flMiscSlideProgress) * 30.0f);

		// General Tab
		if (MiscTab == EMiscTabs::GENERAL) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("General", MiscTab == EMiscTabs::GENERAL))
			MiscTab = EMiscTabs::GENERAL;
		if (MiscTab == EMiscTabs::GENERAL) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Movement Tab
		if (MiscTab == EMiscTabs::MOVEMENT) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Movement", MiscTab == EMiscTabs::MOVEMENT))
			MiscTab = EMiscTabs::MOVEMENT;
		if (MiscTab == EMiscTabs::MOVEMENT) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Exploits Tab
		if (MiscTab == EMiscTabs::EXPLOITS) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Exploits", MiscTab == EMiscTabs::EXPLOITS))
			MiscTab = EMiscTabs::EXPLOITS;
		if (MiscTab == EMiscTabs::EXPLOITS) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Players Tab
		if (MiscTab == EMiscTabs::PLAYERS) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Players", MiscTab == EMiscTabs::PLAYERS))
			MiscTab = EMiscTabs::PLAYERS;
		if (MiscTab == EMiscTabs::PLAYERS) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Skins Tab
		if (MiscTab == EMiscTabs::SKINS) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Skins", MiscTab == EMiscTabs::SKINS))
			MiscTab = EMiscTabs::SKINS;
		if (MiscTab == EMiscTabs::SKINS) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Recorder Tab
		if (MiscTab == EMiscTabs::RECORDER) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Recorder", MiscTab == EMiscTabs::RECORDER))
			MiscTab = EMiscTabs::RECORDER;
		if (MiscTab == EMiscTabs::RECORDER) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
		m_nCursorY = sub_anchor_y;

		// Theme Tab
		if (MiscTab == EMiscTabs::THEME) flMiscTabTargetX = static_cast<float>(m_nCursorX);
		if (Button("Theme", MiscTab == EMiscTabs::THEME))
			MiscTab = EMiscTabs::THEME;
		if (MiscTab == EMiscTabs::THEME) flMiscTabTargetW = static_cast<float>(m_nLastButtonW);

		H::Draw->Line(
			sub_anchor_x - CFG::Menu_Spacing_X,
			m_nCursorY,
			CFG::Menu_Pos_X + CFG::Menu_Width - 1,
			m_nCursorY,
			Color_t{ 25, 25, 25, 255 } // Sharp dark divider line
		);

		if (s_flMiscTabCurrentX < 0.0f)
		{
			s_flMiscTabCurrentX = flMiscTabTargetX;
			s_flMiscTabCurrentW = flMiscTabTargetW;
		}
		else
		{
			s_flMiscTabCurrentX += (flMiscTabTargetX - s_flMiscTabCurrentX) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
			s_flMiscTabCurrentW += (flMiscTabTargetW - s_flMiscTabCurrentW) * std::clamp(flAnimSpeed, 0.0f, 1.0f);
		}

		H::Draw->Line(
			static_cast<int>(s_flMiscTabCurrentX),
			m_nCursorY,
			static_cast<int>(s_flMiscTabCurrentX + s_flMiscTabCurrentW),
			m_nCursorY,
			CFG::Menu_Accent_Primary
		);

		m_nCursorX = sub_anchor_x + CFG::Menu_Spacing_X + nMiscContentOffsetX;
		m_nCursorY += CFG::Menu_Spacing_Y;

		if (MiscTab == EMiscTabs::GENERAL)
		{
			int anchor_x = m_nCursorX;
			int anchor_y = m_nCursorY;

			GroupBoxStart("Misc", 160);
			{
				CheckBox("Bunnyhop", CFG::Misc_Bunnyhop);
				CheckBox("Choke on Bunnyhop", CFG::Misc_Choke_On_Bhop);
				CheckBox("Bypass sv_pure", CFG::Misc_Pure_Bypass);
				CheckBox("Noise Maker Spam", CFG::Misc_NoiseMaker_Spam);
				CheckBox("No Push", CFG::Misc_No_Push);
				CheckBox("Giant Weapon Sounds", CFG::Misc_MVM_Giant_Weapon_Sounds);
				CheckBox("Equip Region Unlock", CFG::Misc_Equip_Region_Unlock);
				CheckBox("Fast Stop", CFG::Misc_Fast_Stop);
				CheckBox("Anti Server Angle Change", CFG::Misc_Prevent_Server_Angle_Change);
				CheckBox("Resolver", CFG::Resolver_Active);
				if (CheckBox("Ateris Mode", CFG::Misc_Ateris_Mode) && CFG::Misc_Ateris_Mode)
				{
					CFG::Misc_Rijin_Mode = false;
					CFG::Misc_Cowboy_Mode = false;
				}
				if (CheckBox("Rijin Mode", CFG::Misc_Rijin_Mode) && CFG::Misc_Rijin_Mode)
				{
					CFG::Misc_Ateris_Mode = false;
					CFG::Misc_Cowboy_Mode = false;
				}
				if (CheckBox("Cowboy Mode", CFG::Misc_Cowboy_Mode) && CFG::Misc_Cowboy_Mode)
				{
					CFG::Misc_Ateris_Mode = false;
					CFG::Misc_Rijin_Mode = false;
				}

				if (Button("Unlock CVars"))
				{
					auto iter = ICvar::Iterator(I::CVar);
					for (iter.SetFirst(); iter.IsValid(); iter.Next())
					{
						auto cmd = iter.Get();
						if (!cmd) continue;
						if (cmd->m_nFlags & FCVAR_DEVELOPMENTONLY) cmd->m_nFlags &= ~FCVAR_DEVELOPMENTONLY;
						if (cmd->m_nFlags & FCVAR_HIDDEN) cmd->m_nFlags &= ~FCVAR_HIDDEN;
						if (cmd->m_nFlags & FCVAR_PROTECTED) cmd->m_nFlags &= ~FCVAR_PROTECTED;
						if (cmd->m_nFlags & FCVAR_CHEAT) cmd->m_nFlags &= ~FCVAR_CHEAT;
					}
				}
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Game", 160);
			{
				CheckBox("Network Fix", CFG::Misc_Ping_Reducer);
				CheckBox("Prediction Error Jitter Fix", CFG::Misc_Pred_Error_Jitter_Fix);
				CheckBox("ComputeLightingOrigin Fix", CFG::Misc_ComputeLightingOrigin_Fix);
				CheckBox("SetupBones Optimization", CFG::Misc_SetupBones_Optimization);
			}
			GroupBoxEnd();

			GroupBoxStart("Mann vs. Machine", 160);
			{
				InputKey("Instant Respawn", CFG::Misc_MVM_Instant_Respawn_Key);
				CheckBox("Instant Revive", CFG::Misc_MVM_Instant_Revive);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Chat", 160);
			{
				CheckBox("Medieval", CFG::Misc_Chat_Medieval);
				CheckBox("OwO-ify", CFG::Misc_Chat_Owoify);
				CheckBox("Chat Spammer", CFG::Misc_Chat_Spammer);
				SliderFloat("Spam Interval", CFG::Misc_Chat_Spammer_Interval, 0.5f, 10.0f, 0.5f, "%.1fs");
			}
			GroupBoxEnd();
		}

		if (MiscTab == EMiscTabs::MOVEMENT)
		{
			int anchor_x = m_nCursorX;
			int anchor_y = m_nCursorY;

			GroupBoxStart("Auto", 160);
			{
				CheckBox("Auto Disguise", CFG::Misc_Auto_Disguise);
				CheckBox("Auto Vaccinator", CFG::AutoVaccinator_Active);
				SelectSingle("Auto Vaccinator Pop", CFG::AutoVaccinator_Pop, {
					{ "Everyone", 0 },
					{ "Friends Only", 1 }
				});
				CheckBox("Auto Strafe", CFG::Misc_Auto_Strafe);
				SliderFloat("Auto Strafe Turn Scale", CFG::Misc_Auto_Strafe_Turn_Scale, 0.0f, 1.0f, 0.1f, "%.1f");
				InputKey("Auto RJ Key", CFG::Misc_Auto_Rocket_Jump_Key);
				InputKey("Auto AP Key", CFG::Misc_Auto_Air_Pogo_Key);
				InputKey("Auto Heal Key", CFG::Misc_Auto_Medigun_Key);
				InputKey("Undo Glue Key", CFG::Misc_Movement_Lock_Key);
				InputKey("Edge Jump Key", CFG::Misc_Edge_Jump_Key);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Taunt", 160);
			{
				CheckBox("Taunt Slide", CFG::Misc_Taunt_Slide);
				CheckBox("Taunt Control", CFG::Misc_Taunt_Slide_Control);
				InputKey("Taunt Spin Key", CFG::Misc_Taunt_Spin_Key);
				SliderFloat("Taunt Spin Speed", CFG::Misc_Taunt_Spin_Speed, -50.0f, 50.0f, 1.0f, "%.0f");
				CheckBox("Taunt Spin Sine", CFG::Misc_Taunt_Spin_Sine);
				CheckBox("Fake Taunt", CFG::Misc_Fake_Taunt);
			}
			GroupBoxEnd();
		}

		if (MiscTab == EMiscTabs::EXPLOITS)
		{
			int anchor_x = m_nCursorX;
			int anchor_y = m_nCursorY;

			GroupBoxStart("Shifting", 160);
			{
				InputKey("Recharge Key", CFG::Exploits_Shifting_Recharge_Key);
				InputKey("Rapid Fire Key", CFG::Exploits_RapidFire_Key);
				SliderInt("Rapid Fire Ticks", CFG::Exploits_RapidFire_Ticks, 14, MAX_COMMANDS, 1);
				SliderInt("Rapid Fire Delay Ticks", CFG::Exploits_RapidFire_Min_Ticks_Target_Same, 0, 5, 1);
				CheckBox("Rapid Fire Antiwarp", CFG::Exploits_RapidFire_Antiwarp);
				InputKey("Warp Key", CFG::Exploits_Warp_Key);
				SelectSingle("Warp Mode", CFG::Exploits_Warp_Mode, {
					{ "Slow", 0 },
					{ "Full", 1 }
				});
				SelectSingle("Warp Exploit (for 'Full')", CFG::Exploits_Warp_Exploit, {
					{ "None", 0 },
					{ "Fake Peek", 1 },
					{ "0 Velocity", 2 }
				});
				CheckBox("Draw Indicator", CFG::Exploits_Shifting_Draw_Indicator);
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			GroupBoxStart("Crits", 160);
			{
				InputKey("Key", CFG::Exploits_Crits_Force_Crit_Key);
				InputKey("Melee Key", CFG::Exploits_Crits_Force_Crit_Key_Melee);
				CheckBox("Skip Random Crits", CFG::Exploits_Crits_Skip_Random_Crits);
			}
			GroupBoxEnd();

			GroupBoxStart("Seed Pred", 160);
			{
				CheckBox("Active", CFG::Exploits_SeedPred_Active);
				CheckBox("Draw Indicator", CFG::Exploits_SeedPred_DrawIndicator);
			}
			GroupBoxEnd();
		}

		if (MiscTab == EMiscTabs::THEME)
		{
			int anchor_x = m_nCursorX;
			int anchor_y = m_nCursorY;

			GroupBoxStart("Menu Colors", 160);
			{
				ColorPicker("Accent Primary", CFG::Menu_Accent_Primary);
				ColorPicker("Accent Secondary", CFG::Menu_Accent_Secondary);
				ColorPicker("Background", CFG::Menu_Background);
				CheckBox("Menu Snow", CFG::Menu_Snow);
			}
			GroupBoxEnd();
		}
	}

	if (MainTab == EMainTabs::MISC && MiscTab == EMiscTabs::PLAYERS)
	{
		m_nCursorX += CFG::Menu_Spacing_X;

		if (I::EngineClient->IsConnected())
		{
			std::vector<int> players;
			for (auto n{ 1 }; n < I::EngineClient->GetMaxClients() + 1; n++)
			{
				if (n == I::EngineClient->GetLocalPlayer())
				{
					continue;
				}

				player_info_t player_info{};
				if (!I::EngineClient->GetPlayerInfo(n, &player_info) || player_info.fakeplayer)
				{
					continue;
				}

				players.push_back(n);
			}

			std::sort(players.begin(), players.end(), [](int a, int b) {
				int teamA = 0;
				int teamB = 0;
				if (auto pPR = GetTFPlayerResource())
				{
					teamA = pPR->GetTeam(a);
					teamB = pPR->GetTeam(b);
				}
				if (teamA == teamB)
					return a < b;
				return teamA < teamB;
			});

			for (int n : players)
			{
				player_info_t player_info{};
				if (!I::EngineClient->GetPlayerInfo(n, &player_info))
				{
					continue;
				}

				PlayerPriority custom_info{};

				F::Players->GetInfo(n, custom_info);

				auto bx{ m_nCursorX };
				auto by{ m_nCursorY };

				if (custom_info.Ignored)
				{
					playerListButton(Utils::ConvertUtf8ToWide(player_info.name).c_str(), 150, CFG::Color_Friend, false);
				}

				else if (custom_info.Cheater)
				{
					playerListButton(Utils::ConvertUtf8ToWide(player_info.name).c_str(), 150, CFG::Color_Cheater, false);
				}

				else if (custom_info.RetardLegit)
				{
					playerListButton(Utils::ConvertUtf8ToWide(player_info.name).c_str(), 150, CFG::Color_RetardLegit, false);
				}

				else
				{
					playerListButton(Utils::ConvertUtf8ToWide(player_info.name).c_str(), 150, CFG::Menu_Text_Inactive, false);
				}

				int button_w = 150 + CFG::Menu_Spacing_X * 2;
				int button_h = H::Fonts->Get(EFonts::Menu).m_nTall + CFG::Menu_Spacing_Y - 1;
				if (IsHovered(bx, by, button_w, button_h, nullptr))
				{
					if (H::Input->IsPressed(VK_RBUTTON) && !m_bClickConsumed)
					{
						m_bClickConsumed = true;

						uint64_t steamID64 = static_cast<uint64_t>(player_info.friendsID) + 76561197960265728ULL;
						char url[128];
						snprintf(url, sizeof(url), "https://steamcommunity.com/profiles/%llu", steamID64);
						ShellExecuteA(nullptr, "open", url, nullptr, nullptr, SW_SHOWNORMAL);
					}
				}

				m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
				m_nCursorY = by;

				if (playerListButton(L"ignored", 60, custom_info.Ignored ? CFG::Color_Friend : CFG::Menu_Text_Inactive, true))
				{
					F::Players->Mark(n, { !custom_info.Ignored, false });
				}

				m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
				m_nCursorY = by;

				if (playerListButton(L"cheater", 60, custom_info.Cheater ? CFG::Color_Cheater : CFG::Menu_Text_Inactive, true))
				{
					F::Players->Mark(n, { false, !custom_info.Cheater });
				}

				m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
				m_nCursorY = by;

				if (playerListButton(L"retard legit", 60, custom_info.RetardLegit ? CFG::Color_RetardLegit : CFG::Menu_Text_Inactive, true))
				{
					F::Players->Mark(n, { false, false, !custom_info.RetardLegit });
				}

				m_nCursorX = bx;
				m_nCursorY = by;

				m_nCursorY += H::Fonts->Get(EFonts::Menu).m_nTall + (CFG::Menu_Spacing_Y + 1);
			}
		}
	}

	if (MainTab == EMainTabs::CONFIGS)
	{
		static std::string strSelected = {};
		const auto& configFolder = U::Storage->GetConfigFolder();

		int nCount = 0;

		for (const auto &entry : std::filesystem::directory_iterator(configFolder))
		{
			if (std::string(std::filesystem::path(entry).filename().string()).find(".json") == std::string_view::npos)
				continue;

			nCount++;
		}

		if (nCount < 11)
		{
			std::string strInput = {};

			auto anchor_x{ m_nCursorX };
			auto anchor_y{ m_nCursorY };

			if (InputText("Create New", "Enter a Name:", strInput))
			{
				bool bAlreadyExists = [&]() -> bool
				{
					for (const auto &entry : std::filesystem::directory_iterator(configFolder))
					{
						if (std::string(std::filesystem::path(entry).filename().string()).find(".json") == std::string_view::npos)
							continue;

						if (!std::string(std::filesystem::path(entry).filename().string()).compare(strInput))
							return true;
					}

					return false;
				}();

				if (!bAlreadyExists)
				{
					std::string newFile = strInput + ".json";
					Config::Save(configFolder / newFile);
					g_SkinChanger.Save(configFolder / newFile);
				}
			}
			
			//can't do this nicely after getting rid of std::any..

			/*auto anchor_x2{ anchor_x };

			m_nCursorX = anchor_x + m_nLastButtonW + CFG::Menu_Spacing_X;
			m_nCursorY = anchor_y;

			if (Button("Restore Defaults"))
			{
				for (const auto &var : Config::vecVarPtrs)
				{
					if (var->m_bNoSave)
					{
						continue;
					}

					var->m_Value = var->m_DefaultValue;
				}
			}

			m_nCursorX = anchor_x2;*/
		}

		if (strSelected.empty())
		{
			if (nCount > 0)
			{
				GroupBoxStart("Configs", 150);
				{
					m_nCursorY += CFG::Menu_Spacing_Y;

					for (const auto &entry : std::filesystem::directory_iterator(configFolder))
					{
						if (std::string(std::filesystem::path(entry).filename().string()).find(".json") == std::string_view::npos)
							continue;

						std::string s = entry.path().filename().string();
						s.erase(s.end() - 5, s.end());

						if (Button(s.c_str(), false, ((m_nLastGroupBoxW + 1) - (CFG::Menu_Spacing_X * 6))))
							strSelected = s;
					}
				}
				GroupBoxEnd();
			}
		}

		else
		{
			GroupBoxStart(strSelected.c_str(), 150);
			{
				m_nCursorY += CFG::Menu_Spacing_Y;

				int anchor_y = m_nCursorY;

				if (Button("Load")) {
					std::string fileName = strSelected + ".json";
					Config::Load(configFolder / fileName);
					g_SkinChanger.Load(configFolder / fileName);
					strSelected = {};
				}

				m_nCursorX += 90;
				m_nCursorY = anchor_y;

				if (Button("Update")) {
					std::string fileName = strSelected + ".json";
					Config::Save(configFolder / fileName);
					g_SkinChanger.Save(configFolder / fileName);
					strSelected = {};
				}

				if (Button("Delete")) {
					std::string fileName = strSelected + ".json";
					std::filesystem::remove(configFolder / fileName);
					// Also delete the associated skins file
					std::string skinsFileName = strSelected + "_skins.json";
					std::filesystem::remove(configFolder / skinsFileName);
					strSelected = {};
				}

				if (Button("Cancel"))
					strSelected = {};

				m_nCursorX -= 90;
			}
			GroupBoxEnd();
		}
	}

	if (MainTab == EMainTabs::MISC && MiscTab == EMiscTabs::SKINS)
	{
		m_nCursorX += CFG::Menu_Spacing_X;

		int weaponIndex = g_SkinChanger.GetWeaponIndex();

		if (weaponIndex == -1)
		{
			H::Draw->String(
				H::Fonts->Get(EFonts::Menu),
				m_nCursorX, m_nCursorY,
				CFG::Menu_Text,
				POS_DEFAULT,
				"Please enter a game and hold a weapon to customize it."
			);
		}
		else
		{
			int anchor_x = m_nCursorX;
			int anchor_y = m_nCursorY;

			// COLUMN 1: Weapon Status & Skins Selection
			GroupBoxStart("Weapon Status", 160);
			{
				auto getWeaponName = [](int index) -> std::string
				{
					switch (index)
					{
						case 13: case 200: return "Scattergun";
						case 18: case 205: return "Rocket Launcher";
						case 21: case 208: return "Flame Thrower";
						case 19: case 206: return "Grenade Launcher";
						case 20: case 207: return "Stickybomb Launcher";
						case 15: case 202: return "Minigun";
						case 7: case 197: return "Wrench";
						case 29: case 211: return "MediGun";
						case 14: case 201: return "Sniper Rifle";
						case 16: case 203: return "SMG";
						case 4: case 194: return "Knife";
						case 24: case 210: return "Revolver";
						case 10: case 199: return "Shotgun";
						case 23: case 209: return "Pistol";
						case 0: case 190: return "Bat";
						case 6: case 196: return "Shovel";
						case 2: case 192: return "Fire Axe";
						case 1: case 191: return "Bottle";
						case 8: case 198: return "Bonesaw";
						case 3: case 193: return "Kukri";
						default: return std::format("Weapon #{}", index);
					}
				};

				std::string nameStr = std::format("Holding: {}", getWeaponName(weaponIndex));
				H::Draw->String(
					H::Fonts->Get(EFonts::Menu),
					m_nCursorX, m_nCursorY,
					CFG::Menu_Text,
					POS_DEFAULT,
					nameStr.c_str()
				);
				m_nCursorY += H::Fonts->Get(EFonts::Menu).m_nTall + CFG::Menu_Spacing_Y;

				if (Button("Save Skins"))
				{
					g_SkinChanger.Save();
				}
				if (Button("Load Skins"))
				{
					g_SkinChanger.Load();
				}
			}
			GroupBoxEnd();

			GroupBoxStart("Skins", 160);
			{
				static const std::vector<std::pair<const char*, int>> skinOptions = {
					{ "None", 0 },
					{ "Wrapped Reviver Mk.II", 102 },
					{ "Carpet Bomber Mk.II", 104 },
					{ "Masked Mender Mk.II", 105 },
					{ "Woodland Warrior Mk.II", 106 },
					{ "Forest Fire Mk.II", 109 },
					{ "Backwoods Boomstick Mk.II", 112 },
					{ "Woodsy Widowmaker Mk.II", 113 },
					{ "Night Owl Mk.II", 114 },
					{ "Iron Wood Mk.II", 120 },
					{ "Plaid Potshotter Mk.II", 122 },
					{ "Bovine Blazemaker Mk.II", 130 },
					{ "Civil Servant Mk.II", 139 },
					{ "Smalltown Bringdown Mk.II", 143 },
					{ "Civic Duty Mk.II", 144 },
					{ "Dead Reckoner Mk.II", 151 },
					{ "Autumn Mk.II", 160 },
					{ "Nutcracker Mk.II", 161 },
					{ "Macabre Web Mk.II", 163 },
					{ "Bloom Buffed", 200 },
					{ "Quack Canvassed", 201 },
					{ "Bank Rolled", 202 },
					{ "Merc Stained", 203 },
					{ "Kill Covered", 204 },
					{ "Fire Glazed", 205 },
					{ "Pizza Polished", 206 },
					{ "Bonk Varnished", 207 },
					{ "Star Crossed", 208 },
					{ "Clover Camo'd", 209 },
					{ "Freedom Wrapped", 210 },
					{ "Cardboard Boxed", 211 },
					{ "Dream Piped", 212 },
					{ "Miami Element", 213 },
					{ "Neo Tokyo", 214 },
					{ "Geometrical Teams", 215 },
					{ "Bomber Soul", 217 },
					{ "Uranium", 218 },
					{ "Cabin Fevered", 220 },
					{ "Polar Surprise", 221 },
					{ "Hana", 223 },
					{ "Dovetailed", 224 },
					{ "Cosmic Calamity", 225 },
					{ "Hazard Warning", 226 },
					{ "Mosaic", 228 },
					{ "Jazzy", 230 },
					{ "Alien Tech", 232 },
					{ "Damascus and Mahogany", 234 },
					{ "Skull Study", 235 },
					{ "Haunted Ghosts", 236 },
					{ "Spectral Shimmered", 237 },
					{ "Spirit of Halloween", 238 },
					{ "Horror Holiday", 239 },
					{ "Totally Boned", 240 },
					{ "Electroshocked", 241 },
					{ "Ghost Town", 242 },
					{ "Tumor Toasted", 243 },
					{ "Calavera Canvas", 244 },
					{ "Snow Covered", 245 },
					{ "Frost Ornamented", 246 },
					{ "Smissmas Village", 247 },
					{ "Igloo", 248 },
					{ "Seriously Snowed", 249 },
					{ "Smissmas Camo", 250 },
					{ "Sleighin' Style", 251 },
					{ "Alpine", 252 },
					{ "Gift Wrapped", 253 },
					{ "Winterland Wrapped", 254 },
					{ "Helldriver", 255 },
					{ "Organ-ically Hellraised", 256 },
					{ "Spectrum Splattered", 257 },
					{ "Candy Coated", 258 },
					{ "Pumpkin Pied", 259 },
					{ "Sweet Toothed", 260 },
					{ "Crawlspace Critters", 261 },
					{ "Portal Plastered", 262 },
					{ "Death Deluxe", 263 },
					{ "Raving Dead", 264 },
					{ "Eyestalker", 265 },
					{ "Spider's Cluster", 266 },
					{ "Gourdy Green", 267 },
					{ "Mummified Mimic", 268 },
					{ "Spider Season", 269 },
					{ "Gingerbread Winner", 270 },
					{ "Saccharine Striped", 271 },
					{ "Elfin Enamel", 272 },
					{ "Peppermint Swirl", 273 },
					{ "Snow Globalization", 275 },
					{ "Gifting Wrapping Paper", 276 },
					{ "Snowflake Swirled", 277 },
					{ "Smissmas Spycrabs", 278 },
					{ "Frozen Aurora", 279 },
					{ "Starlight Serenity", 280 },
					{ "Frosty Delivery", 281 },
					{ "Glacial Glazed", 282 },
					{ "Cookie Fortress", 283 },
					{ "Sarsaparilla Sprayed", 284 },
					{ "Swashbuckled", 285 },
					{ "Skull Cracked", 286 },
					{ "Misfortunate", 287 },
					{ "Neon-ween", 289 },
					{ "Simple Spirits", 290 },
					{ "Broken Bones", 291 },
					{ "Potent Poison", 292 },
					{ "Searing Souls", 293 },
					{ "Party Phantoms", 294 },
					{ "Polter-Guised", 295 },
					{ "Kiln and Conquer", 296 },
					{ "Necromanced", 297 },
					{ "Yeti Coated", 300 },
					{ "Park Pigmented", 301 },
					{ "Mannana Peeled", 302 },
					{ "Macaw Masked", 303 },
					{ "Sax Waxed", 304 },
					{ "Anodized Aloha", 305 },
					{ "Bamboo Brushed", 306 },
					{ "Tiger Buffed", 307 },
					{ "Croc Dusted", 308 },
					{ "PiÃ±a Polished", 309 },
					{ "Leopard Printed", 310 },
					{ "Dragon Slayer", 390 },
					{ "Smissmas Sweater", 391 },
					{ "Ghoul Blaster", 400 },
					{ "Cream Corned", 401 },
					{ "Sunriser", 402 },
					{ "Sacred Slayer", 403 },
					{ "Metalized Soul", 404 },
					{ "Bonzo Gnawed", 405 },
					{ "Health and Hell", 406 },
					{ "Health and Hell (Green)", 407 },
					{ "Hypergon", 408 },
					{ "Pumpkin Plastered", 409 },
					{ "Chilly Autumn", 410 },
					{ "Steel Brushed", 411 },
					{ "Secretly Serviced", 412 },
					{ "Sky Stallion", 413 },
					{ "Bomb Carrier", 414 },
					{ "Business Class", 415 },
					{ "Deadly Dragon", 416 },
					{ "Team Serviced", 417 },
					{ "Warborn", 418 },
					{ "Pacific Peacemaker", 419 },
					{ "Mechanized Monster", 420 }
				};

				auto getAttrValue = [&](uint16_t attrIndex, float defaultValue = 0.0f) -> float
				{
					const auto& skin = g_SkinChanger.GetSkinInfo(weaponIndex);
					for (const auto& attr : skin.m_Attributes)
					{
						if (attr.attributeIndex == attrIndex)
						{
							if (attrIndex == attributes::paintkit_proto_def_index)
							{
								return static_cast<float>(StupidFloatToInt(attr.attributeValue));
							}
							return attr.attributeValue;
						}
					}
					return defaultValue;
				};

				// Paint Kit dropdown
				static int skinVal = 0;
				skinVal = static_cast<int>(getAttrValue(attributes::paintkit_proto_def_index, 0.0f));
				int prevSkinVal = skinVal;
				SelectSingle("Paint Kit", skinVal, skinOptions);
				if (skinVal != prevSkinVal)
				{
					if (skinVal == 0)
					{
						g_SkinChanger.RemoveAttribute(weaponIndex, "paintkit_proto_def_index");
					}
					else
					{
						g_SkinChanger.SetAttribute(weaponIndex, "paintkit_proto_def_index", static_cast<float>(skinVal));
					}
				}

				// Wear dropdown
				static const std::vector<std::pair<const char*, int>> wearOptions = {
					{ "Factory New", 0 },
					{ "Minimal Wear", 1 },
					{ "Field-Tested", 2 },
					{ "Well-Worn", 3 },
					{ "Battle Scarred", 4 }
				};

				auto indexToWear = [](int idx) -> float
				{
					switch (idx)
					{
						case 0: return 0.0f;
						case 1: return 0.2f;
						case 2: return 0.4f;
						case 3: return 0.6f;
						case 4: return 0.8f;
						default: return 0.0f;
					}
				};
				auto wearToIndex = [](float wear) -> int
				{
					if (wear <= 0.2f) return 0;
					if (wear <= 0.4f) return 1;
					if (wear <= 0.6f) return 2;
					if (wear <= 0.8f) return 3;
					return 4;
				};

				static int wearIdx = 0;
				wearIdx = wearToIndex(getAttrValue(attributes::set_item_texture_wear, 0.0f));
				int prevWearIdx = wearIdx;
				SelectSingle("Wear", wearIdx, wearOptions);
				if (wearIdx != prevWearIdx)
				{
					g_SkinChanger.SetAttribute(weaponIndex, "set_item_texture_wear", indexToWear(wearIdx));
				}
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			// COLUMN 2: Cosmetic Effects
			GroupBoxStart("Weapon Effects", 160);
			{
				auto getAttrValue = [&](uint16_t attrIndex, float defaultValue = 0.0f) -> float
				{
					const auto& skin = g_SkinChanger.GetSkinInfo(weaponIndex);
					for (const auto& attr : skin.m_Attributes)
					{
						if (attr.attributeIndex == attrIndex)
						{
							return attr.attributeValue;
						}
					}
					return defaultValue;
				};

				static const std::vector<std::pair<const char*, int>> unusualOptions = {
					{ "None", 0 },
					{ "Community Sparkle", 4 },
					{ "Hot", 701 },
					{ "Isotope", 702 },
					{ "Cool", 703 },
					{ "Energy Orb", 704 }
				};

				static const std::vector<std::pair<const char*, int>> tierOptions = {
					{ "None", 0 },
					{ "Basic", 1 },
					{ "Specialized", 2 },
					{ "Professional", 3 }
				};

				static const std::vector<std::pair<const char*, int>> sheenOptions = {
					{ "None", 0 },
					{ "Team shine", 1 },
					{ "Deadly daffodil", 2 },
					{ "Manndarin", 3 },
					{ "Mean green", 4 },
					{ "Agonizing emerald", 5 },
					{ "Villainous violet", 6 },
					{ "Hot rod", 7 }
				};

				static const std::vector<std::pair<const char*, int>> effectOptions = {
					{ "None", 0 },
					{ "Cerebral Discharge", 1 },
					{ "Fire Horns", 2 },
					{ "Flames", 3 },
					{ "Hypno-Beam", 4 },
					{ "Incinerator", 5 },
					{ "Singularity", 6 },
					{ "Tornado", 7 }
				};

				// Each dropdown needs its own static int so SelectSingle can track open/close state by unique address
				static int unusualVal1 = 0;
				unusualVal1 = static_cast<int>(getAttrValue(attributes::set_attached_particle, 0.0f));
				int prevUnusual1 = unusualVal1;
				SelectSingle("Unusual Effect 1", unusualVal1, unusualOptions);
				if (unusualVal1 != prevUnusual1)
				{
					if (unusualVal1 == 0) g_SkinChanger.RemoveAttribute(weaponIndex, "set_attached_particle");
					else g_SkinChanger.SetAttribute(weaponIndex, "set_attached_particle", static_cast<float>(unusualVal1));
				}

				static int unusualVal2 = 0;
				unusualVal2 = static_cast<int>(getAttrValue(attributes::set_attached_particle_static, 0.0f));
				int prevUnusual2 = unusualVal2;
				SelectSingle("Unusual Effect 2", unusualVal2, unusualOptions);
				if (unusualVal2 != prevUnusual2)
				{
					if (unusualVal2 == 0) g_SkinChanger.RemoveAttribute(weaponIndex, "set_attached_particle_static");
					else g_SkinChanger.SetAttribute(weaponIndex, "set_attached_particle_static", static_cast<float>(unusualVal2));
				}

				static int tierVal = 0;
				tierVal = static_cast<int>(getAttrValue(attributes::killstreak_tier, 0.0f));
				int prevTier = tierVal;
				SelectSingle("Killstreak Tier", tierVal, tierOptions);
				if (tierVal != prevTier)
				{
					if (tierVal == 0) g_SkinChanger.RemoveAttribute(weaponIndex, "killstreak_tier");
					else g_SkinChanger.SetAttribute(weaponIndex, "killstreak_tier", static_cast<float>(tierVal));
				}

				static int sheenVal = 0;
				sheenVal = static_cast<int>(getAttrValue(attributes::killstreak_idleeffect, 0.0f));
				int prevSheen = sheenVal;
				SelectSingle("Killstreak Sheen", sheenVal, sheenOptions);
				if (sheenVal != prevSheen)
				{
					if (sheenVal == 0) g_SkinChanger.RemoveAttribute(weaponIndex, "killstreak_idleeffect");
					else g_SkinChanger.SetAttribute(weaponIndex, "killstreak_idleeffect", static_cast<float>(sheenVal));
				}

				static int effectVal = 0;
				effectVal = static_cast<int>(getAttrValue(attributes::killstreak_effect, 0.0f));
				int prevEffect = effectVal;
				SelectSingle("Killstreak Effect", effectVal, effectOptions);
				if (effectVal != prevEffect)
				{
					if (effectVal == 0) g_SkinChanger.RemoveAttribute(weaponIndex, "killstreak_effect");
					else g_SkinChanger.SetAttribute(weaponIndex, "killstreak_effect", static_cast<float>(effectVal));
				}
			}
			GroupBoxEnd();

			m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
			m_nCursorY = anchor_y;

			// COLUMN 3: Weapon Attributes
			GroupBoxStart("Weapon Attributes", 160);
			{
				auto hasAttr = [&](uint16_t attrIndex) -> bool
				{
					const auto& skin = g_SkinChanger.GetSkinInfo(weaponIndex);
					for (const auto& attr : skin.m_Attributes)
					{
						if (attr.attributeIndex == attrIndex)
							return true;
					}
					return false;
				};

				auto handleCheckbox = [&](const char* label, uint16_t attrIndex, const char* attrStr)
				{
					bool val = hasAttr(attrIndex);
					if (CheckBox(label, val))
					{
						if (val)
						{
							g_SkinChanger.SetAttribute(weaponIndex, attrStr, 1.0f);
						}
						else
						{
							g_SkinChanger.RemoveAttribute(weaponIndex, attrStr);
						}
					}
				};

				handleCheckbox("Festivized", attributes::is_festivized, "is_festivized");
				handleCheckbox("Australium", attributes::is_australium_item, "is_australium_item");
				handleCheckbox("Paintkit Team Coloured", attributes::has_team_color_paintkit, "has_team_color_paintkit");
				handleCheckbox("Can Inspect", attributes::weapon_allow_inspect, "weapon_allow_inspect");
				handleCheckbox("Pumpkin Bombs", attributes::halloween_pumpkin_explosions, "halloween_pumpkin_explosions");
				handleCheckbox("Halloween Flames", attributes::halloween_green_flames, "halloween_green_flames");
				handleCheckbox("Voices Below", attributes::halloween_voice_modulation, "halloween_voice_modulation");
				handleCheckbox("Jingle Footsteps", attributes::add_jingle_to_footsteps, "add_jingle_to_footsteps");
			}
			GroupBoxEnd();
		}
	}

	if (MainTab == EMainTabs::MISC && MiscTab == EMiscTabs::RECORDER)
	{
		m_nCursorX += CFG::Menu_Spacing_X;
		auto anchor_y = m_nCursorY;

		GroupBoxStart("Settings", 185);
		{
			CheckBox("Active", CFG::MovementRecorder_Active);
			InputKey("Record Key", CFG::MovementRecorder_Record_Key);
			InputKey("Replay Key", CFG::MovementRecorder_Replay_Key);
			ColorPicker("Start Marker Color", CFG::Color_MovementRecorder_Start);
		}
		GroupBoxEnd();

		m_nCursorX += m_nLastGroupBoxW + (CFG::Menu_Spacing_X * 2);
		m_nCursorY = anchor_y;

		GroupBoxStart("Recordings", 230);
		{
			F::MovementRecorder->RefreshRecordings();

			for (const auto& recordName : F::MovementRecorder->m_RecordingsList)
			{
				auto bx = m_nCursorX;
				auto by = m_nCursorY;

				bool bIsSelected = (F::MovementRecorder->m_strSelectedRecording == recordName);
				Color_t color = bIsSelected ? CFG::Color_Friend : CFG::Menu_Text_Inactive;

				if (playerListButton(Utils::ConvertUtf8ToWide(recordName).c_str(), 140, color, false))
				{
					F::MovementRecorder->LoadRecording(recordName);
				}

				m_nCursorX += m_nLastButtonW + CFG::Menu_Spacing_X;
				m_nCursorY = by;

				if (playerListButton(L"Delete", 50, CFG::Menu_Text_Inactive, true))
				{
					F::MovementRecorder->DeleteRecording(recordName);
				}

				m_nCursorX = bx;
				m_nCursorY = by;
				m_nCursorY += H::Fonts->Get(EFonts::Menu).m_nTall + (CFG::Menu_Spacing_Y + 1);
			}

			if (!F::MovementRecorder->m_strSelectedRecording.empty())
			{
				m_nCursorY += CFG::Menu_Spacing_Y * 2;
				static std::string strRenameName = "";
				if (InputText("Rename Selected", "Enter New Name:", strRenameName))
				{
					if (!strRenameName.empty())
					{
						F::MovementRecorder->RenameRecording(F::MovementRecorder->m_strSelectedRecording, strRenameName);
						strRenameName.clear();
					}
				}
			}
		}
		GroupBoxEnd();
	}
}

void CMenu::Snow()
{
	struct SnowFlake_t
	{
		float m_flPosX = 0.0f;
		float m_flPosY = 0.0f;
		float m_flFallSpeed = 0.0f;
		float m_flDriftXSpeed = 0.0f;
		byte m_nAlpha{ 0 };
		int m_nSize{};
	};

	static std::vector<SnowFlake_t> vecSnowFlakes = {};

	if (!CFG::Menu_Snow)
	{
		if (!vecSnowFlakes.empty())
		{
			vecSnowFlakes.clear();
		}

		return;
	}

	auto GenerateSnowFlake = [](bool bFirstTime = false)
	{
		SnowFlake_t Out = {};

		Out.m_flPosX = static_cast<float>(Utils::RandInt(-(H::Draw->GetScreenW() / 2), H::Draw->GetScreenW()));
		Out.m_flPosY = static_cast<float>(Utils::RandInt(bFirstTime ? -(H::Draw->GetScreenH() * 2) : -100, -50));
		Out.m_flFallSpeed = static_cast<float>(Utils::RandInt(100, 200));
		Out.m_flDriftXSpeed = static_cast<float>(Utils::RandInt(10, 70));
		Out.m_nAlpha = static_cast<byte>(Utils::RandInt(5, 255));
		Out.m_nSize = Utils::RandInt(1, 2);

		return Out;
	};

	if (vecSnowFlakes.empty())
	{
		for (int n = 0; n < 1400; n++)
		{
			vecSnowFlakes.push_back(GenerateSnowFlake(true));
		}
	}

	for (auto &SnowFlake : vecSnowFlakes)
	{
		if (SnowFlake.m_flPosY > H::Draw->GetScreenH() + 50)
		{
			SnowFlake = GenerateSnowFlake();

			continue;
		}

		SnowFlake.m_flPosX += SnowFlake.m_flDriftXSpeed * I::GlobalVars->frametime;
		SnowFlake.m_flPosY += SnowFlake.m_flFallSpeed * I::GlobalVars->frametime;

		int nSize = SnowFlake.m_nSize;

		float flEasedAlpha = m_flAlpha * m_flAlpha * (3.0f - 2.0f * m_flAlpha);
		H::Draw->Rect(static_cast<int>(SnowFlake.m_flPosX), static_cast<int>(SnowFlake.m_flPosY), nSize, nSize, { 230, 230, 230, static_cast<byte>(SnowFlake.m_nAlpha * flEasedAlpha) });
	}
}



void CMenu::Indicators()
{
	if (CFG::Misc_Ateris_Mode)
		return;

	auto pLocal = H::Entities->GetLocal();

	int x = 2;
	int tall = H::Fonts->Get(EFonts::ESP_SMALL).m_nTall;
	int numitems = (pLocal && GetTFPlayerResource()) ? 3 : 2;
	int y = H::Draw->GetScreenH() - ((numitems * tall) + 2);
	int offset = 0;
	Color_t clr = { 200, 200, 200, 255 };

	H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), x, y + (offset++ * tall), clr, POS_DEFAULT, "fps %d", static_cast<int>(1.0f / I::GlobalVars->absoluteframetime));

	if (auto pPR = GetTFPlayerResource())
	{
		if (pLocal)
		{
			H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), x, y + (offset++ * tall), clr, POS_DEFAULT, "ping %d", pPR->GetPing(pLocal->entindex()));
		}
	}

	//H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), x, y + (offset++ * tall), clr, POS_DEFAULT, "choked %d", I::ClientState->chokedcommands);
	H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), x, y + (offset++ * tall), clr, POS_DEFAULT, "build %hs", __DATE__/* " " __TIME__*/);
}

void CMenu::Run()
{
	if (CFG::Misc_Clean_Screenshot && I::EngineClient->IsTakingScreenshot())
	{
		return;
	}

	if (!H::Input->IsGameFocused() && m_bOpen) {
		m_bMenuOpenTarget = false;
		m_flAlpha = 0.0f;
		m_bOpen = false;
		I::MatSystemSurface->SetCursorAlwaysVisible(false);
		return;
	}

	if (!m_pGradient)
	{
		m_pGradient = std::make_unique<Color_t[]>(200 * 200);

		float hue = 0.0f, sat = 0.99f, lum = 1.0f;

		for (int i = 0; i < 200; i++)
		{
			for (int j = 0; j < 200; j++)
			{
				*reinterpret_cast<Color_t *>(m_pGradient.get() + j + i * 200) = ColorUtils::HSLToRGB(hue, sat, lum);
				hue += 1.0f / 200.0f;
			}

			lum -= 1.0f / 200.0f;
			hue = 0.0f;
		}

		m_nColorPickerTextureId = I::MatSystemSurface->CreateNewTextureID(true);
		I::MatSystemSurface->DrawSetTextureRGBAEx(m_nColorPickerTextureId, reinterpret_cast<const unsigned char *>(m_pGradient.get()), 200, 200, IMAGE_FORMAT_RGBA8888);
	}

	if (H::Input->IsPressed(VK_INSERT) || H::Input->IsPressed(VK_F3))
	{
		m_bMenuOpenTarget = !m_bMenuOpenTarget;
		if (m_bMenuOpenTarget)
		{
			m_bOpen = true;
			I::MatSystemSurface->SetCursorAlwaysVisible(true);
		}
	}

	// Update alpha transition using high-precision real-time delta
	static auto lastTime = std::chrono::high_resolution_clock::now();
	auto now = std::chrono::high_resolution_clock::now();
	float flDelta = std::chrono::duration<float>(now - lastTime).count();
	lastTime = now;

	// Clamp delta to prevent erratic jumps during load screens or pauses
	if (flDelta > 0.1f)
		flDelta = 0.1f;

	const float flTarget = m_bMenuOpenTarget ? 1.0f : 0.0f;
	const float flSpeed = 1.0f / 0.08f; // SNAPPY: 0.08 seconds transition speed!

	if (m_flAlpha < flTarget)
	{
		m_flAlpha = std::min(m_flAlpha + flSpeed * flDelta, flTarget);
	}
	else if (m_flAlpha > flTarget)
	{
		m_flAlpha = std::max(m_flAlpha - flSpeed * flDelta, flTarget);
	}

	if (!m_bMenuOpenTarget && m_flAlpha <= 0.0f)
	{
		m_bOpen = false;
		I::MatSystemSurface->SetCursorAlwaysVisible(false);
	}

	Indicators();
	DrawBinds();

	if (m_bOpen)
	{
		if (m_bMenuOpenTarget)
		{
			I::MatSystemSurface->UnlockCursor();
			I::MatSystemSurface->SetCursorAlwaysVisible(true);
		}
		else
		{
			I::MatSystemSurface->SetCursorAlwaysVisible(false);
		}

		m_bClickConsumed = false;

		H::LateRender->Clear();
		
		// Apply premium smoothstep cubic easing for a buttery-smooth organic transition
		float flEasedAlpha = m_flAlpha * m_flAlpha * (3.0f - 2.0f * m_flAlpha);
		
		H::LateRender->SetAlphaScale(flEasedAlpha);
		H::Draw->SetAlphaScale(flEasedAlpha);

		MainWindow();

		H::LateRender->DrawAll();
		H::Draw->SetAlphaScale(1.0f);

		// Custom High-Contrast Premium Cursor
		{
			int mx = H::Input->GetMouseX();
			int my = H::Input->GetMouseY();

			Color_t black = { 0, 0, 0, static_cast<byte>(255 * flEasedAlpha) };
			Color_t white = { 255, 255, 255, static_cast<byte>(255 * flEasedAlpha) };

			// Outlines
			H::Draw->Line(mx, my, mx + 16, my + 10, black);
			H::Draw->Line(mx + 16, my + 10, mx + 9, my + 12, black);
			H::Draw->Line(mx + 9, my + 12, mx + 13, my + 19, black);
			H::Draw->Line(mx + 13, my + 19, mx + 11, my + 20, black);
			H::Draw->Line(mx + 11, my + 20, mx + 7, my + 13, black);
			H::Draw->Line(mx + 7, my + 13, mx, my + 16, black);
			H::Draw->Line(mx, my + 16, mx, my, black);

			// Inner white fills
			H::Draw->Line(mx + 1, my + 2, mx + 1, my + 14, white);
			H::Draw->Line(mx + 2, my + 3, mx + 2, my + 13, white);
			H::Draw->Line(mx + 3, my + 4, mx + 3, my + 12, white);
			H::Draw->Line(mx + 4, my + 5, mx + 4, my + 11, white);
			H::Draw->Line(mx + 5, my + 6, mx + 5, my + 11, white);
			H::Draw->Line(mx + 6, my + 7, mx + 6, my + 12, white);
			H::Draw->Line(mx + 7, my + 8, mx + 7, my + 12, white);
			H::Draw->Line(mx + 8, my + 9, mx + 8, my + 13, white);
			H::Draw->Line(mx + 9, my + 10, mx + 9, my + 11, white);
			H::Draw->Line(mx + 10, my + 11, mx + 10, my + 14, white);
			H::Draw->Line(mx + 11, my + 12, mx + 11, my + 16, white);
			H::Draw->Line(mx + 12, my + 13, mx + 12, my + 18, white);
		}

		Snow();
	}
}

void CMenu::DrawBinds()
{
	// Watermark
	{
		if (!CFG::Misc_Cowboy_Mode)
		{
			char timebuf[16] = {};
			time_t now = time(nullptr);
			struct tm t;
			localtime_s(&t, &now);
			strftime(timebuf, sizeof(timebuf), "%H:%M:%S", &t);

			int fps = (I::GlobalVars->frametime > 0.f) ? static_cast<int>(1.f / I::GlobalVars->frametime) : 0;
			int ping = 0;
			if (I::EngineClient->IsInGame())
			{
				if (auto pPR = GetTFPlayerResource())
				{
					if (auto pLocal = H::Entities->GetLocal())
					{
						ping = pPR->GetPing(pLocal->entindex());
					}
				}
				if (ping <= 0)
				{
					ping = static_cast<int>(SDKUtils::GetLatency() * 1000.0f);
				}
			}
			static std::string staticUserName = "";
			if (staticUserName.empty())
			{
				// 1. Try to fetch from Named Shared Memory (Fileless / No TXT dependency)
				static HANDLE hMapPersistent = nullptr;
				HANDLE hMapFile = OpenFileMappingA(FILE_MAP_READ, FALSE, "Local\\BabyUserSharedMemory");
				if (hMapFile != nullptr)
				{
					char* pBuf = (char*)MapViewOfFile(hMapFile, FILE_MAP_READ, 0, 0, 256);
					if (pBuf != nullptr)
					{
						staticUserName = pBuf;
						UnmapViewOfFile(pBuf);
					}
					hMapPersistent = hMapFile; // Keep open to preserve memory allocation
				}

				// 2. Fallback to baby_user.txt if shared memory was empty
				if (staticUserName.empty())
				{
					char tempPath[MAX_PATH];
					if (GetTempPathA(MAX_PATH, tempPath) > 0)
					{
						char userFilePath[MAX_PATH];
						sprintf_s(userFilePath, "%sbaby_user.txt", tempPath);
						
						FILE* f = nullptr;
						if (fopen_s(&f, userFilePath, "r") == 0 && f != nullptr)
						{
							char buf[128] = { 0 };
							if (fgets(buf, sizeof(buf), f) != nullptr)
							{
								size_t len = strlen(buf);
								while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
								{
									buf[len - 1] = '\0';
									len--;
								}
								staticUserName = buf;
							}
							fclose(f);
						}
					}
				}
			}
			if (staticUserName.empty())
			{
				staticUserName = "guest";
			}
			const char* userName = staticUserName.c_str();

			// Row 1 Text
			const char* text_ateris = "baby.tech";
			const char* text_beta = "beta";

			// Row 2 Text
			char row2_text[128];
			snprintf(row2_text, sizeof(row2_text), "ping: %d | r: %d | user: %s | %d/%d", ping, fps, userName, t.tm_mon + 1, t.tm_mday);

			int w = 200;
			int header_h = 16;
			int body_h = 14;
			int total_h = header_h + body_h + 1;

			int x = 4;
			int y = 4;

			Color_t bg_color = { 15, 15, 15, 255 };
			Color_t border_color = { 0, 0, 0, 255 };
			Color_t line_color = CFG::Menu_Accent_Primary;
			Color_t text_color_white = { 255, 255, 255, 255 };
			Color_t text_color_grey = { 200, 200, 200, 255 };

			// Header bg
			H::Draw->Rect(x, y, w, header_h, bg_color);
			H::Draw->OutlinedRect(x, y, w, header_h, border_color);

			// Header text
			H::Draw->String(H::Fonts->Get(EFonts::Menu), x + 4, y + 1, text_color_white, POS_DEFAULT, text_ateris);
			H::Draw->String(H::Fonts->Get(EFonts::Menu), x + w - 4, y + 1, CFG::Menu_Accent_Primary, POS_RIGHT, text_beta);

			// Separator line
			H::Draw->Line(x, y + header_h, x + w, y + header_h, line_color);

			// Body bg
			H::Draw->Rect(x, y + header_h + 1, w, body_h, bg_color);
			H::Draw->OutlinedRect(x, y + header_h + 1, w, body_h, border_color);

			// Body text
			H::Draw->String(H::Fonts->Get(EFonts::ESP_SMALL), x + w / 2, y + header_h + 2, text_color_white, POS_CENTERX, row2_text);

			// Double Outlining (Slide Padding Outlining)
			H::Draw->OutlinedRect(x - 1, y - 1, w + 2, total_h + 2, Color_t{ 12, 12, 12, 255 });
			H::Draw->OutlinedRect(x - 2, y - 2, w + 4, total_h + 4, Color_t{ 45, 45, 45, 255 });
			H::Draw->OutlinedRect(x - 3, y - 3, w + 6, total_h + 6, Color_t{ 12, 12, 12, 255 });

			return;
		}

		if (CFG::Misc_Cowboy_Mode)
		{
			const char* text_sway = "Sway";
			const char* text_cowboy = " Cowboy";

			int sway_w, sway_h;
			I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(text_sway).c_str(), sway_w, sway_h);

			int cowboy_w, cowboy_h;
			I::MatSystemSurface->GetTextSize(H::Fonts->Get(EFonts::Menu).m_dwFont, Utils::ConvertUtf8ToWide(text_cowboy).c_str(), cowboy_w, cowboy_h);

			const int total_text_w = sway_w + cowboy_w;
			const int total_text_h = std::max(sway_h, cowboy_h);

			const int padding_x = 12;
			const int padding_y = 5;
			const int box_w = total_text_w + padding_x * 2;
			const int box_h = total_text_h + padding_y * 2;

			const int x = 20;
			const int y = 20;

			// 1. Draw glowing background shadow
			Color_t glow_color = { 100, 160, 220, 255 };
			for (int i = 12; i > 0; --i) {
				H::Draw->FillRectRounded(x - i, y - i, box_w + i * 2, box_h + i * 2, 8 + i, Color_t{ glow_color.r, glow_color.g, glow_color.b, static_cast<byte>(15 / i) });
			}

			// 2. Draw low-opacity black pill background
			H::Draw->FillRectRounded(x, y, box_w, box_h, 8, Color_t{ 10, 10, 10, 150 });

			// 3. Draw text
			Color_t sway_color = { 135, 175, 220, 255 };
			Color_t cowboy_color = { 255, 255, 255, 255 };
			const int textY = y + (box_h / 2) - (total_text_h / 2);
			
			H::Draw->String(H::Fonts->Get(EFonts::Menu), x + padding_x, textY, sway_color, POS_DEFAULT, text_sway);
			H::Draw->String(H::Fonts->Get(EFonts::Menu), x + padding_x + sway_w, textY, cowboy_color, POS_DEFAULT, text_cowboy);
			return;
		}
	}
}

void CMenu::DrawSplash()
{
	// Show a full-screen splash for SPLASH_DURATION seconds, then fade out over SPLASH_FADE seconds
	static constexpr float SPLASH_DURATION = 2.0f;
	static constexpr float SPLASH_FADE     = 0.6f;

	static auto s_startTime = std::chrono::high_resolution_clock::now();
	static bool s_done      = false;

	if (s_done)
		return;

	auto now     = std::chrono::high_resolution_clock::now();
	float elapsed = std::chrono::duration<float>(now - s_startTime).count();

	float alpha = 1.0f;
	if (elapsed >= SPLASH_DURATION + SPLASH_FADE)
	{
		s_done = true;
		return;
	}
	else if (elapsed >= SPLASH_DURATION)
	{
		// Fade out
		float t = (elapsed - SPLASH_DURATION) / SPLASH_FADE;
		alpha = 1.0f - t;
	}

	byte a = static_cast<byte>(alpha * 255.0f);

	int sw = H::Draw->GetScreenW();
	int sh = H::Draw->GetScreenH();

	// Light gray background
	H::Draw->Rect(0, 0, sw, sh, Color_t{ 220, 220, 220, a });

	int cx = sw / 2;
	int cy = sh / 2;

	// --- "BABY.TECH" bold title ---
	const CFont &titleFont = H::Fonts->Get(EFonts::SplashTitle);

	int tw = 0, th = 0;
	I::MatSystemSurface->GetTextSize(titleFont.m_dwFont, L"BABY.TECH", tw, th);

	H::Draw->String(titleFont, cx - tw / 2, cy - th, Color_t{ 30, 30, 30, a }, POS_DEFAULT, "BABY.TECH");

	// --- subtitle ---
	const CFont &subFont = H::Fonts->Get(EFonts::SplashSubtitle);

	int sw2 = 0, sh2 = 0;
	I::MatSystemSurface->GetTextSize(subFont.m_dwFont, L"the software you wish you didn't have", sw2, sh2);

	H::Draw->String(subFont, cx - sw2 / 2, cy + 12, Color_t{ 80, 80, 80, a }, POS_DEFAULT, "the software you wish you didn't have");
}

CMenu::CMenu()
{
	/*m_strConfigPath = std::filesystem::current_path().string() + "\\SEOwnedDE\\configs";
	
	if (!std::filesystem::exists(m_strConfigPath))
	{
		std::filesystem::create_directories(m_strConfigPath);
	}*/
}













































































//the piper never dies