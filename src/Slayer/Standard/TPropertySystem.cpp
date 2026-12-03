// TPropertySystem.cpp -- property registration and definition.
// flags: /O2 /Ob2
#include <StdRtti.h>
#include <TProperty.h>
#include "TPropertySystem.h"
#include "TPropertyTemplates.h"
#include "TPropertyHandler.h"
#include "StdDynArray.hpp"
#include "StdSortedArray.h"
#include <limits.h>
// Descriptive names for the property flag masks.
enum { PROPERTY_READ_ONLY = 1, PROPERTY_HIDDEN = 2, PROPERTY_READ_ONLY_EDITOR = 0x10, PROPERTY_STATIC = 0x8000 };
typedef TArray<TProperty*> TPropertyArray;
TPropertySystem::TPropertySystem() // FUNCTION: SHH 0x100ca5b0
{
	m_pPropertyControllerIterator = 0;
	m_nPropertyControlChildIndex = 0;
	m_bIgnoreControllerAdds = false;
}
// TPropertySystem::~TPropertySystem
TPropertySystem::~TPropertySystem() // FUNCTION: SHH 0x100ca5f0
{
}
// TPropertySystem::FindProperty
TProperty* TPropertySystem::FindProperty(const char* pszDescription, bool bScanChildren) // FUNCTION: SHH 0x100ca600
{
	return TProperty::FindProperty(GetPropertyArray(), pszDescription, bScanChildren);
}
// TPropertySystem::FindProperty
TProperty* TPropertySystem::FindProperty(int nOffset, bool bScanChildren) // FUNCTION: SHH 0x100ca630
{
	return TProperty::FindProperty(GetPropertyArray(), nOffset, bScanChildren);
}
// TPropertySystem::FindProperty
TProperty** TPropertySystem::FindProperty(TArray<TProperty *>& aPropertyArray, int nOffset, bool bScanChildren) // FUNCTION: SHH 0x100d3c60
{
	TProperty** ppResult = 0;
	for (int i = 0; i < aPropertyArray.Length() && !ppResult; ++i)
	{
		TProperty* pProperty = aPropertyArray[i];
		if (pProperty)
		{
			if (pProperty->offset == nOffset)
			{
				ppResult = &aPropertyArray[i];
			}
			else if (bScanChildren)
			{
				TArray<TProperty*>* pChildren = pProperty->GetChildren();
				if (pChildren)
				{
					ppResult = FindProperty(*pChildren, nOffset, bScanChildren);
				}
			}
		}
	}
	return ppResult;
}
// TPropertySystem::UpdateProperties
void TPropertySystem::UpdateProperties(TPropertyHandler* pPropertyHandler) // FUNCTION: SHH 0x100ca660
{

	Prop_DefineType(pPropertyHandler);
	pPropertyHandler->Prop_Serialize();
	Prop_UndefineType();
}
// TPropertySystem::Prop_DefineType
void TPropertySystem::Prop_DefineType(void* aPropertyDataPtr) // FUNCTION: SHH 0x100e96d0
{
	ASSERTMSG(GetPropertyStack().Length() == 0, TString("Invalid recursion matchup!"));
	GetPropertyStack().Push(TPropertyInstanceInfo(0, aPropertyDataPtr));
}
// TPropertySystem::Prop_UndefineType
void TPropertySystem::Prop_UndefineType() // FUNCTION: SHH 0x100d9d40
{
	ASSERTMSG(GetPropertyStack().Length() == 1, TString("Invalid recursion matchup!"));
	GetPropertyStack().Pop();
}
// TPropertySystem::GetScriptName
const char* TPropertySystem::GetScriptName() // FUNCTION: SHH 0x100ca690
{
	return "";
}
// TPropertySystem::GetParentPropertySystem
TPropertySystem* TPropertySystem::GetParentPropertySystem() // FUNCTION: SHH 0x100ca6a0
{
	return 0;
}
// TPropertySystem::DuplicateProperty
TProperty* TPropertySystem::DuplicateProperty(TProperty* pProperty) // FUNCTION: SHH 0x100ca6b0
{
	if (pProperty->flags & PROPERTY_STATIC) { return pProperty->DuplicateProperty(); }
	return pProperty;
}
bool TPropertySystem::Prop_StandardPropertyAdd(TProperty*& pProperty, void* aPropertyDataPtr, const char* pszDesc, unsigned short nFlags, short nMaxItems) // FUNCTION: SHH 0x100ca6d0
{
	pProperty->Init(Prop_GetOffset(aPropertyDataPtr), GetDescription(pszDesc), nFlags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;

	return Prop_StandardPropertyAddData(pProperty, 0);
}


bool TPropertySystem::Prop_StandardPropertyAddData(TProperty*& pProperty, void* pItemData) // FUNCTION: SHH 0x100e0390 // Verify property ownership, parent dispatch and duplicate-name assertions.
{	pProperty->pPropertySystemOwner = this;
	pProperty = DuplicateProperty(pProperty);

	if (GetPropertyStack().Length() > 1)
	{
		TPropertyInstanceInfo aPropertyInstanceInfo = GetPropertyStack().Back();

		switch (aPropertyInstanceInfo.pParent->GetPropType())
		{
		case eptController:
		{
			ASSERTMSG(pProperty->GetPropType() == eptGroup, TString("Child of a controller must be a group!"));
			ASSERTMSG(pItemData, TString("Child of a controller must have item data!"));

			TControllerItemData* pControllerItemData = static_cast<TControllerItemData*>(pItemData);

			verify_cast<TProperty_Controller>(aPropertyInstanceInfo.pParent)->AddChildGroup(pControllerItemData->pszDesc, verify_cast<TProperty_Group>(pProperty), pControllerItemData->aControllerHandler);
			break;
		}

		case eptFlags:
			ASSERTMSG(pProperty->GetPropType() == eptFlagBit, TString("Child of a flag must be a flag bit!"));
			ASSERTMSG(!IsPropertyNameAlreadyUsed( (TPropertyArray &) verify_cast<TProperty_Flags>( aPropertyInstanceInfo.pParent )->dBitList, pProperty ), TString("Property name already in use: %s!", pProperty->pszDesc));
			verify_cast<TProperty_Flags>(aPropertyInstanceInfo.pParent)->dBitList.Add(verify_cast<TProperty_FlagBit>(pProperty));
			break;

		default:
		{
			TProperty_GroupInterface* pPropertyGroupInterface = rtti_cast<TProperty_GroupInterface>(aPropertyInstanceInfo.pParent);
			if (pPropertyGroupInterface) {
				ASSERTMSG(!IsPropertyNameAlreadyUsed( pPropertyGroupInterface->dChild, pProperty ), TString("Property name already in use: %s!", pProperty->pszDesc));
				pPropertyGroupInterface->dChild.Add(pProperty);
			}
			else
			{
				ASSERTMSG(false, TString("Invalid parent type!"));
			}
			break;
		}
		}
	}

	else
	{
		ASSERTMSG(!IsPropertyNameAlreadyUsed( GetPropertyArray(), pProperty ), TString("Property name already in use: %s::%s!", GetScriptName(), pProperty->pszDesc));
		GetPropertyArray().Add(pProperty);
	}

	return pProperty->nInstanceCount <= 1;
}
// TPropertySystem::IsPropertyNameAlreadyUsed
bool TPropertySystem::IsPropertyNameAlreadyUsed(TArray<TProperty *>& aPropertyArray, TProperty* pProperty) // FUNCTION: SHH 0x100d3cf0 // Verify the result local and loop exit.
{
	bool bReturn = false;
	int nTotal = aPropertyArray.Length();
	for (int ii = 0; ii < nTotal; ++ii)
	{
		if (StrCmp(pProperty->pszDesc, aPropertyArray[ii]->pszDesc) == 0)
		{
			bReturn = true;
			break;
		}
	}
	return bReturn;
}

// TPropertySystem::IsPropertyBeingDefined
bool TPropertySystem::IsPropertyBeingDefined() // FUNCTION: SHH 0x100d11a0
{
	return GetPropertyStack().Length() > 0;
}
// TPropertySystem::Prop_GetBeginOffset
void* TPropertySystem::Prop_GetBeginOffset() // FUNCTION: SHH 0x100d3d60
{
	return GetPropertyStack().Back().aPropertyDataPtr;
}
// TPropertySystem::Prop_GetOffset
short TPropertySystem::Prop_GetOffset(void* aPropertyDataPtr) // FUNCTION: SHH 0x100ca750
{
	int Offset = static_cast<char*>(aPropertyDataPtr) - static_cast<char*>(Prop_GetBeginOffset());

	ASSERTMSG(Offset >= 0, "Bad offset value for property. Are you trying to serialize a static variable?");
	ASSERTMSG(Offset < 65536, "Offset value for property is too large!");

	return static_cast<short>(Offset);
}
// TPropertySystem::ConvertStringList

void TPropertySystem::ConvertStringList(const char* const* const pszList, unsigned int nListCount, TArray<const char*>& aList) // FUNCTION: SHH 0x100e09c0
{
	aList.SetLength(nListCount, 0);
	for (unsigned int i = 0; i < nListCount; ++i)
	{
		aList[i] = pszList[i];
	}
}


void TPropertySystem::Prop_CorrectListOffset(TProperty* pProperty, short delta) // FUNCTION: SHH 0x100d3d80 // Verify the controller check and recursive offset update.
{	if (pProperty)
	{
		pProperty->offset += delta;

		TArray<TProperty*>* pChildren = pProperty->GetChildren();

		if (pChildren)
		{
			verify_cast<TProperty_Controller>(pProperty);
			for (int i = 0; i < pChildren->Length(); ++i)
			{
				Prop_CorrectListOffset((*pChildren)[i], delta);
			}
		}
	}
}
void TPropertySystem::Prop_ConvertToList(TProperty* pProperty, void* pAddressCorrection, short maxItem) // FUNCTION: SHH 0x100ca8b0
{
	if (maxItem == 0)
	{
		maxItem = SHRT_MAX;
	}

	ASSERTMSG(maxItem >= 1, TString("You can't have a negative maximum item count!"));

	pProperty->maxItem = maxItem;
	Prop_CorrectListOffset(pProperty, -pProperty->offset);
	pProperty->offset = Prop_GetOffset(pAddressCorrection);
}
// TPropertySystem::IgnoreDropListAsserts
bool TPropertySystem::IgnoreDropListAsserts() // FUNCTION: SHH 0x100ca9f0
{
	return true;
}
// TPropertySystem::Prop_ReadOnly
void TPropertySystem::Prop_ReadOnly(void* aPropertyDataPtr, bool bReadOnly) // FUNCTION: SHH 0x100caa00
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't change a prop readonly status now!"));

	TProperty** ppProperty = FindProperty(GetPropertyArray(), Prop_GetOffset(aPropertyDataPtr), false);

	if (ppProperty)
	{
		TProperty* pProperty = (*ppProperty)->DuplicateProperty();
		if (bReadOnly)
		{
			pProperty->flags |= PROPERTY_READ_ONLY;
		}
		else
		{
			pProperty->flags &= ~PROPERTY_READ_ONLY;
		}
		*ppProperty = DuplicateProperty(pProperty);
	}
}
// TPropertySystem::Prop_ReadOnlyEditor
void TPropertySystem::Prop_ReadOnlyEditor(void* aPropertyDataPtr, bool bReadOnly) // FUNCTION: SHH 0x100cab60
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't change a prop readonly status now!"));

	TProperty** ppProperty = FindProperty(GetPropertyArray(), Prop_GetOffset(aPropertyDataPtr), false);

	if (ppProperty)
	{
		TProperty* pProperty = (*ppProperty)->DuplicateProperty();
		if (bReadOnly)
		{
			pProperty->flags |= PROPERTY_READ_ONLY_EDITOR;
		}
		else
		{
			pProperty->flags &= ~PROPERTY_READ_ONLY_EDITOR;
		}
		*ppProperty = DuplicateProperty(pProperty);
	}


}
// TPropertySystem::Prop_Show
void TPropertySystem::Prop_Show(void* aPropertyDataPtr, bool bShow) // FUNCTION: SHH 0x100cacc0
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't change a prop vis status now!"));

	TProperty** ppProperty = FindProperty(GetPropertyArray(), Prop_GetOffset(aPropertyDataPtr), false);

	if (ppProperty)
	{
		TProperty* pProperty = (*ppProperty)->DuplicateProperty();
		if (bShow)
		{
			pProperty->flags &= ~PROPERTY_HIDDEN;
		}
		else
		{
			pProperty->flags |= PROPERTY_HIDDEN;
		}
		*ppProperty = DuplicateProperty(pProperty);
	}


}
// TPropertySystem::Prop_ShowAll
void TPropertySystem::Prop_ShowAll(TPropertySystem* pPropertySystem, bool bShow) // FUNCTION: SHH 0x100d3df0
{
	TArray<TProperty*>& aPropertyArray = GetPropertyArray();

	for (int i = 0; i < aPropertyArray.Length(); ++i)
	{
		TProperty* pProperty = aPropertyArray[i];

		if (pProperty && pProperty->pPropertySystemOwner == pPropertySystem)
		{
			TProperty* pNewProperty = pProperty->DuplicateProperty();

			if (bShow)
			{
				pNewProperty->flags &= ~PROPERTY_HIDDEN;
			}
			else
			{
				pNewProperty->flags |= PROPERTY_HIDDEN;
			}

			aPropertyArray[i] = DuplicateProperty(pNewProperty);
		}
	}

}
// TPropertySystem::Prop_PushNamespace
void TPropertySystem::Prop_PushNamespace(const char* pszNamespace) // FUNCTION: SHH 0x100e0a20
{
	TArray<const char*>& aNamespaceArray = GetNamespaceArray();
	aNamespaceArray.Add(pszNamespace);

	BuildCurrentNamespace();
}
// TPropertySystem::Prop_PopNamespace
void TPropertySystem::Prop_PopNamespace(const char* pszNamespace) // FUNCTION: SHH 0x100d9e60
{
	TArray<const char*>& aNamespaceArray = GetNamespaceArray();

	ASSERT(!aNamespaceArray.IsEmpty() && EqualsI( pszNamespace, aNamespaceArray.Back() ));
	aNamespaceArray.Pop();

	BuildCurrentNamespace();
}
// TPropertySystem::GetNamespaceArray
TArray<char const *>& TPropertySystem::GetNamespaceArray() // FUNCTION: SHH 0x100d9f10
{
	static TArray<const char*> s_aNamespaceArray;
	return s_aNamespaceArray;
}
// TPropertySystem::GetCurrentNamespace
TString& TPropertySystem::GetCurrentNamespace() // FUNCTION: SHH 0x100d11c0
{
	static TString s_strCurrentNamespace;
	return s_strCurrentNamespace;
}
// TPropertySystem::BuildCurrentNamespace
void TPropertySystem::BuildCurrentNamespace() // FUNCTION: SHH 0x100d3e90
{
	TArray<const char*>& aNamespaceArray = GetNamespaceArray();
	TString& strNamespace = GetCurrentNamespace();

	strNamespace.Empty();

	if (!aNamespaceArray.IsEmpty())
	{
		strNamespace = ":";

		int nCount = aNamespaceArray.Length();
		for (int i = 0; i < nCount; ++i)
		{
			strNamespace += aNamespaceArray[i];
			strNamespace += "/";
		}
		strNamespace += ":";
	}
}


const char* TPropertySystem::GetDescription(const char* pszDesc) // STUB: SHH 0x100d9fc0 // Verify the sorted description table and local-static referents.
{
	const char* pszReturn = pszDesc;
	TString& strCurrentNamespace = GetCurrentNamespace();
	if (!strCurrentNamespace.IsEmpty())
	{
		static TArraySorted<TString, int> s_aSortedArray;
		TString strName = strCurrentNamespace + TString(pszDesc);

		pszReturn = *strName;
		unsigned int nKey = reinterpret_cast<unsigned int>(pszReturn);

		if (!s_aSortedArray.Contains(nKey))
		{


			s_aSortedArray.Add(nKey, strName);
		}
	}
	return pszReturn;
}

TProperty* TPropertySystem::Prop_AddBool(const char* pFieldName, bool& field, unsigned short flags) // FUNCTION: SHH 0x100e0a60
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Bool aProperty;
	TProperty_Bool* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddBoolList(const char* pFieldName, TArray<bool>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e0bd0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Bool aProperty;
	TProperty_Bool* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddInt(const char* pFieldName, int& field, unsigned short flags, int min, int max) // FUNCTION: SHH 0x100e0d50
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Integer aProperty;
	TProperty_Integer* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddIntList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags, int min, int max) // FUNCTION: SHH 0x100e0ed0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Integer aProperty;
	TProperty_Integer* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddShrtInt(const char* pFieldName, short& field, unsigned short flags, short min, short max) // FUNCTION: SHH 0x100e1060
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_ShortInteger aProperty;
	TProperty_ShortInteger* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddShrtIntList(const char* pFieldName, TArray<short>& field, short nMaxItems, unsigned short flags, short min, short max) // FUNCTION: SHH 0x100e11e0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_ShortInteger aProperty;
	TProperty_ShortInteger* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddFlt(const char* pFieldName, float& field, unsigned short flags, float min, float max) // FUNCTION: SHH 0x100e1370
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Float aProperty;
	TProperty_Float* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddFltList(const char* pFieldName, TArray<float>& field, short nMaxItems, unsigned short flags, float min, float max) // FUNCTION: SHH 0x100e1500
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Float aProperty;
	TProperty_Float* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags) // FUNCTION: SHH 0x100e1690
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Color aProperty;
	TProperty_Color* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddClrList(const char* pFieldName, TArray<TRGB>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e1800
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Color aProperty;
	TProperty_Color* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddClrMdl(const char* pFieldName, TColorModel& field, unsigned short flags) // FUNCTION: SHH 0x100e1980
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_ColorModel aProperty;
	TProperty_ColorModel* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddClrMdlList(const char* pFieldName, TArray<TColorModel>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e1af0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_ColorModel aProperty;
	TProperty_ColorModel* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags) // FUNCTION: SHH 0x100e1c70
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_String aProperty;
	TProperty_String* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e1de0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_String aProperty;
	TProperty_String* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddLngStr(const char* pFieldName, TString& field, unsigned short flags) // FUNCTION: SHH 0x100e1f50
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_LongString aProperty;
	TProperty_LongString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddLngStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e20c0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_LongString aProperty;
	TProperty_LongString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddIDStr(const char* pFieldName, TIDString& field, unsigned short flags) // FUNCTION: SHH 0x100e2230
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_IDString aProperty;
	TProperty_IDString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e23a0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_IDString aProperty;
	TProperty_IDString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddLngIDStr(const char* pFieldName, TIDString& field, unsigned short flags) // FUNCTION: SHH 0x100e2510
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_LongIDString aProperty;
	TProperty_LongIDString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddLngIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e2680
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_LongIDString aProperty;
	TProperty_LongIDString* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}
TProperty* TPropertySystem::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const char* const* pDropList, unsigned int listCount) // FUNCTION: SHH 0x100e27f0
{
	TArray<const char*> aDropList;
	ConvertStringList(pDropList, listCount, aDropList);

	return Prop_AddDrp(pFieldName, field, flags, aDropList);

}


TProperty* TPropertySystem::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<const char*>& aDropList) // FUNCTION: SHH 0x100e28d0 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DropList aProperty;
	TProperty_DropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}
// TPropertySystem::Prop_AddDrpList
TProperty* TPropertySystem::Prop_AddDrpList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* const* pDropList, unsigned int listCount) // FUNCTION: SHH 0x100e2b30
{
	TArray<const char*> aDropList;
	ConvertStringList(pDropList, listCount, aDropList);

	return Prop_AddDrpList(pFieldName, field, nMaxItems, flags, aDropList);

}


TProperty* TPropertySystem::Prop_AddDrpList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const TArray<const char*>& aDropList) // FUNCTION: SHH 0x100e2c10 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DropList aProperty;
	TProperty_DropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}
// TPropertySystem::Prop_AddDrpStr
TProperty* TPropertySystem::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const char* const* pDropList, unsigned int listCount) // FUNCTION: SHH 0x100e2e80
{
	TArray<const char*> aDropList;
	ConvertStringList(pDropList, listCount, aDropList);

	return Prop_AddDrpStr(pFieldName, field, flags, aDropList);

}


TProperty* TPropertySystem::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const TArray<const char*>& aDropList) // FUNCTION: SHH 0x100e2f60 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_StringDropList aProperty;
	TProperty_StringDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}
// TPropertySystem::Prop_AddDrpStrList
TProperty* TPropertySystem::Prop_AddDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, const char* const* pDropList, unsigned int listCount) // FUNCTION: SHH 0x100e31c0
{
	TArray<const char*> aDropList;
	ConvertStringList(pDropList, listCount, aDropList);

	return Prop_AddDrpStrList(pFieldName, field, nMaxItems, flags, aDropList);

}


TProperty* TPropertySystem::Prop_AddDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, const TArray<const char*>& aDropList) // FUNCTION: SHH 0x100e32a0 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_StringDropList aProperty;
	TProperty_StringDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDrpID(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<TIDString>& aDropIDList) // FUNCTION: SHH 0x100e3510 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropIDList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DropIDList aProperty;
	TProperty_DropIDList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropIDList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDrpIDList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropIDList) // FUNCTION: SHH 0x100e3770 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropIDList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DropIDList aProperty;
	TProperty_DropIDList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropIDList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, const TArray<TIDString>& aDropIDList) // FUNCTION: SHH 0x100e39e0 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropIDList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_StringDropIDList aProperty;
	TProperty_StringDropIDList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropIDList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropIDList) // FUNCTION: SHH 0x100e3c40 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropIDList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_StringDropIDList aProperty;
	TProperty_StringDropIDList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropIDList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDynDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList) // FUNCTION: SHH 0x100e3eb0 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DynamicDropList aProperty;
	TProperty_DynamicDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDynDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList) // FUNCTION: SHH 0x100e4120 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DynamicDropList aProperty;
	TProperty_DynamicDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDataDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList) // FUNCTION: SHH 0x100e4390 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DataDropList aProperty;
	TProperty_DataDropList* pProperty = &aProperty;
	pProperty->SetConstraints(Prop_GetOffset(&aDropList));
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDataDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList) // FUNCTION: SHH 0x100e4610 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DataDropList aProperty;
	TProperty_DataDropList* pProperty = &aProperty;
	pProperty->SetConstraints(Prop_GetOffset(&aDropList));
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}










TProperty* TPropertySystem::Prop_AddDynDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, TArray<TIDString>& aDropList) // FUNCTION: SHH 0x100e4890 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DynamicDropIDStrList aProperty;
	TProperty_DynamicDropIDStrList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDynDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropList) // FUNCTION: SHH 0x100e4b00 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DynamicDropIDStrList aProperty;
	TProperty_DynamicDropIDStrList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddDataDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, TArray<TIDString>& aDropList) // FUNCTION: SHH 0x100e4d70 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DataDropIDStrList aProperty;
	TProperty_DataDropIDStrList* pProperty = &aProperty;
	pProperty->SetConstraints(Prop_GetOffset(&aDropList));
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}



TProperty* TPropertySystem::Prop_AddDataDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropList) // FUNCTION: SHH 0x100e4ff0 // Verify property construction and the drop-list assertion.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	ASSERTMSG(IgnoreDropListAsserts() || !aDropList.IsEmpty(), TString("Class %s was passed an invalid parameter when defining property: %s", GetScriptName(), pFieldName));

	TProperty_DataDropIDStrList aProperty;
	TProperty_DataDropIDStrList* pProperty = &aProperty;
	pProperty->SetConstraints(Prop_GetOffset(&aDropList));
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}











TProperty* TPropertySystem::Prop_AddTfm(const char* pFieldName, TMatrix4& matrix, unsigned short flags) // FUNCTION: SHH 0x100e5270
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Transform aProperty;
	TProperty_Transform* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &matrix, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddTfmList(const char* pFieldName, TArray<TMatrix4>& matrix, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e53e0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Transform aProperty;
	TProperty_Transform* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &matrix, pFieldName, flags, nMaxItems);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddVec(const char* pFieldName, TVector& vector, unsigned short flags) // FUNCTION: SHH 0x100e5560
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Vector aProperty;
	TProperty_Vector* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &vector, pFieldName, flags, 0);
	return pProperty;
}

TProperty* TPropertySystem::Prop_AddVecList(const char* pFieldName, TArray<TVector>& vector, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e56d0
{ ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));


	TProperty_Vector aProperty;
	TProperty_Vector* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &vector, pFieldName, flags, nMaxItems);
	return pProperty;
}
TProperty* TPropertySystem::Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags) // FUNCTION: SHH 0x100e5850 // Verify resource constraint assignment and constructor inlining.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_ResourceString aProperty;
	TProperty_ResourceString* pProperty = &aProperty;
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = pszInitialFolder;
	pProperty->pszExt = pszExt;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddResList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e59e0 // Verify resource constraint assignment and constructor inlining.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_ResourceString aProperty;
	TProperty_ResourceString* pProperty = &aProperty;
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = pszInitialFolder;
	pProperty->pszExt = pszExt;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddImg(const char* pFieldName, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x100e97f0 // Verify resource constraint assignment and constructor inlining.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Image aProperty;
	TProperty_Image* pProperty = &aProperty;
	pProperty->pszPath = "";
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddImgList(const char* pFieldName, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e9980 // Verify resource constraint assignment and constructor inlining.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Image aProperty;
	TProperty_Image* pProperty = &aProperty;
	pProperty->pszPath = "";
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddMat(const char* pFieldName, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x100e82c0 // Verify material path fields and property registration.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Material aProperty;
	TProperty_Material* pProperty = &aProperty;
	pProperty->pszPath = "";
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddMatList(const char* pFieldName, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x100e8450 // Verify material path fields and property registration.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Material aProperty;
	TProperty_Material* pProperty = &aProperty;
	pProperty->pszPath = "";
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask) // FUNCTION: SHH 0x100cae20 // Verify the flag mask constraint and registration.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_FlagBit aProperty;
	TProperty_FlagBit* pProperty = &aProperty;
	pProperty->SetConstraints(nMask);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddFlg_Begin_(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x100e9b10 // Verify flag property registration and stack entry.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Flags aProperty(pFile, line);
	TProperty_Flags* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
	return pProperty;
}


TProperty* TPropertySystem::Prop_AddFlgList_Begin_(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x100e9cd0 // Verify flag property registration and stack entry.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Flags aProperty(pFile, line);
	TProperty_Flags* pProperty = &aProperty;
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
	return pProperty;
}
// TPropertySystem::Prop_AddFlg_End
void TPropertySystem::Prop_AddFlg_End() // FUNCTION: SHH 0x100da120
{
	GetPropertyStack().Pop();
}

// STUB: SHH 0x100e9ea0 ?Prop_AddIGrp_@TPropertySystem@@UAEPAUTProperty@@PBDAAUTPropertyGroupInterface@@G0H@Z // Property template or concrete property definition is pending.
















// STUB: SHH 0x100ea0a0 ?Prop_AddIGrpPtr_@TPropertySystem@@UAEPAUTProperty@@PBDAAPAUTPropertyGroupInterface@@G0H@Z // Property template or concrete property definition is pending.
















// TPropertySystem::Prop_AddGrpBegin_
TProperty* TPropertySystem::Prop_AddGrpBegin_(void* aPropertyDataPtr, const char* pFieldName, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x100cafa0
{
	bool bShared = true;
	TProperty* pProperty = Prop_Group_Init__(aPropertyDataPtr, pFieldName, flags, pFile, line, bShared);

	if (!bShared)
	{
		Prop_Group_Begin__(pProperty);
		return pProperty;
	}

	return 0;



}


TProperty* TPropertySystem::Prop_Group_Init__(void* aPropertyDataPtr, const char* pFieldName, unsigned short flags, const char* pFile, int line, bool& bShared) // FUNCTION: SHH 0x100da150 // Verify group construction and shared-state output.
{	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_Group aProperty(pFile, line);
	TProperty_Group* pProperty = &aProperty;
	bShared = !Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), aPropertyDataPtr, pFieldName, flags, 0);
	return pProperty;
}
// TPropertySystem::Prop_Group_Begin__
void TPropertySystem::Prop_Group_Begin__(TProperty* pProperty) // FUNCTION: SHH 0x100ea370
{
	GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
}


void TPropertySystem::Prop_GroupList_Begin__(TProperty* pProperty) // FUNCTION: SHH 0x100ea3c0 // Verify the checked group cast and first-item address.
{	GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, verify_cast<TProperty_GroupInterface>(pProperty)->GetPropertyDataPtrForItem(Prop_GetBeginOffset(), 0)));
}

void TPropertySystem::Prop_Group_End__() // FUNCTION: SHH 0x100da2f0
{
	TPropertyInstanceInfo aPropertyInstanceInfo = GetPropertyStack().Back();
	TProperty_GroupInterface* pPropertyGroupInterface = rtti_cast<TProperty_GroupInterface>(aPropertyInstanceInfo.pParent);

	ASSERTMSG(pPropertyGroupInterface, TString("Prop_Group_End does not have a corresponding Prop_Group_Begin"));
	GetPropertyStack().Pop();
}


TProperty* TPropertySystem::Prop_Controller_Begin_(const char* pFieldName, TControllerInterface<int, void>& field, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x100ea430 // Verify the new and shared controller paths.
{
	TProperty_Controller aProperty(pFile, line);
	TProperty_Controller* pProperty = &aProperty;

	if (Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, 0));
		m_bIgnoreControllerAdds = false;
	}
	else
	{
		m_bIgnoreControllerAdds = true;
		m_pPropertyControllerIterator = pProperty;
		m_nPropertyControlChildIndex = 0;
	}
	return pProperty;
}


TProperty* TPropertySystem::Prop_ControllerList_Begin_(const char* pFieldName, TArray<TControllerInterface<int, void> >& field, short nMaxItems, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x100ea550 // Verify the new and shared controller paths.
{
	TProperty_Controller aProperty(pFile, line);
	TProperty_Controller* pProperty = &aProperty;

	if (Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, 0));
		m_bIgnoreControllerAdds = false;
	}
	else
	{
		m_bIgnoreControllerAdds = true;
		m_pPropertyControllerIterator = pProperty;
		m_nPropertyControlChildIndex = 0;
	}
	return pProperty;
}

TProperty* TPropertySystem::Prop_Controller_Add_NextRef__() // FUNCTION: SHH 0x100d3ff0 // Verify the checked casts and child index increment.
{	ASSERT(m_pPropertyControllerIterator);
	return verify_cast<TProperty_Group>(verify_cast<TProperty_Controller>(m_pPropertyControllerIterator)->dChild[m_nPropertyControlChildIndex++]);
}


TProperty* TPropertySystem::Prop_Controller_Add_Init__(void* aPropertyDataPtr, TControllerItemData& aControllerItemData, const char* pFile, int line, bool& bShared) // FUNCTION: SHH 0x100ea670 // Verify child property registration and shared-state output.
{	ASSERTMSG(GetPropertyStack().Back().pParent->GetPropType() == eptController, TString("Controller_Add must be between a Controller_Begin and Controller_End"));

	TProperty_Group aProperty(pFile, line);
	TProperty_Group* pProperty = &aProperty;

	bShared = true;
	pProperty->Init(0, aControllerItemData.pszDesc, PROPERTY_STATIC);
	bShared = !Prop_StandardPropertyAddData(reinterpret_cast<TProperty*&>(pProperty), &aControllerItemData);

	if (!bShared)
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, aPropertyDataPtr));
	}

	return pProperty;
}


void TPropertySystem::Prop_Controller_Add_End__() // FUNCTION: SHH 0x100da460 // Verify the controller cast checked after popping the child.
{	GetPropertyStack().Pop();
	ASSERTMSG(rtti_cast<TProperty_Controller>( GetPropertyStack().Back().pParent ), TString("Invalid type!"));
}


void TPropertySystem::Prop_Controller_AddNull(const char* pszDesc) // FUNCTION: SHH 0x100d4070 // Verify the null child and its controller handler.
{	if (!m_bIgnoreControllerAdds)
	{
		ASSERTMSG(GetPropertyStack().Back().pParent->GetPropType() == eptController, TString("Controller_Add must be between a Controller_Begin and Controller_End"));
		TProperty* pGroupProp = GetPropertyStack().Back().pParent;
		ASSERTMSG(pGroupProp->GetPropType() == eptController, TString("Not adding to a controller!"));
		verify_cast<TProperty_Controller>(pGroupProp)->AddChildGroup(pszDesc, 0, TControllerHandler(0, 0));
	}
}


void TPropertySystem::Prop_Controller_End() // FUNCTION: SHH 0x100da5b0 // Verify the default item added for an empty controller list.
{	if (!m_bIgnoreControllerAdds)
	{
		TProperty_Controller* pProperty = verify_cast<TProperty_Controller>(GetPropertyStack().Back().pParent);

		GetPropertyStack().Pop();

		if (pProperty->maxItem && !pProperty->GetListLength(Prop_GetBeginOffset()))
		{
			pProperty->AddItem(Prop_GetBeginOffset(), Prop_GetBeginOffset());
		}
	}
}

// STUB: SHH 0x100da660 ?Prop_AddFltrGrpBegin_@TPropertySystem@@UAEPAUTProperty@@PBDAAHG0H@Z // Property template or concrete property definition is pending.


















// STUB: SHH 0x100da840 ?Prop_AddFltrGrpBegin_@TPropertySystem@@UAEPAUTProperty@@PBDAA_NG0H@Z // Property template or concrete property definition is pending.


















// STUB: SHH 0x100e5b70 ?Prop_AddFltrGrp_Label@TPropertySystem@@UAEXPBD@Z // Property template or concrete property definition is pending.










// TPropertySystem::Prop_AddFltrGrp_End
void TPropertySystem::Prop_AddFltrGrp_End() // FUNCTION: SHH 0x100cb010
{
	Prop_AddFltrGrp_Label("");
	Prop_Group_End__();
}


#include "StdColor.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "TColorModel.h"

struct TProperty_FlagBit;
struct TProperty_Group;

// Property-system template instances
// FUNCTION: SHH 0x100ca050 ?EqualsI@@YA_NPBD0@Z
// FUNCTION: SHH 0x100ca070 ??0TControllerHandler@@QAE@P6APAXXZP6AXPAX@Z@Z // Verify out-of-line emission of the inline callback-pair constructor.
// FUNCTION: SHH 0x100ca090 ??0TPropertyInstanceInfo@@QAE@PAUTProperty@@PAX@Z
// FUNCTION: SHH 0x100ca0b0 ??1?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAE@XZ
// FUNCTION: SHH 0x100ca0c0 ??1?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100ca0d0 ??1?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAE@XZ
// FUNCTION: SHH 0x100ca0e0 ??1?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAE@XZ
// FUNCTION: SHH 0x100ca0f0 ??1?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca100 ??1?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca110 ??1?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca120 ??1?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca130 ??1?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca140 ??1?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca150 ??1?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100ca160 ??1?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca170 ??1?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100ca180 ??1?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca190 ??1?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca1a0 ??1?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca1b0 ??1?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca1c0 ??1?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca1d0 ?GetRTTI@TProperty_Group@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100ca1f0 ?GetRTTI@TProperty_FilterGroupInterface@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca210 ?GetRTTI@TProperty_FlagBit@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca230 ??0TProperty_FlagBit@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca250 ?GetTypeInfo@TProperty_FlagBit@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca280 ?IsTypeOf@TProperty_FlagBit@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100ca2f0 ?GetParentTypeInfo@TProperty_FlagBit@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca320 ?GetTypeName@TProperty_FlagBit@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca330 ??1TProperty_FlagBit@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca340 ?GetPropType@TProperty_FlagBit@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca350 ?GetPropTypeName@TProperty_FlagBit@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca360 ??_ETProperty_FlagBit@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca390 ?GetRTTI@TProperty_Flags@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca3b0 ??1?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAE@XZ
// FUNCTION: SHH 0x100ca3c0 ?GetRTTI@TProperty_Controller@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca3e0 ??1?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100ca3f0 ??1?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca400 ??1?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100ca410 ??0TProperty_Resource@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca440 ?GetRTTI@TProperty_Resource@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca460 ?GetTypeInfo@TProperty_Resource@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca490 ?IsTypeOf@TProperty_Resource@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100ca500 ?GetParentTypeInfo@TProperty_Resource@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca530 ?GetTypeName@TProperty_Resource@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca540 ??1TProperty_Resource@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca550 ?GetPropTypeName@TProperty_Resource@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca560 ?GetPropType@TProperty_Resource@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca570 ??_ETProperty_Resource@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca5a0 ??1?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ca5d0 ?IsDefaultTemplateProperty@TPropertySystem@@UBE_NPBUTProperty@@@Z
// FUNCTION: SHH 0x100ca5e0 ?Prop_AddGrpEnd@TPropertySystem@@UAEXXZ
// FUNCTION: SHH 0x100cb040 ??0?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb060 ?GetRTTI@TProperty_Bool@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb080 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb0d0 ?Serialize@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb120 ?Constrain@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cb1a0 ?GetList@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@MBEAAU?$TArray@_N@@QAX@Z
// FUNCTION: SHH 0x100cb1f0 ??0?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb210 ?GetRTTI@TProperty_Integer@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb230 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb280 ?Serialize@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb2d0 ?Constrain@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cb350 ?GetList@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@MBEAAU?$TArray@H@@QAX@Z
// FUNCTION: SHH 0x100cb3a0 ??0?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb3c0 ?GetRTTI@TProperty_ShortInteger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb3e0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb430 ?Serialize@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb480 ?Constrain@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cb500 ?GetList@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@MBEAAU?$TArray@F@@QAX@Z
// FUNCTION: SHH 0x100cb550 ??0?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb570 ?GetRTTI@TProperty_Float@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb590 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb5e0 ?Serialize@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb630 ?Constrain@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cb6b0 ?GetList@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@MBEAAU?$TArray@M@@QAX@Z
// FUNCTION: SHH 0x100cb700 ??0?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb720 ??0TRGB@@QAE@XZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cb740 ??0TRGB@@QAE@ABU0@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cb760 ??8TRGB@@QBE_NABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cb7e0 ?GetRTTI@TProperty_Color@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb800 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb850 ?Serialize@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb8a0 ?Constrain@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cb920 ?GetList@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@MBEAAU?$TArray@UTRGB@@@@QAX@Z
// FUNCTION: SHH 0x100cb970 ??0?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cb990 ?Data@TColor@@QAEAAIXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cb9a0 ?Data@TColor@@QBEIXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cb9b0 ??0TColor@@QAE@ABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cb9c0 ?GetRTTI@TProperty_ColorModel@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cb9e0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cba80 ?Serialize@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbad0 ?Constrain@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cbb50 ?GetList@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@MBEAAU?$TArray@UTColorModel@@@@QAX@Z
// FUNCTION: SHH 0x100cbba0 ??0?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbbc0 ?GetRTTI@TProperty_DropList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbbe0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbc30 ?Serialize@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbc80 ?Constrain@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cbd00 ?GetList@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@MBEAAU?$TArray@H@@QAX@Z
// FUNCTION: SHH 0x100cbd50 ??0?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbd70 ?GetRTTI@TProperty_StringDropList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbd90 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbe20 ?Serialize@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbe70 ?Constrain@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cbef0 ?GetList@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH 0x100cbf40 ??0?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbf60 ?GetRTTI@TProperty_DropIDList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbf80 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cbfd0 ?Serialize@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc020 ?Constrain@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cc0a0 ?GetList@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@MBEAAU?$TArray@H@@QAX@Z
// FUNCTION: SHH 0x100cc0f0 ??0?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100cc110 ?ConvertToCRC64@@YA_KII@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cc120 ?GetRTTI@TProperty_StringDropIDList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc140 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc1e0 ?Serialize@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc230 ?Constrain@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cc2b0 ?GetList@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@MBEAAU?$TArray@UTIDString@@@@QAX@Z
// FUNCTION: SHH 0x100cc300 ??0?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc320 ?GetRTTI@TProperty_DynamicDropIDStrList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc340 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc3e0 ?Serialize@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc430 ?Constrain@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cc4b0 ?GetList@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@MBEAAU?$TArray@UTIDString@@@@QAX@Z
// FUNCTION: SHH 0x100cc500 ??0?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc520 ?GetRTTI@TProperty_DataDropIDStrList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc540 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc5e0 ?Serialize@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc630 ?Constrain@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cc6b0 ?GetList@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@MBEAAU?$TArray@UTIDString@@@@QAX@Z
// FUNCTION: SHH 0x100cc700 ??0?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc720 ?GetRTTI@TProperty_DynamicDropList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc740 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc7d0 ?Serialize@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc820 ?Constrain@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cc8a0 ?GetList@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH 0x100cc8f0 ??0?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc910 ?GetRTTI@TProperty_DataDropList@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc930 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cc9c0 ?Serialize@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cca10 ?Constrain@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cca90 ?GetList@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH 0x100ccae0 ??0?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccb00 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccb50 ?Serialize@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccba0 ?Constrain@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEXPAXF@Z
// FUNCTION: SHH 0x100ccc20 ?GetList@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MBEAAU?$TArray@I@@QAX@Z
// FUNCTION: SHH 0x100ccc70 ??0?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccc90 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccce0 ?Serialize@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccd30 ?Constrain@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEXPAXF@Z
// FUNCTION: SHH 0x100ccdb0 ?GetList@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@MBEAAU?$TArray@U?$TControllerInterface@HX@@@@QAX@Z
// FUNCTION: SHH 0x100cce00 ??0?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cce20 ??8TVector@@QBE_NABU0@@Z
// FUNCTION: SHH 0x100ccea0 ?GetRTTI@TProperty_Vector@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100ccec0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccf10 ?Serialize@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ccf60 ?Constrain@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100ccfe0 ?GetList@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@MBEAAU?$TArray@UTVector@@@@QAX@Z
// FUNCTION: SHH 0x100cd030 ??0?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100cd050 ??9TVector@@QBE_NABU0@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cd0d0 ??8TMatrix4@@QBE_NABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cd280 ?GetRTTI@TProperty_Transform@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100cd2a0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd2f0 ?Serialize@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd340 ?Constrain@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100cd3c0 ?GetList@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MBEAAU?$TArray@UTMatrix4@@@@QAX@Z
// FUNCTION: SHH 0x100cd410 ??0?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd440 ?GetRTTI@TProperty_ResourceString@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd460 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd4f0 ?Serialize@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd540 ?Constrain@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEXPAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd5c0 ?GetList@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd610 ??_E?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd640 ??_E?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd670 ??_G?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd6a0 ??_E?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd6d0 ??_E?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd700 ??_G?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd730 ??_G?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd760 ??_G?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd790 ??_E?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd7c0 ??_G?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd7f0 ??_G?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd820 ??_E?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd850 ??_G?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd880 ??_G?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd8b0 ??_G?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd8e0 ??_E?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd910 ??_G?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd940 ??_E?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cd970 ??_E?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cd9a0 ??__G@YGXPAX0IHP6EPAX00@Z@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cd9f0 ??0?$TControllerInterface@HX@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cda10 ??1?$TControllerInterface@HX@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cda20 ?Length@?$TArray@UTPropertyInstanceInfo@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cda30 ??0?$TArray@PBD@@QAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cda60 ?OnHeapSwitch@?$TArray@PBD@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cda80 ?Length@?$TArray@PBD@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cda90 ?Length@?$TArray@UTIDString@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdaa0 ??0?$TArray@H@@QAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdad0 ?OnHeapSwitch@?$TArray@H@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdaf0 ?Length@?$TArray@H@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdb00 ??0?$TArray@PAUTProperty_FlagBit@@@@QAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdb30 ?OnHeapSwitch@?$TArray@PAUTProperty_FlagBit@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdb50 ??0?$TArray@PAUTProperty_Group@@@@QAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdb80 ?OnHeapSwitch@?$TArray@PAUTProperty_Group@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdba0 ??0?$TArray@UTControllerHandler@@@@QAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdbd0 ?OnHeapSwitch@?$TArray@UTControllerHandler@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdbf0 ??0?$TArraySorted@UTString@@H@@QAE@XZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cdc00 ?Length@?$TArray@_N@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc10 ?Length@?$TArray@F@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc20 ?Length@?$TArray@M@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc30 ?Length@?$TArray@UTRGB@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc40 ?Length@?$TArray@UTColorModel@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc50 ?Length@?$TArray@UTMatrix4@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdc60 ??$verify_cast@UTProperty_GroupInterface@@@@YAPAUTProperty_GroupInterface@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdcd0 ?Length@?$TArray@U?$TControllerInterface@HX@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cdce0 ??$rtti_cast@UTProperty_Controller@@@@YAPAUTProperty_Controller@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100cdd20 ??$rtti_cast@UTProperty_FilterGroupInterface@@@@YAPAUTProperty_FilterGroupInterface@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdd60 ??$rtti_cast@UTProperty_Bool@@@@YAPAUTProperty_Bool@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cdda0 ??$rtti_cast@UTProperty_Integer@@@@YAPAUTProperty_Integer@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cdde0 ??$rtti_cast@UTProperty_ShortInteger@@@@YAPAUTProperty_ShortInteger@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cde20 ??$rtti_cast@UTProperty_Float@@@@YAPAUTProperty_Float@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cde60 ??$rtti_cast@UTProperty_Color@@@@YAPAUTProperty_Color@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cdea0 ??$rtti_cast@UTProperty_ColorModel@@@@YAPAUTProperty_ColorModel@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100cdee0 ??$rtti_cast@UTProperty_DropList@@@@YAPAUTProperty_DropList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdf20 ??$rtti_cast@UTProperty_StringDropList@@@@YAPAUTProperty_StringDropList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdf60 ??$rtti_cast@UTProperty_DropIDList@@@@YAPAUTProperty_DropIDList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdfa0 ??$rtti_cast@UTProperty_StringDropIDList@@@@YAPAUTProperty_StringDropIDList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cdfe0 ??$rtti_cast@UTProperty_DynamicDropIDStrList@@@@YAPAUTProperty_DynamicDropIDStrList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce020 ??$rtti_cast@UTProperty_DataDropIDStrList@@@@YAPAUTProperty_DataDropIDStrList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce060 ??$rtti_cast@UTProperty_DynamicDropList@@@@YAPAUTProperty_DynamicDropList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce0a0 ??$rtti_cast@UTProperty_DataDropList@@@@YAPAUTProperty_DataDropList@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce0e0 ??$rtti_cast@UTProperty_Flags@@@@YAPAUTProperty_Flags@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce120 ??$rtti_cast@UTProperty_Vector@@@@YAPAUTProperty_Vector@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100ce160 ??$rtti_cast@UTProperty_Transform@@@@YAPAUTProperty_Transform@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100ce1a0 ??$rtti_cast@UTProperty_ResourceString@@@@YAPAUTProperty_ResourceString@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce1e0 ??0TNode@?$TArraySorted@UTString@@H@@QAE@XZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce200 ??1TNode@?$TArraySorted@UTString@@H@@QAE@XZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce210 ??4TNode@?$TArraySorted@UTString@@H@@QAEAAU01@ABU01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce240 ?IsPtrType@?$type_utils@PBD@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce250 ?IsInGlobalHeap@?$type_utils@PBD@@SA_NPBD@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce260 ?IsPtrType@?$type_utils@UTIDString@@@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce270 ?IsInGlobalHeap@?$type_utils@UTIDString@@@@SA_NABUTIDString@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce280 ?IsPtrType@?$type_utils@H@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce290 ?IsInGlobalHeap@?$type_utils@H@@SA_NABH@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce2a0 ?IsPtrType@?$type_utils@PAUTProperty_FlagBit@@@@SA_NXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce2b0 ?IsInGlobalHeap@?$type_utils@PAUTProperty_FlagBit@@@@SA_NPBUTProperty_FlagBit@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce2c0 ?IsPtrType@?$type_utils@_N@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce2d0 ?IsInGlobalHeap@?$type_utils@_N@@SA_NAB_N@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce2e0 ?IsPtrType@?$type_utils@F@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce2f0 ?IsInGlobalHeap@?$type_utils@F@@SA_NABF@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce300 ?IsPtrType@?$type_utils@M@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce310 ?IsInGlobalHeap@?$type_utils@M@@SA_NABM@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce320 ?IsPtrType@?$type_utils@UTRGB@@@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce330 ?IsInGlobalHeap@?$type_utils@UTRGB@@@@SA_NABUTRGB@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce340 ?IsPtrType@?$type_utils@UTColorModel@@@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce350 ?IsInGlobalHeap@?$type_utils@UTColorModel@@@@SA_NABUTColorModel@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce360 ?IsPtrType@?$type_utils@UTMatrix4@@@@SA_NXZ // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce370 ?IsInGlobalHeap@?$type_utils@UTMatrix4@@@@SA_NABUTMatrix4@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce380 ?IsPtrType@?$type_utils@U?$TControllerInterface@HX@@@@SA_NXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce390 ?IsInGlobalHeap@?$type_utils@U?$TControllerInterface@HX@@@@SA_NABU?$TControllerInterface@HX@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce3a0 ?Begin@?$TArray@UTPropertyInstanceInfo@@@@QAEPAUTPropertyInstanceInfo@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce3b0 ?End@?$TArray@UTPropertyInstanceInfo@@@@QAEPAUTPropertyInstanceInfo@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce3c0 ?At@?$TArray@UTPropertyInstanceInfo@@@@QAEAAUTPropertyInstanceInfo@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce480 ?Begin@?$TArray@PBD@@QAEPAPBDXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce490 ?End@?$TArray@PBD@@QAEPAPBDXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce4a0 ?At@?$TArray@PBD@@QAEAAPBDH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce560 ?Begin@?$TArray@UTIDString@@@@QAEPAUTIDString@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce570 ?End@?$TArray@UTIDString@@@@QAEPAUTIDString@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce580 ?At@?$TArray@UTIDString@@@@QAEAAUTIDString@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce650 ?Begin@?$TArray@H@@QAEPAHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce660 ?End@?$TArray@H@@QAEPAHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce670 ?At@?$TArray@H@@QAEAAHH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce730 ?Begin@?$TArray@PAUTProperty_FlagBit@@@@QAEPAPAUTProperty_FlagBit@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce740 ?Begin@?$TArray@PAUTProperty_Group@@@@QAEPAPAUTProperty_Group@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce750 ?At@?$TArray@PAUTProperty_Group@@@@QAEAAPAUTProperty_Group@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce810 ?Begin@?$TArray@UTControllerHandler@@@@QAEPAUTControllerHandler@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ce820 ??$rtti_cast@UTProperty_Group@@@@YAPAUTProperty_Group@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce860 ??$rtti_cast@UTProperty_FlagBit@@@@YAPAUTProperty_FlagBit@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ce8a0 ?SearchItemIndex@?$TArraySorted@UTString@@H@@QBEHABH@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce960 ?SearchItem@?$TArraySorted@UTString@@H@@IBEHABH@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ce9f0 ?Begin@?$TArray@_N@@QAEPA_NXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cea00 ?End@?$TArray@_N@@QAEPA_NXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cea10 ?Begin@?$TArray@F@@QAEPAFXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cea20 ?End@?$TArray@F@@QAEPAFXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cea30 ?At@?$TArray@F@@QAEAAFH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceaf0 ?Begin@?$TArray@M@@QAEPAMXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceb00 ?End@?$TArray@M@@QAEPAMXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceb10 ?At@?$TArray@M@@QAEAAMH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cebd0 ?Begin@?$TArray@UTRGB@@@@QAEPAUTRGB@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cebe0 ?End@?$TArray@UTRGB@@@@QAEPAUTRGB@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cebf0 ?At@?$TArray@UTRGB@@@@QAEAAUTRGB@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cecc0 ?Begin@?$TArray@UTColorModel@@@@QAEPAUTColorModel@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cecd0 ?End@?$TArray@UTColorModel@@@@QAEPAUTColorModel@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cecf0 ?At@?$TArray@UTColorModel@@@@QAEAAUTColorModel@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cedc0 ?Begin@?$TArray@UTMatrix4@@@@QAEPAUTMatrix4@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cedd0 ?End@?$TArray@UTMatrix4@@@@QAEPAUTMatrix4@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cede0 ?At@?$TArray@UTMatrix4@@@@QAEAAUTMatrix4@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceea0 ?Begin@?$TArray@U?$TControllerInterface@HX@@@@QAEPAU?$TControllerInterface@HX@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceeb0 ?End@?$TArray@U?$TControllerInterface@HX@@@@QAEPAU?$TControllerInterface@HX@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100ceec0 ?At@?$TArray@U?$TControllerInterface@HX@@@@QAEAAU?$TControllerInterface@HX@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cef80 ?IsPtrType@?$type_utils@UTPropertyInstanceInfo@@@@SA_NXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cef90 ?IsInGlobalHeap@?$type_utils@UTPropertyInstanceInfo@@@@SA_NABUTPropertyInstanceInfo@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cefa0 ??$DestroyOpt@PAUTPropertyInstanceInfo@@@detail@opt@@YAXPAUTPropertyInstanceInfo@@0U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cefb0 ?Allocate@?$TArray@PBD@@CAPAPBDH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cefe0 ??$DestroyOpt@PAPBD@detail@opt@@YAXPAPBD0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100ceff0 ?Allocate@?$TArray@H@@CAPAHH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf020 ??$DestroyOpt@PAH@detail@opt@@YAXPAH0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf030 ?Length@?$TArray@PAUTProperty_FlagBit@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf040 ?Allocate@?$TArray@PAUTProperty_FlagBit@@@@CAPAPAUTProperty_FlagBit@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf070 ??$DestroyOpt@PAPAUTProperty_FlagBit@@@detail@opt@@YAXPAPAUTProperty_FlagBit@@0U?$IsPODTag@$00@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf080 ?Length@?$TArray@PAUTProperty_Group@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf090 ??$DestroyOpt@PAPAUTProperty_Group@@@detail@opt@@YAXPAPAUTProperty_Group@@0U?$IsPODTag@$00@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf0a0 ?Length@?$TArray@UTControllerHandler@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf0b0 ??$DestroyOpt@PAUTControllerHandler@@@detail@opt@@YAXPAUTControllerHandler@@0U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf0c0 ??$DestroyOpt@PA_N@detail@opt@@YAXPA_N0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf0d0 ?Allocate@?$TArray@F@@CAPAFH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf100 ??$DestroyOpt@PAF@detail@opt@@YAXPAF0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf110 ?Allocate@?$TArray@M@@CAPAMH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf140 ??$DestroyOpt@PAM@detail@opt@@YAXPAM0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf150 ?Allocate@?$TArray@UTRGB@@@@CAPAUTRGB@@H@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100cf180 ??$DestroyOpt@PAUTRGB@@@detail@opt@@YAXPAUTRGB@@0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf190 ?Allocate@?$TArray@UTColorModel@@@@CAPAUTColorModel@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf1d0 ?Allocate@?$TArray@UTMatrix4@@@@CAPAUTMatrix4@@H@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100cf200 ??$DestroyOpt@PAUTMatrix4@@@detail@opt@@YAXPAUTMatrix4@@0U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf210 ?Allocate@?$TArray@U?$TControllerInterface@HX@@@@CAPAU?$TControllerInterface@HX@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf240 ??_GTIDString@@QAEPAXI@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf270 ??_GTColorModel@@QAEPAXI@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf2a0 ??_G?$TControllerInterface@HX@@QAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf2c0 ?Allocate@?$TArray@UTPropertyInstanceInfo@@@@CAPAUTPropertyInstanceInfo@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf2f0 ??$UninitializedCopyOpt@PAPBDPAPBD@detail@opt@@YAXPAPBD00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf320 ??$UninitializedCopyOpt@PAHPAH@detail@opt@@YAXPAH00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf350 ??$UninitializedCopyOpt@PAPAUTProperty_FlagBit@@PAPAU1@@detail@opt@@YAXPAPAUTProperty_FlagBit@@00U?$IsPODTag@$00@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf380 ??$UninitializedCopyOpt@PA_NPA_N@detail@opt@@YAXPA_N00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf3b0 ??$UninitializedCopyOpt@PAFPAF@detail@opt@@YAXPAF00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf3e0 ??$UninitializedCopyOpt@PAMPAM@detail@opt@@YAXPAM00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cf410 ??$UninitializedCopyOpt@PAUTRGB@@PAU1@@detail@opt@@YAXPAUTRGB@@00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cf450 ??$UninitializedCopyOpt@PAUTMatrix4@@PAU1@@detail@opt@@YAXPAUTMatrix4@@00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf490 ??$MoveOpt@PBD@detail@opt@@YAXPAPBD00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf4c0 ??$placement_new@UTIDString@@U1@@@YAPAUTIDString@@PAXABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf4f0 ??$MoveOpt@H@detail@opt@@YAXPAH00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf520 ??$MoveOpt@PAUTProperty_FlagBit@@@detail@opt@@YAXPAPAUTProperty_FlagBit@@00U?$IsPODTag@$00@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf550 ??$MoveOpt@_N@detail@opt@@YAXPA_N00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf570 ??$MoveOpt@F@detail@opt@@YAXPAF00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf5a0 ??$MoveOpt@M@detail@opt@@YAXPAM00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cf5d0 ??$MoveOpt@UTRGB@@@detail@opt@@YAXPAUTRGB@@00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cf610 ??$MoveOpt@UTMatrix4@@@detail@opt@@YAXPAUTMatrix4@@00U?$IsPODTag@$00@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf640 ??$placement_new@U?$TControllerInterface@HX@@U1@@@YAPAU?$TControllerInterface@HX@@PAXABU0@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf660 ??$placement_new@UTPropertyInstanceInfo@@U1@@@YAPAUTPropertyInstanceInfo@@PAXABU0@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100cf680 ??DTString@@QBEPBDXZ // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100cf690 ??8TString@@QBE_NABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf6c0 ??0?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@QAE@XZ
// STUB: SHH 0x100cf6e0 ?ReadArrayHeader@detail@@YAHAAUTArchive@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf770 ?ReadArrayFooter@detail@@YAXAAUTArchive@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf7d0 ?WriteArrayFooter@detail@@YAXAAUTArchive@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cf910 ?Capacity@?$TArray@_N@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cf920 ??1?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@UAE@XZ
// FUNCTION: SHH 0x100cf930 ??_E?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cf960 ??0?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@QAE@XZ
// FUNCTION: SHH 0x100cfa60 ?Capacity@?$TArray@H@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cfa70 ??1?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@UAE@XZ
// FUNCTION: SHH 0x100cfa80 ??_G?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cfab0 ??0?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@QAE@XZ
// FUNCTION: SHH 0x100cfbb0 ?Capacity@?$TArray@F@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cfbc0 ??1?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@UAE@XZ
// FUNCTION: SHH 0x100cfbd0 ??_G?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cfc00 ??0?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@QAE@XZ
// FUNCTION: SHH 0x100cfd00 ?Capacity@?$TArray@M@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cfd10 ??1?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@UAE@XZ
// FUNCTION: SHH 0x100cfd20 ??_E?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cfd50 ??0?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@QAE@XZ
// STUB: SHH 0x100cfd70 ??6@YAAAUTArchive@@AAU0@AAUTRGB@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100cfeb0 ?Capacity@?$TArray@UTRGB@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100cfec0 ??1?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100cfed0 ??_E?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100cff00 ??0?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d0000 ?Capacity@?$TArray@UTColorModel@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d0010 ??1?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0020 ??_E?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d0050 ??1?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0060 ??1?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0070 ??1?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0080 ??1?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0090 ??0?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0190 ??1?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d01a0 ??_E?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d01d0 ??0?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d02d0 ?Capacity@?$TArray@UTString@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d02e0 ??1?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d02f0 ??_G?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0320 ??0?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0420 ??1?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0430 ??_E?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0460 ??0?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0560 ?Capacity@?$TArray@UTIDString@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d0570 ??1?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0580 ??_E?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d05b0 ??0?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d06b0 ??1?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d06c0 ??_E?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d06f0 ??0?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d07f0 ??1?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0800 ??_E?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0830 ??0?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0930 ??1?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0940 ??_E?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0970 ??0?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0a70 ??1?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0a80 ??_G?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0ab0 ??0?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0bb0 ?Capacity@?$TArray@I@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d0bc0 ??1?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0bd0 ??_E?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d0c00 ??0?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d0d60 ?Capacity@?$TArray@UTVector@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d0d70 ??1?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0d80 ??_G?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d0db0 ??0?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d0fd0 ?Capacity@?$TArray@UTMatrix4@@@@QBEHXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d0fe0 ??1?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d0ff0 ??_E?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d1020 ??0?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1130 ??1?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1140 ??_E?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1170 ??_ETPropertySystem@@UAEPAXI@Z
// FUNCTION: SHH 0x100d1230 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1250 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d12e0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1300 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d1390 ?GetListLength@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d13b0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d1440 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1460 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d1510 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d1530 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1640 ?GetListLength@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1660 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d1760 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1780 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1810 ?GetListLength@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d1830 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1930 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1950 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d19e0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1a00 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1b00 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1b20 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1c20 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1c40 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1d40 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d1d60 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1e60 ?GetListLength@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d1e80 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1f80 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d1fa0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2030 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2050 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d20e0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2100 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d2210 ?GetListLength@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2230 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100d22d0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d22f0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d23f0 ??0TColorModel@@QAE@ABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2420 ?Back@?$TArray@UTPropertyInstanceInfo@@@@QAEAAUTPropertyInstanceInfo@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2430 ?IsEmpty@?$TArray@PBD@@QBE_NXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2440 ?Back@?$TArray@PBD@@QAEAAPBDXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2450 ??A?$TArray@PBD@@QAEAAPBDH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2460 ?IsEmpty@?$TArray@UTIDString@@@@QBE_NXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2470 ??A?$TArray@UTIDString@@@@QAEAAUTIDString@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2480 ?IsEmpty@?$TArray@UTString@@@@QBE_NXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2490 ??A?$TArray@UTString@@@@QAEAAUTString@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d24a0 ??A?$TArray@H@@QAEAAHH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d24b0 ??A?$TArray@PAUTProperty_Group@@@@QAEAAPAUTProperty_Group@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d24c0 ??$verify_cast@UTProperty_Controller@@@@YAPAUTProperty_Controller@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2530 ??$verify_cast@UTProperty_Group@@@@YAPAUTProperty_Group@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d25a0 ??$verify_cast@UTProperty_Flags@@@@YAPAUTProperty_Flags@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2610 ??$verify_cast@UTProperty_FlagBit@@@@YAPAUTProperty_FlagBit@@PAUTRTTI@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2680 ?Contains@?$TArraySorted@UTString@@H@@QBE_NABH@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d26a0 ??A?$TArray@_N@@QAEAA_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d26b0 ??A?$TArray@F@@QAEAAFH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d26c0 ??A?$TArray@M@@QAEAAMH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d26d0 ??A?$TArray@UTRGB@@@@QAEAAUTRGB@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d26e0 ??A?$TArray@UTColorModel@@@@QAEAAUTColorModel@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d26f0 ??A?$TArray@UTMatrix4@@@@QAEAAUTMatrix4@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2700 ??A?$TArray@UTVector@@@@QAEAAUTVector@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2710 ??A?$TArray@U?$TControllerInterface@HX@@@@QAEAAU?$TControllerInterface@HX@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2720 ??_ETNode@?$TArraySorted@UTString@@H@@QAEPAXI@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2790 ??$Destroy@PAUTPropertyInstanceInfo@@@opt@@YAXPAUTPropertyInstanceInfo@@0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d27a0 ??$Destroy@PAPBD@opt@@YAXPAPBD0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d27b0 ??$Destroy@PAH@opt@@YAXPAH0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d27c0 ?End@?$TArray@PAUTProperty_FlagBit@@@@QAEPAPAUTProperty_FlagBit@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d27d0 ??$Destroy@PAPAUTProperty_FlagBit@@@opt@@YAXPAPAUTProperty_FlagBit@@0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d27e0 ?End@?$TArray@PAUTProperty_Group@@@@QAEPAPAUTProperty_Group@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d27f0 ??$Destroy@PAPAUTProperty_Group@@@opt@@YAXPAPAUTProperty_Group@@0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2800 ?End@?$TArray@UTControllerHandler@@@@QAEPAUTControllerHandler@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d2810 ??$Destroy@PAUTControllerHandler@@@opt@@YAXPAUTControllerHandler@@0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d2820 ??$Destroy@PA_N@opt@@YAXPA_N0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2830 ??$Destroy@PAF@opt@@YAXPAF0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2840 ??$Destroy@PAM@opt@@YAXPAM0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2850 ??$Destroy@PAUTRGB@@@opt@@YAXPAUTRGB@@0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2860 ??$Destroy@PAUTMatrix4@@@opt@@YAXPAUTMatrix4@@0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2870 ??$WriteArrayHeader@_N@detail@@YAXAAUTArchive@@ABU?$TArray@_N@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2910 ??$WriteArrayHeader@H@detail@@YAXAAUTArchive@@ABU?$TArray@H@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d29b0 ??$WriteArrayHeader@F@detail@@YAXAAUTArchive@@ABU?$TArray@F@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2a50 ??$WriteArrayHeader@M@detail@@YAXAAUTArchive@@ABU?$TArray@M@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2af0 ??$WriteArrayHeader@UTRGB@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTRGB@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2b90 ??$WriteArrayHeader@UTColorModel@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTColorModel@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2c30 ??$WriteArrayHeader@UTString@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTString@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2cd0 ??$WriteArrayHeader@UTIDString@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTIDString@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2d70 ??$WriteArrayHeader@I@detail@@YAXAAUTArchive@@ABU?$TArray@I@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2e10 ??$WriteArrayHeader@UTVector@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTVector@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2eb0 ??$WriteArrayHeader@UTMatrix4@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTMatrix4@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2f50 ??$UninitializedCopy@PAPBDPAPBD@opt@@YAXPAPBD00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2f80 ??$DestroyOpt@PAUTIDString@@@detail@opt@@YAXPAUTIDString@@0U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2fb0 ??$UninitializedCopy@PAHPAH@opt@@YAXPAH00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d2fe0 ??$UninitializedCopy@PAPAUTProperty_FlagBit@@PAPAU1@@opt@@YAXPAPAUTProperty_FlagBit@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3010 ??$UninitializedCopy@PA_NPA_N@opt@@YAXPA_N00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3040 ??$UninitializedCopy@PAFPAF@opt@@YAXPAF00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3070 ??$UninitializedCopy@PAMPAM@opt@@YAXPAM00@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d30a0 ??$UninitializedCopy@PAUTRGB@@PAU1@@opt@@YAXPAUTRGB@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d30e0 ??$DestroyOpt@PAUTColorModel@@@detail@opt@@YAXPAUTColorModel@@0U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d3110 ??$UninitializedCopy@PAUTMatrix4@@PAU1@@opt@@YAXPAUTMatrix4@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3150 ??$DestroyOpt@PAU?$TControllerInterface@HX@@@detail@opt@@YAXPAU?$TControllerInterface@HX@@0U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3160 ??$Move@PAPBDPAPBD@opt@@YAXPAPBD00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3190 ??$UninitializedCopyOpt@PAUTIDString@@PAU1@@detail@opt@@YAXPAUTIDString@@00U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d31d0 ??$Move@PAHPAH@opt@@YAXPAH00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3200 ?Erase@?$TArray@PAUTProperty_FlagBit@@@@QAEXPAPAUTProperty_FlagBit@@0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d3270 ??$Move@PAPAUTProperty_FlagBit@@PAPAU1@@opt@@YAXPAPAUTProperty_FlagBit@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d32a0 ??$Move@PA_NPA_N@opt@@YAXPA_N00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d32c0 ??$Move@PAFPAF@opt@@YAXPAF00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d32f0 ??$Move@PAMPAM@opt@@YAXPAM00@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d3320 ??$Move@PAUTRGB@@PAU1@@opt@@YAXPAUTRGB@@00@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d3360 ??$Move@PAUTMatrix4@@PAU1@@opt@@YAXPAUTMatrix4@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3390 ??$UninitializedCopyOpt@PAU?$TControllerInterface@HX@@PAU1@@detail@opt@@YAXPAU?$TControllerInterface@HX@@00U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d33d0 ??$UninitializedCopyOpt@PAUTPropertyInstanceInfo@@PAU1@@detail@opt@@YAXPAUTPropertyInstanceInfo@@00U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3410 ??$MoveOpt@PAUTIDString@@PAU1@@detail@opt@@YAXPAUTIDString@@00U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d3460 ??$placement_new@UTColorModel@@U1@@@YAPAUTColorModel@@PAXABU0@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d34d0 ??$MoveOpt@PAU?$TControllerInterface@HX@@PAU1@@detail@opt@@YAXPAU?$TControllerInterface@HX@@00U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3510 ??$MoveOpt@PAUTPropertyInstanceInfo@@PAU1@@detail@opt@@YAXPAUTPropertyInstanceInfo@@00U?$IsPODTag@$0A@@01@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3550 ??0?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@QAE@XZ
// FUNCTION: SHH 0x100d3570 ??1?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@UAE@XZ
// FUNCTION: SHH 0x100d3580 ??_G?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@UAEPAXI@Z
// FUNCTION: SHH 0x100d35b0 ??0?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@QAE@XZ
// FUNCTION: SHH 0x100d35d0 ??1?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100d35e0 ??_G?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3610 ??0?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@QAE@XZ
// FUNCTION: SHH 0x100d3630 ??1?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@UAE@XZ
// FUNCTION: SHH 0x100d3640 ??_E?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3670 ??0?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@QAE@XZ
// FUNCTION: SHH 0x100d3690 ??1?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@UAE@XZ
// FUNCTION: SHH 0x100d36a0 ??_G?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@UAEPAXI@Z
// FUNCTION: SHH 0x100d36d0 ??0?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d36f0 ??1?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d3700 ??_E?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3730 ??0?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d3750 ??1?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d3760 ??_G?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3790 ??1?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d37a0 ??1?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d37b0 ??1?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d37c0 ??1?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d37d0 ??0?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d37f0 ??1?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3800 ??_G?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3830 ??0?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3850 ??1?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3860 ??_E?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3890 ??0?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d38b0 ??1?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d38c0 ??_E?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d38f0 ??0?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3910 ??1?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3920 ??_E?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3950 ??0?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3970 ??1?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3980 ??_E?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d39b0 ??0?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d39d0 ??1?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d39e0 ??_E?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3a10 ??0?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3a30 ??1?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3a40 ??_G?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3a70 ??0?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3a90 ??1?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3aa0 ??_E?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3ad0 ??0?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3af0 ??1?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3b00 ??_G?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3b30 ??0?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d3b50 ??1?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d3b60 ??_G?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3b90 ??0?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d3bb0 ??1?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d3bc0 ??_G?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d3bf0 ??0?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3c20 ??1?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d3c30 ??_E?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d42b0 ?GetData@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@MBEAA_NQAXF@Z
// FUNCTION: SHH 0x100d4330 ?GetData@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@MBEAAHQAXF@Z
// FUNCTION: SHH 0x100d43b0 ?GetData@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@MBEAAFQAXF@Z
// FUNCTION: SHH 0x100d4430 ?GetData@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@MBEAAMQAXF@Z
// FUNCTION: SHH 0x100d44b0 ?GetData@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@MBEAAUTRGB@@QAXF@Z
// FUNCTION: SHH 0x100d4530 ?GetData@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@MBEAAUTColorModel@@QAXF@Z
// FUNCTION: SHH 0x100d45b0 ?GetData@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@MBEAAHQAXF@Z
// FUNCTION: SHH 0x100d4630 ?GetData@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z
// FUNCTION: SHH 0x100d46b0 ?GetData@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@MBEAAHQAXF@Z
// FUNCTION: SHH 0x100d4730 ?GetData@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@MBEAAUTIDString@@QAXF@Z
// FUNCTION: SHH 0x100d47b0 ?GetData@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@MBEAAUTIDString@@QAXF@Z
// FUNCTION: SHH 0x100d4830 ?GetData@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@MBEAAUTIDString@@QAXF@Z
// FUNCTION: SHH 0x100d48b0 ?GetData@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z
// FUNCTION: SHH 0x100d4930 ?GetData@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z
// FUNCTION: SHH 0x100d49b0 ?GetData@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@MBEAAIQAXF@Z
// FUNCTION: SHH 0x100d4a30 ?GetData@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@MBEAAU?$TControllerInterface@HX@@QAXF@Z
// FUNCTION: SHH 0x100d4ab0 ?GetData@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@MBEAAUTVector@@QAXF@Z
// FUNCTION: SHH 0x100d4b30 ?GetData@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@MBEAAUTMatrix4@@QAXF@Z
// FUNCTION: SHH 0x100d4bb0 ?GetData@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@MBEAAUTString@@QAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d4c30 ??1?$TArray@PBD@@UAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4cd0 ?OnHeapReset@?$TArray@PBD@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4d20 ??1?$TArray@H@@UAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4dc0 ?OnHeapReset@?$TArray@H@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4e10 ??1?$TArray@PAUTProperty_FlagBit@@@@UAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4eb0 ?OnHeapReset@?$TArray@PAUTProperty_FlagBit@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4f00 ??1?$TArray@PAUTProperty_Group@@@@UAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4fa0 ?OnHeapReset@?$TArray@PAUTProperty_Group@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d4ff0 ??1?$TArray@UTControllerHandler@@@@UAE@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5090 ?OnHeapReset@?$TArray@UTControllerHandler@@@@UAEXXZ // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100d50e0 ??1?$TArraySorted@UTString@@H@@QAE@XZ // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d5110 ?Add@?$TArraySorted@UTString@@H@@QAEHABHABUTString@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d52c0 ??_E?$TArray@PBD@@UAEPAXI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d52f0 ??_E?$TArray@H@@UAEPAXI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5320 ??_E?$TArray@PAUTProperty_FlagBit@@@@UAEPAXI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5350 ??_E?$TArray@PAUTProperty_Group@@@@UAEPAXI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5380 ??_E?$TArray@UTControllerHandler@@@@UAEPAXI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d53b0 ?Erase@?$TArray@UTPropertyInstanceInfo@@@@QAEXPAUTPropertyInstanceInfo@@0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5430 ?Erase@?$TArray@PBD@@QAEXPAPBD0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d54a0 ?MoveToNewBuffer@?$TArray@PBD@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5500 ?Erase@?$TArray@H@@QAEXPAH0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5570 ?MoveToNewBuffer@?$TArray@H@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d55d0 ?MoveToNewBuffer@?$TArray@PAUTProperty_FlagBit@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5630 ?Erase@?$TArray@F@@QAEXPAF0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d56a0 ?MoveToNewBuffer@?$TArray@F@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5700 ?Erase@?$TArray@M@@QAEXPAM0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5770 ?MoveToNewBuffer@?$TArray@M@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d57d0 ?Erase@?$TArray@UTRGB@@@@QAEXPAUTRGB@@0@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100d5860 ?MoveToNewBuffer@?$TArray@UTRGB@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d58e0 ??$Destroy@PAUTColorModel@@@opt@@YAXPAUTColorModel@@0@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d5910 ?Erase@?$TArray@UTMatrix4@@@@QAEXPAUTMatrix4@@0@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100d5990 ?MoveToNewBuffer@?$TArray@UTMatrix4@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5a10 ??$Destroy@PAU?$TControllerInterface@HX@@@opt@@YAXPAU?$TControllerInterface@HX@@0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d5a20 ?SetAllocLength@?$TArray@PBD@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5b10 ??$UninitializedCopy@PAUTIDString@@PAU1@@opt@@YAXPAUTIDString@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d5b40 ?SetAllocLength@?$TArray@H@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5c30 ?SetAllocLength@?$TArray@PAUTProperty_FlagBit@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5d20 ?SetAllocLength@?$TArray@F@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d5e00 ?SetAllocLength@?$TArray@M@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100d5ee0 ?SetAllocLength@?$TArray@UTRGB@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100d5fe0 ?SetAllocLength@?$TArray@UTMatrix4@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d60c0 ??$UninitializedCopy@PAU?$TControllerInterface@HX@@PAU1@@opt@@YAXPAU?$TControllerInterface@HX@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6100 ??$UninitializedCopy@PAUTPropertyInstanceInfo@@PAU1@@opt@@YAXPAUTPropertyInstanceInfo@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6140 ??$UninitializedCopyOpt@PAUTColorModel@@PAU1@@detail@opt@@YAXPAUTColorModel@@00U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d61a0 ??$Move@PAU?$TControllerInterface@HX@@PAU1@@opt@@YAXPAU?$TControllerInterface@HX@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d61e0 ??$Move@PAUTPropertyInstanceInfo@@PAU1@@opt@@YAXPAUTPropertyInstanceInfo@@00@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6220 ??$MoveOpt@PAUTColorModel@@PAU1@@detail@opt@@YAXPAUTColorModel@@00U?$IsPODTag@$0A@@01@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100d6280 ??0TProperty_GroupInterface@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6320 ?GetTypeInfo@TProperty_GroupInterface@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6350 ?IsTypeOf@TProperty_GroupInterface@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d63c0 ?GetParentTypeInfo@TProperty_GroupInterface@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d63f0 ?GetTypeName@TProperty_GroupInterface@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d6400 ?GetListLength@TProperty_GroupInterface@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d64e0 ?GetPropType@TProperty_GroupInterface@@UBEIXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d64f0 ?GetPropTypeName@TProperty_GroupInterface@@UBEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d6500 ?SetString@TProperty_GroupInterface@@UAEXABUTString@@QAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d65e0 ??0?$TPropertyValueTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@@@QAE@XZ
// FUNCTION: SHH 0x100d66a0 ??1?$TPropertyValueTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@@@UAE@XZ
// FUNCTION: SHH 0x100d66b0 ??_E?$TPropertyValueTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d66e0 ??0?$TPropertyValueTemplate@UTProperty_Integer@@HU?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@@@QAE@XZ
// FUNCTION: SHH 0x100d67a0 ??1?$TPropertyValueTemplate@UTProperty_Integer@@HU?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@@@UAE@XZ
// FUNCTION: SHH 0x100d67b0 ??_E?$TPropertyValueTemplate@UTProperty_Integer@@HU?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d67e0 ??0?$TPropertyValueTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@@@QAE@XZ
// FUNCTION: SHH 0x100d68a0 ??1?$TPropertyValueTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@@@UAE@XZ
// FUNCTION: SHH 0x100d68b0 ??_G?$TPropertyValueTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d68e0 ??0?$TPropertyValueTemplate@UTProperty_Float@@MU?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@@@QAE@XZ
// FUNCTION: SHH 0x100d69c0 ??1?$TPropertyValueTemplate@UTProperty_Float@@MU?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@@@UAE@XZ
// FUNCTION: SHH 0x100d69d0 ??_E?$TPropertyValueTemplate@UTProperty_Float@@MU?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d6a00 ??0?$TPropertyValueTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d6af0 ??1?$TPropertyValueTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6b00 ??_G?$TPropertyValueTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d6b30 ??0?$TPropertyValueTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d6ca0 ??1?$TPropertyValueTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6cb0 ??_E?$TPropertyValueTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d6ce0 ??1?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6cf0 ??1?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6d00 ??1?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6d10 ??1?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d6d20 ??0?$TPropertyValueTemplate@UTProperty_DropList@@HU?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6de0 ??1?$TPropertyValueTemplate@UTProperty_DropList@@HU?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6df0 ??_E?$TPropertyValueTemplate@UTProperty_DropList@@HU?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6e20 ??0?$TPropertyValueTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6f60 ??1?$TPropertyValueTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6f70 ??_G?$TPropertyValueTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d6fa0 ??0?$TPropertyValueTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7060 ??1?$TPropertyValueTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7070 ??_E?$TPropertyValueTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d70a0 ??0?$TPropertyValueTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d71e0 ??1?$TPropertyValueTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d71f0 ??_G?$TPropertyValueTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7220 ??0?$TPropertyValueTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7360 ??1?$TPropertyValueTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7370 ??_E?$TPropertyValueTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d73a0 ??0?$TPropertyValueTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d74e0 ??1?$TPropertyValueTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d74f0 ??_G?$TPropertyValueTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7520 ??0?$TPropertyValueTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7660 ??1?$TPropertyValueTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7670 ??_G?$TPropertyValueTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d76a0 ??0?$TPropertyValueTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d77e0 ??1?$TPropertyValueTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d77f0 ??_E?$TPropertyValueTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7820 ??0?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d78e0 ??1?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d78f0 ??_E?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7920 ??0TProperty_Controller@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7a10 ?GetTypeInfo@TProperty_Controller@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7a40 ?IsTypeOf@TProperty_Controller@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d7ab0 ?GetParentTypeInfo@TProperty_Controller@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7ae0 ?GetTypeName@TProperty_Controller@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7af0 ?GetPropType@TProperty_Controller@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7b00 ?GetPropTypeName@TProperty_Controller@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7b10 ??0TProperty_Controller@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7c10 ??1TProperty_Controller@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7cc0 ??_GTProperty_Controller@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d7cf0 ??0?$TPropertyValueTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d7de0 ??1?$TPropertyValueTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d7df0 ??_E?$TPropertyValueTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d7e20 ??0?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@QAE@XZ
// FUNCTION: SHH 0x100d7f60 ??1?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAE@XZ
// FUNCTION: SHH 0x100d7f70 ??_E?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d7fa0 ??0?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d80f0 ??1?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8100 ??_G?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8130 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100d81b0 ??$ClearAndDelete@U?$TArray@PAUTProperty@@@@@@YAXAAU?$TArray@PAUTProperty@@@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8230 ?Pop@?$TArray@UTPropertyInstanceInfo@@@@QAE?AUTPropertyInstanceInfo@@XZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8270 ?Pop@?$TArray@PBD@@QAEPBDXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d82a0 ?Remove@?$TArray@H@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d82d0 ?Remove@?$TArray@_N@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8300 ?Remove@?$TArray@F@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8330 ?Remove@?$TArray@M@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8360 ?Remove@?$TArray@UTRGB@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d83a0 ?Remove@?$TArray@UTMatrix4@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d83d0 ?Remove@?$TArray@UTVector@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8400 ?Expand@?$TArray@PBD@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8470 ?Expand@?$TArray@H@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d84e0 ?Expand@?$TArray@PAUTProperty_FlagBit@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8550 ?Expand@?$TArray@F@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d85c0 ?Expand@?$TArray@M@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8630 ?Expand@?$TArray@UTRGB@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d86a0 ?Erase@?$TArray@UTColorModel@@@@QAEXPAUTColorModel@@0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d87b0 ?Expand@?$TArray@UTMatrix4@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8820 ?Erase@?$TArray@U?$TControllerInterface@HX@@@@QAEXPAU?$TControllerInterface@HX@@0@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d88a0 ?MoveToNewBuffer@?$TArray@U?$TControllerInterface@HX@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8910 ?MoveToNewBuffer@?$TArray@UTPropertyInstanceInfo@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8980 ??$UninitializedCopy@PAUTColorModel@@PAU1@@opt@@YAXPAUTColorModel@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d89b0 ?SetAllocLength@?$TArray@U?$TControllerInterface@HX@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8aa0 ?SetAllocLength@?$TArray@UTPropertyInstanceInfo@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100d8b90 ??$Move@PAUTColorModel@@PAU1@@opt@@YAXPAUTColorModel@@00@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100d8bc0 ??1TProperty_GroupInterface@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8c50 ??_ETProperty_GroupInterface@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8c80 ??0?$TPropertyTemplate@UTProperty_Bool@@_NUTProperty@@_N@@QAE@XZ
// FUNCTION: SHH 0x100d8ca0 ??1?$TPropertyTemplate@UTProperty_Bool@@_NUTProperty@@_N@@UAE@XZ
// FUNCTION: SHH 0x100d8cb0 ??_G?$TPropertyTemplate@UTProperty_Bool@@_NUTProperty@@_N@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8ce0 ??0?$TPropertyTemplate@UTProperty_Integer@@HUTProperty@@H@@QAE@XZ
// FUNCTION: SHH 0x100d8d00 ??1?$TPropertyTemplate@UTProperty_Integer@@HUTProperty@@H@@UAE@XZ
// FUNCTION: SHH 0x100d8d10 ??_E?$TPropertyTemplate@UTProperty_Integer@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8d40 ??0?$TPropertyTemplate@UTProperty_ShortInteger@@FUTProperty@@F@@QAE@XZ
// FUNCTION: SHH 0x100d8d60 ??1?$TPropertyTemplate@UTProperty_ShortInteger@@FUTProperty@@F@@UAE@XZ
// FUNCTION: SHH 0x100d8d70 ??_G?$TPropertyTemplate@UTProperty_ShortInteger@@FUTProperty@@F@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8da0 ??0?$TPropertyTemplate@UTProperty_Float@@MUTProperty@@M@@QAE@XZ
// FUNCTION: SHH 0x100d8dc0 ??1?$TPropertyTemplate@UTProperty_Float@@MUTProperty@@M@@UAE@XZ
// FUNCTION: SHH 0x100d8dd0 ??_E?$TPropertyTemplate@UTProperty_Float@@MUTProperty@@M@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8e00 ??0?$TPropertyTemplate@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d8e20 ??1?$TPropertyTemplate@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8e30 ??_E?$TPropertyTemplate@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8e60 ??0?$TPropertyTemplate@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d8e80 ??1?$TPropertyTemplate@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8e90 ??_G?$TPropertyTemplate@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d8ec0 ??1?$TPropertyTemplate@UTProperty_String@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8ed0 ??1?$TPropertyTemplate@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8ee0 ??1?$TPropertyTemplate@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8ef0 ??1?$TPropertyTemplate@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d8f00 ??0?$TPropertyTemplate@UTProperty_DropList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8f20 ??1?$TPropertyTemplate@UTProperty_DropList@@HUTProperty@@H@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8f30 ??_E?$TPropertyTemplate@UTProperty_DropList@@HUTProperty@@H@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8f60 ??0?$TPropertyTemplate@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8f80 ??1?$TPropertyTemplate@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8f90 ??_E?$TPropertyTemplate@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8fc0 ??0?$TPropertyTemplate@UTProperty_DropIDList@@HUTProperty@@H@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8fe0 ??1?$TPropertyTemplate@UTProperty_DropIDList@@HUTProperty@@H@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d8ff0 ??_E?$TPropertyTemplate@UTProperty_DropIDList@@HUTProperty@@H@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9020 ??0?$TPropertyTemplate@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9040 ??1?$TPropertyTemplate@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9050 ??_E?$TPropertyTemplate@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9080 ??0?$TPropertyTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d90a0 ??1?$TPropertyTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d90b0 ??_E?$TPropertyTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d90e0 ??0?$TPropertyTemplate@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9100 ??1?$TPropertyTemplate@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9110 ??_G?$TPropertyTemplate@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9140 ??0?$TPropertyTemplate@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9160 ??1?$TPropertyTemplate@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9170 ??_G?$TPropertyTemplate@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d91a0 ??0?$TPropertyTemplate@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d91c0 ??1?$TPropertyTemplate@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d91d0 ??_G?$TPropertyTemplate@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9200 ??0TProperty_Group@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9230 ?GetTypeInfo@TProperty_Group@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9260 ?IsTypeOf@TProperty_Group@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d92d0 ?GetParentTypeInfo@TProperty_Group@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9300 ?GetTypeName@TProperty_Group@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9310 ??1TProperty_Group@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9320 ??_ETProperty_Group@@UAEPAXI@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9350 ??0TProperty_FilterGroupInterface@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9420 ?GetTypeInfo@TProperty_FilterGroupInterface@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9450 ?IsTypeOf@TProperty_FilterGroupInterface@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d94c0 ?GetParentTypeInfo@TProperty_FilterGroupInterface@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d94f0 ?GetTypeName@TProperty_FilterGroupInterface@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9500 ?GetMaxLabelCount@TProperty_FilterGroupInterface@@UBEIXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9510 ?GetPropType@TProperty_FilterGroupInterface@@UBEIXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9520 ?GetPropTypeName@TProperty_FilterGroupInterface@@UBEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9530 ??1TProperty_FilterGroupInterface@@UAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d95b0 ??_ETProperty_FilterGroupInterface@@UAEPAXI@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d95e0 ??0TProperty_FilterGroup@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9610 ?GetRTTI@TProperty_FilterGroup@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9630 ?GetTypeInfo@TProperty_FilterGroup@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9660 ?IsTypeOf@TProperty_FilterGroup@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d96d0 ?GetParentTypeInfo@TProperty_FilterGroup@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9700 ?GetTypeName@TProperty_FilterGroup@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9710 ??1TProperty_FilterGroup@@UAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9720 ??_GTProperty_FilterGroup@@UAEPAXI@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9750 ??0TProperty_FilterGroupBool@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9780 ?GetRTTI@TProperty_FilterGroupBool@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d97a0 ?GetTypeInfo@TProperty_FilterGroupBool@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d97d0 ?IsTypeOf@TProperty_FilterGroupBool@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9840 ?GetParentTypeInfo@TProperty_FilterGroupBool@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9870 ?GetTypeName@TProperty_FilterGroupBool@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9880 ?GetMaxLabelCount@TProperty_FilterGroupBool@@UBEIXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9890 ??1TProperty_FilterGroupBool@@UAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d98a0 ??_GTProperty_FilterGroupBool@@UAEPAXI@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d98d0 ??0TProperty_IGroup@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9900 ?GetRTTI@TProperty_IGroup@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9920 ?GetTypeInfo@TProperty_IGroup@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9950 ?IsTypeOf@TProperty_IGroup@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d99c0 ?GetParentTypeInfo@TProperty_IGroup@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d99f0 ?GetTypeName@TProperty_IGroup@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9a00 ??1TProperty_IGroup@@UAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9a10 ??_GTProperty_IGroup@@UAEPAXI@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9a40 ??0TProperty_IGroupPtr@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9a70 ?GetRTTI@TProperty_IGroupPtr@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9a90 ?GetTypeInfo@TProperty_IGroupPtr@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9ac0 ?IsTypeOf@TProperty_IGroupPtr@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9b30 ?GetParentTypeInfo@TProperty_IGroupPtr@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9b60 ?GetTypeName@TProperty_IGroupPtr@@UAEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9b70 ??1TProperty_IGroupPtr@@UAE@XZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100d9b80 ??_ETProperty_IGroupPtr@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9bb0 ??0?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9bd0 ??1?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9be0 ??_G?$TPropertyTemplate@UTProperty_Flags@@IUTProperty@@I@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9c10 ??0?$TPropertyTemplate@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d9c30 ??1?$TPropertyTemplate@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d9c40 ??_G?$TPropertyTemplate@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d9c70 ??0?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@QAE@XZ
// FUNCTION: SHH 0x100d9c90 ??1?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x100d9ca0 ??_E?$TPropertyTemplate@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100d9cd0 ??0?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9d00 ??1?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100d9d10 ??_G?$TPropertyTemplate@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100daa20 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100daa70 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100daac0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dab10 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dab60 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dabb0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dac00 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dac50 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100daca0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dacf0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dad40 ?SetLength@?$TArray@PBD@@QAEXHABQBD@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dadc0 ?Add@?$TArray@PBD@@QAEHABQBD@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100daeb0 ?Push@?$TArray@PBD@@QAEXABQBD@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100daec0 ?Remove@?$TArray@UTIDString@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100daf00 ?Remove@?$TArray@UTString@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100daf30 ?Add@?$TArray@H@@QAEHABH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db000 ?Add@?$TArray@PAUTProperty_FlagBit@@@@QAEHABQAUTProperty_FlagBit@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db0f0 ?Add@?$TArray@F@@QAEHABF@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db1d0 ?Add@?$TArray@M@@QAEHABM@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db2b0 ?Add@?$TArray@UTRGB@@@@QAEHABUTRGB@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db3f0 ?Remove@?$TArray@UTColorModel@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100db430 ?Add@?$TArray@UTMatrix4@@@@QAEHABUTMatrix4@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db5b0 ?Remove@?$TArray@U?$TControllerInterface@HX@@@@QAE_NH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db5e0 ?SetLength@?$TArray@I@@QAEXHABI@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db660 ?SetLength@?$TArray@H@@QAEXHABH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db6e0 ?SetLength@?$TArray@_N@@QAEXHAB_N@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db760 ?SetLength@?$TArray@F@@QAEXHABF@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db7e0 ?SetLength@?$TArray@M@@QAEXHABM@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100db8d0 ?SetLength@?$TArray@UTRGB@@@@QAEXHABUTRGB@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dba30 ?MoveToNewBuffer@?$TArray@UTColorModel@@@@AAEXXZ // Container instantiation or its optimized code shape is pending.
// STUB: SHH 0x100dbab0 ?SetLength@?$TArray@UTMatrix4@@@@QAEXHABUTMatrix4@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dbd60 ?SetLength@?$TArray@UTVector@@@@QAEXHABUTVector@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dbec0 ?Expand@?$TArray@U?$TControllerInterface@HX@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dbf30 ?Expand@?$TArray@UTPropertyInstanceInfo@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dbfa0 ?SetAllocLength@?$TArray@UTColorModel@@@@QAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100dc0c0 ??0TProperty_Bool@@QAE@XZ
// FUNCTION: SHH 0x100dc0e0 ?GetTypeInfo@TProperty_Bool@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dc110 ?IsTypeOf@TProperty_Bool@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dc180 ?GetParentTypeInfo@TProperty_Bool@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc1b0 ?GetTypeName@TProperty_Bool@@UAEPBDXZ
// FUNCTION: SHH 0x100dc1c0 ?GetPropType@TProperty_Bool@@UBEIXZ
// FUNCTION: SHH 0x100dc1d0 ?GetPropTypeName@TProperty_Bool@@UBEPBDXZ
// FUNCTION: SHH 0x100dc1e0 ?GetUninitValue@TProperty_Bool@@UBE_NXZ
// FUNCTION: SHH 0x100dc1f0 ??1TProperty_Bool@@UAE@XZ
// FUNCTION: SHH 0x100dc200 ??_GTProperty_Bool@@UAEPAXI@Z
// FUNCTION: SHH 0x100dc230 ??0TProperty_Integer@@QAE@XZ
// FUNCTION: SHH 0x100dc250 ?GetTypeInfo@TProperty_Integer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dc280 ?IsTypeOf@TProperty_Integer@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dc2f0 ?GetParentTypeInfo@TProperty_Integer@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc320 ?GetTypeName@TProperty_Integer@@UAEPBDXZ
// FUNCTION: SHH 0x100dc330 ?GetPropType@TProperty_Integer@@UBEIXZ
// FUNCTION: SHH 0x100dc340 ?GetPropTypeName@TProperty_Integer@@UBEPBDXZ
// STUB: SHH 0x100dc350 ??$MathMax@HH@@YAHHH@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc370 ??$MathMin@HH@@YAHHH@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc390 ??$MathRange@HHH@@YAHHHH@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc3b0 ?GetUninitValue@TProperty_Integer@@UBEHXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc3d0 ??1TProperty_Integer@@UAE@XZ
// FUNCTION: SHH 0x100dc3e0 ??_ETProperty_Integer@@UAEPAXI@Z
// FUNCTION: SHH 0x100dc410 ??0TProperty_ShortInteger@@QAE@XZ
// FUNCTION: SHH 0x100dc430 ?GetTypeInfo@TProperty_ShortInteger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dc460 ?IsTypeOf@TProperty_ShortInteger@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dc4d0 ?GetParentTypeInfo@TProperty_ShortInteger@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc500 ?GetTypeName@TProperty_ShortInteger@@UAEPBDXZ
// FUNCTION: SHH 0x100dc510 ?GetPropType@TProperty_ShortInteger@@UBEIXZ
// FUNCTION: SHH 0x100dc520 ?GetPropTypeName@TProperty_ShortInteger@@UBEPBDXZ
// STUB: SHH 0x100dc530 ??$MathMax@FH@@YAFFH@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc550 ??$MathMin@FF@@YAFFF@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc570 ??$MathRange@FHF@@YAFFHF@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc5a0 ?GetUninitValue@TProperty_ShortInteger@@UBEFXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc5d0 ??1TProperty_ShortInteger@@UAE@XZ
// FUNCTION: SHH 0x100dc5e0 ??_GTProperty_ShortInteger@@UAEPAXI@Z
// FUNCTION: SHH 0x100dc610 ??0TProperty_Float@@QAE@XZ
// STUB: SHH 0x100dc630 ??$MathMin@MM@@YAMMM@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc670 ??$MathMax@MM@@YAMMM@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100dc6b0 ?GetTypeInfo@TProperty_Float@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dc6e0 ?IsTypeOf@TProperty_Float@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dc750 ?GetParentTypeInfo@TProperty_Float@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc780 ?GetTypeName@TProperty_Float@@UAEPBDXZ
// FUNCTION: SHH 0x100dc790 ?GetPropType@TProperty_Float@@UBEIXZ
// FUNCTION: SHH 0x100dc7a0 ?GetPropTypeName@TProperty_Float@@UBEPBDXZ
// STUB: SHH 0x100dc7b0 ??$MathRange@MMM@@YAMMMM@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100dc810 ?GetUninitValue@TProperty_Float@@UBEMXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc860 ??1TProperty_Float@@UAE@XZ
// FUNCTION: SHH 0x100dc870 ??_GTProperty_Float@@UAEPAXI@Z
// FUNCTION: SHH 0x100dc8a0 ??0TProperty_Color@@QAE@XZ
// FUNCTION: SHH 0x100dc8c0 ??0TRGB@@QAE@MMM@Z
// FUNCTION: SHH 0x100dc8f0 ?GetTypeInfo@TProperty_Color@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dc920 ?IsTypeOf@TProperty_Color@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dc990 ?GetParentTypeInfo@TProperty_Color@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dc9c0 ?GetTypeName@TProperty_Color@@UAEPBDXZ
// FUNCTION: SHH 0x100dc9d0 ?GetPropType@TProperty_Color@@UBEIXZ
// FUNCTION: SHH 0x100dc9e0 ?GetPropTypeName@TProperty_Color@@UBEPBDXZ
// FUNCTION: SHH 0x100dc9f0 ?GetUninitValue@TProperty_Color@@UBE?AUTRGB@@XZ
// FUNCTION: SHH 0x100dca10 ??1TProperty_Color@@UAE@XZ
// FUNCTION: SHH 0x100dca20 ??_GTProperty_Color@@UAEPAXI@Z
// FUNCTION: SHH 0x100dca50 ??0TProperty_ColorModel@@QAE@XZ
// FUNCTION: SHH 0x100dca70 ?GetTypeInfo@TProperty_ColorModel@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dcaa0 ?IsTypeOf@TProperty_ColorModel@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dcb10 ?GetParentTypeInfo@TProperty_ColorModel@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dcb40 ?GetTypeName@TProperty_ColorModel@@UAEPBDXZ
// FUNCTION: SHH 0x100dcb50 ?GetPropType@TProperty_ColorModel@@UBEIXZ
// FUNCTION: SHH 0x100dcb60 ?GetPropTypeName@TProperty_ColorModel@@UBEPBDXZ
// FUNCTION: SHH 0x100dcb70 ?GetUninitValue@TProperty_ColorModel@@UBE?AUTColorModel@@XZ
// FUNCTION: SHH 0x100dcba0 ??1TProperty_ColorModel@@UAE@XZ
// FUNCTION: SHH 0x100dcbb0 ??_GTProperty_ColorModel@@UAEPAXI@Z
// FUNCTION: SHH 0x100dcbe0 ??1TProperty_String@@UAE@XZ
// FUNCTION: SHH 0x100dcbf0 ?GetRTTI@TProperty_String@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dcc10 ?GetTypeInfo@TProperty_String@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dcc40 ?IsTypeOf@TProperty_String@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dccb0 ?GetParentTypeInfo@TProperty_String@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dcce0 ?GetTypeName@TProperty_String@@UAEPBDXZ
// FUNCTION: SHH 0x100dccf0 ?GetPropType@TProperty_String@@UBEIXZ
// FUNCTION: SHH 0x100dcd00 ?GetPropTypeName@TProperty_String@@UBEPBDXZ
// FUNCTION: SHH 0x100dcd10 ?GetUninitValue@TProperty_String@@UBE?AUTString@@XZ
// FUNCTION: SHH 0x100dcf40 ?NewProperty@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100dcfc0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd050 ?Serialize@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd0a0 ?Constrain@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100dd120 ?GetList@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH 0x100dd170 ??$rtti_cast@UTProperty_String@@@@YAPAUTProperty_String@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100dd1b0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100dd1d0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd2d0 ?GetData@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z
// FUNCTION: SHH 0x100dd350 ??_ETProperty_String@@UAEPAXI@Z
// FUNCTION: SHH 0x100dd380 ??1TProperty_LongString@@UAE@XZ
// FUNCTION: SHH 0x100dd390 ?GetRTTI@TProperty_LongString@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dd3b0 ?GetTypeInfo@TProperty_LongString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dd3e0 ?IsTypeOf@TProperty_LongString@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dd450 ?GetParentTypeInfo@TProperty_LongString@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd480 ?GetTypeName@TProperty_LongString@@UAEPBDXZ
// FUNCTION: SHH 0x100dd490 ?GetPropType@TProperty_LongString@@UBEIXZ
// FUNCTION: SHH 0x100dd4a0 ?GetPropTypeName@TProperty_LongString@@UBEPBDXZ
// FUNCTION: SHH 0x100dd4b0 ?GetUninitValue@TProperty_LongString@@UBE?AUTString@@XZ
// FUNCTION: SHH 0x100dd6e0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100dd760 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd7f0 ?Serialize@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dd840 ?Constrain@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100dd8c0 ?GetList@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z
// FUNCTION: SHH 0x100dd910 ??$rtti_cast@UTProperty_LongString@@@@YAPAUTProperty_LongString@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100dd950 ?GetListLength@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100dd970 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dda70 ?GetData@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z
// FUNCTION: SHH 0x100ddaf0 ??_GTProperty_LongString@@UAEPAXI@Z
// FUNCTION: SHH 0x100ddb20 ??1TProperty_IDString@@UAE@XZ
// FUNCTION: SHH 0x100ddb30 ?GetRTTI@TProperty_IDString@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100ddb50 ?GetTypeInfo@TProperty_IDString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100ddb80 ?IsTypeOf@TProperty_IDString@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100ddbf0 ?GetParentTypeInfo@TProperty_IDString@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ddc20 ?GetTypeName@TProperty_IDString@@UAEPBDXZ
// FUNCTION: SHH 0x100ddc30 ?GetPropType@TProperty_IDString@@UBEIXZ
// FUNCTION: SHH 0x100ddc40 ?GetPropTypeName@TProperty_IDString@@UBEPBDXZ
// FUNCTION: SHH 0x100ddc50 ?GetUninitValue@TProperty_IDString@@UBE?AUTIDString@@XZ
// FUNCTION: SHH 0x100dde80 ?NewProperty@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100ddf00 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ddfa0 ?Serialize@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ddff0 ?Constrain@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100de070 ?GetList@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@MBEAAU?$TArray@UTIDString@@@@QAX@Z
// FUNCTION: SHH 0x100de0c0 ??$rtti_cast@UTProperty_IDString@@@@YAPAUTProperty_IDString@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100de100 ?GetListLength@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100de120 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100de220 ?GetData@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@MBEAAUTIDString@@QAXF@Z
// FUNCTION: SHH 0x100de2a0 ??_ETProperty_IDString@@UAEPAXI@Z
// FUNCTION: SHH 0x100de2d0 ??1TProperty_LongIDString@@UAE@XZ
// FUNCTION: SHH 0x100de2e0 ?GetRTTI@TProperty_LongIDString@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100de300 ?GetTypeInfo@TProperty_LongIDString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100de330 ?IsTypeOf@TProperty_LongIDString@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100de3a0 ?GetParentTypeInfo@TProperty_LongIDString@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100de3d0 ?GetTypeName@TProperty_LongIDString@@UAEPBDXZ
// FUNCTION: SHH 0x100de3e0 ?GetPropType@TProperty_LongIDString@@UBEIXZ
// FUNCTION: SHH 0x100de3f0 ?GetPropTypeName@TProperty_LongIDString@@UBEPBDXZ
// FUNCTION: SHH 0x100de400 ?GetUninitValue@TProperty_LongIDString@@UBE?AUTIDString@@XZ
// FUNCTION: SHH 0x100de630 ?NewProperty@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100de6b0 ?SetToDefault@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEXPAX0F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100de750 ?Serialize@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100de7a0 ?Constrain@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x100de820 ?GetList@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@MBEAAU?$TArray@UTIDString@@@@QAX@Z
// FUNCTION: SHH 0x100de870 ??$rtti_cast@UTProperty_LongIDString@@@@YAPAUTProperty_LongIDString@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x100de8b0 ?GetListLength@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UBEHQAX@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100de8d0 ?IsEqualItem@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x100de9d0 ?GetData@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@MBEAAUTIDString@@QAXF@Z
// FUNCTION: SHH 0x100dea50 ??_GTProperty_LongIDString@@UAEPAXI@Z
// FUNCTION: SHH 0x100dea80 ??0TProperty_DropList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100deb00 ?GetTypeInfo@TProperty_DropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100deb30 ?IsTypeOf@TProperty_DropList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100deba0 ?GetParentTypeInfo@TProperty_DropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100debd0 ?GetTypeName@TProperty_DropList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100debe0 ?GetPropType@TProperty_DropList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100debf0 ?GetPropTypeName@TProperty_DropList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dec00 ?GetUninitValue@TProperty_DropList@@UBEHXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dec10 ??1TProperty_DropList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dec80 ??_GTProperty_DropList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100decb0 ??0TProperty_StringDropList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ded30 ?GetTypeInfo@TProperty_StringDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ded60 ?IsTypeOf@TProperty_StringDropList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100dedd0 ?GetParentTypeInfo@TProperty_StringDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dee00 ?GetTypeName@TProperty_StringDropList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dee10 ?GetPropType@TProperty_StringDropList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dee20 ?GetPropTypeName@TProperty_StringDropList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dee30 ?At@?$TArray@PBD@@QBEABQBDH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100deef0 ??A?$TArray@PBD@@QBEABQBDH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100def00 ?GetUninitValue@TProperty_StringDropList@@UBE?AUTString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100def40 ??1TProperty_StringDropList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100defb0 ??_GTProperty_StringDropList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100defe0 ??0TProperty_DropIDList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df060 ?GetTypeInfo@TProperty_DropIDList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df090 ?IsTypeOf@TProperty_DropIDList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100df100 ?GetParentTypeInfo@TProperty_DropIDList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df130 ?GetTypeName@TProperty_DropIDList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df140 ?GetPropType@TProperty_DropIDList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df150 ?GetPropTypeName@TProperty_DropIDList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df160 ?GetUninitValue@TProperty_DropIDList@@UBEHXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df170 ??1TProperty_DropIDList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df1e0 ??_ETProperty_DropIDList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df210 ??0TProperty_StringDropIDList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df290 ?GetTypeInfo@TProperty_StringDropIDList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df2c0 ?IsTypeOf@TProperty_StringDropIDList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100df330 ?GetParentTypeInfo@TProperty_StringDropIDList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df360 ?GetTypeName@TProperty_StringDropIDList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df370 ?GetPropType@TProperty_StringDropIDList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df380 ?GetPropTypeName@TProperty_StringDropIDList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df390 ?At@?$TArray@UTIDString@@@@QBEABUTIDString@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100df460 ??A?$TArray@UTIDString@@@@QBEABUTIDString@@H@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100df470 ?GetUninitValue@TProperty_StringDropIDList@@UBE?AUTIDString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df4b0 ??1TProperty_StringDropIDList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df520 ??_GTProperty_StringDropIDList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df550 ??0TProperty_DynamicDropIDStrList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df570 ?GetTypeInfo@TProperty_DynamicDropIDStrList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df5a0 ?IsTypeOf@TProperty_DynamicDropIDStrList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100df610 ?GetParentTypeInfo@TProperty_DynamicDropIDStrList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df640 ?GetTypeName@TProperty_DynamicDropIDStrList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df650 ?GetPropType@TProperty_DynamicDropIDStrList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df660 ?GetPropTypeName@TProperty_DynamicDropIDStrList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df670 ?GetUninitValue@TProperty_DynamicDropIDStrList@@UBE?AUTIDString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df6b0 ??1TProperty_DynamicDropIDStrList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df6c0 ??_ETProperty_DynamicDropIDStrList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df6f0 ??0TProperty_DataDropIDStrList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df710 ?GetTypeInfo@TProperty_DataDropIDStrList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df740 ?IsTypeOf@TProperty_DataDropIDStrList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100df7b0 ?GetParentTypeInfo@TProperty_DataDropIDStrList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df7e0 ?GetTypeName@TProperty_DataDropIDStrList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df7f0 ?GetPropType@TProperty_DataDropIDStrList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df800 ?GetPropTypeName@TProperty_DataDropIDStrList@@UBEPBDXZ // Property template or concrete property definition is pending.
// STUB: SHH 0x100df810 ?GetUninitValue@TProperty_DataDropIDStrList@@UBE?AUTIDString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df840 ??1TProperty_DataDropIDStrList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df850 ??_GTProperty_DataDropIDStrList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df880 ??0TProperty_DynamicDropList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df8a0 ?GetTypeInfo@TProperty_DynamicDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df8d0 ?IsTypeOf@TProperty_DynamicDropList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100df940 ?GetParentTypeInfo@TProperty_DynamicDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df970 ?GetTypeName@TProperty_DynamicDropList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df980 ?GetPropType@TProperty_DynamicDropList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df990 ?GetPropTypeName@TProperty_DynamicDropList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df9a0 ?GetUninitValue@TProperty_DynamicDropList@@UBE?AUTString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df9d0 ??1TProperty_DynamicDropList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100df9e0 ??_ETProperty_DynamicDropList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfa10 ??0TProperty_DataDropList@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfa30 ?GetTypeInfo@TProperty_DataDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfa60 ?IsTypeOf@TProperty_DataDropList@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100dfad0 ?GetParentTypeInfo@TProperty_DataDropList@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb00 ?GetTypeName@TProperty_DataDropList@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb10 ?GetPropType@TProperty_DataDropList@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb20 ?GetPropTypeName@TProperty_DataDropList@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb30 ?GetUninitValue@TProperty_DataDropList@@UBE?AUTString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb60 ??1TProperty_DataDropList@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfb70 ??_GTProperty_DataDropList@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfba0 ??0TProperty_Flags@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfc30 ?GetTypeInfo@TProperty_Flags@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfc60 ?IsTypeOf@TProperty_Flags@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// STUB: SHH 0x100dfcd0 ?GetParentTypeInfo@TProperty_Flags@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd00 ?GetTypeName@TProperty_Flags@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd10 ?GetPropType@TProperty_Flags@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd20 ?GetPropTypeName@TProperty_Flags@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd30 ?GetBits@TProperty_Flags@@UAEPAU?$TArray@PAUTProperty_FlagBit@@@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd40 ?GetUninitValue@TProperty_Flags@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfd50 ??0TProperty_Flags@@QAE@PBDH@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfdf0 ??1TProperty_Flags@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfe80 ??_GTProperty_Flags@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dfeb0 ??0TProperty_Vector@@QAE@XZ
// FUNCTION: SHH 0x100dfed0 ?GetTypeInfo@TProperty_Vector@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100dff00 ?IsTypeOf@TProperty_Vector@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100dff70 ?GetParentTypeInfo@TProperty_Vector@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100dffa0 ?GetTypeName@TProperty_Vector@@UAEPBDXZ
// FUNCTION: SHH 0x100dffb0 ?GetPropType@TProperty_Vector@@UBEIXZ
// FUNCTION: SHH 0x100dffc0 ?GetPropTypeName@TProperty_Vector@@UBEPBDXZ
// FUNCTION: SHH 0x100dffd0 ?GetUninitValue@TProperty_Vector@@UBE?AUTVector@@XZ
// FUNCTION: SHH 0x100dfff0 ??1TProperty_Vector@@UAE@XZ
// FUNCTION: SHH 0x100e0000 ??_ETProperty_Vector@@UAEPAXI@Z
// FUNCTION: SHH 0x100e0030 ??0TProperty_Transform@@QAE@XZ
// FUNCTION: SHH 0x100e0050 ?GetTypeInfo@TProperty_Transform@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x100e0080 ?IsTypeOf@TProperty_Transform@@UBE_NUTTypeInfoPrim@@@Z
// STUB: SHH 0x100e00f0 ?GetParentTypeInfo@TProperty_Transform@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0120 ?GetTypeName@TProperty_Transform@@UAEPBDXZ
// FUNCTION: SHH 0x100e0130 ?GetPropType@TProperty_Transform@@UBEIXZ
// FUNCTION: SHH 0x100e0140 ?GetPropTypeName@TProperty_Transform@@UBEPBDXZ
// FUNCTION: SHH 0x100e0150 ?GetUninitValue@TProperty_Transform@@UBE?AUTMatrix4@@XZ
// FUNCTION: SHH 0x100e01b0 ??1TProperty_Transform@@UAE@XZ
// FUNCTION: SHH 0x100e01c0 ??_GTProperty_Transform@@UAEPAXI@Z
// FUNCTION: SHH 0x100e01f0 ??0TProperty_ResourceString@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0220 ?GetTypeInfo@TProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0250 ?IsTypeOf@TProperty_ResourceString@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e02c0 ?GetParentTypeInfo@TProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e02f0 ?GetTypeName@TProperty_ResourceString@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0300 ?GetPropType@TProperty_ResourceString@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0310 ?GetUninitValue@TProperty_ResourceString@@UBE?AUTString@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0340 ?RemapResource@TProperty_ResourceString@@MAEXAAUTString@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0350 ??1TProperty_ResourceString@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e0360 ??_GTProperty_ResourceString@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e5da0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e5e30 ?AddItem@?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e5e90 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e5f20 ?AddItem@?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e5f80 ?NewProperty@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6010 ?AddItem@?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6070 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6100 ?AddItem@?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6160 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e61f0 ?AddItem@?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6260 ?NewProperty@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e62f0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6350 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e63a0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e63f0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6440 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6490 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6510 ?AddItem@?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6570 ?NewProperty@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e65f0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6640 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e66c0 ?AddItem@?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6720 ?NewProperty@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e67a0 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e67f0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6880 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e68d0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6970 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e69c0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6a50 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6aa0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6b40 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6b90 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6c10 ?AddItem@?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6c70 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6cc0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6d50 ?AddItem@?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6db0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x100e6e40 ?AddItem@?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6ea0 ?NewProperty@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6f40 ?RemoveItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEXQAXF@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e6f90 ?Add@?$TArray@U?$TControllerInterface@HX@@@@QAEHABU?$TControllerInterface@HX@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e7080 ??$?6_N@@YAAAUTArchive@@AAU0@AAU?$TArray@_N@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e71e0 ??$?6H@@YAAAUTArchive@@AAU0@AAU?$TArray@H@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e7340 ??$?6F@@YAAAUTArchive@@AAU0@AAU?$TArray@F@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e74a0 ??$?6M@@YAAAUTArchive@@AAU0@AAU?$TArray@M@@@Z // Supporting template or compiler-generated code is pending.
// STUB: SHH 0x100e7610 ??$?6UTRGB@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTRGB@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e77d0 ??$?6I@@YAAAUTArchive@@AAU0@AAU?$TArray@I@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e7930 ??$?6UTVector@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTVector@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e7ae0 ??$?6UTMatrix4@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTMatrix4@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e7c20 ?Add@?$TArray@UTPropertyInstanceInfo@@@@QAEHABUTPropertyInstanceInfo@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e7d10 ?SetLength@?$TArray@UTIDString@@@@QAEXHABUTIDString@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e7db0 ?SetLength@?$TArray@UTString@@@@QAEXHABUTString@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e7ea0 ?Expand@?$TArray@UTColorModel@@@@AAEXH@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e7f10 ??0TProperty_EngineResource@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e7f40 ?GetRTTI@TProperty_EngineResource@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e7f60 ?GetTypeInfo@TProperty_EngineResource@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e7f90 ?IsTypeOf@TProperty_EngineResource@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8000 ?GetParentTypeInfo@TProperty_EngineResource@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8030 ?GetTypeName@TProperty_EngineResource@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8040 ??1TProperty_EngineResource@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8050 ??_ETProperty_EngineResource@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8080 ??0TProperty_Material@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e80b0 ?GetRTTI@TProperty_Material@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e80d0 ?GetTypeInfo@TProperty_Material@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8100 ?IsTypeOf@TProperty_Material@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8170 ?GetParentTypeInfo@TProperty_Material@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e81a0 ?GetTypeName@TProperty_Material@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e81b0 ?GetPropTypeName@TProperty_Material@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e81c0 ?GetPropType@TProperty_Material@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e81d0 ??1TProperty_Material@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e81e0 ?NewProperty@TProperty_Material@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8290 ??_ETProperty_Material@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8680 ?AddItem@?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8720 ?AddItem@?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e87c0 ?AddItem@?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8860 ?AddItem@?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8920 ?AddItem@?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e89e0 ?AddItem@?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8a80 ?AddItem@?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8b20 ?AddItem@?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8bc0 ?AddItem@?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8c60 ?AddItem@?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8d20 ?AddItem@?$TPropertyTemplateBase@UTProperty_Controller@@U?$TControllerInterface@HX@@UTProperty@@H@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8dd0 ?AddItem@?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e8e70 ?Push@?$TArray@UTPropertyInstanceInfo@@@@QAEXABUTPropertyInstanceInfo@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e8e80 ?Add@?$TArray@UTColorModel@@@@QAEHABUTColorModel@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e9040 ??$?6UTString@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTString@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e91d0 ??$?6UTIDString@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTIDString@@@@@Z // Supporting template or compiler-generated code is pending.
// FUNCTION: SHH 0x100e9360 ?SetLength@?$TArray@UTColorModel@@@@QAEXHABUTColorModel@@@Z // Container instantiation or its optimized code shape is pending.
// FUNCTION: SHH 0x100e9490 ??0TProperty_Image@@QAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e94c0 ?GetRTTI@TProperty_Image@@SA?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e94e0 ?GetTypeInfo@TProperty_Image@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e9510 ?IsTypeOf@TProperty_Image@@UBE_NUTTypeInfoPrim@@@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e9580 ?GetParentTypeInfo@TProperty_Image@@UBE?AUTTypeInfoPrim@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e95b0 ?GetTypeName@TProperty_Image@@UAEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e95c0 ?GetPropTypeName@TProperty_Image@@UBEPBDXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e95d0 ?GetPropType@TProperty_Image@@UBEIXZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e95e0 ??1TProperty_Image@@UAE@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e95f0 ?NewProperty@TProperty_Image@@UBEPAUTProperty@@XZ // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100e96a0 ??_GTProperty_Image@@UAEPAXI@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100ea880 ?AddItem@?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@UAEHQAX0@Z // Property template or concrete property definition is pending.
// FUNCTION: SHH 0x100eaa80 ??$?6UTColorModel@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTColorModel@@@@@Z // Supporting template or compiler-generated code is pending.

struct TProperty_Transform;
struct TProperty_Vector;
struct TProperty_Controller;
struct TProperty_Flags;
struct TProperty_DataDropList;
struct TProperty_DynamicDropList;
struct TProperty_DataDropIDStrList;
struct TProperty_DynamicDropIDStrList;
struct TProperty_StringDropIDList;
struct TProperty_DropIDList;
struct TProperty_StringDropList;
struct TProperty_DropList;
struct TProperty_LongIDString;
struct TProperty_IDString;
struct TProperty_LongString;
struct TProperty_String;
struct TProperty_ColorModel;
struct TProperty_Color;
struct TProperty_Float;
struct TProperty_ShortInteger;
struct TProperty_Integer;
struct TProperty_Bool;
template TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::~TPropertyTemplateBase();
template TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::Constrain(void *,short);
template TArray<bool> & TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::Constrain(void *,short);
template TArray<int> & TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::Constrain(void *,short);
template TArray<short> & TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::Constrain(void *,short);
template TArray<float> & TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::Constrain(void *,short);
template TArray<TRGB> & TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::Constrain(void *,short);
template TArray<TColorModel> & TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::Constrain(void *,short);
template TArray<int> & TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::Constrain(void *,short);
template TArray<TString> & TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::Constrain(void *,short);
template TArray<int> & TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::Constrain(void *,short);
template TArray<TIDString> & TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::Constrain(void *,short);
template TArray<TIDString> & TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::Constrain(void *,short);
template TArray<TIDString> & TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::Constrain(void *,short);
template TArray<TString> & TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::Constrain(void *,short);
template TArray<TString> & TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::Constrain(void *,short);
template TArray<unsigned int> & TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::Constrain(void *,short);
template TArray<TControllerInterface<int,void> > & TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::Constrain(void *,short);
template TArray<TVector> & TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::GetList(void * const) const;
template TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::TPropertyTemplateBase();
template void TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::Constrain(void *,short);
template TArray<TMatrix4> & TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::GetList(void * const) const;
template TControllerInterface<int,void>::TControllerInterface();
template TControllerInterface<int,void>::~TControllerInterface();
template int TArray<TPropertyInstanceInfo>::Length() const;
template TArray<char const *>::TArray();
template void TArray<char const *>::OnHeapSwitch();
template int TArray<char const *>::Length() const;
template int TArray<TIDString>::Length() const;
template TArray<int>::TArray();
template void TArray<int>::OnHeapSwitch();
template int TArray<int>::Length() const;
template TArray<TProperty_FlagBit *>::TArray();
template void TArray<TProperty_FlagBit *>::OnHeapSwitch();
template TArray<TProperty_Group *>::TArray();
template void TArray<TProperty_Group *>::OnHeapSwitch();
template TArray<TControllerHandler>::TArray();
template void TArray<TControllerHandler>::OnHeapSwitch();
template int TArray<bool>::Length() const;
template int TArray<short>::Length() const;
template int TArray<float>::Length() const;
template int TArray<TRGB>::Length() const;
template int TArray<TColorModel>::Length() const;
template int TArray<TMatrix4>::Length() const;
template int TArray<TControllerInterface<int,void> >::Length() const;
template bool type_utils<char const *>::IsPtrType();
template bool type_utils<char const *>::IsInGlobalHeap(char const *);
template bool type_utils<TIDString>::IsPtrType();
template bool type_utils<TIDString>::IsInGlobalHeap(TIDString const &);
template bool type_utils<int>::IsPtrType();
template bool type_utils<int>::IsInGlobalHeap(int const &);
template bool type_utils<TProperty_FlagBit *>::IsPtrType();
template bool type_utils<TProperty_FlagBit *>::IsInGlobalHeap(TProperty_FlagBit const *);
template bool type_utils<bool>::IsPtrType();
template bool type_utils<bool>::IsInGlobalHeap(bool const &);
template bool type_utils<short>::IsPtrType();
template bool type_utils<short>::IsInGlobalHeap(short const &);
template bool type_utils<float>::IsPtrType();
template bool type_utils<float>::IsInGlobalHeap(float const &);
template bool type_utils<TRGB>::IsPtrType();
template bool type_utils<TRGB>::IsInGlobalHeap(TRGB const &);
template bool type_utils<TColorModel>::IsPtrType();
template bool type_utils<TColorModel>::IsInGlobalHeap(TColorModel const &);
template bool type_utils<TMatrix4>::IsPtrType();
template bool type_utils<TMatrix4>::IsInGlobalHeap(TMatrix4 const &);
template bool type_utils<TControllerInterface<int,void> >::IsPtrType();
template bool type_utils<TControllerInterface<int,void> >::IsInGlobalHeap(TControllerInterface<int,void> const &);
template TPropertyInstanceInfo * TArray<TPropertyInstanceInfo>::Begin();
template TPropertyInstanceInfo * TArray<TPropertyInstanceInfo>::End();
template TPropertyInstanceInfo & TArray<TPropertyInstanceInfo>::At(int);
template char const * * TArray<char const *>::Begin();
template char const * * TArray<char const *>::End();
template char const * & TArray<char const *>::At(int);
template TIDString * TArray<TIDString>::Begin();
template TIDString * TArray<TIDString>::End();
template TIDString & TArray<TIDString>::At(int);
template int * TArray<int>::Begin();
template int * TArray<int>::End();
template int & TArray<int>::At(int);
template TProperty_FlagBit * * TArray<TProperty_FlagBit *>::Begin();
template TProperty_Group * * TArray<TProperty_Group *>::Begin();
template TProperty_Group * & TArray<TProperty_Group *>::At(int);
template TControllerHandler * TArray<TControllerHandler>::Begin();
template bool * TArray<bool>::Begin();
template bool * TArray<bool>::End();
template short * TArray<short>::Begin();
template short * TArray<short>::End();
template short & TArray<short>::At(int);
template float * TArray<float>::Begin();
template float * TArray<float>::End();
template float & TArray<float>::At(int);
template TRGB * TArray<TRGB>::Begin();
template TRGB * TArray<TRGB>::End();
template TRGB & TArray<TRGB>::At(int);
template TColorModel * TArray<TColorModel>::Begin();
template TColorModel * TArray<TColorModel>::End();
template TColorModel & TArray<TColorModel>::At(int);
template TMatrix4 * TArray<TMatrix4>::Begin();
template TMatrix4 * TArray<TMatrix4>::End();
template TMatrix4 & TArray<TMatrix4>::At(int);
template TControllerInterface<int,void> * TArray<TControllerInterface<int,void> >::Begin();
template TControllerInterface<int,void> * TArray<TControllerInterface<int,void> >::End();
template TControllerInterface<int,void> & TArray<TControllerInterface<int,void> >::At(int);
template bool type_utils<TPropertyInstanceInfo>::IsPtrType();
template bool type_utils<TPropertyInstanceInfo>::IsInGlobalHeap(TPropertyInstanceInfo const &);
template char const * * TArray<char const *>::Allocate(int);
template int * TArray<int>::Allocate(int);
template int TArray<TProperty_FlagBit *>::Length() const;
template TProperty_FlagBit * * TArray<TProperty_FlagBit *>::Allocate(int);
template int TArray<TProperty_Group *>::Length() const;
template int TArray<TControllerHandler>::Length() const;
template short * TArray<short>::Allocate(int);
template float * TArray<float>::Allocate(int);
template TRGB * TArray<TRGB>::Allocate(int);
template TColorModel * TArray<TColorModel>::Allocate(int);
template TMatrix4 * TArray<TMatrix4>::Allocate(int);
template TControllerInterface<int,void> * TArray<TControllerInterface<int,void> >::Allocate(int);
template TPropertyInstanceInfo * TArray<TPropertyInstanceInfo>::Allocate(int);
template int TArray<bool>::Capacity() const;
template int TArray<int>::Capacity() const;
template int TArray<short>::Capacity() const;
template int TArray<float>::Capacity() const;
template int TArray<TRGB>::Capacity() const;
template int TArray<TColorModel>::Capacity() const;
template int TArray<TString>::Capacity() const;
template int TArray<TIDString>::Capacity() const;
template int TArray<unsigned int>::Capacity() const;
template int TArray<TVector>::Capacity() const;
template int TArray<TMatrix4>::Capacity() const;
template int TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::GetListLength(void * const) const;
template int TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::GetListLength(void * const) const;
template TPropertyInstanceInfo & TArray<TPropertyInstanceInfo>::Back();
template bool TArray<char const *>::IsEmpty() const;
template char const * & TArray<char const *>::Back();
template char const * & TArray<char const *>::operator[](int);
template bool TArray<TIDString>::IsEmpty() const;
template TIDString & TArray<TIDString>::operator[](int);
template bool TArray<TString>::IsEmpty() const;
template TString & TArray<TString>::operator[](int);
template int & TArray<int>::operator[](int);
template TProperty_Group * & TArray<TProperty_Group *>::operator[](int);
template bool & TArray<bool>::operator[](int);
template short & TArray<short>::operator[](int);
template float & TArray<float>::operator[](int);
template TRGB & TArray<TRGB>::operator[](int);
template TColorModel & TArray<TColorModel>::operator[](int);
template TMatrix4 & TArray<TMatrix4>::operator[](int);
template TVector & TArray<TVector>::operator[](int);
template TControllerInterface<int,void> & TArray<TControllerInterface<int,void> >::operator[](int);
template TProperty_FlagBit * * TArray<TProperty_FlagBit *>::End();
template TProperty_Group * * TArray<TProperty_Group *>::End();
template TControllerHandler * TArray<TControllerHandler>::End();
template void TArray<TProperty_FlagBit *>::Erase(TProperty_FlagBit * *,TProperty_FlagBit * *);
template bool & TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::GetData(void * const,short) const;
template int & TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::GetData(void * const,short) const;
template short & TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::GetData(void * const,short) const;
template float & TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::GetData(void * const,short) const;
template TRGB & TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::GetData(void * const,short) const;
template TColorModel & TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::GetData(void * const,short) const;
template int & TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::GetData(void * const,short) const;
template TString & TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::GetData(void * const,short) const;
template int & TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::GetData(void * const,short) const;
template TIDString & TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::GetData(void * const,short) const;
template TIDString & TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::GetData(void * const,short) const;
template TIDString & TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::GetData(void * const,short) const;
template TString & TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::GetData(void * const,short) const;
template TString & TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::GetData(void * const,short) const;
template unsigned int & TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::GetData(void * const,short) const;
template TControllerInterface<int,void> & TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::GetData(void * const,short) const;
template TVector & TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::GetData(void * const,short) const;
template TMatrix4 & TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::GetData(void * const,short) const;
template TArray<char const *>::~TArray();
template void TArray<char const *>::OnHeapReset();
template TArray<int>::~TArray();
template void TArray<int>::OnHeapReset();
template TArray<TProperty_FlagBit *>::~TArray();
template void TArray<TProperty_FlagBit *>::OnHeapReset();
template TArray<TProperty_Group *>::~TArray();
template void TArray<TProperty_Group *>::OnHeapReset();
template TArray<TControllerHandler>::~TArray();
template void TArray<TControllerHandler>::OnHeapReset();
template void TArray<TPropertyInstanceInfo>::Erase(TPropertyInstanceInfo *,TPropertyInstanceInfo *);
template void TArray<char const *>::Erase(char const * *,char const * *);
template void TArray<char const *>::MoveToNewBuffer();
template void TArray<int>::Erase(int *,int *);
template void TArray<int>::MoveToNewBuffer();
template void TArray<TProperty_FlagBit *>::MoveToNewBuffer();
template void TArray<short>::Erase(short *,short *);
template void TArray<short>::MoveToNewBuffer();
template void TArray<float>::Erase(float *,float *);
template void TArray<float>::MoveToNewBuffer();
template void TArray<TRGB>::Erase(TRGB *,TRGB *);
template void TArray<TRGB>::MoveToNewBuffer();
template void TArray<TMatrix4>::Erase(TMatrix4 *,TMatrix4 *);
template void TArray<TMatrix4>::MoveToNewBuffer();
template void TArray<char const *>::SetAllocLength(int);
template void TArray<int>::SetAllocLength(int);
template void TArray<TProperty_FlagBit *>::SetAllocLength(int);
template void TArray<short>::SetAllocLength(int);
template void TArray<float>::SetAllocLength(int);
template void TArray<TRGB>::SetAllocLength(int);
template void TArray<TMatrix4>::SetAllocLength(int);
template TPropertyInstanceInfo TArray<TPropertyInstanceInfo>::Pop();
template char const * TArray<char const *>::Pop();
template bool TArray<int>::Remove(int);
template bool TArray<bool>::Remove(int);
template bool TArray<short>::Remove(int);
template bool TArray<float>::Remove(int);
template bool TArray<TRGB>::Remove(int);
template bool TArray<TMatrix4>::Remove(int);
template bool TArray<TVector>::Remove(int);
template void TArray<char const *>::Expand(int);
template void TArray<int>::Expand(int);
template void TArray<TProperty_FlagBit *>::Expand(int);
template void TArray<short>::Expand(int);
template void TArray<float>::Expand(int);
template void TArray<TRGB>::Expand(int);
template void TArray<TColorModel>::Erase(TColorModel *,TColorModel *);
template void TArray<TMatrix4>::Expand(int);
template void TArray<TControllerInterface<int,void> >::Erase(TControllerInterface<int,void> *,TControllerInterface<int,void> *);
template void TArray<TControllerInterface<int,void> >::MoveToNewBuffer();
template void TArray<TPropertyInstanceInfo>::MoveToNewBuffer();
template void TArray<TControllerInterface<int,void> >::SetAllocLength(int);
template void TArray<TPropertyInstanceInfo>::SetAllocLength(int);
template void TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::RemoveItem(void * const,short);
template void TArray<char const *>::SetLength(int,char const * const &);
template int TArray<char const *>::Add(char const * const &);
template void TArray<char const *>::Push(char const * const &);
template bool TArray<TIDString>::Remove(int);
template bool TArray<TString>::Remove(int);
template int TArray<int>::Add(int const &);
template int TArray<TProperty_FlagBit *>::Add(TProperty_FlagBit * const &);
template int TArray<short>::Add(short const &);
template int TArray<float>::Add(float const &);
template int TArray<TRGB>::Add(TRGB const &);
template bool TArray<TColorModel>::Remove(int);
template int TArray<TMatrix4>::Add(TMatrix4 const &);
template bool TArray<TControllerInterface<int,void> >::Remove(int);
template void TArray<unsigned int>::SetLength(int,unsigned int const &);
template void TArray<int>::SetLength(int,int const &);
template void TArray<bool>::SetLength(int,bool const &);
template void TArray<short>::SetLength(int,short const &);
template void TArray<float>::SetLength(int,float const &);
template void TArray<TRGB>::SetLength(int,TRGB const &);
template void TArray<TColorModel>::MoveToNewBuffer();
template void TArray<TMatrix4>::SetLength(int,TMatrix4 const &);
template void TArray<TVector>::SetLength(int,TVector const &);
template void TArray<TControllerInterface<int,void> >::Expand(int);
template void TArray<TPropertyInstanceInfo>::Expand(int);
template void TArray<TColorModel>::SetAllocLength(int);
template void TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::Constrain(void *,short);
template TArray<TString> & TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::GetList(void * const) const;
template int TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::GetListLength(void * const) const;
template TString & TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::GetData(void * const,short) const;
template void TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::Constrain(void *,short);
template TArray<TString> & TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::GetList(void * const) const;
template int TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::GetListLength(void * const) const;
template TString & TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::GetData(void * const,short) const;
template void TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::Constrain(void *,short);
template TArray<TIDString> & TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::GetList(void * const) const;
template int TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::GetListLength(void * const) const;
template TIDString & TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::GetData(void * const,short) const;
template void TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::SetToDefault(void *,void *,short);
template void TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::Serialize(TArchive &,void *,void *,short);
template void TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::Constrain(void *,short);
template TArray<TIDString> & TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::GetList(void * const) const;
template int TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::GetListLength(void * const) const;
template TIDString & TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::GetData(void * const,short) const;
template char const * const & TArray<char const *>::At(int) const;
template char const * const & TArray<char const *>::operator[](int) const;
template TIDString const & TArray<TIDString>::At(int) const;
template TIDString const & TArray<TIDString>::operator[](int) const;
template int TPropertyTemplateBase<TProperty_Bool,bool,TProperty,bool>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_Integer,int,TProperty,int>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_ShortInteger,short,TProperty,short>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_Float,float,TProperty,float>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_Color,TRGB,TProperty,TRGB>::AddItem(void * const,void * const);
template void TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::RemoveItem(void * const,short);
template int TPropertyTemplateBase<TProperty_DropList,int,TProperty,int>::AddItem(void * const,void * const);
template void TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::RemoveItem(void * const,short);
template int TPropertyTemplateBase<TProperty_DropIDList,int,TProperty,int>::AddItem(void * const,void * const);
template void TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::RemoveItem(void * const,short);
template void TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::RemoveItem(void * const,short);
template int TPropertyTemplateBase<TProperty_Flags,unsigned int,TProperty,unsigned int>::AddItem(void * const,void * const);
template void TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::RemoveItem(void * const,short);
template int TPropertyTemplateBase<TProperty_Vector,TVector,TProperty,TVector>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_Transform,TMatrix4,TProperty,TMatrix4>::AddItem(void * const,void * const);
template int TArray<TControllerInterface<int,void> >::Add(TControllerInterface<int,void> const &);
template int TArray<TPropertyInstanceInfo>::Add(TPropertyInstanceInfo const &);
template void TArray<TIDString>::SetLength(int,TIDString const &);
template void TArray<TString>::SetLength(int,TString const &);
template void TArray<TColorModel>::Expand(int);
template int TPropertyTemplateBase<TProperty_String,TString,TProperty,TString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_LongString,TString,TProperty,TString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_IDString,TIDString,TProperty,TIDString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_LongIDString,TIDString,TProperty,TIDString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_StringDropList,TString,TProperty,TString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_StringDropIDList,TIDString,TProperty,TIDString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_DynamicDropIDStrList,TIDString,TProperty,TIDString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_DataDropIDStrList,TIDString,TProperty,TIDString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_DynamicDropList,TString,TProperty,TString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_DataDropList,TString,TProperty,TString>::AddItem(void * const,void * const);
template int TPropertyTemplateBase<TProperty_Controller,TControllerInterface<int,void>,TProperty,int>::AddItem(void * const,void * const);
template void TArray<TPropertyInstanceInfo>::Push(TPropertyInstanceInfo const &);
template int TArray<TColorModel>::Add(TColorModel const &);
template void TArray<TColorModel>::SetLength(int,TColorModel const &);
template int TPropertyTemplateBase<TProperty_ColorModel,TColorModel,TProperty,TColorModel>::AddItem(void * const,void * const);

// FUNCTION: SHH 0x100cf830 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@MAEXAAUTArchive@@AA_N@Z
template void TPropertySerializeTemplate<TProperty_Bool, bool, TPropertyTemplateBase<TProperty_Bool, bool, TProperty, bool> >::SerializeItem(TArchive&, bool&);
// FUNCTION: SHH 0x100cf850 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Bool, bool, TPropertyTemplateBase<TProperty_Bool, bool, TProperty, bool> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cf890 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Bool, bool, TPropertyTemplateBase<TProperty_Bool, bool, TProperty, bool> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cf8d0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Bool, bool, TPropertyTemplateBase<TProperty_Bool, bool, TProperty, bool> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100cf980 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAH@Z
template void TPropertySerializeTemplate<TProperty_Integer, int, TPropertyTemplateBase<TProperty_Integer, int, TProperty, int> >::SerializeItem(TArchive&, int&);
// FUNCTION: SHH 0x100cf9a0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Integer, int, TPropertyTemplateBase<TProperty_Integer, int, TProperty, int> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cf9e0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Integer, int, TPropertyTemplateBase<TProperty_Integer, int, TProperty, int> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cfa20 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Integer, int, TPropertyTemplateBase<TProperty_Integer, int, TProperty, int> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100cfad0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@MAEXAAUTArchive@@AAF@Z
template void TPropertySerializeTemplate<TProperty_ShortInteger, short, TPropertyTemplateBase<TProperty_ShortInteger, short, TProperty, short> >::SerializeItem(TArchive&, short&);
// FUNCTION: SHH 0x100cfaf0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_ShortInteger, short, TPropertyTemplateBase<TProperty_ShortInteger, short, TProperty, short> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cfb30 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_ShortInteger, short, TPropertyTemplateBase<TProperty_ShortInteger, short, TProperty, short> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cfb70 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_ShortInteger, short, TPropertyTemplateBase<TProperty_ShortInteger, short, TProperty, short> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100cfc20 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@MAEXAAUTArchive@@AAM@Z
template void TPropertySerializeTemplate<TProperty_Float, float, TPropertyTemplateBase<TProperty_Float, float, TProperty, float> >::SerializeItem(TArchive&, float&);
// FUNCTION: SHH 0x100cfc40 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Float, float, TPropertyTemplateBase<TProperty_Float, float, TProperty, float> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cfc80 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Float, float, TPropertyTemplateBase<TProperty_Float, float, TProperty, float> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cfcc0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Float, float, TPropertyTemplateBase<TProperty_Float, float, TProperty, float> >::ConstrainItem(void*, short);
// STUB: SHH 0x100cfdb0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTRGB@@@Z // Verify the recovered property-template method on this type.
template void TPropertySerializeTemplate<TProperty_Color, TRGB, TPropertyTemplateBase<TProperty_Color, TRGB, TProperty, TRGB> >::SerializeItem(TArchive&, TRGB&);
// FUNCTION: SHH 0x100cfdf0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Color, TRGB, TPropertyTemplateBase<TProperty_Color, TRGB, TProperty, TRGB> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cfe30 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Color, TRGB, TPropertyTemplateBase<TProperty_Color, TRGB, TProperty, TRGB> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cfe70 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Color, TRGB, TPropertyTemplateBase<TProperty_Color, TRGB, TProperty, TRGB> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100cff20 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTColorModel@@@Z
template void TPropertySerializeTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateBase<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::SerializeItem(TArchive&, TColorModel&);
// FUNCTION: SHH 0x100cff40 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateBase<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100cff80 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateBase<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100cffc0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateBase<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d00b0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAH@Z
template void TPropertySerializeTemplate<TProperty_DropList, int, TPropertyTemplateBase<TProperty_DropList, int, TProperty, int> >::SerializeItem(TArchive&, int&);
// FUNCTION: SHH 0x100d00d0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DropList, int, TPropertyTemplateBase<TProperty_DropList, int, TProperty, int> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0110 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DropList, int, TPropertyTemplateBase<TProperty_DropList, int, TProperty, int> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0150 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DropList, int, TPropertyTemplateBase<TProperty_DropList, int, TProperty, int> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d01f0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_StringDropList, TString, TPropertyTemplateBase<TProperty_StringDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100d0210 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_StringDropList, TString, TPropertyTemplateBase<TProperty_StringDropList, TString, TProperty, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0250 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_StringDropList, TString, TPropertyTemplateBase<TProperty_StringDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0290 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_StringDropList, TString, TPropertyTemplateBase<TProperty_StringDropList, TString, TProperty, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0340 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAH@Z
template void TPropertySerializeTemplate<TProperty_DropIDList, int, TPropertyTemplateBase<TProperty_DropIDList, int, TProperty, int> >::SerializeItem(TArchive&, int&);
// FUNCTION: SHH 0x100d0360 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DropIDList, int, TPropertyTemplateBase<TProperty_DropIDList, int, TProperty, int> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d03a0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DropIDList, int, TPropertyTemplateBase<TProperty_DropIDList, int, TProperty, int> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d03e0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DropIDList, int, TPropertyTemplateBase<TProperty_DropIDList, int, TProperty, int> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0480 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTIDString@@@Z
template void TPropertySerializeTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateBase<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, TIDString&);
// FUNCTION: SHH 0x100d04a0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateBase<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d04e0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateBase<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0520 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateBase<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d05d0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTIDString@@@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, TIDString&);
// FUNCTION: SHH 0x100d05f0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0630 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0670 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0710 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTIDString@@@Z
template void TPropertySerializeTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, TIDString&);
// FUNCTION: SHH 0x100d0730 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0770 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d07b0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0850 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateBase<TProperty_DynamicDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100d0870 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateBase<TProperty_DynamicDropList, TString, TProperty, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d08b0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateBase<TProperty_DynamicDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d08f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateBase<TProperty_DynamicDropList, TString, TProperty, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0990 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_DataDropList, TString, TPropertyTemplateBase<TProperty_DataDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100d09b0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_DataDropList, TString, TPropertyTemplateBase<TProperty_DataDropList, TString, TProperty, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d09f0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_DataDropList, TString, TPropertyTemplateBase<TProperty_DataDropList, TString, TProperty, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0a30 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_DataDropList, TString, TPropertyTemplateBase<TProperty_DataDropList, TString, TProperty, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0ad0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAEXAAUTArchive@@AAI@Z
template void TPropertySerializeTemplate<TProperty_Flags, unsigned int, TPropertyTemplateBase<TProperty_Flags, unsigned int, TProperty, unsigned int> >::SerializeItem(TArchive&, unsigned int&);
// FUNCTION: SHH 0x100d0af0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Flags, unsigned int, TPropertyTemplateBase<TProperty_Flags, unsigned int, TProperty, unsigned int> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0b30 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Flags, unsigned int, TPropertyTemplateBase<TProperty_Flags, unsigned int, TProperty, unsigned int> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0b70 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Flags, unsigned int, TPropertyTemplateBase<TProperty_Flags, unsigned int, TProperty, unsigned int> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0c60 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTVector@@@Z
template void TPropertySerializeTemplate<TProperty_Vector, TVector, TPropertyTemplateBase<TProperty_Vector, TVector, TProperty, TVector> >::SerializeItem(TArchive&, TVector&);
// FUNCTION: SHH 0x100d0ca0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Vector, TVector, TPropertyTemplateBase<TProperty_Vector, TVector, TProperty, TVector> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0ce0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Vector, TVector, TPropertyTemplateBase<TProperty_Vector, TVector, TProperty, TVector> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0d20 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Vector, TVector, TPropertyTemplateBase<TProperty_Vector, TVector, TProperty, TVector> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d0ef0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTMatrix4@@@Z
template void TPropertySerializeTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateBase<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::SerializeItem(TArchive&, TMatrix4&);
// FUNCTION: SHH 0x100d0f10 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateBase<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d0f50 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateBase<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d0f90 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateBase<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d1050 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_ResourceString, TString, TPropertyTemplateBase<TProperty_ResourceString, TString, TProperty_Resource, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100d1070 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_ResourceString, TString, TPropertyTemplateBase<TProperty_ResourceString, TString, TProperty_Resource, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100d10b0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_ResourceString, TString, TPropertyTemplateBase<TProperty_ResourceString, TString, TProperty_Resource, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100d10f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_ResourceString, TString, TPropertyTemplateBase<TProperty_ResourceString, TString, TProperty_Resource, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100d6600 ?GetValue@?$TPropertyValueTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@@@UBE_NQAXF@Z
template bool TPropertyValueTemplate<TProperty_Bool, bool, TPropertyTemplateSerialize<TProperty_Bool, bool, TProperty, bool> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6670 ?SetValue@?$TPropertyValueTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateSerialize@UTProperty_Bool@@_NUTProperty@@_N@@@@UAEXPAXAB_NF@Z
template void TPropertyValueTemplate<TProperty_Bool, bool, TPropertyTemplateSerialize<TProperty_Bool, bool, TProperty, bool> >::SetValue(void*, const bool&, short);
// FUNCTION: SHH 0x100d6700 ?GetValue@?$TPropertyValueTemplate@UTProperty_Integer@@HU?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@@@UBEHQAXF@Z
template int TPropertyValueTemplate<TProperty_Integer, int, TPropertyTemplateSerialize<TProperty_Integer, int, TProperty, int> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6770 ?SetValue@?$TPropertyValueTemplate@UTProperty_Integer@@HU?$TPropertyTemplateSerialize@UTProperty_Integer@@HUTProperty@@H@@@@UAEXPAXABHF@Z
template void TPropertyValueTemplate<TProperty_Integer, int, TPropertyTemplateSerialize<TProperty_Integer, int, TProperty, int> >::SetValue(void*, const int&, short);
// FUNCTION: SHH 0x100d6800 ?GetValue@?$TPropertyValueTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@@@UBEFQAXF@Z
template short TPropertyValueTemplate<TProperty_ShortInteger, short, TPropertyTemplateSerialize<TProperty_ShortInteger, short, TProperty, short> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6870 ?SetValue@?$TPropertyValueTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateSerialize@UTProperty_ShortInteger@@FUTProperty@@F@@@@UAEXPAXABFF@Z
template void TPropertyValueTemplate<TProperty_ShortInteger, short, TPropertyTemplateSerialize<TProperty_ShortInteger, short, TProperty, short> >::SetValue(void*, const short&, short);
// FUNCTION: SHH 0x100d6900 ?GetValue@?$TPropertyValueTemplate@UTProperty_Float@@MU?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@@@UBEMQAXF@Z
template float TPropertyValueTemplate<TProperty_Float, float, TPropertyTemplateSerialize<TProperty_Float, float, TProperty, float> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6990 ?SetValue@?$TPropertyValueTemplate@UTProperty_Float@@MU?$TPropertyTemplateSerialize@UTProperty_Float@@MUTProperty@@M@@@@UAEXPAXABMF@Z
template void TPropertyValueTemplate<TProperty_Float, float, TPropertyTemplateSerialize<TProperty_Float, float, TProperty, float> >::SetValue(void*, const float&, short);
// FUNCTION: SHH 0x100d6a20 ?GetValue@?$TPropertyValueTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UBE?AUTRGB@@QAXF@Z
template TRGB TPropertyValueTemplate<TProperty_Color, TRGB, TPropertyTemplateSerialize<TProperty_Color, TRGB, TProperty, TRGB> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6ab0 ?SetValue@?$TPropertyValueTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateSerialize@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@UAEXPAXABUTRGB@@F@Z
template void TPropertyValueTemplate<TProperty_Color, TRGB, TPropertyTemplateSerialize<TProperty_Color, TRGB, TProperty, TRGB> >::SetValue(void*, const TRGB&, short);
// FUNCTION: SHH 0x100d6b50 ?SetValue@?$TPropertyValueTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UAEXPAXABUTColorModel@@F@Z
template void TPropertyValueTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateSerialize<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::SetValue(void*, const TColorModel&, short);
// FUNCTION: SHH 0x100d6ba0 ?GetValue@?$TPropertyValueTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateSerialize@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@UBE?AUTColorModel@@QAXF@Z
template TColorModel TPropertyValueTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateSerialize<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6d40 ?GetValue@?$TPropertyValueTemplate@UTProperty_DropList@@HU?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@@@UBEHQAXF@Z
template int TPropertyValueTemplate<TProperty_DropList, int, TPropertyTemplateSerialize<TProperty_DropList, int, TProperty, int> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6db0 ?SetValue@?$TPropertyValueTemplate@UTProperty_DropList@@HU?$TPropertyTemplateSerialize@UTProperty_DropList@@HUTProperty@@H@@@@UAEXPAXABHF@Z
template void TPropertyValueTemplate<TProperty_DropList, int, TPropertyTemplateSerialize<TProperty_DropList, int, TProperty, int> >::SetValue(void*, const int&, short);
// FUNCTION: SHH 0x100d6e40 ?GetValue@?$TPropertyValueTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_StringDropList, TString, TPropertyTemplateSerialize<TProperty_StringDropList, TString, TProperty, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d6f30 ?SetValue@?$TPropertyValueTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_StringDropList, TString, TPropertyTemplateSerialize<TProperty_StringDropList, TString, TProperty, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100d6fc0 ?GetValue@?$TPropertyValueTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@@@UBEHQAXF@Z
template int TPropertyValueTemplate<TProperty_DropIDList, int, TPropertyTemplateSerialize<TProperty_DropIDList, int, TProperty, int> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d7030 ?SetValue@?$TPropertyValueTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateSerialize@UTProperty_DropIDList@@HUTProperty@@H@@@@UAEXPAXABHF@Z
template void TPropertyValueTemplate<TProperty_DropIDList, int, TPropertyTemplateSerialize<TProperty_DropIDList, int, TProperty, int> >::SetValue(void*, const int&, short);
// FUNCTION: SHH 0x100d70c0 ?GetValue@?$TPropertyValueTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UBE?AUTIDString@@QAXF@Z
template TIDString TPropertyValueTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateSerialize<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d71b0 ?SetValue@?$TPropertyValueTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@UAEXPAXABUTIDString@@F@Z
template void TPropertyValueTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateSerialize<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::SetValue(void*, const TIDString&, short);
// FUNCTION: SHH 0x100d7240 ?GetValue@?$TPropertyValueTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UBE?AUTIDString@@QAXF@Z
template TIDString TPropertyValueTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d7330 ?SetValue@?$TPropertyValueTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEXPAXABUTIDString@@F@Z
template void TPropertyValueTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::SetValue(void*, const TIDString&, short);
// FUNCTION: SHH 0x100d73c0 ?GetValue@?$TPropertyValueTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UBE?AUTIDString@@QAXF@Z
template TIDString TPropertyValueTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d74b0 ?SetValue@?$TPropertyValueTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@UAEXPAXABUTIDString@@F@Z
template void TPropertyValueTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::SetValue(void*, const TIDString&, short);
// FUNCTION: SHH 0x100d7540 ?GetValue@?$TPropertyValueTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateSerialize<TProperty_DynamicDropList, TString, TProperty, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d7630 ?SetValue@?$TPropertyValueTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateSerialize<TProperty_DynamicDropList, TString, TProperty, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100d76c0 ?GetValue@?$TPropertyValueTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_DataDropList, TString, TPropertyTemplateSerialize<TProperty_DataDropList, TString, TProperty, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d77b0 ?SetValue@?$TPropertyValueTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_DataDropList, TString, TPropertyTemplateSerialize<TProperty_DataDropList, TString, TProperty, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100d7840 ?GetValue@?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UBEIQAXF@Z
template unsigned int TPropertyValueTemplate<TProperty_Flags, unsigned int, TPropertyTemplateSerialize<TProperty_Flags, unsigned int, TProperty, unsigned int> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d78b0 ?SetValue@?$TPropertyValueTemplate@UTProperty_Flags@@IU?$TPropertyTemplateSerialize@UTProperty_Flags@@IUTProperty@@I@@@@UAEXPAXABIF@Z
template void TPropertyValueTemplate<TProperty_Flags, unsigned int, TPropertyTemplateSerialize<TProperty_Flags, unsigned int, TProperty, unsigned int> >::SetValue(void*, const unsigned int&, short);
// FUNCTION: SHH 0x100d7d10 ?SetValue@?$TPropertyValueTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UAEXPAXABUTVector@@F@Z
template void TPropertyValueTemplate<TProperty_Vector, TVector, TPropertyTemplateSerialize<TProperty_Vector, TVector, TProperty, TVector> >::SetValue(void*, const TVector&, short);
// FUNCTION: SHH 0x100d7d50 ?GetValue@?$TPropertyValueTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateSerialize@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@UBE?AUTVector@@QAXF@Z
template TVector TPropertyValueTemplate<TProperty_Vector, TVector, TPropertyTemplateSerialize<TProperty_Vector, TVector, TProperty, TVector> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d7e40 ?SetValue@?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UAEXPAXABUTMatrix4@@F@Z
template void TPropertyValueTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateSerialize<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::SetValue(void*, const TMatrix4&, short);
// STUB: SHH 0x100d7e80 ?GetValue@?$TPropertyValueTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateSerialize@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@UBE?AUTMatrix4@@QAXF@Z // Verify the recovered property-template method on this type.
template TMatrix4 TPropertyValueTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateSerialize<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d7fd0 ?GetValue@?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_ResourceString, TString, TPropertyTemplateSerialize<TProperty_ResourceString, TString, TProperty_Resource, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100d80c0 ?SetValue@?$TPropertyValueTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_ResourceString, TString, TPropertyTemplateSerialize<TProperty_ResourceString, TString, TProperty_Resource, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100dcd40 ?GetValue@?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_String, TString, TPropertyTemplateSerialize<TProperty_String, TString, TProperty, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100dce30 ?SetValue@?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_String, TString, TPropertyTemplateSerialize<TProperty_String, TString, TProperty, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100dce60 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_String, TString, TPropertyTemplateBase<TProperty_String, TString, TProperty, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100dce80 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_String, TString, TPropertyTemplateBase<TProperty_String, TString, TProperty, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100dcec0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_String, TString, TPropertyTemplateBase<TProperty_String, TString, TProperty, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100dcf00 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_String, TString, TPropertyTemplateBase<TProperty_String, TString, TProperty, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100dd4e0 ?GetValue@?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
template TString TPropertyValueTemplate<TProperty_LongString, TString, TPropertyTemplateSerialize<TProperty_LongString, TString, TProperty, TString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100dd5d0 ?SetValue@?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
template void TPropertyValueTemplate<TProperty_LongString, TString, TPropertyTemplateSerialize<TProperty_LongString, TString, TProperty, TString> >::SetValue(void*, const TString&, short);
// FUNCTION: SHH 0x100dd600 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
template void TPropertySerializeTemplate<TProperty_LongString, TString, TPropertyTemplateBase<TProperty_LongString, TString, TProperty, TString> >::SerializeItem(TArchive&, TString&);
// FUNCTION: SHH 0x100dd620 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_LongString, TString, TPropertyTemplateBase<TProperty_LongString, TString, TProperty, TString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100dd660 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_LongString, TString, TPropertyTemplateBase<TProperty_LongString, TString, TProperty, TString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100dd6a0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_LongString, TString, TPropertyTemplateBase<TProperty_LongString, TString, TProperty, TString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100ddc80 ?GetValue@?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UBE?AUTIDString@@QAXF@Z
template TIDString TPropertyValueTemplate<TProperty_IDString, TIDString, TPropertyTemplateSerialize<TProperty_IDString, TIDString, TProperty, TIDString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100ddd70 ?SetValue@?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAEXPAXABUTIDString@@F@Z
template void TPropertyValueTemplate<TProperty_IDString, TIDString, TPropertyTemplateSerialize<TProperty_IDString, TIDString, TProperty, TIDString> >::SetValue(void*, const TIDString&, short);
// FUNCTION: SHH 0x100ddda0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTIDString@@@Z
template void TPropertySerializeTemplate<TProperty_IDString, TIDString, TPropertyTemplateBase<TProperty_IDString, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, TIDString&);
// FUNCTION: SHH 0x100dddc0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_IDString, TIDString, TPropertyTemplateBase<TProperty_IDString, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100dde00 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_IDString, TIDString, TPropertyTemplateBase<TProperty_IDString, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100dde40 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_IDString, TIDString, TPropertyTemplateBase<TProperty_IDString, TIDString, TProperty, TIDString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100de430 ?GetValue@?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UBE?AUTIDString@@QAXF@Z
template TIDString TPropertyValueTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateSerialize<TProperty_LongIDString, TIDString, TProperty, TIDString> >::GetValue(void*, short) const;
// FUNCTION: SHH 0x100de520 ?SetValue@?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAEXPAXABUTIDString@@F@Z
template void TPropertyValueTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateSerialize<TProperty_LongIDString, TIDString, TProperty, TIDString> >::SetValue(void*, const TIDString&, short);
// FUNCTION: SHH 0x100de550 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTIDString@@@Z
template void TPropertySerializeTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateBase<TProperty_LongIDString, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, TIDString&);
// FUNCTION: SHH 0x100de570 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
template void TPropertySerializeTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateBase<TProperty_LongIDString, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x100de5b0 ?SerializeItem@?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
template void TPropertySerializeTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateBase<TProperty_LongIDString, TIDString, TProperty, TIDString> >::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x100de5f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@MAEXPAXF@Z
template void TPropertySerializeTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateBase<TProperty_LongIDString, TIDString, TProperty, TIDString> >::ConstrainItem(void*, short);
// FUNCTION: SHH 0x100e85e0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Bool@@_NU?$TPropertyTemplateBase@UTProperty_Bool@@_NUTProperty@@_N@@@@MAEXAAUTArchive@@AAU?$TArray@_N@@@Z
template void TPropertySerializeTemplate<TProperty_Bool, bool, TPropertyTemplateBase<TProperty_Bool, bool, TProperty, bool> >::SerializeList(TArchive&, TArray<bool>&);
// FUNCTION: SHH 0x100e8600 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Integer@@HU?$TPropertyTemplateBase@UTProperty_Integer@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAU?$TArray@H@@@Z
template void TPropertySerializeTemplate<TProperty_Integer, int, TPropertyTemplateBase<TProperty_Integer, int, TProperty, int> >::SerializeList(TArchive&, TArray<int>&);
// FUNCTION: SHH 0x100e8620 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ShortInteger@@FU?$TPropertyTemplateBase@UTProperty_ShortInteger@@FUTProperty@@F@@@@MAEXAAUTArchive@@AAU?$TArray@F@@@Z
template void TPropertySerializeTemplate<TProperty_ShortInteger, short, TPropertyTemplateBase<TProperty_ShortInteger, short, TProperty, short> >::SerializeList(TArchive&, TArray<short>&);
// FUNCTION: SHH 0x100e8640 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Float@@MU?$TPropertyTemplateBase@UTProperty_Float@@MUTProperty@@M@@@@MAEXAAUTArchive@@AAU?$TArray@M@@@Z
template void TPropertySerializeTemplate<TProperty_Float, float, TPropertyTemplateBase<TProperty_Float, float, TProperty, float> >::SerializeList(TArchive&, TArray<float>&);
// FUNCTION: SHH 0x100e8660 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Color@@UTRGB@@U?$TPropertyTemplateBase@UTProperty_Color@@UTRGB@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTRGB@@@@@Z
template void TPropertySerializeTemplate<TProperty_Color, TRGB, TPropertyTemplateBase<TProperty_Color, TRGB, TProperty, TRGB> >::SerializeList(TArchive&, TArray<TRGB>&);
// FUNCTION: SHH 0x100e8900 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DropList@@HU?$TPropertyTemplateBase@UTProperty_DropList@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAU?$TArray@H@@@Z
template void TPropertySerializeTemplate<TProperty_DropList, int, TPropertyTemplateBase<TProperty_DropList, int, TProperty, int> >::SerializeList(TArchive&, TArray<int>&);
// FUNCTION: SHH 0x100e89c0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DropIDList@@HU?$TPropertyTemplateBase@UTProperty_DropIDList@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAU?$TArray@H@@@Z
template void TPropertySerializeTemplate<TProperty_DropIDList, int, TPropertyTemplateBase<TProperty_DropIDList, int, TProperty, int> >::SerializeList(TArchive&, TArray<int>&);
// FUNCTION: SHH 0x100e8d00 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Flags@@IU?$TPropertyTemplateBase@UTProperty_Flags@@IUTProperty@@I@@@@MAEXAAUTArchive@@AAU?$TArray@I@@@Z
template void TPropertySerializeTemplate<TProperty_Flags, unsigned int, TPropertyTemplateBase<TProperty_Flags, unsigned int, TProperty, unsigned int> >::SerializeList(TArchive&, TArray<unsigned int>&);
// FUNCTION: SHH 0x100e8d90 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Vector@@UTVector@@U?$TPropertyTemplateBase@UTProperty_Vector@@UTVector@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTVector@@@@@Z
template void TPropertySerializeTemplate<TProperty_Vector, TVector, TPropertyTemplateBase<TProperty_Vector, TVector, TProperty, TVector> >::SerializeList(TArchive&, TArray<TVector>&);
// FUNCTION: SHH 0x100e8db0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_Transform@@UTMatrix4@@U?$TPropertyTemplateBase@UTProperty_Transform@@UTMatrix4@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTMatrix4@@@@@Z
template void TPropertySerializeTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateBase<TProperty_Transform, TMatrix4, TProperty, TMatrix4> >::SerializeList(TArchive&, TArray<TMatrix4>&);
// FUNCTION: SHH 0x100ea920 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_String, TString, TPropertyTemplateBase<TProperty_String, TString, TProperty, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100ea940 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_LongString, TString, TPropertyTemplateBase<TProperty_LongString, TString, TProperty, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100ea960 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTIDString@@@@@Z
template void TPropertySerializeTemplate<TProperty_IDString, TIDString, TPropertyTemplateBase<TProperty_IDString, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, TArray<TIDString>&);
// FUNCTION: SHH 0x100ea980 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTIDString@@@@@Z
template void TPropertySerializeTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateBase<TProperty_LongIDString, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, TArray<TIDString>&);
// FUNCTION: SHH 0x100ea9a0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_StringDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_StringDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_StringDropList, TString, TPropertyTemplateBase<TProperty_StringDropList, TString, TProperty, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100ea9c0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_StringDropIDList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_StringDropIDList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTIDString@@@@@Z
template void TPropertySerializeTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateBase<TProperty_StringDropIDList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, TArray<TIDString>&);
// FUNCTION: SHH 0x100ea9e0 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DynamicDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTIDString@@@@@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, TArray<TIDString>&);
// FUNCTION: SHH 0x100eaa00 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DataDropIDStrList@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_DataDropIDStrList@@UTIDString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTIDString@@@@@Z
template void TPropertySerializeTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateBase<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> >::SerializeList(TArchive&, TArray<TIDString>&);
// FUNCTION: SHH 0x100eaa20 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DynamicDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DynamicDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateBase<TProperty_DynamicDropList, TString, TProperty, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100eaa40 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_DataDropList@@UTString@@U?$TPropertyTemplateBase@UTProperty_DataDropList@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_DataDropList, TString, TPropertyTemplateBase<TProperty_DataDropList, TString, TProperty, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100eaa60 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ResourceString@@UTString@@U?$TPropertyTemplateBase@UTProperty_ResourceString@@UTString@@UTProperty_Resource@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
template void TPropertySerializeTemplate<TProperty_ResourceString, TString, TPropertyTemplateBase<TProperty_ResourceString, TString, TProperty_Resource, TString> >::SerializeList(TArchive&, TArray<TString>&);
// FUNCTION: SHH 0x100eac10 ?SerializeList@?$TPropertySerializeTemplate@UTProperty_ColorModel@@UTColorModel@@U?$TPropertyTemplateBase@UTProperty_ColorModel@@UTColorModel@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTColorModel@@@@@Z
template void TPropertySerializeTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateBase<TProperty_ColorModel, TColorModel, TProperty, TColorModel> >::SerializeList(TArchive&, TArray<TColorModel>&);
