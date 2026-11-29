#include "StdFileHandle.h"
#include "StdFileSystem.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include <windows.h>

// GLOBAL: SHH 0x11a513f0
TStdFileHandle TFileHandleMgr::m_pool[32];































TStdFileHandle::TStdFileHandle() // FUNCTION: SHH 0x100b4ac0
{


	m_uncompressedBlock = 0;
	m_pNext = 0;
	m_pPrev = 0;
	Reset();
}





bool TStdFileHandle::IsValid() // FUNCTION: SHH 0x100b4b40
{
	return m_fileReferenceId != -1 && m_requestId != -1;
}





void TStdFileHandle::Reset() // STUB: SHH 0x100b4b80 // The field stores agree, but the retail frame reserves twenty additional bytes.
{
	m_syncFullPath[0] = 0;
	m_pSyncHandle = 0;
	m_syncReadMode = false;
	m_syncWriteMode = false;

	m_fileReferenceId = -1;
	m_requestId = -1;
	m_pMemoryFile = 0;
	m_syncError = 0;
	m_bIsMemoryFile = false;
	m_memoryFileReading = false;
	m_memoryFileReadPos = 0;
	m_pMemoryFileReadSource = 0;
	m_memoryFileReadLength = 0;
	m_dMemoryFile.Reset();

	m_totalBytesSerialized = 0;
	m_bInUse = false;

	m_bIsPakFile = false;
	m_bIsCompressed = false;
	unk153 = false;
	m_pCompressedData = 0;
	m_uncompressedFileReadPos = 0;
	m_numCompressedBlocks = 0;
	m_compressedBlockNum = 0;
	m_uncompressedBlockOffset = 0;
	m_CompressionType = COMP_NONE;

	if (m_uncompressedBlock)
	{
		SlayerFileSystem().m_fileHandleMgr.FreeUncompressedBlock(m_uncompressedBlock);
		m_uncompressedBlock = 0;
	}
}







TFileHandleMgr::TFileHandleMgr() : m_bInitialized(false) // FUNCTION: SHH 0x100b4ce0
{

}



void TFileHandleMgr::InitializePool() // FUNCTION: SHH 0x100b4d00
{
	ASSERT(!m_bInitialized);
	m_pFreeList = m_pool;
	m_pActiveList = 0;
	TStdFileHandle* pCurrPoolEntry = m_pool; // The last link is cleared after linking the pool.
	pCurrPoolEntry->m_pPrev = 0;

	for (int i = 0; i < (int)(sizeof(m_pool) / sizeof(*m_pool)); ++i, ++pCurrPoolEntry)
	{
		pCurrPoolEntry->m_pNext = &m_pool[1] + i;
		if (pCurrPoolEntry->m_pNext)
			pCurrPoolEntry->m_pNext->m_pPrev = pCurrPoolEntry;
	}
	--pCurrPoolEntry;
	pCurrPoolEntry->m_pNext = 0;
}






const TStdFileHandle* TFileHandleMgr::RequestHandle() // FUNCTION: SHH 0x100b4dd0
{
	if (!m_bInitialized)
	{
		InitializePool();
		m_bInitialized = true;
	}

	if (!m_pFreeList)
	{

		IStandard->base.pLog("File handle limit hit! Listing active handles:");
		TStdFileHandle* pHandle = m_pActiveList;
		while (pHandle)
		{
			IStandard->base.pLog(pHandle->m_syncFullPath);
			pHandle = pHandle->m_pNext;
		}

		ASSERTMSG(0, "File handle limit hit!");
		return 0;
	}

	TStdFileHandle* pHandle = m_pFreeList;
	pHandle->m_bInUse = true;
	MoveToActiveList(pHandle);

	return pHandle;


}





void TFileHandleMgr::ReleaseHandle(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b4f00
{
	TStdFileHandle* pHandle = const_cast<TStdFileHandle*>(fileHandle);
	pHandle->Reset();
	MoveToFreeList(pHandle);

}

unsigned char* TFileHandleMgr::AllocUncompressedBlock() // FUNCTION: SHH 0x100b4f30
{


	TUncompressedBlock* block = 0;

	for (int i = 0; i < m_uncompressedBlocks.Length(); ++i)
	{
		if (!m_uncompressedBlocks[i]->m_inUse)
		{
			block = m_uncompressedBlocks[i];
			break;
		}
	}
	if (!block)
	{
		block = new TUncompressedBlock;
		m_uncompressedBlocks.Add(block);
		ASSERT(m_uncompressedBlocks.Length() <= 8);
	}

	ASSERT(block);
	block->m_inUse = true;
	return block->m_data;
}

void TFileHandleMgr::FreeUncompressedBlock(unsigned char* data) // FUNCTION: SHH 0x100b5080
{
	for (int i = 0; i < m_uncompressedBlocks.Length(); ++i)
	{
		if (m_uncompressedBlocks[i]->m_data == data)
		{
			ASSERT(m_uncompressedBlocks[i]->m_inUse);
			m_uncompressedBlocks[i]->m_inUse = false;
			return;
		}
	}

	ASSERTMSG(FALSE, TString("Block not found in uncompressed list."));
}

void TFileHandleMgr::MoveToActiveList(TStdFileHandle* pHandle) // FUNCTION: SHH 0x100b5210
{
	if (m_pFreeList == pHandle)
		m_pFreeList = m_pFreeList->m_pNext;

	pHandle->m_pNext = m_pActiveList;
	pHandle->m_pPrev = 0;
	if (m_pActiveList)
		m_pActiveList->m_pPrev = pHandle;
	m_pActiveList = pHandle;


}

void TFileHandleMgr::MoveToFreeList(TStdFileHandle* pHandle) // FUNCTION: SHH 0x100b5270
{
	if (pHandle->m_pPrev)
		pHandle->m_pPrev->m_pNext = pHandle->m_pNext;
	if (pHandle->m_pNext)
		pHandle->m_pNext->m_pPrev = pHandle->m_pPrev;
	if (m_pActiveList == pHandle)
	{
		m_pActiveList = pHandle->m_pNext;
		pHandle->m_pNext = 0;
	}

	pHandle->m_pNext = m_pFreeList;
	m_pFreeList = pHandle;


}

// FUNCTION: SHH 0x100b54f0 ??0?$TArray@E@@QAE@XZ

// STUB: SHH 0x100b5570 ??1?$TArray@E@@UAE@XZ // The byte-array destruction temporaries occupy different stack slots.

// FUNCTION: SHH 0x100b5710 ?OnHeapSwitch@?$TArray@E@@UAEXXZ

// STUB: SHH 0x100b5750 ?OnHeapReset@?$TArray@E@@UAEXXZ // The byte-array destruction temporaries occupy different stack slots.


// Compiler-generated in this object:
// FUNCTION: SHH 0x100b5ae0 ??_E?$TArray@E@@UAEPAXI@Z
// FUNCTION: SHH 0x100b5b20 ??_G?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100b6170 ??1TStdFileHandle@@QAE@XZ

// STUB: SHH 0x100b5660 ?Reset@?$TArray@E@@QAEXXZ // The byte-array destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x100b5800 ??0?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAE@XZ
// FUNCTION: SHH 0x100b5880 ?OnHeapSwitch@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEXXZ
// STUB: SHH 0x100b58c0 ?OnHeapReset@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAEXXZ // The inlined destruction temporaries occupy different stack slots.
// STUB: SHH 0x100b5980 ?Add@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEHABQAUTUncompressedBlock@TFileHandleMgr@@@Z // The placement copy and its temporary lifetime still differ.
// STUB: SHH 0x100b5b60 ??1?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@UAE@XZ // The inlined destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x100b5c50 ?At@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEAAPAUTUncompressedBlock@TFileHandleMgr@@H@Z
// FUNCTION: SHH 0x100b5d40 ?Expand@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@AAEXH@Z
// FUNCTION: SHH 0x100b5de0 ?MoveToNewBuffer@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@AAEXXZ
// STUB: SHH 0x100b5e90 ?SetAllocLength@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEXH@Z // The allocation and buffer-move inline expansions differ.
// STUB: SHH 0x100b6040 ?Allocate@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@CAPAPAUTUncompressedBlock@TFileHandleMgr@@H@Z // The raw byte-array allocation has a different result temporary.
// FUNCTION: SHH 0x100b6090 ?Erase@?$TArray@PAUTUncompressedBlock@TFileHandleMgr@@@@QAEXPAPAUTUncompressedBlock@TFileHandleMgr@@0@Z
