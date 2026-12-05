#ifndef IINSTANCEPTR_HPP
#define IINSTANCEPTR_HPP

#include "IInstancePtrGOInterface.h"

// An instance reference held by ID (m_data is the instance's GetID(), -1 for none) and resolved through
// IInstancePtrGOInterface. The X360 build records bodies for every member; the PC bytes show the ones written here.
template <class T>
struct IInstancePtr {
	IInstancePtr(int nId) { m_data = nId; } // iinstanceptr.hpp:52
	IInstancePtr(T* rhs) { IInstance* pInstance = rhs; m_data = pInstance ? pInstance->GetID() : -1; } // iinstanceptr.hpp:19
	IInstancePtr(const IInstancePtr<T>& rhs) { m_data = rhs.m_data; } // iinstanceptr.hpp:31
	template <class U> IInstancePtr(const IInstancePtr<U>& rhs) { m_data = rhs.m_data; } // iinstanceptr.hpp:39
	IInstancePtr() { m_data = -1; } // iinstanceptr.hpp:12
	~IInstancePtr() {} // FUNCTION: SHH 0x102b83c0 // FUNCTION: SHH 0x102b0c90
	IInstancePtr<T>& operator=(T* rhs) { IInstance* pInstance = rhs; m_data = pInstance ? pInstance->GetID() : -1; return *this; } // iinstanceptr.hpp:59
	IInstancePtr<T>& operator=(const IInstancePtr<T>& rhs) { m_data = rhs.m_data; return *this; } // iinstanceptr.hpp:129
	operator T*() const { return GetPtr(); } // iinstanceptr.hpp:422
	bool operator!() const { return !GetPtr(); } // iinstanceptr.hpp:444
	T* operator->() const { return GetPtr(); } // iinstanceptr.hpp:437
	T& operator*() const;
	T* GetPtr() const { return (T*)IInstancePtrGOInterface::GetIObject(m_data); } // iinstanceptr.hpp:194
	int GetInternalData() { return m_data; } // iinstanceptr.hpp:203
	typedef int internal_data_type;
private:
	template <class U> friend struct IInstancePtr;
	int m_data; /* +0x000 */
}; // sizeof 0x4





































































































































































































































































































































































































































template <class T, class U>
inline bool operator==(const IInstancePtr<T>& lhs, const IInstancePtr<U>& rhs) {
	return lhs.GetPtr() == rhs.GetPtr();
}


template <class T, class U>
inline bool operator!=(const IInstancePtr<T>& lhs, const IInstancePtr<U>& rhs)
{
	return lhs.GetPtr() != rhs.GetPtr();
}



template <class T>
inline bool operator==(const IInstancePtr<T>& lhs, T* rhs) {
template <class T>
inline bool operator==(const IInstancePtr<T>& lhs, T* rhs)
{
	return lhs.GetPtr() == rhs;
}










template <class T>
inline bool operator==(T* lhs, const IInstancePtr<T>& rhs) {
template <class T>
inline bool operator!=(const IInstancePtr<T>& lhs, T* rhs)
{
	return lhs.GetPtr() != rhs;
}


template <class T>
inline bool operator==(T* lhs, const IInstancePtr<T>& rhs)
{
	return lhs == rhs.GetPtr();
}

















template <class T>
inline bool operator!=(const IInstancePtr<T>& lhs, int rhs) {
	return lhs.GetPtr() != (T*)rhs;
}

template <class T>
inline bool operator!=(T* lhs, const IInstancePtr<T>& rhs)
{
	return lhs != rhs.GetPtr();
}

// The X360 PDB also records operator==/!= against int (iinstanceptr.hpp:493-509). PC code compares
// those through the T* conversion (SHV_ISilentHillStreamTrigger::Tick), so they are left out.

#endif
