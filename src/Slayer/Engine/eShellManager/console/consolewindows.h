#ifndef CONSOLEWINDOWS_H
#define CONSOLEWINDOWS_H

#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdMathVector.h"
#include "../../../Standard/StdMathTrig.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdString.h"
#include "../../../StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleWindow
{
	friend struct TConsole; friend struct TConsoleCommandSizeWindow;
protected:
	TVector2 m_vOffset;
	TVector2 m_vExtent;
	unsigned int m_ulFlags;
	bool m_fVisible;
	TString m_strName;
	TString m_strKeys;
	unsigned int m_ulKey1;
	bool m_fCtrl;
	bool m_fAlt;
	TConsoleDebugDisplay* m_lpDisplay;
	unsigned int m_ulStyle;
	TRGBA m_rgbaBackground;
	TRGBA m_rgbaForeground;

public:
	TConsoleWindow(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt);
	virtual ~TConsoleWindow();
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x10f62760
	virtual void GetClientRect(TRectangle* lpRect);
	virtual void SetOffset(int x, int y);
	virtual void SetStyle(unsigned int style);
	virtual void SetExtent(int w, int h);
	virtual const TVector2& GetOffset() const;
	virtual const TVector2& GetExtent() const;
	virtual void ResizeWindow(int x, int y, int w, int h);
	virtual void SetVisible(bool fVisible);
	virtual bool GetVisible();
	unsigned int GetFlags() const { return m_ulFlags; }
	TConsoleDebugDisplay* GetDisplay() { return m_lpDisplay; }
	virtual void Render();
	virtual void SetClientExtent(const TVector2& vExtent);
	virtual void SetDocking(unsigned int ulDocking);
	virtual void Dock();
	const TString& GetDisplayName() { return m_strName; }
	void SetDisplayName(const TString& name) { m_strName = name; }
};

template <int Minimum>
inline int ClampConsoleExtent(int extent)
{
	if (extent < Minimum)
		return Minimum;
	else
		return extent;
}

inline void TConsoleWindow::SetExtent(int w, int h) // FUNCTION: SHH 0x10f62770
{
	m_vExtent.x = float(ClampConsoleExtent<100>(w));
	m_vExtent.y = float(ClampConsoleExtent<50>(h));
	if (m_lpDisplay)
		m_lpDisplay->m_vLastExtent = m_vExtent;
}

inline void TConsoleWindow::GetClientRect(TRectangle* lpRect)
{
	lpRect->x = m_vOffset.x + 1.0 + 20.0;
	lpRect->y = m_vOffset.y + 1.0 + 20.0 + 24.0;
	lpRect->width = m_vExtent.x - 2.0 - 40.0;
	lpRect->height = m_vExtent.y - 2.0 - 40.0 - 24.0;
}

inline void TConsoleWindow::SetOffset(int x, int y)
{
	m_vOffset.x = x;
	m_vOffset.y = y;
}

inline void TConsoleWindow::SetStyle(unsigned int style)
{
	m_ulStyle = style;
}

inline const TVector2& TConsoleWindow::GetOffset() const
{
	return m_vOffset;
}

inline const TVector2& TConsoleWindow::GetExtent() const
{
	return m_vExtent;
}

inline void TConsoleWindow::ResizeWindow(int x, int y, int w, int h)
{
	SetOffset(x, y);
	SetExtent(w, h);
}

inline void TConsoleWindow::SetVisible(bool fVisible)
{
	m_fVisible = fVisible;
	if (fVisible)
	{
		m_lpDisplay->Show();
	}
	else
	{
		m_lpDisplay->Hide();
	}
}

inline bool TConsoleWindow::GetVisible()
{
	return m_fVisible;
}

#endif
