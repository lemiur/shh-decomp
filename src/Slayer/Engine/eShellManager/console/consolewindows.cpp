#include "RenderAPI.h"
#include "consolewindows.h"
#include "consoleascii.h"
#include "../../eGraphics/system/rndDeviceManager.h"
#include "../../eGraphics/Helpers/RndFont.h"
#include "../../eGraphics/Helpers/Rnd2DPrim.h"






























// Creates a hidden window of 100x50 in the top left corner. It takes ownership of lpDisplay, which draws the
// contents. ulKey1, together with CTRL and ALT if wanted, is the hotkey that shows or hides the window.
TConsoleWindow::TConsoleWindow(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) : m_ulFlags(ulFlags), m_fVisible(false), m_strName(lpszName), m_ulKey1(ulKey1), m_fCtrl(fCtrl), m_fAlt(fAlt), m_lpDisplay(lpDisplay), m_ulStyle(1), m_rgbaBackground(1.0f, 0.0f, 0.0f, 0.0f), m_rgbaForeground(0.8f, 0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10f61310
{
	m_vOffset.Set(0.0f, 0.0f);
	m_vExtent.Set(100.0f, 50.0f);

	m_strKeys.Set("%s%s%s", m_fAlt ? "ALT+" : "", m_fCtrl ? "CTRL+" : "", m_ulKey1 ? (g_rglpszKeys[m_ulKey1] ? g_rglpszKeys[m_ulKey1] : "?") : "");
}
// Deletes the display that draws the window's contents.
TConsoleWindow::~TConsoleWindow() // FUNCTION: SHH 0x10f61530
{
	delete m_lpDisplay;
	m_lpDisplay = 0;
}
// Fits the window around contents of this size, as far as its flags let it grow or shrink.
void TConsoleWindow::SetClientExtent(const TVector2& vExtent) // FUNCTION: SHH 0x10f615d0
{










	TVector2 vTmp;
	vTmp.x = vExtent.x + 2.0 + 40.0;
	vTmp.y = vExtent.y + 24.0 + 2.0 + 40.0;


	TVector2 vTitle;
	vTitle.x = 40.0f;

	vTitle.x += int(TRndFont::GetASCIIStringWidth(0, m_strName.GetBufPtr(), 0.5f));
	vTitle.x += int(TRndFont::GetASCIIStringWidth(0, m_strKeys.GetBufPtr(), 0.5f));
	vTmp.x = MathMax(vTmp.x, vTitle.x);
	if (vTmp.x < m_vExtent.x && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_LESS_X)) vTmp.x = m_vExtent.x;

	if (vTmp.x > m_vExtent.x && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_MORE_X)) vTmp.x = m_vExtent.x;
	if (vTmp.y < m_vExtent.y && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_LESS_Y)) vTmp.y = m_vExtent.y;
	if (vTmp.y > m_vExtent.y && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_MORE_Y)) vTmp.y = m_vExtent.y;


	SetExtent(int(vTmp.x), int(vTmp.y));
}

// Docks the window to more screen edges, replacing the opposite ones. 0 undocks it from all edges.
void TConsoleWindow::SetDocking(unsigned int ulDocking) // FUNCTION: SHH 0x10f617b0
{
	if (!ulDocking)
	{
		m_ulFlags &= ~(DBGWFLAG_DOCK_TOP | DBGWFLAG_DOCK_LEFT | DBGWFLAG_DOCK_RIGHT | DBGWFLAG_DOCK_BOTTOM);
	}
	else
	{
		if (ulDocking & DBGWFLAG_DOCK_TOP)
		{
			m_ulFlags &= ~DBGWFLAG_DOCK_BOTTOM;
			ulDocking &= ~DBGWFLAG_DOCK_BOTTOM;
		}
		if (ulDocking & DBGWFLAG_DOCK_LEFT)
		{
			m_ulFlags &= ~DBGWFLAG_DOCK_RIGHT;
			ulDocking &= ~DBGWFLAG_DOCK_RIGHT;
		}
		if (ulDocking & DBGWFLAG_DOCK_RIGHT)
		{
			m_ulFlags &= ~DBGWFLAG_DOCK_LEFT;
			ulDocking &= ~DBGWFLAG_DOCK_LEFT;
		}
		if (ulDocking & DBGWFLAG_DOCK_BOTTOM)
		{
			m_ulFlags &= ~DBGWFLAG_DOCK_TOP;
			ulDocking &= ~DBGWFLAG_DOCK_TOP;
		}
		m_ulFlags |= ulDocking;
		Dock();
	}




}

// Moves the window to the screen edges that it is docked to. The offset of the visible area is never set here,
// so the resulting position is undefined.
void TConsoleWindow::Dock() // FUNCTION: SHH 0x10f61890
{
	TVector2 vCanvasExtent;
	TVector2 vCanvasOffset;
	// Original quirk: vCanvasOffset is uninitialized on PC (safe-area offset was console-only).
	TRndDeviceManager::GetCanvasResolution(vCanvasExtent.x, vCanvasExtent.y, 0);

	if (m_ulFlags & DBGWFLAG_DOCK_TOP)
		SetOffset(int(m_vOffset.x), int(vCanvasOffset.y));
	if (m_ulFlags & DBGWFLAG_DOCK_LEFT)
		SetOffset(int(vCanvasOffset.x), int(m_vOffset.y));
	if (m_ulFlags & DBGWFLAG_DOCK_RIGHT)
		SetOffset(int(vCanvasOffset.x + vCanvasExtent.x - m_vExtent.x), int(m_vOffset.y));
	if (m_ulFlags & DBGWFLAG_DOCK_BOTTOM)
		SetOffset(int(m_vOffset.x), int(vCanvasOffset.y + vCanvasExtent.y - m_vExtent.y));

















}

// Draws the frame, background and title bar, which is red while the window is being moved or sized.
void TConsoleWindow::Render() // FUNCTION: SHH 0x10f61990
{
	enum { WINDOW_STYLE_BORDER = 1, WINDOW_STYLE_NO_FILL = 2, WINDOW_STYLE_NO_FRAME = 4 };
	if (m_ulStyle & WINDOW_STYLE_NO_FRAME)
		return;

	bool fIsModifying = g_lpConsole->GetSizingWindow() == this || g_lpConsole->GetMovingWindow() == this;
	{
		TVector2 res;
		TRndDeviceManager::GetCanvasResolution(res.x, res.y, 0);
		TRectangle safeRect;
		safeRect.x = 0.0f;
		safeRect.y = 0.0f;
		safeRect.width = res.x;
		safeRect.height = res.y;
		TVector2 safeLR;
		safeLR.x = safeRect.x + safeRect.width;
		safeLR.y = safeRect.y + safeRect.height;
		TVector2 boxLR;
		boxLR.x = m_vOffset.x + m_vExtent.x;
		boxLR.y = m_vOffset.y + m_vExtent.y;
		if (boxLR.x > safeLR.x)
			m_vOffset.x -= boxLR.x - safeLR.x;
		if (boxLR.y > safeLR.y)
			m_vOffset.y -= boxLR.y - safeLR.y;
		if (m_vOffset.x < safeRect.x)
			m_vOffset.x += safeRect.x - m_vOffset.x;
		if (m_vOffset.y < safeRect.y)
			m_vOffset.y += safeRect.y - m_vOffset.y;
	}

	TRectangle rect = TRectangle(m_vOffset.x, m_vOffset.y, m_vExtent.x - 1.0, m_vExtent.y - 1.0);
	if (m_ulStyle & WINDOW_STYLE_BORDER)
		TRnd2DPrim::Rectangle(rect, false, TColor(m_rgbaBackground), false, 0.0f, false, -1);
	rect.x += 1.0;
	rect.y += 1.0;
	rect.width -= 1.0;
	rect.height -= 1.0;
	if (!(m_ulStyle & WINDOW_STYLE_NO_FILL))
		TRnd2DPrim::Rectangle(rect, true, TColor(m_rgbaForeground), true, 0.0f, false, -1);

	rect.Set(m_vOffset.x + 1.0, m_vOffset.y + 1.0 + 24.0, m_vExtent.x - 2.0, 1.0f);
	TRnd2DPrim::Rectangle(rect, true, TColor(m_rgbaBackground), false, 0.0f, false, -1);
	rect.Set(m_vOffset.x + 1.0, m_vOffset.y + 1.0, m_vExtent.x - 2.0, 24.0f);
	TRnd2DPrim::Rectangle(rect, true, TColor(fIsModifying ? TRGBA(1.0f, 1.0f, 0.0f, 0.0f) : TRGBA(1.0f, 0.1f, 0.1f, 0.1f)), false, 0.0f, false, -1);

	rect.width = rect.height = 18.0f;
	rect.y = m_vOffset.y;
	rect.y += (24.0 - rect.height) / 2.0;
	rect.x = m_vOffset.x + m_vExtent.x - 4.0 - 1.0 - rect.width;
	TRnd2DPrim::Rectangle(rect, false, TColor(m_rgbaBackground), false, 0.0f, false, -1);

	if (!m_strKeys.IsEmpty())
	{
		rect.x -= 6.0;
		rect.y -= 1.0;
		rect.width = static_cast<int>(TRndFont::GetASCIIStringWidth(0, *m_strKeys, 0.5f));
		rect.x -= rect.width;
		rect.x = MMax(rect.x, static_cast<float>(m_vOffset.x + 1.0 + 20.0 + 5.0 + TRndFont::GetASCIIStringWidth(0, *m_strName, 0.5f)));
		TRndFont::DrawASCIIString(rect.x, rect.y, *m_strKeys, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), 0.5f, 0.5f, -1, -1);
	}

	if (!m_strName.IsEmpty())
		TRndFont::DrawASCIIString(m_vOffset.x + 1.0 + 20.0 + 4.0, m_vOffset.y + 1.0, *m_strName, TColor(TRGBA(1.0f, 0.8f, 0.8f, 0.8f)), 0.5f, 0.5f, -1, -1);
}

























































// Compiler-generated in this object:
// FUNCTION: SHH 0x10f62810 ??_GTConsoleWindow@@UAEPAXI@Z
