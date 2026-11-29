// TSplineCubic.cpp -- interpolate a spline segment.
// flags: /O2 /Ob2
#include "TSplineCubic.h"
#include "StdDynArray.hpp"


float CubicInterpolate(float x, float v0, float v1, float v2, float v3) // FUNCTION: SHH 0x10cae700
{
	float fP = (v3 - v2) - (v0 - v1);
	float fQ = (v0 - v1) - fP;
	float fR = v2 - v0;
	float fS = v1;
	return fP * (x * x * x) + fQ * (x * x) + fR * x + fS;
}






TSplineCubic::TSplineCubic() // FUNCTION: SHH 0x10cae7d0
{
	m_eAxisMode = 0;
}

TSplineCubic::~TSplineCubic() // FUNCTION: SHH 0x10cae800
{
}

TVector TSplineCubic::Interpolate(float fPortion, int nStartKnot) // STUB: SHH 0x10cae840 // Knot pointer lifetimes and linear interpolation yield different register allocation.
{
	TVector newVector;
	if (nStartKnot >= 0 && nStartKnot < m_vKnotList.Length() - 1)
	{
		TTCBKnot* p0 = &m_vKnotList.At(nStartKnot > 0 ? nStartKnot - 1 : 0);
		TTCBKnot* p1 = &m_vKnotList[nStartKnot];
		TTCBKnot* p2 = &m_vKnotList[nStartKnot + 1];
		TTCBKnot* p3 = &m_vKnotList[nStartKnot + 2 < m_vKnotList.Length() ? nStartKnot + 2 : nStartKnot + 1];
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
