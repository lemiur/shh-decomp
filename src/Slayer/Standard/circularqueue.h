#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include "StdAssert.h"
#include "StdSimple.h"
#include "StdTypes.h"
// A ring buffer for Size items. When it is full, a new item replaces the oldest one.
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
	// Starts empty, with all items set to zero bytes.
	TCircularQueue() // FUNCTION: SHH 0x10f4c930
		: m_ulHead(0), m_ulTail(0), m_ulSize(Size), m_ulItemCount(0)
	{
		MemSet(m_rgData, 0, sizeof(m_rgData));
	}

	T& Add();




















	// Adds an item at the end. When the queue is full, this overwrites the oldest item.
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

	// Returns the item that is lIndex places after the oldest one. A negative index counts back around the
	// ring, which is only reliable if Size is a power of two.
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
