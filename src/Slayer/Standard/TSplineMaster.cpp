// flags: /O2 /Ob2
#include "TSplineMaster.h"
#include "TSplineCos.h"
#include "TSplineCubic.h"
#include "StdAssert.h"
#include "StdMem_Track.h"






TSplineMaster::TSplineMaster() // FUNCTION: SHH 0x100f9c50
{

}

TSplineMaster::~TSplineMaster() // FUNCTION: SHH 0x100f9c90
{

}

TVector TSplineMaster::Interpolate(float fPortion, int nStartKnot) // FUNCTION: SHH 0x100f9640
{
	TVector newVector;
	if (nStartKnot >= 0 && nStartKnot < m_vKnotList.Length() - 1)
	{
		const TTCBKnot& start = m_vKnotList[nStartKnot];
		const TTCBKnot& end = m_vKnotList[nStartKnot + 1];
		newVector.x = LinearInterpolate(fPortion, start.x, end.x);
		newVector.y = LinearInterpolate(fPortion, start.y, end.y);
		newVector.z = LinearInterpolate(fPortion, start.z, end.z);
	}
	return newVector;
}

int TSplineMaster::AppendKnot(int ntime, float x, float y, float z) // FUNCTION: SHH 0x100fa2b0
{
	TTCBKnot newKnot;
	newKnot.time = ntime;
	newKnot.x = x;
	newKnot.y = y;
	newKnot.z = z;
	m_vKnotList.Push(newKnot);
	return m_vKnotList.Length() - 1;
}

bool TSplineMaster::DeleteKnot(int nKnot) // FUNCTION: SHH 0x100f9e70
{
	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{
		m_vKnotList.Remove(nKnot);
		return true;
	}
	return false;




}

TTCBKnot* TSplineMaster::GetKnot(int nKnot) // FUNCTION: SHH 0x100f9750
{
	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
		return &m_vKnotList[nKnot];
	return 0;



}



void TSplineMaster::SortKnots() // FUNCTION: SHH 0x100f9780
{
	int nKnots = m_vKnotList.Length();
	for (int i = 0; i < nKnots; ++i)
	{
		TTCBKnot tempKnot = m_vKnotList[i];
		int nSwap = -1;
		for (int j = i + 1; j < nKnots; ++j)
		{
			if (m_vKnotList[j].time < tempKnot.time)
				nSwap = j;
		}
		if (nSwap >= 0)
		{
			m_vKnotList[i] = m_vKnotList[nSwap];
			m_vKnotList[nSwap] = tempKnot;
		}
	}




}

void TSplineMaster::SetTimeToX() // FUNCTION: SHH 0x100f98d0
{
	if (m_vKnotList.Length() > 0)
	{
		for (int i = 0; i < m_vKnotList.Length(); ++i)
			m_vKnotList[i].time = static_cast<int>(m_vKnotList[i].x * 100000.0);
	}



}

bool TSplineMaster::SetKnotPosition(int nKnot, float x, float y, float z) // FUNCTION: SHH 0x100f9930
{
	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{
		m_vKnotList[nKnot].x = x;
		m_vKnotList[nKnot].y = y;
		m_vKnotList[nKnot].z = z;

		return true;
	}

	return false;


}

TVector TSplineMaster::GetKnotPosition(int nKnot) // FUNCTION: SHH 0x100f99a0
{
	TVector newVector;
	if (nKnot >= 0 && nKnot < m_vKnotList.Length())
	{
		newVector.x = m_vKnotList[nKnot].x;
		newVector.y = m_vKnotList[nKnot].y;
		newVector.z = m_vKnotList[nKnot].z;
	}
	else
	{
		newVector.x = newVector.y = newVector.z = 0.0f;
	}

	return newVector;

}

void TSplineMaster::SampleKnots() // FUNCTION: SHH 0x100fa310
{
	AppendKnot(0, 0.0f, 0.0f, 0.0f);
	AppendKnot(0, 0.33f, 0.2f, 0.0f);
	AppendKnot(0, 0.66f, 0.8f, 0.0f);
	AppendKnot(0, 1.0f, 0.0f, 0.0f);
}

bool TSplineMaster::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x100fa410
{
	if (aArchive.IsReading())
	{
		m_vKnotList.Clear();
	}
	aArchive << m_vKnotList;
	aArchive << m_eAxisMode;
	return true;
}





TArchive& operator<<(TArchive& aArchive, TSplineMaster*& pSpline) // FUNCTION: SHH 0x100f90c0
{
	int type;

	if (aArchive.IsReading())
	{
		aArchive << type;
		switch (type)
		{
		case 1:
			pSpline = new TSplineCos();
			break;
		case 2:
			pSpline = new TSplineCubic();
			break;
		default:






			ASSERTMSG(0, TString("Invalid TSpline Type! -DAM"));
			break;
		}
	}
	else
	{
		type = pSpline->GetType();
		aArchive << type;
	}

	bool bSerialized = pSpline->Serialize(aArchive);
	if (!pSpline)
	{


		ASSERTMSG(0, TString("Spline doesn't exist, Failure! -DAM"));
	}
	else
	{
		ASSERTMSG(bSerialized, TString("Spline failed to serialize! -DAM"));
	}
	return aArchive;









}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100f9b20 ??_G?$TArray@UTTCBKnot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f9e40 ??_GTSplineMaster@@UAEPAXI@Z



// FUNCTION: SHH 0x100f93e0 ??0?$TArray@UTTCBKnot@@@@QAE@XZ
// FUNCTION: SHH 0x100f9410 ?OnHeapSwitch@?$TArray@UTTCBKnot@@@@UAEXXZ
// FUNCTION: SHH 0x100f9430 ?IsPtrType@?$type_utils@UTTCBKnot@@@@SA_NXZ
// FUNCTION: SHH 0x100f9440 ?IsInGlobalHeap@?$type_utils@UTTCBKnot@@@@SA_NABUTTCBKnot@@@Z
// FUNCTION: SHH 0x100f9450 ?Capacity@?$TArray@UTTCBKnot@@@@QBEHXZ
// FUNCTION: SHH 0x100f9460 ?Allocate@?$TArray@UTTCBKnot@@@@CAPAUTTCBKnot@@H@Z
// FUNCTION: SHH 0x100f9490 ??$placement_new@UTTCBKnot@@U1@@@YAPAUTTCBKnot@@PAXABU0@@Z
// FUNCTION: SHH 0x100f94e0 ??$WriteArrayHeader@UTTCBKnot@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTTCBKnot@@@@@Z
// FUNCTION: SHH 0x100f9580 ??$UninitializedCopyOpt@PAUTTCBKnot@@PAU1@@detail@opt@@YAXPAUTTCBKnot@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100f95e0 ??$MoveOpt@PAUTTCBKnot@@PAU1@@detail@opt@@YAXPAUTTCBKnot@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100f9a30 ??1?$TArray@UTTCBKnot@@@@UAE@XZ
// FUNCTION: SHH 0x100f9ad0 ?OnHeapReset@?$TArray@UTTCBKnot@@@@UAEXXZ
// FUNCTION: SHH 0x100f9b50 ?Erase@?$TArray@UTTCBKnot@@@@QAEXPAUTTCBKnot@@0@Z
// FUNCTION: SHH 0x100f9bf0 ??$UninitializedCopy@PAUTTCBKnot@@PAU1@@opt@@YAXPAUTTCBKnot@@00@Z
// FUNCTION: SHH 0x100f9c20 ??$Move@PAUTTCBKnot@@PAU1@@opt@@YAXPAUTTCBKnot@@00@Z
// FUNCTION: SHH 0x100f9cb0 ?Remove@?$TArray@UTTCBKnot@@@@QAE_NH@Z
// FUNCTION: SHH 0x100f9ce0 ?MoveToNewBuffer@?$TArray@UTTCBKnot@@@@AAEXXZ
// FUNCTION: SHH 0x100f9d50 ?SetAllocLength@?$TArray@UTTCBKnot@@@@QAEXH@Z
// FUNCTION: SHH 0x100f9eb0 ?Expand@?$TArray@UTTCBKnot@@@@AAEXH@Z
// FUNCTION: SHH 0x100f9f20 ?SetLength@?$TArray@UTTCBKnot@@@@QAEXHABUTTCBKnot@@@Z
// FUNCTION: SHH 0x100f9fe0 ?Add@?$TArray@UTTCBKnot@@@@QAEHABUTTCBKnot@@@Z
// FUNCTION: SHH 0x100fa130 ?Push@?$TArray@UTTCBKnot@@@@QAEXABUTTCBKnot@@@Z
// FUNCTION: SHH 0x100fa140 ??$?6UTTCBKnot@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTTCBKnot@@@@@Z
