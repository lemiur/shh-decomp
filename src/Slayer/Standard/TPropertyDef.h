#ifndef TPROPERTYDEF_H
#define TPROPERTYDEF_H

#include "TPropertySystem.h"
#include "StdMemory.h"
#include "StdDynArray.hpp"

// The PC property wrapper derives from the class whose properties it extends.
template <class T, class TParent>
struct TPropertyDef : public TParent
{
	// The record and member names are inferred from the PC accessor bodies.
	template <class TClass> struct TPropertyDefBasePersistent
	{
		TProperty* m_pFirstProperty;
		TPropertyDefBasePersistent() : m_pFirstProperty(0) {}
	};
	template <class TClass> struct TPropertyDefPersistent
	{
		TArray<TPropertyInstanceInfo> m_aPropertyStack;
		TArray<TProperty*> m_aPropertyArray;
	};
	typedef TPersistentData<TPropertyDefBasePersistent<T> > BaseData;
	typedef TPersistentData<TPropertyDefPersistent<T> > PropertyData;

	TPropertyDef();
	TPropertyDef(const TPropertyDef& source);
	virtual ~TPropertyDef();
	virtual void* Prop_GetPropertyDataPtrDefault() { return GetPropertyDataPtrDefault(unk0); }
	virtual TArray<TPropertyInstanceInfo>& GetPropertyStack() { return PropertyData::Get().m_aPropertyStack; }
	virtual TArray<TProperty*>& GetPropertyArray() { return PropertyData::Get().m_aPropertyArray; }
	virtual void ClearProperties()
	{
		if (PropertyData::IsReady())
		{
			GetPropertyStack().Reset();
			ClearAndDelete(GetPropertyArray());
		}
	}
	static void DeinitPropertyDef();
protected:
	virtual TProperty* GetFirstProperty() { return BaseData::Get().m_pFirstProperty; }
	virtual void SetFirstProperty(TProperty* pProperty) { BaseData::Get().m_pFirstProperty = pProperty; }
private:
	// PC-only enum. The operations are get, construct and destroy respectively.
	enum EDataPtrDefault { unk0, unk1, unk2 };
	static void* GetPropertyDataPtrDefault(EDataPtrDefault operation);
	// Inferred helper shared by the default and copy constructors.
	static void InitPropertyDef()
	{
		BaseData::Init();
		if (PropertyData::Init())
			GetPropertyDataPtrDefault(unk1);
	}
};

template <class T, class TParent>
inline TPropertyDef<T, TParent>::TPropertyDef()
{
	InitPropertyDef();
}

template <class T, class TParent>
inline TPropertyDef<T, TParent>::TPropertyDef(const TPropertyDef& source) : TParent(source)
{
	InitPropertyDef();
}

template <class T, class TParent>
inline TPropertyDef<T, TParent>::~TPropertyDef()
{
	DeinitPropertyDef();
}

template <class T, class TParent>
inline void TPropertyDef<T, TParent>::DeinitPropertyDef()
{
	PropertyData::Deinit();
	if (PropertyData::GetCount() == 1)
		GetPropertyDataPtrDefault(unk2);
	BaseData::Deinit();
}

template <class T, class TParent>
inline void* TPropertyDef<T, TParent>::GetPropertyDataPtrDefault(EDataPtrDefault operation)
{
	static T* s_aPropertyDataPtr = 0;
	switch (operation)
	{
	case unk1:
		{
			s_aPropertyDataPtr = new T;
			break;
		}
	case unk2:
		{
			delete s_aPropertyDataPtr;
			s_aPropertyDataPtr = 0;
			break;
		}
	}
	return s_aPropertyDataPtr;
}

#endif
