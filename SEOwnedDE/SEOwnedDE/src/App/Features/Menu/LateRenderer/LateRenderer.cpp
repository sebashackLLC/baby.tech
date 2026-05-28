#include "LateRenderer.h"

void CLateRenderer::String(const CFont &font, int x, int y, Color_t col, short align, const char *str, const ClipRegion_t &clip)
{
	m_vecStrings.emplace_back(String_t{ font, x, y, col, align, str, clip });
}

void CLateRenderer::Rect(int x, int y, int w, int h, Color_t col)
{
	m_vecRects.emplace_back(Rect_t{ x, y, w, h, col });
}

void CLateRenderer::OutlinedRect(int x, int y, int w, int h, Color_t col)
{
	m_vecOutlinedRects.emplace_back(Rect_t{ x, y, w, h, col });
}

void CLateRenderer::Texture(int id, int x, int y, int w, int h)
{
	m_vecTextures.emplace_back(Texture_t{ id, x, y, w, h });
}

void CLateRenderer::GradientRect(int x, int y, int w, int h, Color_t col1, Color_t col2, bool horizontal)
{
	m_vecGradientRects.emplace_back(GradientRect_t{ x, y, w, h, col1, col2, horizontal });
}

void CLateRenderer::Line(int x, int y, int x1, int y1, Color_t col)
{
	m_vecLines.emplace_back(Line_t{ x, y, x1, y1, col });
}

void CLateRenderer::Clear()
{
	m_vecStrings.clear();
	m_vecOutlinedRects.clear();
	m_vecRects.clear();
	m_vecTextures.clear();
	m_vecGradientRects.clear();
	m_vecLines.clear();
}

void CLateRenderer::DrawAll()
{
	for (const auto &Texture : m_vecTextures) {
		I::MatSystemSurface->DrawSetColor(255, 255, 255, 255);
		I::MatSystemSurface->DrawSetTexture(Texture.m_nID);
		I::MatSystemSurface->DrawTexturedRect(Texture.m_nX, Texture.m_nY, Texture.m_nX + Texture.m_nW, Texture.m_nY + Texture.m_nH);
	}

	for (const auto &Rect : m_vecRects)
		H::Draw->Rect(Rect.m_nX, Rect.m_nY, Rect.m_nW, Rect.m_nH, Rect.m_Color);

	for (const auto &OutlinedRect : m_vecOutlinedRects)
		H::Draw->OutlinedRect(OutlinedRect.m_nX, OutlinedRect.m_nY, OutlinedRect.m_nW, OutlinedRect.m_nH, OutlinedRect.m_Color);

	for (const auto &Grad : m_vecGradientRects)
		H::Draw->GradientRect(Grad.m_nX, Grad.m_nY, Grad.m_nW, Grad.m_nH, Grad.m_Color1, Grad.m_Color2, Grad.m_bHorizontal);

	for (const auto &Line : m_vecLines)
		H::Draw->Line(Line.m_nX, Line.m_nY, Line.m_nX1, Line.m_nY1, Line.m_Color);

	for (const auto &String : m_vecStrings)
	{
		if (String.m_Clip.x) {
			I::MatSystemSurface->DisableClipping(false);
			I::MatSystemSurface->SetClippingRect(String.m_Clip.x, String.m_Clip.y, String.m_Clip.x + String.m_Clip.w, String.m_Clip.y + String.m_Clip.h);
		}

		H::Draw->String(String.m_dwFont, String.m_nX, String.m_nY, String.m_Color, String.m_nAlign, String.m_pwszString);

		if (String.m_Clip.x)
			I::MatSystemSurface->DisableClipping(true);
	}
}