#include "TInstancePropertyTemplate.h"
#include "StdRtti.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "GO.h"
// Returns the global engine interface.
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

// Reduces the resource name to the bare file name, exactly as the parent class does.
void TInstanceProperty_ResourceString::RemapResource(TString& strData) // FUNCTION: SHH 0x10325130
{
	Parent::RemapResource(strData);
}




































// Adds the instance types the property accepts; with an empty list it accepts any type. _bKeepID selects how
// references are compared when an instance is replaced, and must be off for relinking.
void TInstanceProperty_Instance::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x10325150
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}
// Copies the settings of another instance property, including its accepted types and keep-ID flag.
void TInstanceProperty_Instance::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10325180
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Instance* pInstanceProperty = static_cast<const TInstanceProperty_Instance*>(pProperty);
	SetConstraints(pInstanceProperty->aRuntimeIDList, pInstanceProperty->bKeepID);
}
// Also requires the same keep-ID flag and the same accepted types in the same order.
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
// Reads an instance ID from the text, stores it and resets it if that instance isn't accepted.
void TInstanceProperty_Instance::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10325290
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the instance as "name (ID: n)", or "{ Undefined }" when it doesn't exist.
TString TInstanceProperty_Instance::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10325320
{
	IInstance* pInstance = GetValue(pCurrent, nArrayIndex).GetPtr();
	return pInstance ? TString("%s (ID: %d)", pInstance->m_instanceName.ToCharPtr(), pInstance->GetID()) : TString("{ Undefined }");
}
// Lists the script names of the accepted types as "{A + B}", followed by the item limit of a list.
TString TInstanceProperty_Instance::GetConstraintsString() const // FUNCTION: SHH 0x10325470
{
	TString strReturn("{");
	bool bFirst = true;

	for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
	{
		TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aRuntimeIDList[ii]);
		if (pScriptDef)
		{
			if (bFirst)
				bFirst = false;
			else
				strReturn += " + ";

			strReturn += pScriptDef->m_szScript;
		}
	}

	strReturn += "} ";
	strReturn += Parent::GetConstraintsString();

	return strReturn;
}
// Saves the list as instance IDs without the empty entries, or rebuilds the references from such a list.
void TInstanceProperty_Instance::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x10325600
{
	TArray<IInstancePtr<IInstance> >& aInstanceList = GetList(aPropertyDataPtr);
	TArray<int> aIDList;

	if (!aArchive.IsReading())
	{
		for (int ii = 0, nTotal = aInstanceList.Length(); ii < nTotal; ++ii)
		{
			if (aInstanceList[ii])
			{
				aIDList.Add(aInstanceList[ii]->GetID());
			}
		}
	}

	aArchive << aIDList;
	if (aArchive.IsReading())
	{
		aInstanceList.Clear();

		for (int ii = 0, nTotal = aIDList.Length(); ii < nTotal; ++ii)
		{
			aInstanceList.Add(IInstancePtr<IInstance>(aIDList[ii]));
		}
	}
}
// Reads or writes one reference as an instance ID. An instance of a type not accepted is saved as -1.
void TInstanceProperty_Instance::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x103257a0
{
	int nID;
	if (!aArchive.IsReading())
	{
		IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex).GetPtr();
		if (pInstance && !aRuntimeIDList.IsEmpty())
		{
			bool bFound = false;
			for (int ii = 0, iTotal = aRuntimeIDList.Length(); ii < iTotal; ++ii)
			{
				if (pInstance->IsTypeOf(aRuntimeIDList[ii]))
				{
					bFound = true;
					break;
				}
			}
			if (!bFound)
			{
				pInstance = 0;
			}
		}
		nID = pInstance ? pInstance->GetID() : -1;
	}

	aArchive << nID;
	if (aArchive.IsReading())
	{
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nID), nArrayIndex);
	}
}















// Points each reference at the new instance ID the table holds for its old ID. A reference the table doesn't
// know is removed from a list, or cleared if the property is a single reference. Only does something for
// reference type 1 (instances).
void TInstanceProperty_Instance::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10325950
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
// Returns true if the property refers to the instance. With bKeepID it compares a pointer to an ID.
bool TInstanceProperty_Instance::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10325aa0
{
	bool bReturn = false;

	if (nRefType == 1)
	{
		IInstance* pInstance = reinterpret_cast<IInstance*>(nRef);

		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
		{
			if (bKeepID ? (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetPtr() == reinterpret_cast<IInstance*>(pInstance->GetID())) : (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetPtr() == pInstance))
			{
				bReturn = true;
				break;
			}
		}
	}

	return bReturn;
}
// Meant to swap one instance for another, but IDs and pointers are mixed up, with bKeepID and without it.
void TInstanceProperty_Instance::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10325c40
{
	if (nRefType == 1)
	{
		IInstance* pInstanceOld = reinterpret_cast<IInstance*>(nRefOld);
		IInstance* pInstanceNew = reinterpret_cast<IInstance*>(nRefNew);
		int nID = pInstanceOld ? pInstanceOld->GetID() : -1;

		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
		{
			if (bKeepID ? (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetInternalData() == nID) : (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetInternalData() == reinterpret_cast<int>(pInstanceOld)))
			{
				if (maxItem)
				{
					bool bDelete = true;
					if (pInstanceNew)
					{
						if (aRuntimeIDList.Length())
						{
							for (int jj = 0, nCount = aRuntimeIDList.Length(); jj < nCount; ++jj)
							{
								if (aRuntimeIDList[jj] == pInstanceNew->GetTypeInfo())
								{
									bDelete = false;
									break;
								}
							}
						}
						else
						{
							bDelete = false;
						}
					}

					if (bDelete)
					{
						RemoveItem(aPropertyDataPtr, static_cast<short>(ii));
						--nTotal;
						--ii;
					}
					else
					{
						SetValue(aPropertyDataPtr, bKeepID ? reinterpret_cast<IInstance*>(pInstanceNew ? pInstanceNew->GetID() : -1) : pInstanceNew, static_cast<short>(ii));
					}
				}
				else
				{
					SetValue(aPropertyDataPtr, bKeepID ? reinterpret_cast<IInstance*>(pInstanceNew ? pInstanceNew->GetID() : -1) : pInstanceNew, -1);
				}
			}
		}
	}
}


// Adds the instance of every entry to aRefArray, or 0 for an entry whose instance doesn't exist. Only does
// something for reference type 1 (instances).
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
// Resets the reference to none (-1), with a warning, if the instance is missing or its type not accepted.
void TInstanceProperty_Instance::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103260e0
{
	IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex);
	if (pInstance)
	{
		if (aRuntimeIDList.Length())
		{
			int nFound = -1;
			for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
			{
				if (pInstance->IsTypeOf(aRuntimeIDList[ii]))
				{
					nFound = ii;
					break;
				}
			}
			if (nFound == -1)
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to id: %d.  Constraining to default id: -1", pszDesc, pInstance->id));
				SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nFound), nArrayIndex);
			}
		}
	}
	else if (GetValue(aPropertyDataPtr, nArrayIndex).GetInternalData() != -1)
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to id: %d.  Constraining to default id: -1", pszDesc, GetValue(aPropertyDataPtr, nArrayIndex).GetInternalData()));
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(-1), nArrayIndex);
	}
}





// Adds the classes the property may be set to.
void TInstanceProperty_Class::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList) // FUNCTION: SHH 0x10326440
{
	aRuntimeIDList.Add(_aRuntimeIDList);
}
// Copies the settings of another class property, including its allowed classes.
void TInstanceProperty_Class::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10326460
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Class* pClassProperty = static_cast<const TInstanceProperty_Class*>(pProperty);
	SetConstraints(pClassProperty->aRuntimeIDList);
}
// Looks inverted: true only if the class lists differ in length and this list's entries match the other's.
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
// Lists the script names of the allowed classes as "{A + B}", followed by the item limit of a list.
TString TInstanceProperty_Class::GetConstraintsString() const // FUNCTION: SHH 0x10326670
{
	TString strReturn("{");
	bool bFirst = true;

	for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
	{
		TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aRuntimeIDList[ii]);
		if (pScriptDef)
		{
			if (bFirst)
				bFirst = false;
			else
				strReturn += " + ";

			strReturn += pScriptDef->m_szScript;
		}
	}

	strReturn += "} ";
	strReturn += Parent::GetConstraintsString();

	return strReturn;
}
// Reads or writes the class list. Archives older than version 0xa0041 hold script names instead of types.
void TInstanceProperty_Class::SerializeList(TArchive& aArchive, TArray<TTypeInfoPrim>& aDataArray) // FUNCTION: SHH 0x10326800
{
	if (aArchive.version < 0xa0041)
	{
		TArray<TString> aClassList;
		if (aArchive.IsReading())
		{
			aArchive << aClassList;
			int nTotal = aClassList.Length();
			aDataArray.Clear();
			aDataArray.Reserve(nTotal);
			for (int ii = 0; ii < nTotal; ++ii)
			{
				TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*aClassList[ii]);
				if (pScriptDef)
				{
					aDataArray.Add(pScriptDef->GetTypeInfo());
				}
			}
		}
		else
		{
			int nTotal = aDataArray.Length();
			aClassList.Reserve(nTotal);
			for (int ii = 0; ii < nTotal; ++ii)
			{
				TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aDataArray[ii]);
				if (pScriptDef)
				{
					aClassList.Add(pScriptDef->m_szScript);
				}
			}
			aArchive << aClassList;
		}
	}
	else
	{
		aArchive << aDataArray;
	}
}
// Replaces a class that is not in the list by the first one listed, or by none if the list is empty, and warns.
void TInstanceProperty_Class::ConstrainItemData(void* aPropertyDataPtr, TTypeInfoPrim& aTypeInfo) // FUNCTION: SHH 0x103269d0
{
	if (!aRuntimeIDList.IsEmpty())
	{
		int nFound = -1;
		for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
		{
			if (aRuntimeIDList[ii] == aTypeInfo)
			{
				nFound = ii;
				break;
			}
		}
		if (nFound == -1)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to class: %s.  Constraining to default class: %s", pszDesc, aTypeInfo.unk0, aRuntimeIDList[0].unk0));
			aTypeInfo = aRuntimeIDList[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to class: %s.  Constraining to { Undefined } class", pszDesc, aTypeInfo.unk0));
		aTypeInfo = TTypeInfoPrim();
	}
}












// Takes the mesh file from the default object. The folder of that file is added to the current path instead of
// replacing it.
void TInstanceProperty_Mesh::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x10326c20
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.SetFile(GetValue(aPropertyDataPtrDefault, nArrayIndex));
}
// Returns the path of the mesh file with its extension, or an empty string for an index outside the list.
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

// Sets the folder and file name of the mesh from a path.
void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex) // FUNCTION: SHH 0x10326d80
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.Set(strValue);
}
// Reads or writes a list of mesh specs and corrects the path of each one it reads.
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
// Reads or writes one mesh spec and corrects its path after reading.
void TInstanceProperty_Mesh::SerializeItem(TArchive& aArchive, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10326e40
{
	aArchive << aMeshSpec;
	if (aArchive.IsReading())
		RemapMesh(aMeshSpec);
}
// Replaces the mesh path by the one the resource system has for that file name, if the two differ.
void TInstanceProperty_Mesh::RemapMesh(TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10326e90
{
	if (IEngine()->Res())
	{
		TString message;
		TFileName originalName;
		TFileName newName;
		aMeshSpec.GetResourceLockName(originalName);
		if (IEngine()->Res()->QueryPath(originalName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, newName) && !newName.Compare(originalName, COMPARE_ALL))
		{
			if (!aMeshSpec.AcceptFileRemap(newName))
			{
				TString strOrig(originalName.GetFilePath(KEEP_EXT));
				TString strNew(newName.GetFilePath(KEEP_EXT));
				Warning(WARNING_Programming, TString("Could not remap mesh file '%s' to '%s', as this remap directory is out of range for this property base directory (%s)", *strOrig, *strNew, aMeshSpec.m_file.GetPath()));
			}
			else if (TGO::RunningEditor())
			{
				TString strOrig(originalName.GetFilePath(KEEP_EXT));
				TString strNew(newName.GetFilePath(KEEP_EXT));
				Log(TString("Mesh file '%s' successfully remapped to '%s'", *strOrig, *strNew));
			}
		}
	}
}









// Accepts any mesh and only corrects its path if the resource system knows the file under another one.
void TInstanceProperty_Mesh::ConstrainItemData(void* aPropertyDataPtr, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10327260
{
	RemapMesh(aMeshSpec);
}




// Returns -1: sounds have no resource manager type.
int TInstanceProperty_Sound::GetResourceManagerType() // FUNCTION: SHH 0x10327290
{
	return -1;
}





// Returns -1: music has no resource manager type.
int TInstanceProperty_Music::GetResourceManagerType() // FUNCTION: SHH 0x103272a0
{
	return -1;
}




// Only warns: a set of path node groups can't be entered as text.
void TInstanceProperty_PathNodeGroups::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103272b0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a PathNodeGroup", pszDesc));
}

// Returns the value as a hexadecimal number.
TString TInstanceProperty_PathNodeGroups::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327380 // The virtual call and formatted TString result need byte verification.
{
	return TString("%X", GetValue(pCurrent, nArrayIndex));
}
// Does nothing; every value is accepted.
void TInstanceProperty_PathNodeGroups::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x103273d0
{
}


// Returns the modulator attribute at the property: for a list the pointer stored at nArrayIndex, otherwise the
// field itself. Returns 0 without data or for an index outside the list.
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





// Sets which type of scene component the property names, for example a light, a portal or a sector.
void TInstanceProperty_Component::SetConstraints(ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10327480
{
	m_eSceneComponentType = eSceneComponentType;
}
// Copies the settings of another component property, including its component type.
void TInstanceProperty_Component::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103274a0
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Component* pComponentProperty = static_cast<const TInstanceProperty_Component*>(pProperty);
	SetConstraints(pComponentProperty->m_eSceneComponentType);
}
// Looks inverted: the properties count as equal only if their component types differ.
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
// Stores the component name as given; the check that follows accepts any name.
void TInstanceProperty_Component::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10327530
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the component name.
TString TInstanceProperty_Component::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327580
{
	return GetValue(pCurrent, nArrayIndex);
}
// Returns the component type, for example "{Light}", followed by the item limit of a list.
TString TInstanceProperty_Component::GetConstraintsString() const // FUNCTION: SHH 0x103275c0
{
	TString strReturn("{");
	switch (m_eSceneComponentType)
	{
	case esctBound:
		strReturn += "General Bound";
		break;
	case esctSectorBound:
		strReturn += "Sector Bound";
		break;
	case esctSector:
		strReturn += "Sector";
		break;
	case esctPortal:
		strReturn += "Portal";
		break;
	case esctCollision:
		strReturn += "Collision";
		break;
	case esctLight:
		strReturn += "Light";
		break;
	case esctModel:
		strReturn += "Model";
		break;
	default:
		strReturn += "Unknown";
		break;
	}
	strReturn += "} ";
	strReturn += Parent::GetConstraintsString();
	return strReturn;
}
















// Reads or writes the list of component names.
void TInstanceProperty_Component::SerializeList(TArchive& aArchive, TArray<TString>& aDataArray) // FUNCTION: SHH 0x10327830
{
	aArchive << aDataArray;
}
// Does nothing; a name is accepted even if no such component exists.
void TInstanceProperty_Component::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x10327850
{
}








// FUNCTION: SHH 0x10328230 ?Clear@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x103282d0 ?At@?$TArray@PAUTFXModAttribute@@@@QAEAAPAUTFXModAttribute@@H@Z



