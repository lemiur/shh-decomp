#ifndef TCOREPROPERTY_H
#define TCOREPROPERTY_H

#include "TPropertyHandler.h"
#include "TPropertySystem.h"

struct TCoreProperty_Object;
template <class T> struct IInstancePtr;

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
