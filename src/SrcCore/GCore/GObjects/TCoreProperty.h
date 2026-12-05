#ifndef TCOREPROPERTY_H
#define TCOREPROPERTY_H

#include "TPropertyHandler.h"
#include "TPropertySystem.h"
#include "TPropertyTemplates.h"
#include "../IInstancePtr.hpp"

struct IInstance;

struct TCoreProperty_Object : public TPropertyTemplateValue<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >
{
	RTTI_DECLARE(TCoreProperty_Object, TParentTemplate) // FUNCTION: SHH 0x10323bd0 // FUNCTION: SHH 0x10323c00 // FUNCTION: SHH 0x10323c80 // FUNCTION: SHH 0x10323cb0
	TArray<TTypeInfoPrim> aRuntimeIDList; /* +0x028 */
	bool bKeepID; /* +0x048 */
	TCoreProperty_Object() {} // FUNCTION: SHH 0x10323cd0
	virtual ~TCoreProperty_Object() {} // FUNCTION: SHH 0x10323d60
	virtual void SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID);
	virtual void InitProperty(const TProperty* pProperty);
	virtual const char* GetPropTypeName() const { return "Object"; } // FUNCTION: SHH 0x10323dd0
	virtual unsigned int GetPropType() const { return 0x15; } // FUNCTION: SHH 0x10323df0
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char *>& aRefLinkHash, int nRefType);
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType);
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType);
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char *>& aRefArray, int nRefType);
	virtual IInstancePtr<IInstance> GetUninitValue() const { return IInstancePtr<IInstance>((IInstance*)0); } // FUNCTION: SHH 0x10323e10
protected:
	virtual void SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void ConstrainItem(void* aPropertyDataPtr, short nArrayIndex);
};

struct TCorePropertyHandler : public TPropertyHandler, public TPropertySystem
{
	RTTI_DECLARE(TCorePropertyHandler, TPropertyHandler)
	virtual void Prop_ConstructDefaults() {}
	virtual void* Prop_GetPropertyDataPtr() { return this; }
	virtual TArray<TProperty*>& Prop_GetPropertyArray() { return GetPropertyArray(); }
	virtual TProperty* Prop_FindProperty(const char* pszDesc) { return FindProperty(pszDesc, false); }
	template <class T> TCoreProperty_Object* Prop_AddInstPtr(const char* pFieldName, IInstancePtr<T>& field, unsigned short flags)
	{
		TArray<TTypeInfoPrim> aRuntimeIDList;
		aRuntimeIDList.Add(T::GetRTTI());
		return Prop_AddInst__(pFieldName, (int&)field, false, flags, aRuntimeIDList);
	}
	template <class T> TCoreProperty_Object* Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags)
	{
		TArray<TTypeInfoPrim> aRuntimeIDList;
		aRuntimeIDList.Add(T::GetRTTI());
		return Prop_AddInstList__(pFieldName, (TArray<int>&)field, false, nMaxItems, flags, aRuntimeIDList);
	}
protected:
	TCoreProperty_Object* Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
	TCoreProperty_Object* Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
};

#endif
