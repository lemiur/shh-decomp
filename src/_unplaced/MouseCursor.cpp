#include "../SrcCore/GCore/MouseCursor.h"
#include "InstanceManager.h"
#include "../Slayer/Engine/eGraphics/system/RndDeviceManager.h"
#include "StdSimple.h"
#include "StdMathInclude.h"
#include "../SrcCore/GCore/GObjects/GO.h"
#include "../SrcCore/GCore/GObjects/CommandManager.h"
#include "../Slayer/StdGlobal/EGInterface.h"
#include "../Slayer/StdGlobal/StdGlobalParams.h"
INSTANCE_IMPLEMENT(IMouseCursor, IEntity) // FUNCTION: SHH 0x107e1170 // FUNCTION: SHH 0x107e1180 // FUNCTION: SHH 0x107e1190 // FUNCTION: SHH 0x107e11a0 // FUNCTION: SHH 0x107e11b0

IMouseCursor::IMouseCursor() // FUNCTION: SHH 0x107e11f0
	: m_dragX(0.0f), m_dragY(0.0f), m_cursorX(0.0f), m_cursorY(0.0f)
{
	m_bCursorEnabled = false;
	m_bCursorLocked = false;
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_timerGroup = 0x17;
}

IMouseCursor::~IMouseCursor() // FUNCTION: SHH 0x107e12a0
{
}

// The PC build appends the mouse commands after the X360 command list (77 and 78 the axes, 79 the drag button).
void IMouseCursor::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107e12c0
{
	if (m_bCursorEnabled)
	{
		float x = TGO::GetControl(77, static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
		float y = TGO::GetControl(78, static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
		if (!m_bCursorLocked)
		{
			m_cursorX += x;
			m_cursorY += y;
			m_cursorX = MathRange(m_cursorX, 0.0, 1.0);
			m_cursorY = MathRange(m_cursorY, 0.0, 1.0);
		}
		const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream), 79, false, 0);
		if (state.m_Info.m_FirstOn || !state.m_Info.m_on)
			ResetDrag();
		else if (state.m_Info.m_on)
		{
			m_dragX += x;
			m_dragY += y;
		}
	}
}

void IMouseCursor::GetCursorPos(float& x, float& y) // FUNCTION: SHH 0x107e1520
{
	x = m_cursorX;
	y = m_cursorY;
}

void IMouseCursor::SetCursorPos(float x, float y) // FUNCTION: SHH 0x107e1550
{
	m_cursorX = MathRange(x, 0.0, 1.0);
	m_cursorY = MathRange(y, 0.0, 1.0);
}

void IMouseCursor::GetCursorPosScreenSpace(float& x, float& y) // FUNCTION: SHH 0x107e1630
{
	GetCursorPos(x, y);

	float width, height;
	TRndDeviceManager::GetDisplayResolution(width, height, 0);
	x *= width;
	y *= height;
}

void IMouseCursor::SetCursorPosScreenSpace(float x, float y) // FUNCTION: SHH 0x107e16a0
{
	float width, height;
	TRndDeviceManager::GetDisplayResolution(width, height, 0);
	if (width > 0.0f && height > 0.0f)
	{
		x /= width;
		y /= height;
		m_cursorX = MathRange(x, 0.0, 1.0);
		m_cursorY = MathRange(y, 0.0, 1.0);
	}
}

void IMouseCursor::GetCursorDrag(float& x, float& y) // FUNCTION: SHH 0x107e17f0
{
	x = m_dragX;
	y = m_dragY;
}

void IMouseCursor::SetCursorDrag(float x, float y) // FUNCTION: SHH 0x107e1820
{
	m_dragX = x;
	m_dragY = y;
}

void IMouseCursor::ResetDrag() // FUNCTION: SHH 0x107e1850
{
	m_dragX = m_dragY = 0.0f;
}

void IMouseCursor::ResetPosition() // FUNCTION: SHH 0x107e1890
{
	m_cursorX = 0.5f;
	m_cursorY = 0.5f;
}

void IMouseCursor::EnableCursor(bool bEnabled) // FUNCTION: SHH 0x107e18d0
{
	m_bCursorEnabled = bEnabled;
	m_bCursorLocked = !bEnabled;
}

void IMouseCursor::LockCursor(bool bLocked) // FUNCTION: SHH 0x107e1920
{
	m_bCursorLocked = bLocked;
}

bool IMouseCursor::IsInBounds(TRectangle& bounds) // FUNCTION: SHH 0x107e1950
{
	TVector position(0.0f, 0.0f, 0.0f);
	GetCursorPos(position.x, position.y);
	position.x *= 1280.0f;
	position.y *= 720.0f;
	return position.x >= bounds.x && position.x < bounds.x + bounds.width
		&& position.y >= bounds.y && position.y < bounds.y + bounds.height;
}

// FUNCTION: SHH 0x107e1db0 ??_EIMouseCursor@@UAEPAXI@Z
// FUNCTION: SHH 0x107e1df0 ?CreateInstance@?$TScriptDefTemplate@UIMouseCursor@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107e1f70 ?GetTypeInfo@?$TScriptDefTemplate@UIMouseCursor@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107e1fa0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMouseCursor@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107e2140 ??_E?$TScriptDefTemplate@UIMouseCursor@@@@UAEPAXI@Z
