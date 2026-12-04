#include "TInstancePropertyTemplate.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "StdHash.h"










void TInstanceProperty_ResourceString::RemapResource(TString& strData) // FUNCTION: SHH 0x10325130
{
	Parent::RemapResource(strData);
}






































void TInstanceProperty_Instance::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x10325150
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}

void TInstanceProperty_Instance::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10325180
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Instance* pInstanceProperty = static_cast<const TInstanceProperty_Instance*>(pProperty);
	SetConstraints(pInstanceProperty->aRuntimeIDList, pInstanceProperty->bKeepID);
}

bool TInstanceProperty_Instance::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103251c0
{


	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TInstanceProperty_Instance* pInstanceProperty = static_cast<const TInstanceProperty_Instance*>(pProperty);
		if (bKeepID == pInstanceProperty->bKeepID)
		{
			if (aRuntimeIDList.Length() == pInstanceProperty->aRuntimeIDList.Length())
			{
				bEqual = true;
				for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
				{
					if (aRuntimeIDList[i] != pInstanceProperty->aRuntimeIDList[i])
					{
						bEqual = false;
						break;
					}
				}
			}
		}
	}
	return bEqual;
}

void TInstanceProperty_Instance::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10325290
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}













































































































void TInstanceProperty_Instance::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // STUB: SHH 0x10325950 // Retail reserves a larger frame around the hash lookup and unwind data.
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{







			ASSERT(!bKeepID);
			IInstancePtr<IInstance> pIIOld = GetValue(aPropertyDataPtr, static_cast<short>(i));
			int nNewId = reinterpret_cast<int>(aRefLinkHash.Find(pIIOld.GetInternalData()));
			IInstancePtr<IInstance> pIINew(nNewId);
			SetValue(aPropertyDataPtr, pIINew, static_cast<short>(i));





		}
		UpdateRef(aPropertyDataPtr, 0, 0, nRefType);
	}
}


















































































void TInstanceProperty_Instance::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // FUNCTION: SHH 0x10326000
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(GetValue(aPropertyDataPtr, static_cast<short>(i)).GetPtr()));
		}
	}
}






































void TInstanceProperty_Class::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList) // FUNCTION: SHH 0x10326440
{
	aRuntimeIDList.Add(_aRuntimeIDList);
}

void TInstanceProperty_Class::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10326460
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Class* pClassProperty = static_cast<const TInstanceProperty_Class*>(pProperty);
	SetConstraints(pClassProperty->aRuntimeIDList);
}

bool TInstanceProperty_Class::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103264a0
{

	bool bEqual = false;

	if (Parent::Equals(pProperty, bCompareDesc))
	{

		const TInstanceProperty_Class* pClassProperty = static_cast<const TInstanceProperty_Class*>(pProperty);

		// Retail compares the constraint entries when the list lengths differ.
		if (aRuntimeIDList.Length() != pClassProperty->aRuntimeIDList.Length())
		{
			bEqual = true;
			for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
			{
				if (aRuntimeIDList[i] != pClassProperty->aRuntimeIDList[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}
void TInstanceProperty_Class::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10326560
{
	TTypeInfoPrim aTypeInfo;

	if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*strValue))
	{
		aTypeInfo = pScriptDef->GetTypeInfo();


	}

	SetValue(aPropertyDataPtr, aTypeInfo, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
TString TInstanceProperty_Class::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x103265f0
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(GetValue(pCurrent, nArrayIndex));

	return TString(pDef ? pDef->m_szScript : "{ Undefined }");
}












































































































void TInstanceProperty_Mesh::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x10326c20
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.SetFile(GetValue(aPropertyDataPtrDefault, nArrayIndex));
}

TString TInstanceProperty_Mesh::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x10326cb0
{
	TString str;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
		{
			str.SetSimple(GetData(aPropertyDataPtr, nArrayIndex).m_file.GetFilePath(KEEP_EXT));
		}
	}

	return str;
}


void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex) // FUNCTION: SHH 0x10326d80
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.Set(strValue);
}

void TInstanceProperty_Mesh::SerializeList(TArchive& aArchive, TArray<TGMMeshSpec>& aDataArray) // FUNCTION: SHH 0x10326dc0
{
	aArchive << aDataArray;

	if (aArchive.IsReading())
	{
		for (int i = 0, n = aDataArray.Length(); i < n; ++i)
		{
			RemapMesh(aDataArray[i]);
		}
	}
}

void TInstanceProperty_Mesh::SerializeItem(TArchive& aArchive, TGMMeshSpec& aMeshSpec) // STUB: SHH 0x10326e40 // The mesh archive call agrees and its caller reserves a different frame.
{
	aArchive << aMeshSpec;
	if (aArchive.IsReading())
		RemapMesh(aMeshSpec);
}






































void TInstanceProperty_Mesh::ConstrainItemData(void* aPropertyDataPtr, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10327260
{
	RemapMesh(aMeshSpec);
}





int TInstanceProperty_Sound::GetResourceManagerType() // FUNCTION: SHH 0x10327290
{
	return -1;
}






int TInstanceProperty_Music::GetResourceManagerType() // FUNCTION: SHH 0x103272a0
{
	return -1;
}





void TInstanceProperty_PathNodeGroups::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103272b0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a PathNodeGroup", pszDesc));
}


TString TInstanceProperty_PathNodeGroups::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327380 // The virtual call and formatted TString result need byte verification.
{
	return TString("%X", GetValue(pCurrent, nArrayIndex));
}

void TInstanceProperty_PathNodeGroups::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x103273d0
{
}




TFXModAttribute* TInstanceProperty_ModulatorGroup::GetModAttribute(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x103273e0
{
	TFXModAttribute* pAttribute = 0;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
		{
			if (maxItem)
			{
				pAttribute = (*static_cast<TArray<TFXModAttribute*>*>(GetPropertyDataPtr(aPropertyDataPtr)))[nArrayIndex];
			}
			else
			{
				pAttribute = static_cast<TFXModAttribute*>(GetPropertyDataPtr(aPropertyDataPtr));
			}
		}
	}

	return pAttribute;
}






void TInstanceProperty_Component::SetConstraints(ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10327480
{
	m_eSceneComponentType = eSceneComponentType;
}

void TInstanceProperty_Component::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103274a0
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Component* pComponentProperty = static_cast<const TInstanceProperty_Component*>(pProperty);
	SetConstraints(pComponentProperty->m_eSceneComponentType);
}

bool TInstanceProperty_Component::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103274e0
{

	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TInstanceProperty_Component* pComponentProperty = static_cast<const TInstanceProperty_Component*>(pProperty);
		// Retail compares the scene component types for inequality after the base comparison succeeds.
		bEqual = m_eSceneComponentType != pComponentProperty->m_eSceneComponentType;
	}
	return bEqual;
}

void TInstanceProperty_Component::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10327530
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TInstanceProperty_Component::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327580
{
	return GetValue(pCurrent, nArrayIndex);
}























































void TInstanceProperty_Component::SerializeList(TArchive& aArchive, TArray<TString>& aDataArray) // FUNCTION: SHH 0x10327830
{
	aArchive << aDataArray;
}

void TInstanceProperty_Component::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x10327850
{
}








// FUNCTION: SHH 0x10328230 ?Clear@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x103282d0 ?At@?$TArray@PAUTFXModAttribute@@@@QAEAAPAUTFXModAttribute@@H@Z

template void TArray<TTypeInfoPrim>::Clear();
template TFXModAttribute*& TArray<TFXModAttribute*>::At(int);
