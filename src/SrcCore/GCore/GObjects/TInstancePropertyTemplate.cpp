#include "TInstancePropertyTemplate.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"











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














void TInstanceProperty_Instance::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10325290
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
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















































































































































































void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex) // FUNCTION: SHH 0x10326d80
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.Set(strValue);
}














void TInstanceProperty_Mesh::SerializeItem(TArchive& aArchive, TGMMeshSpec& aMeshSpec) // STUB: SHH 0x10326e40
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











TString TInstanceProperty_PathNodeGroups::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327380 // The virtual call and formatted TString result need byte verification.
{
	return TString("%X", GetValue(pCurrent, nArrayIndex));
}

void TInstanceProperty_PathNodeGroups::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x103273d0
{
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






struct TFXModAttribute;

// FUNCTION: SHH 0x10328230 ?Clear@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x103282d0 ?At@?$TArray@PAUTFXModAttribute@@@@QAEAAPAUTFXModAttribute@@H@Z

template void TArray<TTypeInfoPrim>::Clear();
template TFXModAttribute*& TArray<TFXModAttribute*>::At(int);
