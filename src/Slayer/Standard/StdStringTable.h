#ifndef STDSTRINGTABLE_H
#define STDSTRINGTABLE_H

#include "StdDynArray.h"
#include "StdMemory.h"
#include "StdMem_Helper.h"
// A growing buffer full of strings, each of which is found by a 16-bit index.
struct TStrTable : public TStdContainerManaged
{
	TStrTable(int defaultSize = 2048, int numReserveStrings = 64);
	TStrTable(const TStrTable& other);
	TStrTable& operator=(const TStrTable& other);
	virtual ~TStrTable();
	void Reset();







	void TrackNullString();
	unsigned short Insert(const char* pData, bool useDuplicateIfAvail);
	bool Find(const char* pData, unsigned short& idx) const;
	void Serialize(TArchive&);
	unsigned int Bytes();
	int Merge(const TStrTable& other);
	int SizeOf() const;
	virtual void OnHeapSwitch();
	virtual void OnHeapReset();
	virtual void SetManagedFlags(unsigned short flags);
	const char* operator[](unsigned short idx) const { return idx == static_cast<unsigned short>(-1) ? "" : m_pBuffer + m_dString[idx]; } // FUNCTION: SHH 0x10f09aa0

	int StringCount() const { return m_dString.Length(); }
	int CharCountUsed() const { return m_offsetCur; }
	const char* GetBuffer() const { return m_pBuffer; }

protected:
	void Resize();
	unsigned short InsertRawString(const char* pData, bool useDuplicateIfAvail);
	unsigned int m_bytesTotal;
	unsigned int m_bytesFree;
	unsigned int m_offsetCur;
	TArray<unsigned int> m_dString;
	char* m_pBuffer;
	int m_baseSize;
	bool m_trackNullString;
	unsigned int m_bytesTotal_Persistent;
	unsigned int m_bytesFree_Persistent;
	unsigned int m_offsetCur_Persistent;
	char* m_pBuffer_Persistent;
	int m_baseSize_Persistent;
	bool m_trackNullString_Persistent;
};

















// Sets how the table and its index array take part in heap switches. A table that is registered for them is
// taken off the list first.
inline void TStrTable::SetManagedFlags(unsigned short flags)
{
	if (m_eManagedFlags & (MANAGED_Registered | MANAGED_Ignore))
		Managed_UnRegister();
	m_eManagedFlags = flags;
	m_dString.SetManagedFlags(flags);
}
// Remembers the state of a table in the global heap, so that OnHeapReset() can return to it.
inline void TStrTable::OnHeapSwitch()
{
	if (m_pBuffer && Mem_DataIsInGlobalHeap(m_pBuffer))
	{
		m_bytesTotal_Persistent = m_bytesTotal;
		m_bytesFree_Persistent = m_bytesFree;
		m_offsetCur_Persistent = m_offsetCur;
		m_pBuffer_Persistent = m_pBuffer;
		m_baseSize_Persistent = m_baseSize;
		m_trackNullString_Persistent = m_trackNullString;
	}
}

// Frees a buffer that lies in the level heap and returns to the state that OnHeapSwitch() saved. A table that
// is still in the global heap keeps its contents.
inline void TStrTable::OnHeapReset()
{
	if (m_pBuffer && !Mem_DataIsInGlobalHeap(m_pBuffer))
	{
		delete[] m_pBuffer;
		m_bytesTotal = m_bytesTotal_Persistent;
		m_bytesFree = m_bytesFree_Persistent;
		m_offsetCur = m_offsetCur_Persistent;
		m_pBuffer = m_pBuffer_Persistent;
		m_baseSize = m_baseSize_Persistent;
		m_trackNullString = m_trackNullString_Persistent;
	}
}



// Starts empty. The buffer of defaultSize bytes is only allocated when the first string is added.
inline TStrTable::TStrTable(int defaultSize, int numReserveStrings)
{
	Managed_Register();
	m_pBuffer = NULL;
	m_baseSize = defaultSize;
	m_dString.Reserve(numReserveStrings);
	Reset();
}

// Copies all strings of another table. The old buffer of this table is not freed, so it leaks.
inline TStrTable& TStrTable::operator=(const TStrTable& other)
{
	m_bytesTotal = other.m_bytesTotal;
	m_bytesFree = other.m_bytesFree;
	m_offsetCur = other.m_offsetCur;
	m_dString = other.m_dString;
	// Retail allocates the replacement without releasing the previous buffer.
	m_pBuffer = new char[other.m_bytesTotal];
	MemCpy(m_pBuffer, other.m_pBuffer, other.m_bytesTotal);
	m_baseSize = other.m_baseSize;
	m_trackNullString = other.m_trackNullString;
	return *this;
}
// Empties the table. Its buffer is freed, unless it is in the global heap while a level heap is active.
inline void TStrTable::Reset()
{
	if (!m_pBuffer || !Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pBuffer))
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
		m_offsetCur = 0;
		m_bytesFree = 0;
		m_bytesTotal = 0;
	}
	else
	{
		if (m_pBuffer)
			MemSet(m_pBuffer, 0, m_bytesTotal);
		m_offsetCur = 0;
		m_bytesFree = m_bytesTotal;
	}
	m_dString.Clear();
	m_trackNullString = false;
}














// Frees the buffer, except when it lies in the global heap while the level heap is active.
inline TStrTable::~TStrTable()
{
	Managed_UnRegister();
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pBuffer))
		delete[] m_pBuffer;
}

// Gives the empty string index 0, so that Insert("") returns 0 instead of 65535. Only allowed while the table
// is empty.
inline void TStrTable::TrackNullString() // FUNCTION: SHH 0x107010c0
{
	ASSERT(m_dString.Length() == 0);
	m_trackNullString = true;
	InsertRawString("", false);
}

// Adds a string and returns its index. An empty string gives 65535, or 0 after TrackNullString().
inline unsigned short TStrTable::Insert(const char* pData, bool useDuplicateIfAvail)
{
	ASSERT(pData);
	if (*pData == 0)
	{
		if (m_trackNullString)
			return 0;
		else
			return static_cast<unsigned short>(-1);
	}
	return InsertRawString(pData, useDuplicateIfAvail);
}

// Adds a string and returns its index. With useDuplicateIfAvail, a text that is already in the buffer is not
// stored again, but the string still gets an index of its own.
inline unsigned short TStrTable::InsertRawString(const char* pData, bool useDuplicateIfAvail)
{
	if (useDuplicateIfAvail)
	{
		unsigned short existingIndex;
		if (Find(pData, existingIndex))
		{
			return m_dString.Add(m_dString[existingIndex]);
		}
	}
	unsigned int len = StrLen(pData) + 1;
	while (len > m_bytesFree)
		Resize();


	int idx = m_dString.Add(m_offsetCur);
	ASSERT(idx < 65535);
	MemCpy(m_pBuffer + m_offsetCur, pData, len);
	m_offsetCur += len;
	m_bytesFree -= len;
	ASSERT(m_bytesFree >= 0);
	return idx;
}

// Looks for a text, minding upper and lower case, and sets idx only if it is found.
inline bool TStrTable::Find(const char* pData, unsigned short& idx) const
{
	for (int i = 0; i < m_dString.Length(); i++)
	{
		if (StrCmp((*this)[i], pData) == 0)
		{
			idx = i;
			return true;
		}
	}
	return false;
}


























// Doubles the buffer, or allocates it with the base size on the first call. An old buffer in the global heap is
// not freed while the level heap is active.
inline void TStrTable::Resize()
{
	if (!m_bytesTotal)
	{
		m_bytesTotal = m_bytesFree = m_baseSize;
		m_pBuffer = new char[m_bytesTotal];
	}
	else
	{
		char* pNewBuffer = new char[m_bytesTotal * 2];
		MemCpy(pNewBuffer, m_pBuffer, m_bytesTotal);
		if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pBuffer))
			delete[] m_pBuffer;
		m_pBuffer = pNewBuffer;
		m_bytesFree += m_bytesTotal;
		m_bytesTotal *= 2;
	}
}

#endif
