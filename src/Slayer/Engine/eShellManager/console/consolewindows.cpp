#include "consolewindows.h"
#include "consoleascii.h"
#include "../../eGraphics/system/rndDeviceManager.h"
#include "../../eGraphics/Helpers/RndFont.h"


































TConsoleWindow::TConsoleWindow(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) : m_ulFlags(ulFlags), m_fVisible(false), m_strName(lpszName), m_ulKey1(ulKey1), m_fCtrl(fCtrl), m_fAlt(fAlt), m_lpDisplay(lpDisplay), m_ulStyle(1), m_rgbaBackground(1.0f, 0.0f, 0.0f, 0.0f), m_rgbaForeground(0.8f, 0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10f61310
{
	m_vOffset.Set(0.0f, 0.0f);
	m_vExtent.Set(100.0f, 50.0f);

	m_strKeys.Set("%s%s%s", m_fAlt ? "ALT+" : "", m_fCtrl ? "CTRL+" : "", m_ulKey1 ? (g_rglpszKeys[m_ulKey1] ? g_rglpszKeys[m_ulKey1] : "?") : "");
}

TConsoleWindow::~TConsoleWindow() // FUNCTION: SHH 0x10f61530
{
	delete m_lpDisplay;
	m_lpDisplay = 0;
}

void TConsoleWindow::SetClientExtent(const TVector2& vExtent) // STUB: SHH 0x10f615d0 // frame wall: retail keeps an unused 4-byte slot above the locals (frame 0x20, ours 0x1c)
{










	TVector2 vNewExtent;
	vNewExtent.x = vExtent.x + 2.0 + 40.0;
	vNewExtent.y = vExtent.y + 24.0 + 2.0 + 40.0;


	float fTitleWidth = 40.0f;


	fTitleWidth += int(TRndFont::GetASCIIStringWidth(0, m_strName.GetBufPtr(), 0.5f));
	fTitleWidth += int(TRndFont::GetASCIIStringWidth(0, m_strKeys.GetBufPtr(), 0.5f));
	vNewExtent.x = MathMax(vNewExtent.x, fTitleWidth);
	if (vNewExtent.x < m_vExtent.x && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_LESS_X)) vNewExtent.x = m_vExtent.x;

	if (vNewExtent.x > m_vExtent.x && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_MORE_X)) vNewExtent.x = m_vExtent.x;
	if (vNewExtent.y < m_vExtent.y && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_LESS_Y)) vNewExtent.y = m_vExtent.y;
	if (vNewExtent.y > m_vExtent.y && !(m_ulFlags & DBGWFLAG_SIZE_FITCONTENT_MORE_Y)) vNewExtent.y = m_vExtent.y;


	SetExtent(int(vNewExtent.x), int(vNewExtent.y));
}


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


// STUB: SHH 0x10f61990 // Rendering still needs the console font and rectangle drawing state recovered from the retail path. (void TConsoleWindow::Render())


















































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x10f62810 ??_GTConsoleWindow@@UAEPAXI@Z
