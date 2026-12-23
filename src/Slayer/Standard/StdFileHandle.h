#ifndef STDFILEHANDLE_H
#define STDFILEHANDLE_H
#include <exception>
#include "StdDynArray.h"

#include "compression/Compression.h"

struct TStdFileHandle;

struct TStdFileHandle
{
	TStdFileHandle();
	bool IsValid();
	void Reset();

	TStdFileHandle* m_pNext;
	int m_fileReferenceId;
	int m_requestId;
	unsigned char** m_pMemoryFile;
	void* m_pSyncHandle;
	bool m_syncReadMode;
	bool m_syncWriteMode;
	char m_syncFullPath[256];
	int m_syncError;
	bool m_bIsMemoryFile;
	bool m_memoryFileReading;
	int m_memoryFileReadPos;
	const unsigned char* m_pMemoryFileReadSource;
	int m_memoryFileReadLength;
	TArray<unsigned char> m_dMemoryFile;
	int m_totalBytesSerialized;
	bool m_bInUse;
	bool m_bIsPakFile;
	bool m_bIsCompressed;
	bool unk153;
	unsigned char* m_pCompressedData;
	int m_uncompressedFileReadPos;
	int m_numCompressedBlocks;
	int m_compressedBlockNum;
	int m_uncompressedBlockOffset;
	ECompressionMethod m_CompressionType;
	unsigned char* m_uncompressedBlock;
	TStdFileHandle* m_pPrev;
};

struct TFileHandleMgr
{
	TFileHandleMgr();
	const TStdFileHandle* RequestHandle();
	void ReleaseHandle(const TStdFileHandle* fileHandle);
	unsigned char* AllocUncompressedBlock();
	void FreeUncompressedBlock(unsigned char* data);

private:
	void InitializePool();
	void MoveToFreeList(TStdFileHandle* pHandle);
	void MoveToActiveList(TStdFileHandle* pHandle);
	static TStdFileHandle m_pool[32];
	TStdFileHandle* m_pFreeList;
	TStdFileHandle* m_pActiveList;
	bool m_bInitialized;

	struct TUncompressedBlock
	{
		TUncompressedBlock();
		unsigned char m_data[65536];
		bool m_inUse;
	};
	TArray<TUncompressedBlock*> m_uncompressedBlocks;
};

inline TFileHandleMgr::TUncompressedBlock::TUncompressedBlock() : m_inUse(false)
{
}

#endif
