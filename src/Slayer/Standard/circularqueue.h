#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include "StdAssert.h"
#include "StdSimple.h"
#include "StdTypes.h"

template <class T, int Size>
struct TCircularQueue
{
protected:
	unsigned int m_ulHead;
	unsigned int m_ulTail;
	unsigned int m_ulSize;
	unsigned int m_ulItemCount;
	T m_rgData[Size];

public:

	TCircularQueue() // FUNCTION: SHH 0x10f4c930
		: m_ulHead(0), m_ulTail(0), m_ulSize(Size), m_ulItemCount(0)
	{
		MemSet(m_rgData, 0, sizeof(m_rgData));
	}

	T& Add();





















	void Add(const T& data) // FUNCTION: SHH 0x10f4c5d0
	{

		m_rgData[m_ulTail] = data;

		if (m_ulItemCount < m_ulSize)
		{

			++m_ulItemCount;
			m_ulTail = (m_ulTail + 1) % m_ulSize;
		}
		else
		{

			m_ulHead = (m_ulHead + 1) % m_ulSize;
			m_ulTail = (m_ulTail + 1) % m_ulSize;
		}
	}

	unsigned int GetItemCount()
	{
		return m_ulItemCount;
	}

	void Clear(bool fReset)
	{
		m_ulHead = 0;
		m_ulTail = 0;
		m_ulItemCount = 0;
		if (fReset)
			MemSet(m_rgData, 0, m_ulSize * sizeof(T));
	}



	T& operator[](int lIndex) // FUNCTION: SHH 0x10f4c680
	{
		ASSERT(lIndex < (Slong)m_ulSize && lIndex > -(Slong)m_ulSize);

		lIndex = (m_ulHead + lIndex) % m_ulSize;

		if (lIndex < 0)
			lIndex += m_ulSize;

		return m_rgData[lIndex];
	}
};

#endif
