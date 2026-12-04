#include "TCoreProperty.h"
#include "IInstance.h"
#include "StdHash.h"






void TCoreProperty_Object::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x103223c0
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}

void TCoreProperty_Object::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103223f0
{
	Parent::InitProperty(pProperty);
	const TCoreProperty_Object* pObjectProperty = static_cast<const TCoreProperty_Object*>(pProperty);
	SetConstraints(pObjectProperty->aRuntimeIDList, pObjectProperty->bKeepID);
}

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


void TCoreProperty_Object::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10322500
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TCoreProperty_Object::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10322590
{



	IInstance* pInstance = GetValue(pCurrent, nArrayIndex).GetPtr();
	return pInstance ? TString("%s (ID: %d)", pInstance->m_instanceName.ToCharPtr(), pInstance->GetID()) : TString("{ Undefined }");

}






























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

void TCoreProperty_Object::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // STUB: SHH 0x10322b20 // Retail reserves a larger frame around the hash lookup and unwind data.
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

template void TArray<IInstancePtr<IInstance> >::Clear();
template THash<unsigned char*>::iterator::iterator(THash<unsigned char*> const*);
template THash<unsigned char*>::iterator THash<unsigned char*>::iterator::operator++(int);
template THash<unsigned char*>::iterator& THash<unsigned char*>::iterator::operator++();
template int TArray<unsigned char*>::Add(unsigned char* const&);
template void TArray<unsigned char*>::Expand(int);
template void TArray<unsigned char*>::MoveToNewBuffer();
template void TArray<unsigned char*>::SetAllocLength(int);
template unsigned char** TArray<unsigned char*>::Allocate(int);
template void TArray<unsigned char*>::Erase(unsigned char**, unsigned char**);

// FUNCTION: SHH 0x10323fb0 ?GetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UBE?AU?$IInstancePtr@UIInstance@@@@QAXF@Z
template IInstancePtr<IInstance> TPropertyValueTemplate<TCoreProperty_Object, IInstancePtr<IInstance>, TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> > >::GetValue(void* const, short) const;
// FUNCTION: SHH 0x10324140 ?NewProperty@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::NewProperty() const;
// FUNCTION: SHH 0x10324220 ?AddItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103242d0 ?RemoveItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10324310 ?GetListLength@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetListLength(void* const) const;
// FUNCTION: SHH 0x10324350 ?SetToDefault@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103243f0 ?Serialize@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10324470 ?Constrain@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Constrain(void*, short);
// FUNCTION: SHH 0x10324520 ?GetList@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAX@Z
template TArray<IInstancePtr<IInstance> >& TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetList(void* const) const;
// FUNCTION: SHH 0x10324580 ?GetData@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$IInstancePtr@UIInstance@@@@QAXF@Z
template IInstancePtr<IInstance>& TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetData(void* const, short) const;
// FUNCTION: SHH 0x10324640 ?IsEqualItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::IsEqualItem(void*, TProperty*, void*, void*, short);
// STUB: SHH 0x10324840 ?Find@?$THash@PAE@@QAEPAEI@Z // The shared lookup emits a different iterator comparison and return sequence.
template unsigned char* THash<unsigned char*>::Find(unsigned int);
// FUNCTION: SHH 0x103248d0 ??$rtti_cast@UTCoreProperty_Object@@@@YAPAUTCoreProperty_Object@@PAUTRTTI@@@Z
template TCoreProperty_Object* rtti_cast<TCoreProperty_Object>(TRTTI*);
// FUNCTION: SHH 0x10324ad0 ?FindItem@?$THash@PAE@@QBE?AUiterator@1@I@Z
template THash<unsigned char*>::iterator THash<unsigned char*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x10323e80 ??_ETCoreProperty_Object@@UAEPAXI@Z
// FUNCTION: SHH 0x10323f10 ??1?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x10323f30 ??_G?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10323f70 ??_G?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10324740 ??_E?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z

// FUNCTION: SHH 0x103240f0 ?SetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEXPAXABU?$IInstancePtr@UIInstance@@@@F@Z
