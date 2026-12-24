#include "TCoreProperty.h"
#include "IInstance.h"
#include "StdHash.h"
#include "InstanceManager.h"



// Adds the given types to those that the property may refer to, and sets the bKeepID flag. Types from earlier
// calls stay in the list.
void TCoreProperty_Object::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x103223c0
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}
// Copies another property's settings, including its allowed instance types and its bKeepID flag.
void TCoreProperty_Object::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103223f0
{
	Parent::InitProperty(pProperty);
	const TCoreProperty_Object* pObjectProperty = static_cast<const TCoreProperty_Object*>(pProperty);
	SetConstraints(pObjectProperty->aRuntimeIDList, pObjectProperty->bKeepID);
}
// Meant to compare all settings, but returns false unless bKeepID and the number of types both differ.
bool TCoreProperty_Object::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x10322430
{
	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TCoreProperty_Object* pObjectProperty = static_cast<const TCoreProperty_Object*>(pProperty);

		// BUG: Retail compares the constraint entries when both metadata fields differ.
		if (bKeepID != pObjectProperty->bKeepID && aRuntimeIDList.Length() != pObjectProperty->aRuntimeIDList.Length())
		{
			bEqual = true;
			for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
			{
				if (aRuntimeIDList[i] != pObjectProperty->aRuntimeIDList[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}

	return bEqual;
}

// Sets the reference from an instance ID in text form, then clears it if the instance's type is not allowed.
void TCoreProperty_Object::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10322500
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the instance's name and ID for display, or "{ Undefined }" if there is no such instance.
TString TCoreProperty_Object::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10322590
{



	IInstance* pInstance = GetValue(pCurrent, nArrayIndex).GetPtr();
	return pInstance ? TString("%s (ID: %d)", pInstance->m_instanceName.ToCharPtr(), pInstance->GetID()) : TString("{ Undefined }");

}

// Returns the script names of the allowed types, such as "{A + B}", followed by the item limit of a list.
TString TCoreProperty_Object::GetConstraintsString() const // FUNCTION: SHH 0x103226e0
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


// Saves or loads the list as instance IDs. References to instances that do not exist are left out when saving,
// so the loaded list can be shorter.
void TCoreProperty_Object::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x10322870
{
	TArray<IInstancePtr<IInstance> >& aDataList = GetList(aPropertyDataPtr);
	TArray<int> aIDList;

	if (!aArchive.IsReading())
	{
		for (int i = 0, n = aDataList.Length(); i < n; ++i)
		{
			if (aDataList[i])
			{
				aIDList.Add(aDataList[i]->GetID());
			}
		}
	}

	aArchive << aIDList;
	if (aArchive.IsReading())
	{
		aDataList.Clear();

		for (int i = 0, n = aIDList.Length(); i < n; ++i)
		{
			aDataList.Add(IInstancePtr<IInstance>(aIDList[i]));
		}
	}

}
// Saves or loads one reference as an instance ID. Saves -1 if the instance does not exist.
void TCoreProperty_Object::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x10322a10
{


	int nID;
	if (!aArchive.IsReading())
	{
		IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex).GetPtr();
		nID = pInstance ? pInstance->GetID() : -1;
	}

	aArchive << nID;
	if (aArchive.IsReading())
	{
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nID), nArrayIndex);
	}

}
// Replaces each instance ID with its value in the hash. IDs that are not in it are cleared or removed.
void TCoreProperty_Object::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10322b20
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
// Returns whether the property refers to the instance. With bKeepID, an ID is compared with a pointer.
bool TCoreProperty_Object::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10322c70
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
// Meant to replace an instance, but mixes up ID and address: in the test or, with bKeepID, in the new value.
void TCoreProperty_Object::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10322e10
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

// Adds the instances that the property refers to to the array. A reference without an existing instance adds a
// null entry.
void TCoreProperty_Object::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // FUNCTION: SHH 0x103231d0
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(GetValue(aPropertyDataPtr, static_cast<short>(i)).GetPtr()));
		}
	}
}
// Clears the reference if its instance is not exactly of an allowed type. An empty list allows no type.
void TCoreProperty_Object::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103232b0
{
	IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex);
	if (pInstance)
	{
		int nFound = -1;
		if (aRuntimeIDList.Length())
		{
			for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
			{
				if (aRuntimeIDList[ii] == pInstance->GetTypeInfo())
				{
					nFound = ii;
					break;
				}
			}
		}

		if (nFound == -1)
		{
			SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nFound), nArrayIndex);
		}
	}
}






// Registers an instance reference as an editable property and returns that property. aRuntimeIDList holds the
// types that it accepts. Asserts if no properties are being defined at the moment.
TCoreProperty_Object* TCorePropertyHandler::Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x103233e0
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TCoreProperty_Object aProperty;

	TCoreProperty_Object* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}
TCoreProperty_Object* TCorePropertyHandler::Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10323570
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TCoreProperty_Object aProperty;

	TCoreProperty_Object* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// FUNCTION: SHH 0x10324780 ?Clear@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXXZ
// FUNCTION: SHH 0x10324940 ??0iterator@?$THash@PAE@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10324990 ??Eiterator@?$THash@PAE@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10324a00 ??Eiterator@?$THash@PAE@@QAEAAU01@XZ
// FUNCTION: SHH 0x10324b90 ?Add@?$TArray@PAE@@QAEHABQAE@Z
// FUNCTION: SHH 0x10324cf0 ?Expand@?$TArray@PAE@@AAEXH@Z
// FUNCTION: SHH 0x10324d90 ?MoveToNewBuffer@?$TArray@PAE@@AAEXXZ
// FUNCTION: SHH 0x10324e40 ?SetAllocLength@?$TArray@PAE@@QAEXH@Z
// FUNCTION: SHH 0x10324ff0 ?Allocate@?$TArray@PAE@@CAPAPAEH@Z
// FUNCTION: SHH 0x10325040 ?Erase@?$TArray@PAE@@QAEXPAPAE0@Z












// FUNCTION: SHH 0x10323fb0 ?GetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UBE?AU?$IInstancePtr@UIInstance@@@@QAXF@Z

// FUNCTION: SHH 0x10324140 ?NewProperty@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10324220 ?AddItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x103242d0 ?RemoveItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10324310 ?GetListLength@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEHQAX@Z

// FUNCTION: SHH 0x10324350 ?SetToDefault@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x103243f0 ?Serialize@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10324470 ?Constrain@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10324520 ?GetList@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAX@Z

// FUNCTION: SHH 0x10324580 ?GetData@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$IInstancePtr@UIInstance@@@@QAXF@Z

// FUNCTION: SHH 0x10324640 ?IsEqualItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10324840 ?Find@?$THash@PAE@@QAEPAEI@Z

// FUNCTION: SHH 0x103248d0 ??$rtti_cast@UTCoreProperty_Object@@@@YAPAUTCoreProperty_Object@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10324ad0 ?FindItem@?$THash@PAE@@QBE?AUiterator@1@I@Z

// FUNCTION: SHH 0x10323e80 ??_ETCoreProperty_Object@@UAEPAXI@Z
// FUNCTION: SHH 0x10323f10 ??1?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x10323f30 ??_G?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10323f70 ??_G?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10324740 ??_E?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z

// FUNCTION: SHH 0x103240f0 ?SetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEXPAXABU?$IInstancePtr@UIInstance@@@@F@Z
