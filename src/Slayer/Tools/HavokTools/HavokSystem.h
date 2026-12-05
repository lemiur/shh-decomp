#ifndef HAVOKSYSTEM_H
#define HAVOKSYSTEM_H

#include "HavokSystemApi.h"

class hkFixedMemoryBlockServer;

namespace physics
{
struct THavokMemoryManager : public hkMemory
{
	virtual void allocateChunkBatch(void** blocksOut, int nblocks, int nbytes);
	virtual void deallocateChunkBatch(void** blocks, int nblocks, int nbytes);
	virtual void* allocateChunk(int nbytes, HK_MEMORY_CLASS cl);
	virtual void deallocateChunk(void* p, int nbytes, HK_MEMORY_CLASS cl);
	virtual void* allocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl);
	virtual void deallocateRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl);
	virtual void preAllocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl);
	virtual void provideRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl);
	virtual void freeRuntimeBlocks();
	virtual void printStatistics(hkOstream* stream);
	virtual void calculateStatistics(hkMemoryStatistics& stats);
};

struct THavokMemoryListener : public hkLimitedMemoryListener
{
	virtual void cannotAllocate(hkMemory* mem, unsigned int size);
	virtual void allocationFailure(hkMemory* mem, unsigned int size);

	void (*m_pLowMemCallback)();
};

struct TErrorHandler : public hkDefaultError
{
	TErrorHandler();
	virtual int message(hkError::Message msg, int id, const char* description, const char* file, int line);
};

struct TPhysicsMemoryStats
{
	unsigned int nUsedBytes;
	unsigned int nFreeBytes;
	unsigned int nLargestBlockBytes;
	unsigned int nBytesPerCat[16];
	unsigned int nNumCategories;
	unsigned int nFixedMemSizeBytes;
	const char* aCategoryNames[16];

	TPhysicsMemoryStats() { for (unsigned int i = 0; i < 16; i++) nBytesPerCat[i] = 0; } // havoksystem.h:21
};

extern int g_nFinalPoolSizeMB;
extern void* g_pHavokStack;
extern void* g_pHavokFixedMem;
extern THavokMemoryManager* g_pHavokMemoryManager;
extern hkFixedMemoryBlockServer* g_pHavokMemoryBlockServer;
extern hkThreadMemory* g_pHavokThreadMemory;
extern THavokMemoryListener* g_pHavokLowMemoryListener;

void* HavokSystemMallocOverride(int size, int align);
void HavokSystemFreeOverride(void* p);
void CheckMemoryHealth();
void HavokOutput(const char* str, void* vargs);
void SetLowMemoryCallback(void (*callback)());
void OnMapUnload();
void InitializeBaseSystem();
unsigned int GetTotalMemInUse();
void GetFixedMemoryStats(TPhysicsMemoryStats& memStats, bool bLog);
void ReleaseBaseSystem();
void DebugDisplayCoordSystem(const hkMatrix3& coordsys, const hkVector4& pos);
void DebugOutput(const char* str, void* vargs);
void SetAllocationMark(int eMark);
void ClearAllocationMark();
}

#endif
