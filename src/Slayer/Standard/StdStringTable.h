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
	void Reset()
	{
		if (!m_pBuffer || !Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_pBuffer))
		{ delete[] m_pBuffer; m_pBuffer = NULL; m_offsetCur = 0; m_bytesFree = 0; m_bytesTotal = 0; }
		else
		{ if (m_pBuffer) MemSet(m_pBuffer, 0, m_bytesTotal); m_offsetCur = 0; m_bytesFree = m_bytesTotal; }
		m_dString.Clear(); m_trackNullString = false;
	}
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

#endif
