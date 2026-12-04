#ifndef MOUSECURSOR_H
#define MOUSECURSOR_H

#include "GObjects/IEntity.h"

struct TRectangle;

struct IMouseCursor : public IEntity
{
	INSTANCE_DECLARE(IMouseCursor, IEntity, false) // FUNCTION: SHH 0x107e1c90 // FUNCTION: SHH 0x107e1cc0 // FUNCTION: SHH 0x107e1d50 // FUNCTION: SHH 0x107e1d80 // FUNCTION: SHH 0x107e1da0
	IMouseCursor();
	virtual ~IMouseCursor();
	virtual void Tick(const TGTickParams& params);
	void GetCursorPos(float& x, float& y);
	void SetCursorPos(float x, float y);
	void GetCursorPosScreenSpace(float& x, float& y);
	void SetCursorPosScreenSpace(float x, float y);
	void GetCursorDrag(float& x, float& y);
	void SetCursorDrag(float x, float y);
	void ResetDrag();
	void ResetPosition();
	void EnableCursor(bool bEnabled);
	void LockCursor(bool bLocked);
	bool IsCursorEnabled() const { return m_bCursorEnabled; }
	bool IsInBounds(TRectangle& bounds);

private:
	float m_dragX;
	float m_dragY;
	float m_cursorX;
	float m_cursorY;
	bool m_bCursorEnabled : 1;
	bool m_bCursorLocked : 1;
};

#endif
