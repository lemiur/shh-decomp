#include "HavokSystem.h"
#include "HavokFactory.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include <stdio.h>

// The log argument and its destruction share a source line at both sites. The macro name is inferred.
#define LOG_HAVOK_MESSAGE(buffer) { TErrorString output(buffer); Log(output); }

namespace physics
{
int g_nFinalPoolSizeMB;
void* g_pHavokStack;
void* g_pHavokFixedMem;
THavokMemoryManager* g_pHavokMemoryManager;
hkFixedMemoryBlockServer* g_pHavokMemoryBlockServer;
hkThreadMemory* g_pHavokThreadMemory;
THavokMemoryListener* g_pHavokLowMemoryListener;

enum { HAVOK_ALIGNMENT = 16, HAVOK_OUTPUT_BUFFER_SIZE = 2048 };
































void* HavokSystemMallocOverride(int size, int align) // FUNCTION: SHH 0x108b5550
{
	void* p;
	p = __Mem_Allocate(size, align, __FILE__, __LINE__);
	return p;
}


void HavokSystemFreeOverride(void* p) // FUNCTION: SHH 0x108b5580
{
	if (p)
		Mem_Free(p);
}
















































void* THavokMemoryManager::allocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f50
{
	ASSERT(0);
	return 0;
}

void THavokMemoryManager::deallocateRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6fa0
{
	ASSERT(0);
}

void THavokMemoryManager::preAllocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6ff0
{
	ASSERT(0);
}

void THavokMemoryManager::provideRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b7040
{
	ASSERT(0);
}

void THavokMemoryManager::freeRuntimeBlocks() // FUNCTION: SHH 0x108b7090
{
	ASSERT(0);
}

void THavokMemoryManager::printStatistics(hkOstream* stream) // FUNCTION: SHH 0x108b70e0
{
}

void THavokMemoryManager::calculateStatistics(hkMemoryStatistics& stats) // FUNCTION: SHH 0x108b70f0
{
}





void THavokMemoryManager::allocateChunkBatch(void** blocksOut, int nblocks, int nbytes) // FUNCTION: SHH 0x108b6e40
{
	for (int i = 0; i < nblocks; ++i)
		blocksOut[i] = HavokSystemMallocOverride(nbytes, HAVOK_ALIGNMENT);
}
void THavokMemoryManager::deallocateChunkBatch(void** blocks, int nblocks, int nbytes) // FUNCTION: SHH 0x108b6ea0
{
	for (int i = 0; i < nblocks; ++i) { void* p = blocks[i]; HavokSystemFreeOverride(p); }
}
void* THavokMemoryManager::allocateChunk(int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f00
{
	return HavokSystemMallocOverride(nbytes, HAVOK_ALIGNMENT);
}


void THavokMemoryManager::deallocateChunk(void* p, int nbytes, HK_MEMORY_CLASS cl) // FUNCTION: SHH 0x108b6f30
{
	HavokSystemFreeOverride(p);
}































void CheckMemoryHealth() // FUNCTION: SHH 0x108b55a0
{
}







void HavokOutput(const char* str, void* vargs) // FUNCTION: SHH 0x108b55b0
{
	char buffer[HAVOK_OUTPUT_BUFFER_SIZE];
	sprintf(buffer, "HAVOK: ");




	ASSERT(StrLen( buffer ) + StrLen( str ) < sizeof( buffer ));
	sprintf(buffer + StrLen(buffer), str, vargs);
	LOG_HAVOK_MESSAGE(buffer)
}

void SetLowMemoryCallback(void (*callback)()) // FUNCTION: SHH 0x108b56b0
{
	if (g_pHavokLowMemoryListener)
		g_pHavokLowMemoryListener->m_pLowMemCallback = callback;
}

void OnMapUnload() // FUNCTION: SHH 0x108b56d0
{
	if (g_pHavokThreadMemory)
		g_pHavokThreadMemory->releaseCachedMemory();
	if (g_pHavokMemoryManager)
		g_pHavokMemoryManager->optimize();
}








void InitializeBaseSystem() // STUB: SHH 0x108b5710 // The Havok thread-local and singleton helpers expand inline in the retail initialization path.
{
	Mem_PushCategory("Havok_System", MEMORYGROUP_PROGRAMMING);
	hkSystemMalloc = HavokSystemMallocOverride;
	hkSystemFree = HavokSystemFreeOverride;

	g_pHavokMemoryManager = factory::InstantiateHavokClass<THavokMemoryManager>();
	int maxNumElemsOnFreeList = 0;
	g_pHavokThreadMemory = factory::InstantiateHavokClass<hkThreadMemory>(g_pHavokMemoryManager, maxNumElemsOnFreeList);
	if (hkBaseSystem::init(g_pHavokMemoryManager, g_pHavokThreadMemory, HavokOutput, 0) == HK_FAILURE)
		Abort(TErrorString("Havok hkBaseSystem::init failed."));
	g_pHavokMemoryManager->removeReference();
	enum { HAVOK_STACK_SIZE = 768 * 1024 };
	g_pHavokStack = hkThreadMemory::getInstance().alignedAllocate(HAVOK_ALIGNMENT, HAVOK_STACK_SIZE, HK_MEMORY_CLASS_BASE);
	hkThreadMemory::getInstance().setStackArea(g_pHavokStack, HAVOK_STACK_SIZE);
	hkError::replaceInstance(factory::InstantiateHavokClass<TErrorHandler>());
	hkError::getInstance().setEnabled(0x2a2cde91, hkBool(false));
	hkError::getInstance().setEnabled(0x38f1276d, hkBool(false));
	ClearAllocationMark();
	Mem_PopCategory("Havok_System");
}
































































unsigned int GetTotalMemInUse() // FUNCTION: SHH 0x108b5930
{
	if (g_pHavokMemoryManager)
	{
		hkMemoryStatistics stats;
		MemSet(&stats, 0, sizeof(stats));
		g_pHavokMemoryManager->calculateStatistics(stats);
		return stats.m_used;
	}
	return 0;
}


















void GetFixedMemoryStats(TPhysicsMemoryStats& memStats, bool bLog) // FUNCTION: SHH 0x108b5980
{
	if (g_pHavokMemoryManager)
	{
		hkMemoryStatistics stats;
		MemSet(&stats, 0, sizeof(stats));
		g_pHavokMemoryManager->calculateStatistics(stats);
		if (bLog)
			Log(TString((char*)"Used: %d, Free %d, Largest Block: %d", stats.m_used, stats.m_totalAvailable, stats.m_largestBlock));
		memStats.nNumCategories = 0;
		memStats.nUsedBytes = stats.m_used;
		memStats.nFreeBytes = stats.m_totalAvailable;
		memStats.nLargestBlockBytes = stats.m_largestBlock;
		memStats.nFixedMemSizeBytes = g_nFinalPoolSizeMB * 1024 * 1024;
		memStats.nFreeBytes = 0; // The PC path clears both availability statistics after logging them.
		memStats.nLargestBlockBytes = 0;
	}
}















































































void ReleaseBaseSystem() // STUB: SHH 0x108b5ac0 // The Havok thread-local accessor expands inline before the two stack cleanup calls.
{
	hkThreadMemory::getInstance().setStackArea(0, 0);
	hkThreadMemory::getInstance().deallocate(g_pHavokStack);
	g_pHavokThreadMemory->removeReference();
	hkBaseSystem::quit();

	delete g_pHavokMemoryBlockServer;
	delete g_pHavokLowMemoryListener;
	operator delete(g_pHavokFixedMem);
	g_pHavokMemoryManager = 0;
	g_pHavokThreadMemory = 0;
	g_pHavokMemoryBlockServer = 0;
	g_pHavokLowMemoryListener = 0;
	g_pHavokFixedMem = 0;
	g_pHavokStack = 0;
}

























void DebugDisplayCoordSystem(const hkMatrix3& coordsys, const hkVector4& pos) // FUNCTION: SHH 0x108b5bd0
{
	hkVector4 right, up, dir;
	coordsys.getCols(right, up, dir);
	hkDebugDisplay::getInstance().displayArrow(pos, right, 0xffff0000, 0);
	hkDebugDisplay::getInstance().displayArrow(pos, up, 0xff008000, 0);
	hkDebugDisplay::getInstance().displayArrow(pos, dir, 0xff0000ff, 0); }



void DebugOutput(const char* str, void* vargs) // FUNCTION: SHH 0x108b5c50
{
	char buffer[HAVOK_OUTPUT_BUFFER_SIZE];
	sprintf(buffer, str, vargs);
	LOG_HAVOK_MESSAGE(buffer) }








void SetAllocationMark(int eMark) // FUNCTION: SHH 0x108b5ce0
{
}









void ClearAllocationMark() // FUNCTION: SHH 0x108b5cf0
{
}
















TErrorHandler::TErrorHandler() : hkDefaultError(DebugOutput, 0) {} // STUB: SHH 0x108b5d00 // The base call and vtable agree. The retail constructor has a larger stack frame.



int TErrorHandler::message(hkError::Message msg, int id, const char* description, const char* file, int line) // STUB: SHH 0x108b5d30 // The retail error handler uses a larger stack frame and a different message cleanup path.
{
	char hexId[12];
	hkString::sprintf(hexId, "0x%x", id);
	TString output((char*)"%s(%d): [%s] %s", file, line, hexId, description);
	if (msg == hkError::MESSAGE_WARNING)
		Warning(WARNING_Programming, output);
	else if (msg == hkError::MESSAGE_ASSERT || msg == hkError::MESSAGE_ERROR)
	{
		if (msg == hkError::MESSAGE_ASSERT)
		{















			ASSERTMSG(FALSE, output);
		}
		else
			Abort(output);
		return 1;
	}
	else
		hkDefaultError::message(msg, id, description, file, line);
	return 0;
}
}

// STUB: SHH 0x108b61c0 ?removeReference@hkMemory@@QAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6230 ?getCols@hkMatrix3@@QBEXAAVhkVector4@@00@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6320 ??0hkDefaultError@@QAE@P6AXPBDPAX@Z1@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6410 ?sectionBegin@hkError@@UAEXHPBD@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6420 ?sectionEnd@hkError@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6430 ?setEnabled@hkDefaultError@@UAEXHVhkBool@@@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6480 ?isEnabled@hkDefaultError@@UAE?AVhkBool@@H@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b64c0 ?enableAll@hkDefaultError@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b64e0 ?message@hkDefaultError@@UAEHW4Message@hkError@@HPBD1H@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6670 ?showMessage@hkDefaultError@@IAEXPBDH00HVhkBool@@@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b68e0 ?sectionBegin@hkDefaultError@@UAEXHPBD@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6910 ?sectionEnd@hkDefaultError@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6940 ??_EhkDefaultError@@UAEPAXI@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b69f0 ??1hkError@@UAE@XZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6a20 ??1?$hkPointerMap@HH@@QAE@XZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6a40 ??_EhkError@@UAEPAXI@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6a90 ??_ETErrorHandler@physics@@UAEPAXI@Z // The generated destructor depends on the inlined Havok default-error destructor and class delete.
// STUB: SHH 0x108b6b40 ??3?$hkSingleton@VhkError@@@@SAXPAX@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6b90 ??_E?$hkSingleton@VhkError@@@@UAEPAXI@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6be0 ?pushBack@?$hkArray@H@@QAEXABH@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6c50 ??$InstantiateHavokClass@UTHavokMemoryManager@physics@@@factory@physics@@YAPAUTHavokMemoryManager@1@XZ // The Havok memory class allocator expands to an indirect SDK allocation call.
// STUB: SHH 0x108b6cf0 ??3hkMemory@@SAXPAX@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d10 ?reservePagesFromSystemMemory@hkMemory@@UAEXH@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d20 ?garbageCollect@hkMemory@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d30 ?optimize@hkMemory@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d40 ?releaseUnusedPagesToSystemMemory@hkMemory@@UAEXXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d50 ?isDebugMemory@hkMemory@@UAE_NXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d60 ?setMemoryHardLimit@hkMemory@@UAEXI@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d70 ?getMemoryHardLimit@hkMemory@@UAEIXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d80 ?setMemorySoftLimit@hkMemory@@UAEXI@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6d90 ?getMemorySoftLimit@hkMemory@@UAEIXZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6da0 ?setLimitedMemoryListener@hkMemory@@UAEXPAVhkLimitedMemoryListener@@@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6db0 ?getLimitedMemoryListener@hkMemory@@UAEPAVhkLimitedMemoryListener@@XZ // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6dc0 ?hasMemoryAvailable@hkMemory@@UAE?AVhkBool@@I@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6de0 ?findBaseAddress@hkMemory@@UAEPAXPAXH@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6e00 ?lockBlock@hkMemory@@UAEXPAX@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6e10 ?unlockBlock@hkMemory@@UAEXPAX@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b6e20 ?walkMemory@hkMemory@@UAE?AW4hkResult@@P6AXPAXIVhkBool@@H0@Z0@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b7100 ??_ETHavokMemoryManager@physics@@UAEPAXI@Z // The generated destructor depends on the inlined Havok class delete helper.
// STUB: SHH 0x108b7140 ??$InstantiateHavokClass@VhkThreadMemory@@PAUTHavokMemoryManager@physics@@H@factory@physics@@YAPAVhkThreadMemory@@AAPAUTHavokMemoryManager@1@AAH@Z // The Havok thread-memory allocator expands to an indirect SDK allocation call.
// STUB: SHH 0x108b71e0 ??3hkThreadMemory@@SAXPAX@Z // Havok SDK routine at the prebuilt library boundary.
// STUB: SHH 0x108b7200 ??$InstantiateHavokClass@UTErrorHandler@physics@@@factory@physics@@YAPAUTErrorHandler@1@XZ // The Havok singleton allocator expands thread-local access and allocateChunk inline.
// STUB: SHH 0x108b72b0 ?releaseMemory@?$hkArray@H@@IAEXXZ // Havok SDK routine at the prebuilt library boundary.
