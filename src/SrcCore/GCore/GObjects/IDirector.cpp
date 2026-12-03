// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "IDirector.h"
#include "StdHash.h"
#include "Slayer/standard/TPropertySystem.h"
#include "InstanceManager.h"
#include "StdTime.h"
#include "StdString.h"












int TDirectorItem::TItemList::ChildIdx(IObject* pObject, const char* pszName) // FUNCTION: SHH 0x10761b90
{
	int nReturn = -1;

	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		if (pItem->GetObject() == pObject && (!pszName || StrCmp(pItem->GetName(), pszName) == 0))
		{
			nReturn = ii;
			break;
		}
	}





	return nReturn;
}

void TDirectorItem::TItemList::RemoveChild(int nIndex) // FUNCTION: SHH 0x10761c20
{
	delete (*this)[nIndex];
	Remove(nIndex);
}

void TDirectorItem::TItemList::Init(TDirectorItem::TItemList& aRuntimeList) // FUNCTION: SHH 0x10761c90
{
	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		if (pItem->GetObject())
		{
			aRuntimeList.Add(pItem);
		}
	}

	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		pItem->Init();
		pItem->GetItemList().Init(aRuntimeList);
	}
}

void TDirectorItem::TItemList::Reorder(TDirectorItem* pItemChild, TDirectorItem* pItemAfter) // STUB: SHH 0x10761d50
{
	Remove(Idx(pItemChild));
	InsertAtIndex(Idx(pItemAfter) + 1, pItemChild);
}







TDirectorItem::TDirectorItem(IObject* pObject, const char* pszName) // FUNCTION: SHH 0x10761d90
{
	m_pObject = pObject;
	m_strName = pszName;
	m_nCinematicIndex = -1;
	m_pCinematic = 0;

}

TDirectorItem::TDirectorItem(const TDirectorItem& aItem) // FUNCTION: SHH 0x10761e80
{
	m_pObject = aItem.m_pObject;
	m_strName = aItem.m_strName;
	m_aItemList = aItem.m_aItemList;
	m_nCinematicIndex = -1;
	m_pCinematic = 0;


	Init();
}

TDirectorItem::~TDirectorItem() // FUNCTION: SHH 0x10761f70
{
	ClearAndDelete(m_aItemList);
}




















































































































































































































































































TArchive& operator<<(TArchive& aArchive, TDirectorItem*& pItem) // FUNCTION: SHH 0x10762b10
{
	if (aArchive.IsReading())
	{
		pItem = new TDirectorItem(0, "");
	}

	pItem->Serialize(aArchive);

	return aArchive;
}








void TDirectorItemListImpl::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10762bc0
{
	if (aArchive.IsReading())
	{
		ClearAndDelete(*this);
	}


	TArray<TDirectorItem*>& aList = *this;
	aArchive << aList;

}

void TDirectorItemListImpl::UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10762c10
{
	for (int ii = Length() - 1; ii >= 0; --ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		if (!pItem->UpdateRefLinks(aRefLinkHash, nRefType))
		{
			RemoveChild(ii);
		}
	}
}

bool TDirectorItemListImpl::IsRef(unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10762c80
{
	bool bReturn = false;

	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		if ((*this)[ii]->IsRef(nRef, nRefType))
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TDirectorItemListImpl::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10762d00
{
	for (int ii = Length() - 1; ii >= 0; --ii)
	{
		if (!(*this)[ii]->UpdateRef(nRefOld, nRefNew, nRefType))
		{
			RemoveChild(ii);
		}
	}
}

void TDirectorItemListImpl::AccumulateRef(TArray<unsigned char *>& aRefArray, int nRefType) // FUNCTION: SHH 0x10762d80
{
	for (int ii = 0, iTotal = Length(); ii < iTotal; ++ii)
	{
		(*this)[ii]->AccumulateRef(aRefArray, nRefType);
	}
}







INSTANCE_IMPLEMENT(IDirector, IStreamedCinematicManager) // FUNCTION: SHH 0x10762de0 // FUNCTION: SHH 0x10762df0 // FUNCTION: SHH 0x10762e00 // FUNCTION: SHH 0x10762e10 // FUNCTION: SHH 0x10762e20

































IDirector::~IDirector() // FUNCTION: SHH 0x107631e0
{
	ClearAndDelete(m_aItemList);
}





































































































void IDirector::UnTrigger() // FUNCTION: SHH 0x10763cb0
{
	IObject::UnTrigger();
	Cine_Play(m_eStateWhenUntriggered, false);
}









void IDirector::StopRunning(TDirectorItem* pItem, float fSplitTime) // FUNCTION: SHH 0x10763d80
{
	pItem->Run(fSplitTime);
}
































































































float IDirector::GetLastEventTime() // STUB: SHH 0x107642c0 (x87 divide operand order)
{





















	int nLength = GetStreamedCinematicLength();
	return nLength / static_cast<float>(TTickTime::m_tps);
}








































































































































float IDirector::Cine_GetLastEventTime() // FUNCTION: SHH 0x10764800
{
	return GetLastEventTime();
}


void IDirector::UpdateCinematicTree() // FUNCTION: SHH 0x10764820
{
	for (int ii = 0, iTotal = m_aItemList.Length(); ii < iTotal; ++ii)
	{
		m_aItemList[ii]->UpdateCinematicTree();
	}
}

TDirectorItem::TItemList& IDirector::GetItemList(TDirectorItem* pItem) // FUNCTION: SHH 0x10764880
{
	return pItem ? pItem->GetItemList() : m_aItemList;
}











void IDirector::RemoveCinematicItem(TDirectorItem* pItemParent, TDirectorItem* pItem) // FUNCTION: SHH 0x10764980
{
	GetItemList(pItemParent).RemoveChild(GetItemList(pItemParent).Idx(pItem));
}

void IDirector::SlayEd_Init() // FUNCTION: SHH 0x10763370
{
	UpdateCinematicTree();
}

// FUNCTION: SHH 0x107662c0 ??0?$TArray@PAUTDirectorItem@@@@QAE@XZ
// FUNCTION: SHH 0x10766340 ??1?$TArray@PAUTDirectorItem@@@@UAE@XZ
// FUNCTION: SHH 0x10766510 ?Clear@?$TArray@PAUTDirectorItem@@@@QAEXXZ
// FUNCTION: SHH 0x10766590 ?OnHeapSwitch@?$TArray@PAUTDirectorItem@@@@UAEXXZ
// FUNCTION: SHH 0x107665d0 ?OnHeapReset@?$TArray@PAUTDirectorItem@@@@UAEXXZ
// FUNCTION: SHH 0x10766690 ?Add@?$TArray@PAUTDirectorItem@@@@QAEHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107667f0 ?InsertAtIndex@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107668f0 ?Remove@?$TArray@PAUTDirectorItem@@@@QAE_NH@Z
// FUNCTION: SHH 0x10766960 ?Idx@?$TArray@PAUTDirectorItem@@@@QBEHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x10766e40 ??_G?$TArray@PAUTDirectorItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10767630 ?Reset@?$TArray@PAUTDirectorItem@@@@QAEXXZ
// FUNCTION: SHH 0x107676e0 ?SetLength@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107677e0 ?At@?$TArray@PAUTDirectorItem@@@@QAEAAPAUTDirectorItem@@H@Z
// FUNCTION: SHH 0x10767c20 ?Erase@?$TArray@PAUTDirectorItem@@@@QAEXPAPAUTDirectorItem@@0@Z
// FUNCTION: SHH 0x10767d00 ?Expand@?$TArray@PAUTDirectorItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10767da0 ?MoveToNewBuffer@?$TArray@PAUTDirectorItem@@@@AAEXXZ
// FUNCTION: SHH 0x10767f10 ?SetAllocLength@?$TArray@PAUTDirectorItem@@@@QAEXH@Z
// FUNCTION: SHH 0x107680c0 ?Allocate@?$TArray@PAUTDirectorItem@@@@CAPAPAUTDirectorItem@@H@Z
// FUNCTION: SHH 0x10768110 ??$Add@PBQAUTDirectorItem@@@?$TArray@PAUTDirectorItem@@@@QAEXPBQAUTDirectorItem@@0@Z

template TArray<TDirectorItem*>::TArray();
template TArray<TDirectorItem*>::~TArray();
template void TArray<TDirectorItem*>::Clear();
template void TArray<TDirectorItem*>::OnHeapSwitch();
template void TArray<TDirectorItem*>::OnHeapReset();
template int TArray<TDirectorItem*>::Add(TDirectorItem* const&);
template void TArray<TDirectorItem*>::InsertAtIndex(int, TDirectorItem* const&);
template bool TArray<TDirectorItem*>::Remove(int);
template int TArray<TDirectorItem*>::Idx(TDirectorItem* const&)const ;
template void TArray<TDirectorItem*>::Reset();
template void TArray<TDirectorItem*>::SetLength(int, TDirectorItem* const&);
template TDirectorItem*& TArray<TDirectorItem*>::At(int);
template void TArray<TDirectorItem*>::Erase(TDirectorItem**, TDirectorItem**);
template void TArray<TDirectorItem*>::Expand(int);
template void TArray<TDirectorItem*>::MoveToNewBuffer();
template void TArray<TDirectorItem*>::SetAllocLength(int);
template TDirectorItem** TArray<TDirectorItem*>::Allocate(int);
template void TArray<TDirectorItem*>::Add<TDirectorItem* const*>(TDirectorItem* const*, TDirectorItem* const*);
// FUNCTION: SHH 0x10768150 ?Clear@?$THash@PAUTDirectorItem@@@@QAEXXZ
template void THash<TDirectorItem*>::Clear();
// FUNCTION: SHH 0x107681f0 ?FreeNode@?$THash@PAUTDirectorItem@@@@IAEXPAUTHashNode@1@@Z
template void THash<TDirectorItem*>::FreeNode(THash<TDirectorItem*>::THashNode*);
// FUNCTION: SHH 0x107678d0 ?Add@?$TArray@PAUTDirectorItem@@@@QAEXABU1@@Z
template void TArray<TDirectorItem*>::Add(TArray<TDirectorItem*> const&);
// FUNCTION: SHH 0x10766430 ??4?$TArray@PAUTDirectorItem@@@@QAEAAU0@ABU0@@Z
template TArray<TDirectorItem*>& TArray<TDirectorItem*>::operator=(TArray<TDirectorItem*> const&);

// FUNCTION: SHH 0x107669c0 ??$ClearAndDelete@UTItemList@TDirectorItem@@@@YAXAAUTItemList@TDirectorItem@@@Z
template void ClearAndDelete<TDirectorItem::TItemList>(TDirectorItem::TItemList&);

// FUNCTION: SHH 0x10766bc0 ??$ClearAndDelete@UTDirectorItemListImpl@@@@YAXAAUTDirectorItemListImpl@@@Z
template void ClearAndDelete<TDirectorItemListImpl>(TDirectorItemListImpl&);
// FUNCTION: SHH 0x10768280 ?CreateInstance@?$TScriptDefTemplate@UIDirector@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IDirector>::CreateInstance();
// FUNCTION: SHH 0x10768400 ?GetTypeInfo@?$TScriptDefTemplate@UIDirector@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IDirector>::GetTypeInfo();
// FUNCTION: SHH 0x10768430 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDirector@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IDirector>::CreateDefaultInstance();

// STUB: SHH 0x10766ca0 ??$Prop_AddData@UTDirectorItemListImpl@@@TPropertySystem@@QAEPAUTProperty@@PBDAAUTDirectorItemListImpl@@G@Z
template TProperty* TPropertySystem::Prop_AddData<TDirectorItemListImpl>(const char*, TDirectorItemListImpl&, unsigned short);
// FUNCTION: SHH 0x10766e80 ?GetTypeInfo@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10766eb0 ?IsTypeOf@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10766f30 ?GetParentTypeInfo@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10766f60 ?GetTypeName@?$TProperty_Data@UTDirectorItemListImpl@@@@UAEPBDXZ
// FUNCTION: SHH 0x10766f80 ??1?$TProperty_Data@UTDirectorItemListImpl@@@@UAE@XZ
// FUNCTION: SHH 0x10766fb0 ?NewProperty@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10767060 ?GetPropType@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEIXZ
// FUNCTION: SHH 0x10767080 ?GetPropTypeName@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEPBDXZ
// STUB: SHH 0x107670a0 ?SetString@?$TProperty_Data@UTDirectorItemListImpl@@@@UAEXABUTString@@QAXF@Z
// FUNCTION: SHH 0x107671a0 ?GetString@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTString@@QAXF@Z
// FUNCTION: SHH 0x107671e0 ?GetListLength@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEHQAX@Z
// FUNCTION: SHH 0x107672f0 ?GetValue@?$TProperty_Data@UTDirectorItemListImpl@@@@MBEAAUTDirectorItemListImpl@@QAXF@Z
// FUNCTION: SHH 0x10767410 ?Serialize@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10767480 ?Constrain@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x10767490 ?UpdateRefLinks@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXAAU?$THash@PAE@@H@Z
// FUNCTION: SHH 0x107674e0 ?IsRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAE_NQAXPAEH@Z
// FUNCTION: SHH 0x10767530 ?UpdateRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXPAE1H@Z
// FUNCTION: SHH 0x10767590 ?AccumulateRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXAAU?$TArray@PAE@@H@Z
// FUNCTION: SHH 0x107675e0 ??_G?$TProperty_Data@UTDirectorItemListImpl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10765f90 ??1TItemList@TDirectorItem@@UAE@XZ
// FUNCTION: SHH 0x10765fb0 ??_ETItemList@TDirectorItem@@UAEPAXI@Z
// FUNCTION: SHH 0x10765ff0 ?Played@IStreamedCinematicManager@@UAE_NXZ
// FUNCTION: SHH 0x10766010 ?GetTypeInfo@IDirector@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10766040 ?IsTypeOf@IDirector@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107660e0 ?IsTypeOf@IStreamedCinematicManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10766170 ?GetParentTypeInfo@IDirector@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107661a0 ?GetTypeName@IDirector@@UAEPBDXZ
// FUNCTION: SHH 0x107661c0 ?IsEditorType@IDirector@@UBE_NXZ
// FUNCTION: SHH 0x107661d0 ??_EIDirector@@UAEPAXI@Z
// FUNCTION: SHH 0x10766210 ??1TDirectorItemListImpl@@UAE@XZ
// FUNCTION: SHH 0x10766230 ??1TDirectorItemHash@@QAE@XZ
// STUB: SHH 0x10766280 ??_ETDirectorItemListImpl@@UAEPAXI@Z
// STUB: SHH 0x10766aa0 ??$?6PAUTDirectorItem@@@@YAAAUTArchive@@AAU0@AAU?$TArray@PAUTDirectorItem@@@@@Z
// STUB: SHH 0x10767960 ?Insert@?$TArray@PAUTDirectorItem@@@@QAEPAPAUTDirectorItem@@PAPAU2@ABQAU2@@Z
// FUNCTION: SHH 0x10767e50 ??$WriteArrayHeader@PAUTDirectorItem@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUTDirectorItem@@@@@Z
// FUNCTION: SHH 0x107685d0 ??_E?$TScriptDefTemplate@UIDirector@@@@UAEPAXI@Z
