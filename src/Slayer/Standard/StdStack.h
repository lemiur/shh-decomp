#ifndef STDSTACK_H
#define STDSTACK_H

#include "StdDynArray.h"
#include "StdAssert.h"


































template <class T>
struct TStack : private TArray<T>
{


	TStack() : TArray<T>(4), m_nItems(0)
	{
	}

	virtual ~TStack()
	{
	}

	bool IsEmpty() const { return TArray<T>::IsEmpty(); }
	unsigned int Length() const { return m_nItems; }

	void Push(const T& value)
	{
		this->Add(value);
		++m_nItems;
	}
	void Pop()
	{
		ASSERT(!this->IsEmpty());
		this->Erase(this->End() - 1);
		if (m_nItems > 0) --m_nItems;
	}
	const T& Top() const
	{
		ASSERT(!this->IsEmpty());
		return this->At(TArray<T>::Length() - 1);
	}
private:
	int m_nItems;
};

#endif
