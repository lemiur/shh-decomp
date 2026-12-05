#ifndef STDSTRINGTABLE_H
#define STDSTRINGTABLE_H

#include "StdDynArray.h"
#include "StdMemory.h"
#include "StdMem_Helper.h"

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
	const char* operator[](unsigned short idx) const { return idx == static_cast<unsigned short>(-1) ? "" : m_pBuffer + m_dString[idx]; } // STUB: SHH 0x10f09aa0 // The string table accessor only expands inline in the current unit.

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























































inline void TStrTable::SetManagedFlags(unsigned short flags)
{
	if (m_eManagedFlags & (MANAGED_Registered | MANAGED_Ignore))
		Managed_UnRegister();
	m_eManagedFlags = flags;
	m_dString.SetManagedFlags(flags);
}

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




inline TStrTable::TStrTable(int defaultSize, int numReserveStrings)
{
	Managed_Register();
	m_pBuffer = NULL;
	m_baseSize = defaultSize;
	m_dString.Reserve(numReserveStrings);
	Reset();
}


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




































inline TStrTable::~TStrTable()
{
	Managed_UnRegister();
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pBuffer))
		delete[] m_pBuffer;

}











inline unsigned short TStrTable::Insert(const char* pData, bool useDuplicateIfAvail)
{
	ASSERT(pData);
	if (*pData == 0)
	{
		if (m_trackNullString)
			return 0;
		else
			return 0xFFFF;
	}

			return static_cast<unsigned short>(-1);
	}
	return InsertRawString(pData, useDuplicateIfAvail);
}



inline unsigned short TStrTable::InsertRawString(const char* pData, bool useDuplicateIfAvail)
{
	if (useDuplicateIfAvail)
	{
		unsigned short idx;
		if (Find(pData, idx))
		{
			return m_dString.Add(m_dString[idx]);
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






























inline void TStrTable::Resize()
{
	if (m_bytesTotal == 0)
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
