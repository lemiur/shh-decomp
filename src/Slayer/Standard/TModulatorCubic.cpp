// flags: /O2 /Ob2
#include "TModulatorCubic.h"
#include "StdArchive.h"
#include "StdMathTrig.h"





// Starts with two points that give a value of 1 from time 0 to time 1. The table is not filled yet.
TModulatorCubic::TModulatorCubic() // FUNCTION: SHH 0x100f6e30
{
	spline.AppendKnot(0, 0.0f, 1.0f, 0.0f);
	spline.AppendKnot(1000, 1.0f, 1.0f, 0.0f);
}
// Nothing to release; the spline frees its own points.
TModulatorCubic::~TModulatorCubic() // FUNCTION: SHH 0x100f6f10
{

}
// Samples the curve, smoothed by a cubic spline, into the table that GetValue() reads.
void TModulatorCubic::GenerateTable() // FUNCTION: SHH 0x100f72b0
{
	spline.InterpolationAxis(2);
	spline.SetTimeToX();

	for (int i = 0; i < (int)sizeof(m_LookupTable) - 1; ++i)
	{
		float fTime = (float)i / (sizeof(m_LookupTable) - 1);
		int nValue = (int)(GetSplineValue(fTime) * 255.0f);
		m_LookupTable[i] = (unsigned char)MClamp(nValue, 0, 255);
	}
	m_LookupTable[sizeof(m_LookupTable) - 1] = m_LookupTable[sizeof(m_LookupTable) - 2];



}
// Adds a point at the end of the spline. Points must come in order of x; GenerateTable() applies them.
void TModulatorCubic::AppendKnot(int nKnot, float x, float y) // FUNCTION: SHH 0x100f6f80
{
	spline.AppendKnot(nKnot, x, y, 0.0f);
}

// Removes all points of the spline; the table keeps its values.
void TModulatorCubic::ClearKnots() // FUNCTION: SHH 0x100f7350
{
	spline.ClearKnotList();
}
// Returns the spline at a time, or 1 if it has no points. The time must not be before the first point.
float TModulatorCubic::GetSplineValue(float aTime) // FUNCTION: SHH 0x100f7110
{
	float y = 1.0f;

	int nCount = spline.GetKnotListSize();

	if (!spline.IsEmpty())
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

			float fPortion = FindValuesWeight(aTime, pKnot->x, pNext->x);
			y = spline.Interpolate(fPortion, nKnot).y;
		}
	}
	return y;



}
// Returns the number of points on the cubic spline.
int TModulatorCubic::GetKnotCount() // FUNCTION: SHH 0x100f7080
{
	return spline.GetKnotListSize();
}
// Reads the position of a point on the cubic spline. Returns false if there is no such point.
bool TModulatorCubic::GetKnotPos(int index, TVector& vPos) // FUNCTION: SHH 0x100f7090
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
// Reads or writes the table and then the points of the cubic spline.
bool TModulatorCubic::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x100f6fc0
{
	bool bSuccess = TModulatorTable::Serialize(aArchive);
	if (bSuccess)
		spline.Serialize(aArchive);

	return bSuccess;

}

// Inline and template instances emitted by this object.
// FUNCTION: SHH 0x100f6e20 ?InterpolationAxis@TSplineMaster@@QAEXE@Z
// FUNCTION: SHH 0x100f6f00 ?GetType@TModulatorCubic@@UAEHXZ
// FUNCTION: SHH 0x100f7000 ?Length@?$TArray@UTTCBKnot@@@@QBEHXZ
// FUNCTION: SHH 0x100f7010 ?Begin@?$TArray@UTTCBKnot@@@@QAEPAUTTCBKnot@@XZ
// FUNCTION: SHH 0x100f7020 ?End@?$TArray@UTTCBKnot@@@@QAEPAUTTCBKnot@@XZ
// FUNCTION: SHH 0x100f7030 ??$DestroyOpt@PAUTTCBKnot@@@detail@opt@@YAXPAUTTCBKnot@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100f7040 ?GetKnotListSize@TSplineMaster@@QAEHXZ
// FUNCTION: SHH 0x100f70e0 ?IsEmpty@?$TArray@UTTCBKnot@@@@QBE_NXZ
// FUNCTION: SHH 0x100f70f0 ??$Destroy@PAUTTCBKnot@@@opt@@YAXPAUTTCBKnot@@0@Z
// FUNCTION: SHH 0x100f7250 ?Clear@?$TArray@UTTCBKnot@@@@QAEXXZ
// FUNCTION: SHH 0x100f7280 ?ClearKnotList@TSplineMaster@@QAEXXZ



// Compiler-generated in this object:
// FUNCTION: SHH 0x100f7050 ??_GTModulatorCubic@@UAEPAXI@Z
