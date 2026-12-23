#ifndef TFACTORY_H
#define TFACTORY_H

#include "StdRtti.h"

struct TFactoryBase
{
	TFactoryBase() : m_pRoot(0), m_pLast(0) {}
	void* m_pRoot;
	void* m_pLast;
};

template <class T>
struct TFactoryDef : public TRTTI
{
	TFactoryDef() {}
	void InitFactoryDef();
	virtual TTypeInfoPrim GetFactoryTypeInfo() { return TTypeInfoPrim(); }
	virtual const char* GetFactoryTypeName() { return ""; }
	virtual const char* GetParentFactoryTypeName() { return ""; }
	virtual T* CreateFactoryItem() = 0;
	TFactoryDef* GetNextFactoryDef() { return m_pNext; }
	static TFactoryBase* GetFactoryBase() { return T::GetFactoryBase(); }
	static TFactoryDef* GetRoot() { return static_cast<TFactoryDef*>(GetFactoryBase()->m_pRoot); }
	TFactoryDef* m_pNext;
};

template <class T, class TClass, class TItem, class TParent>
struct TFactoryItem : public TFactoryDef<T>
{
	TFactoryItem() { this->InitFactoryDef(); } virtual TTypeInfoPrim GetFactoryTypeInfo() { return TClass::GetRTTI(); }
	virtual const char* GetFactoryTypeName() { return TClass::GetRTTIName(); }
	virtual const char* GetParentFactoryTypeName() { return TParent::GetRTTIName(); }
	virtual T* CreateFactoryItem() { return new TItem; }
};

template <class T>
inline void TFactoryDef<T>::InitFactoryDef()
{
	m_pNext = 0;
	TFactoryDef* pRoot = GetRoot();
	if (pRoot)
	{
		TFactoryDef* pLast = static_cast<TFactoryDef*>(GetFactoryBase()->m_pLast);
		pLast->m_pNext = this;
	}
	else
		GetFactoryBase()->m_pRoot = this;
	GetFactoryBase()->m_pLast = this;
}

#endif
