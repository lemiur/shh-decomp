#ifndef STDFILEHANDLE_H
#define STDFILEHANDLE_H

#include "StdDynArray.h"

struct TStdFileHandle;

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

#endif
