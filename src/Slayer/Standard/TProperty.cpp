// flags: /O2 /Ob2
#include "StdFile.h"
#include <TProperty.h>
#include "TPropertySystem.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdAssert.h"
#include <exception>
// Flag names for the two PC masks are descriptive.
enum
{
	PROPERTY_READ_ONLY = 1, PROPERTY_WRITE_DEFAULT = 4, PROPERTY_NO_SERIALIZE = 0x100, MAX_SERIALIZE_STRING_LENGTH = 256,
	PROPERTY_READ_ONLY_MASK = 0x0011, PROPERTY_STATIC = 0x8000
};
// Starts as an unnamed property at offset 0 that belongs to no property system.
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
// Does not unlink the property from its list; Unregister() does that when the last use is given up.
TProperty::~TProperty() // FUNCTION: SHH 0x100c7b00
{
}
// Returns the head of the linked list of properties that the owning property system keeps.
TProperty* TProperty::GetFirstProperty() // FUNCTION: SHH 0x100c7b10
{
	return pPropertySystemOwner->GetFirstProperty();
}



// Replaces the head of the owning property system's linked list of properties.
void TProperty::SetFirstProperty(TProperty* pProperty) // FUNCTION: SHH 0x100c7b20
{
	pPropertySystemOwner->SetFirstProperty(pProperty);
}
// Counts one more user of the property. The first one also puts it at the head of the owner's list.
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
// Gives up one use of each property in the array, which deletes unused ones, and empties the array.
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
// Finds the property that describes the field at the given byte offset, searching child groups on request.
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



// Finds a property by its name, searching the children of each property on request. Returns null when there is
// no match.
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




// Sets the byte offset of the field, the name shown in the editor and the flags. A null name keeps the old one.
void TProperty::Init(short _offset, const char* _pszDesc, unsigned short _flags) // FUNCTION: SHH 0x100c7d20
{
	if (_pszDesc)
		pszDesc = _pszDesc;
	offset = _offset;


	flags = _flags;
}

// Copies the description of another property, but never its static flag, since the copy lives on the heap.
void TProperty::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100c7d50
{
	CRASH_TRACE();

	Init(pProperty->offset, pProperty->pszDesc, pProperty->flags & ~PROPERTY_STATIC);
	maxItem = pProperty->maxItem;
	nSlayEdPropType = pProperty->nSlayEdPropType;
	pszHelpText = pProperty->pszHelpText;
	pPropertySystemOwner = pProperty->pPropertySystemOwner;





}
// Returns a registered heap copy of the property; Unregister() deletes it with its last use.
TProperty* TProperty::DuplicateProperty() const // FUNCTION: SHH 0x100c7e30
{
	CRASH_TRACE();
	TProperty* pProperty = NewProperty();
	pProperty->InitProperty(this);
	pProperty->Register();
	return pProperty;
}

// Returns the help text that was set with SetHelpText(), or an empty string.
const char* TProperty::GetHelpText() // FUNCTION: SHH 0x100c7ee0
{

	return pszHelpText;



}









// Returns true when both properties describe the same field: same owner, type, offset, flags and item limit,
// and the same name if bCompareDesc is set. It compares the descriptions, not the values.
bool TProperty::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100c7f00
{
	CRASH_TRACE();
	bool bEqual = false;
	if (pPropertySystemOwner == pProperty->pPropertySystemOwner &&
		GetPropType() == pProperty->GetPropType() &&
		offset == pProperty->offset &&
		((flags ^ pProperty->flags) & ~PROPERTY_STATIC) == 0 &&
		maxItem == pProperty->maxItem)
	{
		if (bCompareDesc)
			bEqual = StrCmp(pszDesc, pProperty->pszDesc) == 0;
		else
			bEqual = true;
	}
	return bEqual;

}
void TProperty::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c8020
{
	CRASH_TRACE();


	if (aPropertyDataPtrDefault)
	{
		unsigned char* writeFile;
		unsigned int writeFileLength = 0;
		const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveWriteFile aArchiveWrite(fileHandle, false);
			aArchiveWrite.m_bArchiveDefaults = true;
			SerializeProperty(aArchiveWrite, aPropertyDataPtrDefault, aPropertyDataPtrDefault, nArrayIndex);
			StdFile::MemoryFileGetData(fileHandle, writeFile, writeFileLength);
			StdFile::MemoryFileClose(fileHandle);
		}
		fileHandle = StdFile::MemoryFileOpen(ReadAccess, writeFile, writeFileLength);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveReadFile aArchiveRead(fileHandle, true);
			aArchiveRead.m_bArchiveDefaults = true;
			SerializeProperty(aArchiveRead, aPropertyDataPtr, aPropertyDataPtrDefault, nArrayIndex);
			StdFile::MemoryFileClose(fileHandle);
		}
		delete writeFile;
	}
}




// A plain property has no children. Properties that contain others override this to return their list.
TArray<TProperty *>* TProperty::GetChildren() // FUNCTION: SHH 0x100c8220
{
	return 0;
}
// Compares two property values, lists item by item. Without default data only the same address is equal.
bool TProperty::IsEqual(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c8230
{
	CRASH_TRACE();

	bool bEqual = false;

	if (aPropertyDataPtr == aPropertyDataPtr2)
	{
		ASSERT(this == pProperty2);
		bEqual = true;
	}
	else if (aPropertyDataPtr && aPropertyDataPtrDefault)
	{
		if (maxItem && nArrayIndex == -1)
		{
			if (GetListLength(aPropertyDataPtr) == pProperty2->GetListLength(aPropertyDataPtr2))
			{
				bEqual = true;
				for (int i = 0, nCount = GetListLength(aPropertyDataPtr); i < nCount; ++i)
				{
					if (!IsEqual(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, i))
					{
						bEqual = false;
						break;
					}
				}
			}

		}
		else if (IsEqualItem(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, nArrayIndex))
		{
			bEqual = true;
		}
	}

	return bEqual;
}
// Compares two single values by writing both to memory files and comparing the bytes.
bool TProperty::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c83f0
{
	CRASH_TRACE();

	bool bEqual = false;

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);
	const TStdFileHandle* fileHandle2 = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

	if (StdFile::GetError(fileHandle) == 0 && StdFile::GetError(fileHandle2) == 0)
	{
		TArchiveWriteFile aArchive(fileHandle, false);
		TArchiveWriteFile aArchive2(fileHandle2, false);

		aArchive.m_bArchiveDefaults = true;
		aArchive2.m_bArchiveDefaults = true;

		if (aPropertyDataPtr)
			SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nArrayIndex);
		if (aPropertyDataPtr2)
			pProperty2->SerializeProperty(aArchive2, aPropertyDataPtr2, aPropertyDataPtrDefault, nArrayIndex);

		unsigned int nPos1 = StdFile::Pos(fileHandle);
		unsigned int nPos2 = StdFile::Pos(fileHandle2);
		if (nPos1 == nPos2 && MemCmp(StdFile::MemoryFileQueryData(fileHandle), StdFile::MemoryFileQueryData(fileHandle2), nPos1) == 0)
			bEqual = true;

		StdFile::MemoryFileClose(fileHandle);
		StdFile::MemoryFileClose(fileHandle2);
	}

	return bEqual;
}










// Returns true when the value equals its default. The owning property system can also claim the property as a
// default, but the base version never does.
bool TProperty::IsSameAsDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c8650
{
	CRASH_TRACE();

	if (IsEqual(aPropertyDataPtr, this, aPropertyDataPtrDefault, aPropertyDataPtrDefault, nArrayIndex))
		return true;
	return pPropertySystemOwner->IsDefaultTemplateProperty(this);
}

// Describes the item limit of a list property for the user; empty for a property that is not a list.
TString TProperty::GetConstraintsString() const // FUNCTION: SHH 0x100c8760
{
	return maxItem ? TString("(max items: %d)", maxItem) : TString();
}
// Reads or writes the value and leaves the property's name in the crash trace while it does so.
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



// Adds a copy of each of the given properties to the group's children.
void TProperty_GroupInterface::SetConstraints(const TArray<TProperty *>& aPropertyArray) // FUNCTION: SHH 0x100c9ca0
{
	int nCount = aPropertyArray.Length();

	for (int i = 0; i < nCount; ++i)
		dChild.Add(aPropertyArray[i]->DuplicateProperty());
}
// Also copies the children of the source group and whether the group deletes its children.
void TProperty_GroupInterface::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100c8a30
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_GroupInterface*>(pProperty)->dChild);
	m_bDestroyChildren = static_cast<const TProperty_GroupInterface*>(pProperty)->m_bDestroyChildren;
}
// Returns how many children apply to the item. In a plain group that is all of them.
int TProperty_GroupInterface::GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8e10
{
	return dChild.Length();
}
// In a plain group every child applies; filter groups override this to pick children by the filter value.
bool TProperty_GroupInterface::IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8a70
{
	return true;
}
// Returns the list of child properties, which the group keeps.
TArray<TProperty *>* TProperty_GroupInterface::GetChildren() // FUNCTION: SHH 0x100c8a80
{
	return &dChild;
}
// Returns the number of properties in the group as text, since a group has no value of its own.
TString TProperty_GroupInterface::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100c8a90
{
	return TString("%d Properties", GetValidChildCount(aPropertyDataPtr, nArrayIndex));
}
// Compares the children one by one. A filter group whose valid children don't start at index 0 never matches.
bool TProperty_GroupInterface::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100c9130
{
	bool bReturn = false;
	TProperty_GroupInterface* pPropertyGroup2 = rtti_cast<TProperty_GroupInterface>(pProperty2);
	TArray<TProperty*>& aPropertyArray = dChild;
	TArray<TProperty*>& aPropertyArray2 = pPropertyGroup2->dChild;
	int nChildPropertyCount = GetValidChildCount(aPropertyDataPtr, nArrayIndex);

	if (nChildPropertyCount == pPropertyGroup2->GetValidChildCount(aPropertyDataPtr, nArrayIndex))
	{
		void* aChildPropertyDataPtr = GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex);
		void* aChildPropertyDataPtr2 = pPropertyGroup2->GetPropertyDataPtrForItem(aPropertyDataPtr2, nArrayIndex);
		void* aChildPropertyDataPtrDefault = GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex);

		for (int ii = 0, iTotal = nChildPropertyCount; ii < iTotal; ii++)
		{
			if (IsChildValid(ii, aPropertyDataPtr, nArrayIndex))
			{
				TProperty* pPropertyChild = aPropertyArray[ii];
				TProperty* pPropertyChild2 = aPropertyArray2[ii];

				if (pPropertyChild->GetTypeInfo() == pPropertyChild2->GetTypeInfo() && pPropertyChild->IsEqual(aChildPropertyDataPtr, pPropertyChild2, aChildPropertyDataPtr2, aChildPropertyDataPtrDefault, -1))
				{
					nChildPropertyCount--;
				}
				else
				{
					break;
				}
			}
		}

		if (nChildPropertyCount == 0)
		{
			bReturn = true;
		}
	}

	return bReturn;
}
// Forwards the reference link update to the valid children of each item in the group.
void TProperty_GroupInterface::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x100c9300
{
	int nItem = 0;
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->UpdateRefLinks(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), aRefLinkHash, nRefType);
		}
	}
}
bool TProperty_GroupInterface::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x100c9400
{
	bool bRef = false;
	int nItem = 0;
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				if (dChild[nChild]->IsRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), nRef, nRefType))
				{
					bRef = true;
					break;
				}
		}
	}
	return bRef;
}

// Has the valid children of each item replace their references to the old object with the new one.
void TProperty_GroupInterface::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x100c9540
{
	int nItem = 0;
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->UpdateRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), nRefOld, nRefNew, nRefType);
		}
	}
}
void TProperty_GroupInterface::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // FUNCTION: SHH 0x100c9640
{
	int nItem = 0;
	int nItems = maxItem ? GetListLength(aPropertyDataPtr) : 1;
	for (; nItem < nItems; ++nItem)
	{
		int nChildren = dChild.Length();
		for (int nChild = 0; nChild < nChildren; ++nChild)
		{
			if (IsChildValid(nChild, aPropertyDataPtr, nItem))
				dChild[nChild]->AccumulateRef(GetPropertyDataPtrForItem(aPropertyDataPtr, nItem), aRefArray, nRefType);
		}
	}
}
void TProperty_GroupInterface::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100c9d00
{
	if (aPropertyDataPtr)
	{
		if (aArchive.IsReading())
		{
			char szStrDesc[MAX_SERIALIZE_STRING_LENGTH];
			int iTotal;
			int len;

			aArchive << iTotal;

			for (int ii = 0; ii < iTotal; ii++)
			{

				aArchive << len;
				ASSERT(len < MAX_SERIALIZE_STRING_LENGTH);
				aArchive.Serialize(szStrDesc, len);
				szStrDesc[len] = 0;

				TProperty* pProperty = FindProperty(dChild, szStrDesc, false);

				aArchive.SizePush();

				if (pProperty && !(pProperty->flags & PROPERTY_READ_ONLY))
				{
					pProperty->SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, -1);
				}

				aArchive.SizePop();
			}
		}
		else
		{
			TArray<TProperty*> aPropertyArray;

			for (int ii = 0, iTotal = dChild.Length(); ii < iTotal; ii++)
			{
				if (IsChildValid(ii, aPropertyDataPtr, -1))
				{
					TProperty* pProperty = dChild[ii];


					if (!(pProperty->flags & PROPERTY_NO_SERIALIZE) && (aArchive.m_bArchiveDefaults || (pProperty->flags & PROPERTY_WRITE_DEFAULT) || !pProperty->IsSameAsDefault(aPropertyDataPtr, aPropertyDataPtrDefault, -1)))
					{

						aPropertyArray.Add(pProperty);
					}
				}
			}

			int nLength = aPropertyArray.Length();

			aArchive << nLength;

			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ii++)
			{
				TProperty* pProperty = aPropertyArray[ii];


				TString temp(pProperty->pszDesc);
				aArchive << temp;

				aArchive.SizePush();
				pProperty->SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, -1);
				aArchive.SizePop();
			}
		}
	}
}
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
// Sets the help text and returns the property for chaining. The text is not copied, so it must stay alive.
TProperty* TProperty::SetHelpText(const char* pHelpText) // FUNCTION: SHH 0x100c7ef0
{
	pszHelpText = pHelpText;
	return this;
}






// Does nothing; only list properties can remove items.
inline void TProperty::RemoveItem(void* const, short) {} // FUNCTION: SHH 0x100c7a90
// Returns the address of this property's field inside the given object.
inline void* TProperty::GetPropertyDataPtr(void* const aPropertyDataPtr) const // FUNCTION: SHH 0x100c7aa0
{
	return static_cast<char*>(aPropertyDataPtr) + offset;
}
// Returns true when the property is read-only, either everywhere or only in the editor.
inline bool TProperty::IsPropertyReadOnly() // FUNCTION: SHH 0x100c7ab0
{
	return (flags & PROPERTY_READ_ONLY_MASK) ? true : false;
}
// A plain property holds no references to other objects, so this and the next three have nothing to do.
inline void TProperty::UpdateRefLinks(void* const, THash<unsigned char*>&, int) {} // FUNCTION: SHH 0x100c7ac0
inline bool TProperty::IsRef(void* const, unsigned char*, int) { return false; } // FUNCTION: SHH 0x100c7ad0
inline void TProperty::UpdateRef(void* const, unsigned char*, unsigned char*, int) {} // FUNCTION: SHH 0x100c7ae0
inline void TProperty::AccumulateRef(void* const, TArray<unsigned char*>&, int) {} // FUNCTION: SHH 0x100c7af0



// FUNCTION: SHH 0x100c77f0 ??0TCrashDescriptionHelper@@QAE@PBD_N@Z
// FUNCTION: SHH 0x100c7820 ?GetRTTI@TProperty_GroupInterface@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100c7890 ?GetRTTI@TProperty@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100c78b0 ?GetTypeInfo@TProperty@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100c78e0 ?IsTypeOf@TProperty@@UBE_NUTTypeInfoPrim@@@Z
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
