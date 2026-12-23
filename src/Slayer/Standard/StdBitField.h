#ifndef STDBITFIELD_H
#define STDBITFIELD_H

#include "StdAssert.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

#define GET_ARRAY_INDEX (bit >> 5)
#define GET_NUMBER_OF_ARRAY_ELEMENTS (sizeof(m_BitArray) / sizeof(m_BitArray[0]))



























template <int N>
inline TBitField<N>::TBitField(unsigned int a) { ASSERT(a != 0); MemSet(m_BitArray, 0, sizeof(m_BitArray)); Set(a); }

















template <int N>
inline bool TBitField<N>::IsSet(unsigned int bit) const
{
	ASSERT(GET_ARRAY_INDEX < GET_NUMBER_OF_ARRAY_ELEMENTS);
	return (m_BitArray[GET_ARRAY_INDEX] & (1 << (bit & 31))) != 0;
}






template <int N>
inline bool TBitField<N>::IsSet(const TBitField& category) const
{
	for (unsigned int i = 0; i < GET_NUMBER_OF_ARRAY_ELEMENTS; ++i)
	{
		if (m_BitArray[i] & category.m_BitArray[i])
			return true;
	}
	return false;
}


template <int N>
inline bool TBitField<N>::IsSetAll(const TBitField& category) const
{
	for (unsigned int i = 0; i < GET_NUMBER_OF_ARRAY_ELEMENTS; ++i)
	{
		if ((m_BitArray[i] & category.m_BitArray[i]) != category.m_BitArray[i])
			return false;
	}
	return true;
}



template <int N>
inline void TBitField<N>::Set(unsigned int bit)
{
	ASSERT(GET_ARRAY_INDEX < GET_NUMBER_OF_ARRAY_ELEMENTS);
	m_BitArray[GET_ARRAY_INDEX] |= (1 << (bit & 31));
}





































template <int N>
inline void TBitField<N>::Unset(unsigned int bit)
{
	ASSERT(GET_ARRAY_INDEX < GET_NUMBER_OF_ARRAY_ELEMENTS);
	m_BitArray[GET_ARRAY_INDEX] &= ~(1 << (bit & 31));
}

#undef GET_ARRAY_INDEX
#undef GET_NUMBER_OF_ARRAY_ELEMENTS

#endif
