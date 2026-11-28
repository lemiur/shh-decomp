#ifndef IINSTANCEPTR_HPP
#define IINSTANCEPTR_HPP

template <class T>
struct IInstancePtr {
	IInstancePtr(int nId); // iinstanceptr.hpp:52
	IInstancePtr(T* rhs); // iinstanceptr.hpp:19
	IInstancePtr(const IInstancePtr<T>& rhs); // iinstanceptr.hpp:31
	IInstancePtr(); // iinstanceptr.hpp:12
	~IInstancePtr(); // iinstanceptr.hpp:408
	IInstancePtr<T>& operator=(T* rhs); // iinstanceptr.hpp:59
	IInstancePtr<T>& operator=(const IInstancePtr<T>& rhs); // iinstanceptr.hpp:129
	operator struct T *() const;
	bool operator!() const; // iinstanceptr.hpp:444
	T* operator->() const; // iinstanceptr.hpp:437
	T& operator*() const;
	T* GetPtr() const; // iinstanceptr.hpp:194
	int GetInternalData(); // iinstanceptr.hpp:203
	typedef int internal_data_type;
private:
	int m_data; /* +0x000 */
}; // sizeof 0x4

#endif
