// flags: /O2 /Ob2

#include "TProperty.h"
#include "TPropertySystem.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdAssert.h"

// Flag names for the two PC masks are descriptive.
enum
{
	PROPERTY_READ_ONLY_MASK = 0x0011,
	PROPERTY_STATIC = 0x8000
};

TProperty::TProperty() // FUNCTION: SHH 0x100c7840
{

	offset = 0;
	maxItem = 0;
	pszDesc = "";
	flags = 0;
	nSlayEdPropType = 0;
	pszHelpText = "";
	nInstanceCount = 0;
	pPropertySystemOwner = 0;
	pHashNext = 0;
	m_pPropertyPrev = 0;
	m_pPropertyNext = 0;




}

TProperty::~TProperty() // FUNCTION: SHH 0x100c7b00
{
}

TProperty* TProperty::GetFirstProperty() // FUNCTION: SHH 0x100c7b10
{
	return pPropertySystemOwner->GetFirstProperty();
}




void TProperty::SetFirstProperty(TProperty* pProperty) // FUNCTION: SHH 0x100c7b20
{
	pPropertySystemOwner->SetFirstProperty(pProperty);
}

void TProperty::Register() // FUNCTION: SHH 0x100c7b30
{
	CRASH_TRACE();

	if (nInstanceCount == 0)
	{
		TProperty* pProperty = GetFirstProperty();
		if (pProperty)
		{
			pProperty->m_pPropertyPrev = this;
			m_pPropertyNext = pProperty;
		}

		SetFirstProperty(this);
	}

	++nInstanceCount;
}
bool TProperty::Unregister() // FUNCTION: SHH 0x100c7bf0
{
	CRASH_TRACE();
	bool bExists = true;
	--nInstanceCount;



	ASSERT(nInstanceCount >= 0);
	if (nInstanceCount == 0)
	{
		TProperty* pPrev = m_pPropertyPrev;
		TProperty* pNext = m_pPropertyNext;
		if (GetFirstProperty() == this)
			SetFirstProperty(pNext);

		if (pNext)
			pNext->m_pPropertyPrev = pPrev;

		if (pPrev)
			pPrev->m_pPropertyNext = pNext;

		if (!(flags & PROPERTY_STATIC))
			delete this;
		bExists = false;
	}

	return bExists;











}

void TProperty::UnregisterPropertyArray(TArray<TProperty*>& aPropertyArray) // FUNCTION: SHH 0x100c9a50
{
	CRASH_TRACE();

	int nCount = aPropertyArray.Length();
	for (int i = 0; i < nCount; ++i)
	{
		TProperty* pProperty = aPropertyArray[i];
		if (pProperty)
			pProperty->Unregister();
	}

	aPropertyArray.Clear();
}

TProperty* TProperty::FindProperty(TArray<TProperty*>& aPropertyArray, int nOffset, bool bScanChildren) // FUNCTION: SHH 0x100c8f20
{
	CRASH_TRACE();

	TProperty* pResult = 0;
	for (int i = 0; !pResult && i < aPropertyArray.Length(); ++i)
	{
		TProperty* pProperty = aPropertyArray[i];
		if (pProperty)
		{
			if (pProperty->offset == nOffset)
				pResult = pProperty;
			else if (bScanChildren)
			{
				TArray<TProperty*>* pChildren = pProperty->GetChildren();
				if (pChildren)
					pResult = FindProperty(*pChildren, nOffset, bScanChildren);
			}
		}
	}
	return pResult;
}





TProperty* TProperty::FindProperty(TArray<TProperty*>& aPropertyArray, const char* pszDescription, bool bScanChildren) // FUNCTION: SHH 0x100c9020
{
	CRASH_TRACE();

	TProperty* pResult = 0;
	for (int i = 0; !pResult && i < aPropertyArray.Length(); ++i)
	{
		TProperty* pProperty = aPropertyArray[i];
		if (pProperty)
		{
			if (StrCmp(pProperty->pszDesc, pszDescription) == 0)
				pResult = pProperty;
			else if (bScanChildren)
			{
				TArray<TProperty*>* pChildren = pProperty->GetChildren();
				if (pChildren)
					pResult = FindProperty(*pChildren, pszDescription, bScanChildren);
			}
		}
	}
	return pResult;
}





void TProperty::Init(short _offset, const char* _pszDesc, unsigned short _flags) // FUNCTION: SHH 0x100c7d20
{
	if (_pszDesc)
		pszDesc = _pszDesc;
	offset = _offset;


	flags = _flags;
}

void TProperty::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100c7d50
{
	CRASH_TRACE();

	Init(pProperty->offset, pProperty->pszDesc, pProperty->flags & ~PROPERTY_STATIC);

	maxItem = pProperty->maxItem;
	nSlayEdPropType = pProperty->nSlayEdPropType;
	pszHelpText = pProperty->pszHelpText;
	pPropertySystemOwner = pProperty->pPropertySystemOwner;




}

TProperty* TProperty::DuplicateProperty() const // FUNCTION: SHH 0x100c7e30
{
	CRASH_TRACE();

	TProperty* pProperty = NewProperty();
	pProperty->InitProperty(this);
	pProperty->Register();
	return pProperty;
}


const char* TProperty::GetHelpText() // FUNCTION: SHH 0x100c7ee0
{

	return pszHelpText;



}










bool TProperty::Equals(const TProperty* pProperty, bool bCompareDesc) const // STUB: SHH 0x100c7f00 // Boolean short-circuit structure and crash-trace cleanup differ.
{
	CRASH_TRACE();

	if (pPropertySystemOwner == pProperty->pPropertySystemOwner &&
		GetPropType() == pProperty->GetPropType() &&
		offset == pProperty->offset &&
		((flags ^ pProperty->flags) & ~PROPERTY_STATIC) == 0 &&
		maxItem == pProperty->maxItem)
	{
		if (bCompareDesc)
			return StrCmp(pszDesc, pProperty->pszDesc) == 0;
		return true;
	}
	return false;

}

// STUB: SHH 0x100c8020 ?SetToDefault@TProperty@@UAEXPAX0F@Z // Still resolving scalar and array default restoration.

































TArray<TProperty *>* TProperty::GetChildren() // FUNCTION: SHH 0x100c8220
{
	return 0;
}

// STUB: SHH 0x100c8230 ?IsEqual@TProperty@@UAE_NPAXPAU1@00F@Z // Still resolving scalar and array dispatch for equality comparisons.





































// STUB: SHH 0x100c83f0 ?IsEqualItem@TProperty@@MAE_NPAXPAU1@00F@Z // Still resolving item defaults and the virtual compare dispatch.












































bool TProperty::IsSameAsDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c8650
{

	CRASH_TRACE();
	if (IsEqual(aPropertyDataPtr, this, aPropertyDataPtrDefault, aPropertyDataPtrDefault, nArrayIndex))
		return true;
	return pPropertySystemOwner->IsDefaultTemplateProperty(this);
}


TString TProperty::GetConstraintsString() const // FUNCTION: SHH 0x100c8760
{
	return maxItem ? TString("(max items: %d)", maxItem) : TString();
}

void TProperty::SerializeProperty(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c8850
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(pszDesc);
	Serialize(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nArrayIndex);
}
void TProperty::ConstrainProperty(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100c8940
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(pszDesc);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




void TProperty_GroupInterface::SetConstraints(const TArray<TProperty *>& aPropertyArray) // FUNCTION: SHH 0x100c9ca0
{
	int nCount = aPropertyArray.Length();

	for (int i = 0; i < nCount; ++i)
		dChild.Add(aPropertyArray[i]->DuplicateProperty());
}

void TProperty_GroupInterface::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100c8a30
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_GroupInterface*>(pProperty)->dChild);
	m_bDestroyChildren = static_cast<const TProperty_GroupInterface*>(pProperty)->m_bDestroyChildren;
}

int TProperty_GroupInterface::GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8e10
{
	return dChild.Length();
}

bool TProperty_GroupInterface::IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8a70
{
	return true;
}

TArray<TProperty *>* TProperty_GroupInterface::GetChildren() // FUNCTION: SHH 0x100c8a80
{
	return &dChild;
}

TString TProperty_GroupInterface::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8a90
{
	return TString("%d Properties", GetValidChildCount(aPropertyDataPtr, nArrayIndex));
}

// STUB: SHH 0x100c9130 ?IsEqualItem@TProperty_GroupInterface@@MAE_NPAXPAUTProperty@@00F@Z // Still resolving group default lookup and recursive child comparison.








































void TProperty_GroupInterface::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // STUB: SHH 0x100c9300 // Child iteration and virtual dispatch scheduling differ.
{
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (int nItem = 0; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->UpdateRefLinks(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), aRefLinkHash, nRefType);
		}
	}
}

bool TProperty_GroupInterface::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // STUB: SHH 0x100c9400 // Child iteration and the early-success branch differ.
{
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (int nItem = 0; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				if (dChild[nChild]->IsRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), nRef, nRefType))
					return true;
		}
	}
	return false;
}







void TProperty_GroupInterface::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // STUB: SHH 0x100c9540 // Child iteration argument setup and virtual dispatch scheduling differ.
{
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (int nItem = 0; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->UpdateRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), nRefOld, nRefNew, nRefType);
		}
	}
}

void TProperty_GroupInterface::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // STUB: SHH 0x100c9640 // Child iteration and reference-array dispatch differ.
{
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (int nItem = 0; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->AccumulateRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), aRefArray, nRefType);
		}
	}
}

// STUB: SHH 0x100c9d00 ?SerializeItem@TProperty_GroupInterface@@MAEXAAUTArchive@@PAX1@Z // Still resolving the group child serialization and archive cleanup paths.






































































void TProperty_GroupInterface::ConstrainItem(void* aPropertyDataPtr) // FUNCTION: SHH 0x100c9740
{
	if (aPropertyDataPtr)
	{
		int nCount = dChild.Length();
		for (int i = 0; i < nCount; ++i)
			if (IsChildValid(i, aPropertyDataPtr, -1))
				dChild[i]->ConstrainProperty(aPropertyDataPtr, -1);
	}





}




// Compiler-generated in this object:
// FUNCTION: SHH 0x100c8de0 ??_GTProperty@@UAEPAXI@Z
// FUNCTION: SHH 0x100c98d0 ??_G?$TArray@PAUTProperty@@@@UAEPAXI@Z

TProperty* TProperty::SetHelpText(const char* pHelpText) // FUNCTION: SHH 0x100c7ef0
{
	pszHelpText = pHelpText;
	return this;
}

inline int TProperty::AddItem(void* const, void* const) // STUB: SHH 0x100c79b0 // The exact assertion belongs to the original header location.
{
	ASSERTMSG(false, TString("TProperty - not a list!"));
	return -1;
}

inline void TProperty::RemoveItem(void* const, short) {} // FUNCTION: SHH 0x100c7a90

inline void* TProperty::GetPropertyDataPtr(void* const aPropertyDataPtr) const // FUNCTION: SHH 0x100c7aa0
{
	return static_cast<char*>(aPropertyDataPtr) + offset;
}

inline bool TProperty::IsPropertyReadOnly() // STUB: SHH 0x100c7ab0 // The compiler emits a wider flags test than the retail byte test.
{
	return (static_cast<unsigned char>(flags) & PROPERTY_READ_ONLY_MASK) != 0;
}

inline void TProperty::UpdateRefLinks(void* const, THash<unsigned char*>&, int) {} // FUNCTION: SHH 0x100c7ac0
inline bool TProperty::IsRef(void* const, unsigned char*, int) { return false; } // FUNCTION: SHH 0x100c7ad0
inline void TProperty::UpdateRef(void* const, unsigned char*, unsigned char*, int) {} // FUNCTION: SHH 0x100c7ae0
inline void TProperty::AccumulateRef(void* const, TArray<unsigned char*>&, int) {} // FUNCTION: SHH 0x100c7af0

template struct TArray<TProperty*>;
template TProperty_GroupInterface* rtti_cast<TProperty_GroupInterface>(TRTTI*);
// FUNCTION: SHH 0x100c77f0 ??0TCrashDescriptionHelper@@QAE@PBD_N@Z
// FUNCTION: SHH 0x100c7820 ?GetRTTI@TProperty_GroupInterface@@SA?AUTTypeInfoPrim@@XZ
// STUB: SHH 0x100c7890 ?GetRTTI@TProperty@@SA?AUTTypeInfoPrim@@XZ // The existing shared RTTI declaration emits a type ID where retail uses a null ID.
// STUB: SHH 0x100c78b0 ?GetTypeInfo@TProperty@@UBE?AUTTypeInfoPrim@@XZ // The existing shared RTTI declaration emits a type ID where retail uses a null ID.
// STUB: SHH 0x100c78e0 ?IsTypeOf@TProperty@@UBE_NUTTypeInfoPrim@@@Z // The existing shared RTTI declaration emits a type ID where retail uses a null ID.
// FUNCTION: SHH 0x100c7970 ?GetParentTypeInfo@TProperty@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100c79a0 ?GetTypeName@TProperty@@UAEPBDXZ
// FUNCTION: SHH 0x100c8ae0 ??0?$TArray@PAUTProperty@@@@QAE@XZ
// FUNCTION: SHH 0x100c8b10 ?OnHeapSwitch@?$TArray@PAUTProperty@@@@UAEXXZ
// FUNCTION: SHH 0x100c8b30 ?Length@?$TArray@PAUTProperty@@@@QBEHXZ
// FUNCTION: SHH 0x100c8b40 ??$rtti_cast@UTProperty_GroupInterface@@@@YAPAUTProperty_GroupInterface@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100c8b80 ?IsPtrType@?$type_utils@PAUTProperty@@@@SA_NXZ
// FUNCTION: SHH 0x100c8b90 ?IsInGlobalHeap@?$type_utils@PAUTProperty@@@@SA_NPBUTProperty@@@Z
// FUNCTION: SHH 0x100c8ba0 ?Begin@?$TArray@PAUTProperty@@@@QAEPAPAUTProperty@@XZ
// FUNCTION: SHH 0x100c8bb0 ?End@?$TArray@PAUTProperty@@@@QAEPAPAUTProperty@@XZ
// FUNCTION: SHH 0x100c8bc0 ?At@?$TArray@PAUTProperty@@@@QAEAAPAUTProperty@@H@Z
// FUNCTION: SHH 0x100c8c80 ?At@?$TArray@PAUTProperty@@@@QBEABQAUTProperty@@H@Z
// FUNCTION: SHH 0x100c8d40 ?Allocate@?$TArray@PAUTProperty@@@@CAPAPAUTProperty@@H@Z
// FUNCTION: SHH 0x100c8d70 ??$DestroyOpt@PAPAUTProperty@@@detail@opt@@YAXPAPAUTProperty@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100c8d80 ??$UninitializedCopyOpt@PAPAUTProperty@@PAPAU1@@detail@opt@@YAXPAPAUTProperty@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100c8db0 ??$MoveOpt@PAUTProperty@@@detail@opt@@YAXPAPAUTProperty@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100c8e20 ??A?$TArray@PAUTProperty@@@@QAEAAPAUTProperty@@H@Z
// FUNCTION: SHH 0x100c8e30 ??A?$TArray@PAUTProperty@@@@QBEABQAUTProperty@@H@Z
// FUNCTION: SHH 0x100c8e40 ??$Destroy@PAPAUTProperty@@@opt@@YAXPAPAUTProperty@@0@Z
// FUNCTION: SHH 0x100c8e50 ??$UninitializedCopy@PAPAUTProperty@@PAPAU1@@opt@@YAXPAPAUTProperty@@00@Z
// FUNCTION: SHH 0x100c8e80 ?Erase@?$TArray@PAUTProperty@@@@QAEXPAPAUTProperty@@0@Z
// FUNCTION: SHH 0x100c8ef0 ??$Move@PAPAUTProperty@@PAPAU1@@opt@@YAXPAPAUTProperty@@00@Z
// FUNCTION: SHH 0x100c97b0 ??1?$TArray@PAUTProperty@@@@UAE@XZ
// FUNCTION: SHH 0x100c9850 ?Clear@?$TArray@PAUTProperty@@@@QAEXXZ
// FUNCTION: SHH 0x100c9880 ?OnHeapReset@?$TArray@PAUTProperty@@@@UAEXXZ
// FUNCTION: SHH 0x100c9900 ?MoveToNewBuffer@?$TArray@PAUTProperty@@@@AAEXXZ
// FUNCTION: SHH 0x100c9960 ?SetAllocLength@?$TArray@PAUTProperty@@@@QAEXH@Z
// FUNCTION: SHH 0x100c9b40 ?Expand@?$TArray@PAUTProperty@@@@AAEXH@Z
// FUNCTION: SHH 0x100c9bb0 ?Add@?$TArray@PAUTProperty@@@@QAEHABQAUTProperty@@@Z
