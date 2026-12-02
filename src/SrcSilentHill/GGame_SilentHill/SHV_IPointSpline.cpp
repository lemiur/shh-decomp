#include "SHV_IPointSpline.h"
#include "InstanceManager.h"
#include <limits.h>
#include "TProperty.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"

struct TControlPoint;
struct TSplineCR;
struct TStrippedIPointSpline;

// FUNCTION: SHH 0x10ebcfa0 ??0?$TArray@PAUTControlPoint@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10ebd070 ??0?$TArray@PAUTControlPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10ebd0f0 ??1?$TArray@PAUTControlPoint@@@@UAE@XZ
// FUNCTION: SHH 0x10ebd1e0 ?Clear@?$TArray@PAUTControlPoint@@@@QAEXXZ
// FUNCTION: SHH 0x10ebd260 ?Reset@?$TArray@PAUTControlPoint@@@@QAEXXZ
// FUNCTION: SHH 0x10ebd310 ?OnHeapSwitch@?$TArray@PAUTControlPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10ebd350 ?OnHeapReset@?$TArray@PAUTControlPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10ebd410 ?Add@?$TArray@PAUTControlPoint@@@@QAEHABQAUTControlPoint@@@Z
// FUNCTION: SHH 0x10ebd830 ?Remove@?$TArray@PAUTControlPoint@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ebde60 ??0?$TArray@PAUTSplineCR@@@@QAE@XZ
// FUNCTION: SHH 0x10ebdee0 ??1?$TArray@PAUTSplineCR@@@@UAE@XZ
// FUNCTION: SHH 0x10ebdfd0 ?OnHeapSwitch@?$TArray@PAUTSplineCR@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe010 ?OnHeapReset@?$TArray@PAUTSplineCR@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe0d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEHABQAUTSplineCR@@@Z
// FUNCTION: SHH 0x10ebe230 ?Remove@?$TArray@PAUTSplineCR@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ebe2a0 ?Contains@?$TArray@PAUTSplineCR@@@@QBE_NABQAUTSplineCR@@@Z
// FUNCTION: SHH 0x10ebe3c0 ??0?$TArray@PAUTStrippedIPointSpline@@@@QAE@XZ
// FUNCTION: SHH 0x10ebe440 ??1?$TArray@PAUTStrippedIPointSpline@@@@UAE@XZ
// FUNCTION: SHH 0x10ebe530 ?OnHeapSwitch@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe570 ?OnHeapReset@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe630 ?Add@?$TArray@PAUTStrippedIPointSpline@@@@QAEHABQAUTStrippedIPointSpline@@@Z
// FUNCTION: SHH 0x10ebe790 ?Contains@?$TArray@PAUTStrippedIPointSpline@@@@QBE_NABQAUTStrippedIPointSpline@@@Z
// FUNCTION: SHH 0x10ebe890 ??_G?$TArray@PAUTControlPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebea30 ??_E?$TArray@PAUTSplineCR@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebea70 ??_G?$TArray@PAUTStrippedIPointSpline@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebeab0 ?At@?$TArray@PAUTControlPoint@@@@QAEAAPAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ebeba0 ?At@?$TArray@PAUTControlPoint@@@@QBEABQAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ebed20 ?Erase@?$TArray@PAUTControlPoint@@@@QAEXPAPAUTControlPoint@@0@Z
// FUNCTION: SHH 0x10ebee00 ?Expand@?$TArray@PAUTControlPoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebeea0 ?MoveToNewBuffer@?$TArray@PAUTControlPoint@@@@AAEXXZ
// FUNCTION: SHH 0x10ebf160 ?At@?$TArray@PAUTSplineCR@@@@QAEAAPAUTSplineCR@@H@Z
// FUNCTION: SHH 0x10ebf250 ?Erase@?$TArray@PAUTSplineCR@@@@QAEXPAPAUTSplineCR@@0@Z
// FUNCTION: SHH 0x10ebf330 ?Expand@?$TArray@PAUTSplineCR@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebf3d0 ?MoveToNewBuffer@?$TArray@PAUTSplineCR@@@@AAEXXZ
// FUNCTION: SHH 0x10ebf7d0 ?Expand@?$TArray@PAUTStrippedIPointSpline@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebf870 ?MoveToNewBuffer@?$TArray@PAUTStrippedIPointSpline@@@@AAEXXZ
// FUNCTION: SHH 0x10ec0370 ?SetAllocLength@?$TArray@PAUTControlPoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0520 ?Allocate@?$TArray@PAUTControlPoint@@@@CAPAPAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ec0570 ??$Add@PBQAUTControlPoint@@@?$TArray@PAUTControlPoint@@@@QAEXPBQAUTControlPoint@@0@Z
// FUNCTION: SHH 0x10ec09d0 ?SetAllocLength@?$TArray@PAUTSplineCR@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0b80 ?Allocate@?$TArray@PAUTSplineCR@@@@CAPAPAUTSplineCR@@H@Z
// FUNCTION: SHH 0x10ec0bd0 ?SetAllocLength@?$TArray@PAUTStrippedIPointSpline@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0d80 ?Allocate@?$TArray@PAUTStrippedIPointSpline@@@@CAPAPAUTStrippedIPointSpline@@H@Z
// FUNCTION: SHH 0x10ec1010 ?Erase@?$TArray@PAUTStrippedIPointSpline@@@@QAEXPAPAUTStrippedIPointSpline@@0@Z

template TArray<TControlPoint*>::TArray(TArray<TControlPoint*> const&);
template TArray<TControlPoint*>::TArray();
template TArray<TControlPoint*>::~TArray();
template void TArray<TControlPoint*>::Clear();
template void TArray<TControlPoint*>::Reset();
template void TArray<TControlPoint*>::OnHeapSwitch();
template void TArray<TControlPoint*>::OnHeapReset();
template int TArray<TControlPoint*>::Add(TControlPoint* const&);
template bool TArray<TControlPoint*>::Remove(int);
template TArray<TSplineCR*>::TArray();
template TArray<TSplineCR*>::~TArray();
template void TArray<TSplineCR*>::OnHeapSwitch();
template void TArray<TSplineCR*>::OnHeapReset();
template int TArray<TSplineCR*>::Add(TSplineCR* const&);
template bool TArray<TSplineCR*>::Remove(int);
template bool TArray<TSplineCR*>::Contains(TSplineCR* const&)const ;
template TArray<TStrippedIPointSpline*>::TArray();
template TArray<TStrippedIPointSpline*>::~TArray();
template void TArray<TStrippedIPointSpline*>::OnHeapSwitch();
template void TArray<TStrippedIPointSpline*>::OnHeapReset();
template int TArray<TStrippedIPointSpline*>::Add(TStrippedIPointSpline* const&);
template bool TArray<TStrippedIPointSpline*>::Contains(TStrippedIPointSpline* const&)const ;
template TControlPoint*& TArray<TControlPoint*>::At(int);
template TControlPoint* const& TArray<TControlPoint*>::At(int)const ;
template void TArray<TControlPoint*>::Erase(TControlPoint**, TControlPoint**);
template void TArray<TControlPoint*>::Expand(int);
template void TArray<TControlPoint*>::MoveToNewBuffer();
template TSplineCR*& TArray<TSplineCR*>::At(int);
template void TArray<TSplineCR*>::Erase(TSplineCR**, TSplineCR**);
template void TArray<TSplineCR*>::Expand(int);
template void TArray<TSplineCR*>::MoveToNewBuffer();
template void TArray<TStrippedIPointSpline*>::Expand(int);
template void TArray<TStrippedIPointSpline*>::MoveToNewBuffer();
template void TArray<TControlPoint*>::SetAllocLength(int);
template TControlPoint** TArray<TControlPoint*>::Allocate(int);
template void TArray<TControlPoint*>::Add<TControlPoint* const*>(TControlPoint* const*, TControlPoint* const*);
template void TArray<TSplineCR*>::SetAllocLength(int);
template TSplineCR** TArray<TSplineCR*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::SetAllocLength(int);
template TStrippedIPointSpline** TArray<TStrippedIPointSpline*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::Erase(TStrippedIPointSpline**, TStrippedIPointSpline**);
// FUNCTION: SHH 0x10ebec90 ?Add@?$TArray@PAUTControlPoint@@@@QAEXABU1@@Z
template void TArray<TControlPoint*>::Add(TArray<TControlPoint*> const&);

TControlPoint::TControlPoint() // FUNCTION: SHH 0x10ead200
{
	m_position.Zero();
	m_up.Zero();
	m_bLinear = false;
	m_deviationLeft = 0.0f;
	m_deviationRight = 0.0f;
	m_deviationUp = 0.0f;
	m_deviationDown = 0.0f;
	m_distanceToNextPoint = 0.0f;
	m_firstEighthDistance = 0.0f;
	m_secondEighthDistance = 0.0f;
	m_thirdEighthDistance = 0.0f;
	m_fourthEighthDistance = 0.0f;
	m_fifthEighthDistance = 0.0f;
	m_sixthEighthDistance = 0.0f;
	m_seventhEighthDistance = 0.0f;
	m_eighthEighthDistance = 0.0f;
}

TControlPoint::TControlPoint(const TVector& position, const TVector& up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft) // FUNCTION: SHH 0x10ead350
{
	m_distanceToNextPoint = 0.0f;
	m_firstEighthDistance = 0.0f;
	m_secondEighthDistance = 0.0f;
	m_thirdEighthDistance = 0.0f;
	m_fourthEighthDistance = 0.0f;
	m_fifthEighthDistance = 0.0f;
	m_sixthEighthDistance = 0.0f;
	m_seventhEighthDistance = 0.0f;
	m_eighthEighthDistance = 0.0f;
	m_position = position;
	m_up = up;
	m_bLinear = bLinear;
	m_deviationUp = DeviationUp;
	m_deviationDown = DeviationDown;
	m_deviationRight = DeviationRight;
	m_deviationLeft = DeviationLeft;
}

TStrippedIPointSpline::TStrippedIPointSpline() // FUNCTION: SHH 0x10eaceb0
{
	m_id = -1;
	m_position.Zero();
	m_up.Set(0.0f, 1.0f, 0.0f);
	m_deviationRight = 0.0f;
	m_deviationLeft = 0.0f;
	m_deviationUp = 0.0f;
	m_deviationDown = 0.0f;
	m_bLinear = false;
	m_nextPointID = -2;
	m_pNext = 0;
	m_bNextPointIsNewSpline = false;
}

TSplineCR::TSplineCR() : m_id(-1) // FUNCTION: SHH 0x10ead470
{
	m_bInited = false;
	m_bArcLengthsCalculated = false;
	m_totalLength = 0.0f;
	m_bRenderSpline = false;
	m_bRenderVolume = false;
	m_nextSplineID = -2;
	m_pNextSpline = 0;
	m_numCombinedSegments = 0;
}

unsigned int TSplineCR::CalculateNumCombinedSegments() // FUNCTION: SHH 0x10eb3000
{
	m_numCombinedSegments = 0;
	TSplineCR* pSpline = this;
	while (pSpline)
	{
		m_numCombinedSegments += pSpline->m_dpControlPoints.Length() - 3;
		if (m_pNextSpline)
		{
			pSpline = pSpline->m_pNextSpline;
		}
		else
		{
			pSpline = 0;
		}
	}
	return m_numCombinedSegments;
}

TControlPoint* TSplineCR::GetControlPoint(unsigned int index) // FUNCTION: SHH 0x10eaeef0
{
	// guess: the original returns a point only past the end of the array (the compare is unsigned, index > count)
	if (index > m_dpControlPoints.Length())
	{
		return m_dpControlPoints.At(index);
	}
	return 0;
}

TControlPoint* TSplineCR::GetFirstTruControlPoint() // FUNCTION: SHH 0x10eaef30
{
	return GetControlPoint(1);
}

TControlPoint* TSplineCR::GetLastTruControlPoint() // FUNCTION: SHH 0x10eaef50
{
	if (m_pNextSpline)
	{
		return m_pNextSpline->GetLastTruControlPoint();
	}
	int nCount = m_dpControlPoints.Length();
	return GetControlPoint(nCount - 2);
}

void TSplineCR::SetRenderSpline(bool bEnable) // FUNCTION: SHH 0x10eb1590
{
	m_bRenderSpline = bEnable;
	if (m_pNextSpline)
	{
		m_pNextSpline->SetRenderSpline(bEnable);
	}
}

void TSplineCR::SetRenderVolume(bool bEnable) // FUNCTION: SHH 0x10eb15c0
{
	m_bRenderVolume = bEnable;
	if (m_pNextSpline)
	{
		m_pNextSpline->SetRenderVolume(bEnable);
	}
}

TSplineCR* TSplineCR::Reverse() // FUNCTION: SHH 0x10eb3b60
{
	TSplineCR* pReversed = Reverse(0);
	pReversed->CalculateNumCombinedSegments();
	return pReversed;
}

TSplineCR* TSplineCR::Reverse(TSplineCR* pPrevSpline) // STUB: SHH 0x10eb3b90
{
	TSplineCR* pReversed = this;
	TArray<TControlPoint *> dPoints(m_dpControlPoints);
	m_dpControlPoints.Clear();
	while (dPoints.Length())
	{
		m_dpControlPoints.Add(dPoints.At(dPoints.Length() - 1));
		dPoints.Remove(dPoints.Length() - 1);
	}
	if (m_pNextSpline)
	{
		pReversed = m_pNextSpline->Reverse(this);
	}
	if (pPrevSpline)
	{
		m_nextSplineID = pPrevSpline->m_id;
		m_pNextSpline = pPrevSpline;
	}
	else
	{
		m_nextSplineID = -2;
		m_pNextSpline = 0;
	}
	return pReversed;
}

struct TStrippedIPointSpline;
struct TControlPoint;
struct TArchive;
struct TProperty;
struct TRTTI;
// FUNCTION: SHH 0x10ebd8a0 ??0?$TArray@UTStrippedIPointSpline@@@@QAE@XZ
template TArray<TStrippedIPointSpline>::TArray();
// FUNCTION: SHH 0x10ebd920 ??1?$TArray@UTStrippedIPointSpline@@@@UAE@XZ
template TArray<TStrippedIPointSpline>::~TArray();
// FUNCTION: SHH 0x10ebda30 ?Reset@?$TArray@UTStrippedIPointSpline@@@@QAEXXZ
template void TArray<TStrippedIPointSpline>::Reset();
// FUNCTION: SHH 0x10ebdb00 ?OnHeapSwitch@?$TArray@UTStrippedIPointSpline@@@@UAEXXZ
template void TArray<TStrippedIPointSpline>::OnHeapSwitch();
// FUNCTION: SHH 0x10ebdb40 ?OnHeapReset@?$TArray@UTStrippedIPointSpline@@@@UAEXXZ
template void TArray<TStrippedIPointSpline>::OnHeapReset();
// FUNCTION: SHH 0x10ebdc20 ?Add@?$TArray@UTStrippedIPointSpline@@@@QAEHABUTStrippedIPointSpline@@@Z
template int TArray<TStrippedIPointSpline>::Add(TStrippedIPointSpline const&);
// FUNCTION: SHH 0x10ebe7f0 ??$ClearAndDelete@U?$TArray@PAUTControlPoint@@@@@@YAXAAU?$TArray@PAUTControlPoint@@@@@Z
template void ClearAndDelete<TArray<TControlPoint*> >(TArray<TControlPoint*>&);
// FUNCTION: SHH 0x10ebef50 ?At@?$TArray@UTStrippedIPointSpline@@@@QAEAAUTStrippedIPointSpline@@H@Z
template TStrippedIPointSpline& TArray<TStrippedIPointSpline>::At(int);
// FUNCTION: SHH 0x10ebf040 ?Expand@?$TArray@UTStrippedIPointSpline@@@@AAEXH@Z
template void TArray<TStrippedIPointSpline>::Expand(int);
// FUNCTION: SHH 0x10ebf0e0 ?MoveToNewBuffer@?$TArray@UTStrippedIPointSpline@@@@AAEXXZ
template void TArray<TStrippedIPointSpline>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ebf920 ??1?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAE@XZ
template TProperty_GroupList<TStrippedIPointSpline>::~TProperty_GroupList();
// FUNCTION: SHH 0x10ebf940 ?GetTypeInfo@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TStrippedIPointSpline>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10ebf970 ?IsTypeOf@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TStrippedIPointSpline>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10ebf9f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TStrippedIPointSpline>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10ebfa20 ?GetTypeName@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEPBDXZ
template char const* TProperty_GroupList<TStrippedIPointSpline>::GetTypeName();
// FUNCTION: SHH 0x10ebfa40 ?NewProperty@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TStrippedIPointSpline>::NewProperty()const ;
// FUNCTION: SHH 0x10ebfb20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TStrippedIPointSpline>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10ebfb50 ?GetValue@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UBEPAUTStrippedIPointSpline@@QAXF@Z
template TStrippedIPointSpline* TProperty_GroupList<TStrippedIPointSpline>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10ebfbf0 ?SetValue@?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEXPAXABQAUTStrippedIPointSpline@@F@Z
template void TProperty_GroupList<TStrippedIPointSpline>::SetValue(void*, TStrippedIPointSpline* const&, short);
// FUNCTION: SHH 0x10ebfc70 ?SerializeList@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TStrippedIPointSpline>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10ebfd70 ?SerializeItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TStrippedIPointSpline>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ebfdd0 ?ConstrainItem@?$TProperty_GroupList@UTStrippedIPointSpline@@@@MAEXPAXF@Z
template void TProperty_GroupList<TStrippedIPointSpline>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10ebfe10 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::NewProperty()const ;
// FUNCTION: SHH 0x10ebfec0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10ebff40 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10ebff80 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10ebffc0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10ec0020 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ec00a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::Constrain(void*, short);
// FUNCTION: SHH 0x10ec0150 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTStrippedIPointSpline@@@@QAX@Z
template TArray<TStrippedIPointSpline>& TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10ec01b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTStrippedIPointSpline@@QAXF@Z
template TStrippedIPointSpline& TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10ec0270 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@UTStrippedIPointSpline@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TStrippedIPointSpline>, TStrippedIPointSpline, TProperty_GroupInterface, TStrippedIPointSpline*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10ec05b0 ?SetLength@?$TArray@UTStrippedIPointSpline@@@@QAEXHABUTStrippedIPointSpline@@@Z
template void TArray<TStrippedIPointSpline>::SetLength(int, TStrippedIPointSpline const&);
// FUNCTION: SHH 0x10ec06f0 ?Remove@?$TArray@UTStrippedIPointSpline@@@@QAE_NH@Z
template bool TArray<TStrippedIPointSpline>::Remove(int);
// FUNCTION: SHH 0x10ec0760 ?SetAllocLength@?$TArray@UTStrippedIPointSpline@@@@QAEXH@Z
template void TArray<TStrippedIPointSpline>::SetAllocLength(int);
// FUNCTION: SHH 0x10ec08c0 ?Allocate@?$TArray@UTStrippedIPointSpline@@@@CAPAUTStrippedIPointSpline@@H@Z
template TStrippedIPointSpline* TArray<TStrippedIPointSpline>::Allocate(int);
// FUNCTION: SHH 0x10ec0dd0 ??$rtti_cast@U?$TProperty_GroupList@UTStrippedIPointSpline@@@@@@YAPAU?$TProperty_GroupList@UTStrippedIPointSpline@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TStrippedIPointSpline>* rtti_cast<TProperty_GroupList<TStrippedIPointSpline> >(TRTTI*);
// FUNCTION: SHH 0x10ec0e40 ?Erase@?$TArray@UTStrippedIPointSpline@@@@QAEXPAUTStrippedIPointSpline@@0@Z
template void TArray<TStrippedIPointSpline>::Erase(TStrippedIPointSpline*, TStrippedIPointSpline*);
// FUNCTION: SHH 0x10ebe8d0 ??_G?$TArray@UTStrippedIPointSpline@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ec02f0 ??_G?$TProperty_GroupList@UTStrippedIPointSpline@@@@UAEPAXI@Z

void TStrippedIPointSpline::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10eacfa0
{
	pScriptDef->Prop_AddInt("MGR_THE_ID", m_id, 6, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("MGR_NEXTPOINT_ID", m_nextPointID, 6, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("MGR_POSITION_X", m_position.x, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_POSITION_Y", m_position.y, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_POSITION_Z", m_position.z, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_X", m_up.x, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_Y", m_up.y, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_UP_Z", m_up.z, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_RIGHT", m_deviationRight, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_LEFT", m_deviationLeft, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_UP", m_deviationUp, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("MGR_DEV_DOWN", m_deviationDown, 6, -1e38f, 1e38f);
	pScriptDef->Prop_AddBool("MGR_LINEAR", m_bLinear, 6);
	pScriptDef->Prop_AddBool("MGR_NEXTPOINTISNEWSPLINE", m_bNextPointIsNewSpline, 6);
}

float TSplineCR::GetSplineTime() // STUB: SHH 0x10eaef90
{
	float fTime = m_dpControlPoints.Length() - 2.00001f;
	fTime = (0.0 <= fTime) ? fTime : 0.0f;
	if (m_pNextSpline)
	{
		fTime = m_pNextSpline->GetSplineTime() + fTime;
	}
	return fTime;
}