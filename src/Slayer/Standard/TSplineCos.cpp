// TSplineCos.cpp -- interpolate a spline segment.
// flags: /O2 /Ob2
#include "TSplineCos.h"
#include "StdDynArray.hpp"


inline float CosInterpolate(float value, float min, float max) // FUNCTION: SHH 0x10cae3c0
{
	float ft = value * 3.14159265f;
	float fvalue = (1.0f - cos(ft)) * 0.5f;
	return min * (1.0f - fvalue) + max * fvalue;
}







TSplineCos::TSplineCos() // FUNCTION: SHH 0x10cae430
{
	m_eAxisMode = 2;
}

TSplineCos::~TSplineCos() // FUNCTION: SHH 0x10cae460
{
}

TVector TSplineCos::Interpolate(float fPortion, int nStartKnot) // FUNCTION: SHH 0x10cae4a0
{
	TVector newVector;
	if (nStartKnot >= 0 && nStartKnot < m_vKnotList.Length() - 1)
	{
		if (m_eAxisMode & 1)
		{
			newVector.x = CosInterpolate(fPortion, m_vKnotList[nStartKnot].x, m_vKnotList[nStartKnot + 1].x);
		}
		else
		{
			newVector.x = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].x, m_vKnotList[nStartKnot + 1].x);
		}
		if (m_eAxisMode & 2)
		{
			newVector.y = CosInterpolate(fPortion, m_vKnotList[nStartKnot].y, m_vKnotList[nStartKnot + 1].y);
		}
		else
		{
			newVector.y = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].y, m_vKnotList[nStartKnot + 1].y);
		}
		if (m_eAxisMode & 4)
		{
			newVector.z = CosInterpolate(fPortion, m_vKnotList[nStartKnot].z, m_vKnotList[nStartKnot + 1].z);
		}
		else
		{
			newVector.z = LinearInterpolate(fPortion, m_vKnotList[nStartKnot].z, m_vKnotList[nStartKnot + 1].z);
		}
	}
	return newVector;
}

// FUNCTION: SHH 0x10cae470 ??_ETSplineCos@@UAEPAXI@Z
// FUNCTION: SHH 0x10cae3a0 ?cos@@YAMM@Z
