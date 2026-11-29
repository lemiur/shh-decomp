// flags: /O2 /Ob2
#include "TModulatorLinear.h"
#include "StdDynArray.hpp"
#include "StdArchive.h"
#include "StdMemory.h"





inline unsigned char BRound(float fValue) // FUNCTION: SHH 0x100f7380
{
	int nValue = (int)(fValue + 0.5f);
	if (nValue > 255)
		return 255;
	return nValue < 0 ? (unsigned char)0 : (unsigned char)nValue;
}


TModulatorLinear::TModulatorLinear() // FUNCTION: SHH 0x100f73c0
{
	spline.AppendKnot(0, 0.0f, 1.0f, 0.0f);
	spline.AppendKnot(1000, 1.0f, 1.0f, 0.0f);
}

TModulatorLinear::~TModulatorLinear() // FUNCTION: SHH 0x100f7480
{

}

void TModulatorLinear::GenerateTable() // FUNCTION: SHH 0x100f7740
{

	spline.InterpolationAxis(2);
	spline.SetTimeToX();
	for (int i = 0; i < (int)sizeof(m_LookupTable) - 1; ++i)
	{
		float fTime = (float)i / (sizeof(m_LookupTable) - 1);

		float fValue = GetSplineValue(fTime) * 255.0f;
		m_LookupTable[i] = BRound(fValue);
	}
	m_LookupTable[sizeof(m_LookupTable) - 1] = m_LookupTable[sizeof(m_LookupTable) - 2];
}

void TModulatorLinear::AppendKnot(int nKnot, float x, float y) // FUNCTION: SHH 0x100f74f0
{
	spline.AppendKnot(nKnot, x, y, 0.0f);
}


void TModulatorLinear::ClearKnots() // FUNCTION: SHH 0x100f77f0
{
	spline.ClearKnotList();
}

float TModulatorLinear::GetSplineValue(float aTime) // FUNCTION: SHH 0x100f7600
{
	float y = 1.0f;

	int nCount = spline.GetKnotListSize();

	if (nCount > 0)
	{

		int nKnot;


		for (nKnot = 0; nKnot < nCount; ++nKnot)
		{
			float x = spline.GetKnot(nKnot)->x;
			if (x == aTime)
				break;

			if (x > aTime)
			{
				--nKnot;
				break;
			}
		}




		if (nKnot >= nCount - 1)

		{
			y = spline.GetKnot(nCount - 1)->y;
		}



		else
		{
			TTCBKnot* pKnot = spline.GetKnot(nKnot);

			TTCBKnot* pNext = spline.GetKnot(nKnot + 1);

			if (!pNext) pNext = pKnot;


			float fPortion = (aTime - pKnot->x) / (pNext->x - pKnot->x);
			y = spline.Interpolate(fPortion, nKnot).y;
		}
	}


	return y;

}

int TModulatorLinear::GetKnotCount() // FUNCTION: SHH 0x100f75a0
{
	return spline.GetKnotListSize();
}

bool TModulatorLinear::GetKnotPos(int index, TVector& vPos) // FUNCTION: SHH 0x100f75b0
{
	bool bSuccess = false;

	if (index >= 0 && index < spline.GetKnotListSize())
	{
		TTCBKnot* tKnot = spline.GetKnot(index);

		if (tKnot)
		{
			vPos.x = tKnot->x;
			vPos.y = tKnot->y;
			vPos.z = tKnot->z;
			bSuccess = true;
		}
	}
	return bSuccess;
}

bool TModulatorLinear::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x100f7530
{
	bool bSuccess = TModulatorTable::Serialize(aArchive);
	if (bSuccess)
	{


		spline.Serialize(aArchive);
	}

	return bSuccess;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100f7570 ??_ETModulatorLinear@@UAEPAXI@Z
