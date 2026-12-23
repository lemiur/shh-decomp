// TSplineCubic.cpp -- interpolate a spline segment.
// flags: /O2 /Ob2
#include "TSplineCubic.h"
#include "StdDynArray.hpp"
#include <exception>
// Blends from v1 to v2 as x goes from 0 to 1. The outer values v0 and v3 bend the curve.
inline float CubicInterpolate(float x, float v0, float v1, float v2, float v3) // FUNCTION: SHH 0x10cae700
{
	float fP = (v3 - v2) - (v0 - v1);
	float fQ = (v0 - v1) - fP;
	float fR = v2 - v0;
	float fS = v1;
	return fP * (x * x * x) + fQ * (x * x) + fR * x + fS;
}





// Starts with linear interpolation on all axes, until InterpolationAxis() selects some for cubic.
TSplineCubic::TSplineCubic() // FUNCTION: SHH 0x10cae7d0
{
	m_eAxisMode = 0;
}
// Nothing to release beyond the knot list.
TSplineCubic::~TSplineCubic() // FUNCTION: SHH 0x10cae800
{
}
// Like TSplineCos, but smooth through four knots; the first and last segment use their end knot twice.
TVector TSplineCubic::Interpolate(float fPortion, int nStartKnot) // FUNCTION: SHH 0x10cae840
{
	TVector newVector;
	if (nStartKnot >= 0 && nStartKnot < m_vKnotList.Length() - 1)
	{
		TTCBKnot *p0, *p1, *p2, *p3;

		if (nStartKnot > 0)
		{
			p0 = &m_vKnotList[nStartKnot - 1];
		}
		else
		{
			p0 = &m_vKnotList[0];
		}

		p1 = &m_vKnotList[nStartKnot];
		p2 = &m_vKnotList[nStartKnot + 1];

		if (nStartKnot + 2 >= m_vKnotList.Length())
		{
			p3 = &m_vKnotList[nStartKnot + 1];
		}
		else
		{
			p3 = &m_vKnotList[nStartKnot + 2];
		}

		if (m_eAxisMode & 1)
		{
			newVector.x = CubicInterpolate(fPortion, p0->x, p1->x, p2->x, p3->x);
		}
		else
		{
			newVector.x = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].x, m_vKnotList[nStartKnot + 1].x);
		}

		if (m_eAxisMode & 2)
		{
			newVector.y = CubicInterpolate(fPortion, p0->y, p1->y, p2->y, p3->y);
		}
		else
		{
			newVector.y = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].y, m_vKnotList[nStartKnot + 1].y);
		}

		if (m_eAxisMode & 4)
		{
			newVector.z = CubicInterpolate(fPortion, p0->z, p1->z, p2->z, p3->z);
		}
		else
		{
			newVector.z = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].z, m_vKnotList[nStartKnot + 1].z);
		}
	}
	return newVector;
}

// FUNCTION: SHH 0x10cae810 ??_ETSplineCubic@@UAEPAXI@Z
