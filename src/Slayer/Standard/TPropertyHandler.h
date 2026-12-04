#ifndef TPROPERTYHANDLER_H
#define TPROPERTYHANDLER_H

#include "StdRTTI.h"
#include "StdDynArray.h"

struct TTypeInfoPrim;
struct TDataInterface : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TDataInterface, TRTTI)
	virtual unsigned char* GetData(int, unsigned int&) = 0; // vtbl slot 5
	virtual bool SetData(int, unsigned char*, unsigned int, bool) = 0; // vtbl slot 6
}; // sizeof 0x4

struct TTypeInfoPrim;
struct TArchive;
struct TProperty;
struct TPropertyHandler : public TDataInterface /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPropertyHandler, TDataInterface)
	virtual unsigned char* GetData(int nDataType, unsigned int& nSize); // override, tpropertyhandler.cpp:13
	virtual bool SetData(int nDataType, unsigned char* pData, unsigned int nSize, bool bArchiveDefaults); // override, tpropertyhandler.cpp:41
	virtual void Serialize(TArchive& aArchive); // vtbl slot 7, tpropertyhandler.cpp:70
	virtual void SerializeProperties(TArchive& aArchive); // vtbl slot 8, tpropertyhandler.cpp:79
	virtual bool IsDefaultTemplateProperty(const TProperty* prop); // vtbl slot 9, tpropertyhandler.h:49
	virtual void Prop_ConstructDefaults() = 0; // vtbl slot 10
	virtual void Prop_Serialize() = 0; // vtbl slot 11
	virtual void* Prop_GetPropertyDataPtr() = 0; // vtbl slot 12
	virtual void* Prop_GetPropertyDataPtrDefault() = 0; // vtbl slot 13
	virtual TArray<TProperty *>& Prop_GetPropertyArray() = 0; // vtbl slot 14
	virtual TProperty* Prop_FindProperty(const char*) = 0; // vtbl slot 15
}; // sizeof 0x4

inline bool TPropertyHandler::IsDefaultTemplateProperty(const TProperty* prop)
{
	return false;
}

#endif
