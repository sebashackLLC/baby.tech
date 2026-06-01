#include "Fonts.h"

void CFontManager::Reload()
{
	m_mapFonts[EFonts::SplashTitle]    = { "Tahoma", 72, FONTFLAG_ANTIALIAS, 800 };
	m_mapFonts[EFonts::SplashSubtitle] = { "Tahoma", 22, FONTFLAG_ANTIALIAS, 400 };
	m_mapFonts[EFonts::Menu] = { "Tahoma", 12, FONTFLAG_ANTIALIAS, 0 };
	m_mapFonts[EFonts::MenuIcons] = { "Segoe MDL2 Assets", 16, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 400 };
	m_mapFonts[EFonts::MenuIconsAlt] = { "Segoe UI Symbol", 16, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 400 };
	m_mapFonts[EFonts::ESP] = { "Tahoma", 12, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 700 };
	m_mapFonts[EFonts::ESP_CONDS] = { "Tahoma", 10, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 0 };
	m_mapFonts[EFonts::ESP_SMALL] = { "Tahoma", 11, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 0 };
	m_mapFonts[EFonts::Indicator] = { "Segoe UI", 13, FONTFLAG_ANTIALIAS | FONTFLAG_DROPSHADOW, 600 };

	for (auto &v : m_mapFonts)
	{
		v.second.m_dwFont = I::MatSystemSurface->CreateFont();
		bool bSuccess = I::MatSystemSurface->SetFontGlyphSet(
			v.second.m_dwFont,
			v.second.m_szName,
			v.second.m_nTall,
			v.second.m_nWeight,
			0,
			0,
			v.second.m_nFlags,
			0,
			0xFFFF // Load full Unicode range, including Private Use Areas (PUA) where MDL2 icons reside
		);

		// Fallback for MenuIcons if Segoe MDL2 Assets fails or is missing
		if (v.first == EFonts::MenuIcons && !bSuccess)
		{
			I::MatSystemSurface->SetFontGlyphSet(
				v.second.m_dwFont,
				"Segoe UI Symbol",
				v.second.m_nTall,
				v.second.m_nWeight,
				0,
				0,
				v.second.m_nFlags,
				0,
				0xFFFF
			);
		}
	}
}

const CFont &CFontManager::Get(EFonts eFont)
{
	return m_mapFonts[eFont];
}