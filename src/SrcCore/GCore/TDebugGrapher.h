#ifndef TDEBUGGRAPHER_H
#define TDEBUGGRAPHER_H

#include "../../Slayer/Standard/StdColor.h"
#include "../../Slayer/Standard/StdMathMatrix.h"

struct TMatrix4;
struct TVector;
struct TDebugGraph_Locator
{
	virtual TMatrix4& GetMatrix() = 0;
	virtual TVector& GetPosition() = 0;
	virtual float GetWidth() = 0;
};

struct TVector;
struct TMatrix3;
struct TDebugGraph_Locator_Absolute : public TDebugGraph_Locator
{
	TDebugGraph_Locator_Absolute(const TDebugGraph_Locator_Absolute&);
	TDebugGraph_Locator_Absolute(float&, float&, float&, float&);
	TDebugGraph_Locator_Absolute(TVector&, float&);
	TDebugGraph_Locator_Absolute(TMatrix4&, float&);
	TDebugGraph_Locator_Absolute(TMatrix3&, TVector&, float&);
	TDebugGraph_Locator_Absolute(float width) : m_mtx(true), m_width(width) {}
	TDebugGraph_Locator_Absolute();
	virtual TMatrix4& GetMatrix() { return m_mtx; } // FUNCTION: SHH 0x108796f0
	virtual TVector& GetPosition() { return m_mtx.GetTranslation(); } // FUNCTION: SHH 0x10879710
	virtual float GetWidth() { return m_width; } // FUNCTION: SHH 0x10879730
	void UpdateMatrix(TMatrix4& mtx) { m_mtx = mtx; }
	const TDebugGraph_Locator_Absolute& operator=(const TDebugGraph_Locator_Absolute&);
private:
	TMatrix4 m_mtx;
	float m_width;
};

struct TVector;
struct TDebugGraph_Locator_Absolute;
struct TDebugGraph_Locator_Relative : public TDebugGraph_Locator
{
	enum eDirection {
	    NONE = 0,
	    X_POS = 1,
	    X_NEG = 2,
	    Y_POS = 3,
	    Y_NEG = 4,
	    Z_POS = 5,
	    Z_NEG = 6,
	};
	TDebugGraph_Locator_Relative(const TDebugGraph_Locator_Relative&);
	TDebugGraph_Locator_Relative(TDebugGraph_Locator& parent, float width, TDebugGraph_Locator_Relative::eDirection relativeDir)
		: m_parent(parent), m_width(width), m_relativeDir(relativeDir) {}
	virtual TMatrix4& GetMatrix() { CalcRelativePos(); return m_mtx; } // FUNCTION: SHH 0x10879750
	virtual TVector& GetPosition() { CalcRelativePos(); return m_mtx.GetTranslation(); } // FUNCTION: SHH 0x10879770
	virtual float GetWidth() { return m_width; } // FUNCTION: SHH 0x10879790
	TVector GetRelativeAxisVecN();
	const TDebugGraph_Locator_Relative& operator=(const TDebugGraph_Locator_Relative&);
	const TDebugGraph_Locator_Relative& operator=(const TDebugGraph_Locator_Absolute&);
private:
	TDebugGraph_Locator& m_parent;
	TMatrix4 m_mtx;
	float m_width;
	TDebugGraph_Locator_Relative::eDirection m_relativeDir;
	void CalcRelativePos();
};

struct TDebugGraph_Locator;
struct TDebugGraph_Bar
{
	TDebugGraph_Bar(const TDebugGraph_Bar&);
	TDebugGraph_Bar(TDebugGraph_Locator& location) : m_location(location), m_scale(12.0f), m_color(g_colorRed) {}
	TDebugGraph_Locator& GetLocation();
	void SetScale(float);
	void RenderNormalizedValue(float value);
	void RenderValue(float value);
private:
	TDebugGraph_Locator& m_location;
	float m_scale;
	TRGBA m_color;
};

#endif
