#include "../SrcCore/GCore/MouseCursor.h"
#include "InstanceManager.h"
#include "../Slayer/Engine/eGraphics/system/RndDeviceManager.h"
#include "StdSimple.h"
INSTANCE_IMPLEMENT(IMouseCursor, IEntity) // FUNCTION: SHH 0x107e1170 // FUNCTION: SHH 0x107e1180 // FUNCTION: SHH 0x107e1190 // FUNCTION: SHH 0x107e11a0 // FUNCTION: SHH 0x107e11b0

IMouseCursor::IMouseCursor() // STUB: SHH 0x107e11f0 // The packed tick-state field still needs its PC declaration.
	: m_dragX(0.0f), m_dragY(0.0f), m_cursorX(0.0f), m_cursorY(0.0f)
{
	m_bCursorEnabled = false;
	m_bCursorLocked = true;
	// The packed tick-state field still needs its PC declaration.
}

IMouseCursor::~IMouseCursor() // FUNCTION: SHH 0x107e12a0
{
}

void IMouseCursor::Tick(const TGTickParams& params) // STUB: SHH 0x107e12c0 // Needs the mouse input and locked-cursor update.
{
	// Needs the mouse input and locked-cursor update.
}

void IMouseCursor::GetCursorPos(float& x, float& y) // FUNCTION: SHH 0x107e1520
{
	x = m_cursorX;
	y = m_cursorY;
}

// STUB: SHH 0x107e1550 ?SetCursorPos@IMouseCursor@@QAEXMM@Z // Needs the viewport clamp and input synchronization.

void IMouseCursor::GetCursorPosScreenSpace(float& x, float& y) // FUNCTION: SHH 0x107e1630
{
	GetCursorPos(x, y);

	float width, height;
	TRndDeviceManager::GetDisplayResolution(width, height, 0);
	x *= width;
	y *= height;
}

// STUB: SHH 0x107e16a0 ?SetCursorPosScreenSpace@IMouseCursor@@QAEXMM@Z // Needs the screen-to-cursor conversion and viewport bounds.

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
