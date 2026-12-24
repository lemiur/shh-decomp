// flags: /O2 /Ob2
#include "StdMemory.h"
#include "StdAssert.h"
#include "StdCrcPathList.h"
#include "StdMem_CallstackHelper.h"
#include "StdMem_Track.h"
#include "StdMem_util.h"
#include "StdSimple.h"
#include "StdThreadMgr.h"
#include "../StdOS/PC/StdMemoryPC.h"
#include "../StdOS/StdThreading.h"
#include <stdio.h>
#include <string.h>
#include "StdTrivialMemoryPool.h"
unsigned int g_DefaultAlignment;
static unsigned int s_lowHeapBound; struct TRefinementTracker; static TRefinementTracker* s_pTracker;
static bool bIgnoreOutOfMemory;
static bool bAssertOnFreeingMemoryFromOtherHeap;
static unsigned int s_baseMemorySize;
static unsigned int s_highHeapBound;
int g_memoryFreeState = 0; // GLOBAL: SHH 0x11a65180
unsigned int g_memoryFreePtr = 0; // GLOBAL: SHH 0x11a65184
unsigned int g_memoryPeakAllocation = 0; // GLOBAL: SHH 0x11a65188
unsigned int g_memoryPeakAllocation_Physical = 0;
bool g_bAllocatingLevelHeap = false;
static bool s_bAllocatingFromLevelHeap = false; // GLOBAL: SHH 0x11a65191
int g_memAllocForTimers = 0;
static bool s_bUseDualHeapScheme = true; // GLOBAL: SHH 0x118e22c0
TStdMem_CallstackHelper TStdMem_CallstackHelper::s_instance;
int g_memFreeForTimers = 0;
int g_memBytesLoaded = 0;
int g_memAtomsLoaded = 0;
void TPersistentDataPrim::DebugLog(const char* pszDebug, const char* pszFile, int nLine) // FUNCTION: SHH 0x100fcd20
{
	Trace(TErrorString("%s - file: %s, line: %d", pszDebug, pszFile, nLine));
}
void TPersistentDataPrim::VerifyReady(int nUseCount, void* pPersistentData, const char* pszFile, int nLine) // FUNCTION: SHH 0x100fcda0
{
	ASSERTMSG(nUseCount && pPersistentData, TErrorString("Failed to verify persistent data - file: %s, line: %d", pszFile, nLine));
}
int g_memBytesLoaded_2 = 0; int g_memAtomsLoaded_2 = 0;
int g_memAllocs = 0;
int g_memFrees = 0;


// Memory accounting state of one thread: the current category, which all its new memory is counted under, the
// stack of earlier categories, and the refinement number (which resource is being loaded).
struct TThreadMemCategoryStat
{
	TThreadMemCategoryStat* pNext;
	TMemoryCategory* MemCategoryStack[64];
	TMemoryCategory* pMemCategoryCur;
	TMemoryCategory* pMemHidden;
	TMemoryCategory* pMemStrings;
	TMemoryCategory* pMemIDStrings;
	TMemoryCategory* pQuickBackup;
	int nMemCategoryStack;
	int bytesDuringHidden;
	unsigned int markHidden;
	int ThreadId;
	int ThreadIndex;
	short refinement;
	short refinementSaved;
	short refinementBackup;
	short currentCategoryLocked;
	void Init(TMemoryCategory* pCategory);
};
// All memory accounting: up to 256 categories, the state of up to 8 threads, and the totals and peaks.
struct TMemCategoryStats
{
	TThreadMemCategoryStat ThreadMemStats[8];
	TThreadMemCategoryStat* pThreadMemStatList;
	TMemoryCategory* pMemCategoryTail;
	TMemoryCategory dMemCategory_Buffer[256];
	int nMemCategory_Buffer;
	unsigned int peakMemory;
	unsigned int curMemory;
	unsigned int curMemoryCount;
	unsigned int peakMemoryCount;
	int nSequence;
	int nDeletes;
	int nThreads;
	bool bTooManyThreads;
	TMemCategoryStats();
};
// Resets the record for a new thread, with pCategory as the current category.
inline void TThreadMemCategoryStat::Init(TMemoryCategory* pCategory) // FUNCTION: SHH 0x100fce50
{
	pMemCategoryCur = pCategory;
	pMemHidden = 0;
	pMemStrings = 0;
	pMemIDStrings = 0;
	pQuickBackup = 0;
	pNext = 0;
	MemCategoryStack[0] = pCategory;
	nMemCategoryStack = 1;
	markHidden = 0;
	bytesDuringHidden = 0;
	refinement = 0;
	currentCategoryLocked = 0;
	ThreadId = 0;
	ThreadIndex = -1;
}

TMemCategoryStats s_MemCategoryStats; // GLOBAL: SHH 0x11a651c8














float g_timeDiskSerialize = 0.0f;
TMemCategoryNode* pMemList = 0; // GLOBAL: SHH 0x11a651b8
// Starts with "Uncategorized" as the only category and with no known threads.
inline TMemCategoryStats::TMemCategoryStats() // FUNCTION: SHH 0x100fced0
{
	pThreadMemStatList = 0;
	TMemoryCategory* pCategory = dMemCategory_Buffer;
	pCategory->group = MEMORYGROUP_UNCATEGORIZED;
	pCategory->countAllocs = 0;
	pCategory->current = 0;
	pCategory->pNext = 0;
	pCategory->index = 0;
	StrCpy(pCategory->pName, "Uncategorized");
	StrCpy(pCategory->pDisplayName, "");

	pMemCategoryTail = pCategory;
	nMemCategory_Buffer = 1;
	peakMemory = 0;
	curMemory = 0;
	curMemoryCount = 0;
	peakMemoryCount = 0;
	nSequence = 0;
	nDeletes = 0;
	nThreads = 0;
	bTooManyThreads = false;

	for (int i = sizeof(ThreadMemStats) / sizeof(ThreadMemStats[0]); i-- != 0; )
		ThreadMemStats[i].Init(pCategory);













}





// Forgets the memory accounting state of a thread that has ended, so that its slot becomes free. The records
// after it move down one place and the list is linked again. Other thread events are ignored.
void ThreadNotifyCallback(const TThreadInfo& info, eThreadManagerNotifyType type) // FUNCTION: SHH 0x100fcfe0
{
	if (type == ThreadManager_NotifyThreadExit)
	{
		for (int i = 0; i < s_MemCategoryStats.nThreads; ++i)
		{
			if (s_MemCategoryStats.ThreadMemStats[i].ThreadId == (int)info.m_threadId)
			{
				for (int j = i; j < s_MemCategoryStats.nThreads - 1; ++j)
					s_MemCategoryStats.ThreadMemStats[j] = s_MemCategoryStats.ThreadMemStats[j + 1];

				s_MemCategoryStats.ThreadMemStats[s_MemCategoryStats.nThreads - 1].Init(s_MemCategoryStats.dMemCategory_Buffer);
				--s_MemCategoryStats.nThreads;
				s_MemCategoryStats.pThreadMemStatList = s_MemCategoryStats.ThreadMemStats;
				for (int j = 0; j < s_MemCategoryStats.nThreads; ++j)
				{
					if (j < s_MemCategoryStats.nThreads - 1)
						s_MemCategoryStats.ThreadMemStats[j].pNext = &s_MemCategoryStats.ThreadMemStats[j + 1];
					else
						s_MemCategoryStats.ThreadMemStats[j].pNext = 0;
				}
				return;
			}
		}
	}
}








// Returns the memory accounting state of the calling thread and creates it on first use. The record moves to
// the front of the list, so the next search is short. Returns null if 8 other threads are already known.
static TThreadMemCategoryStat* GetThreadMemCategoryStatsPtr() // FUNCTION: SHH 0x100fd170 static GetThreadMemCategoryStatsPtr
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	unsigned int ThreadId = Threading_GetCurrentThreadId();


	TThreadMemCategoryStat* pScan = s_MemCategoryStats.pThreadMemStatList;

	if (!pScan || pScan->ThreadId != ThreadId)
	{
		TThreadMemCategoryStat* pPrev = 0;
		unsigned int ThreadIndex = 0;

		while (pScan)
		{
			if (pScan->ThreadId == ThreadId)
			{

				if (pPrev)
				{
					pPrev->pNext = pScan->pNext;
					pScan->pNext = s_MemCategoryStats.pThreadMemStatList;
				}
				s_MemCategoryStats.pThreadMemStatList = pScan;

				return pScan;
			}

			pPrev = pScan;
			pScan = pScan->pNext;
			++ThreadIndex;
		}

		if (s_MemCategoryStats.nThreads >= sizeof(s_MemCategoryStats.ThreadMemStats) / sizeof(s_MemCategoryStats.ThreadMemStats[0]))
		{


			pScan = 0;
		}
		else
		{

			pScan = &s_MemCategoryStats.ThreadMemStats[s_MemCategoryStats.nThreads];
			pScan->Init(s_MemCategoryStats.dMemCategory_Buffer);
			pScan->ThreadId = ThreadId;
			pScan->ThreadIndex = s_MemCategoryStats.nThreads;
			if (s_MemCategoryStats.pThreadMemStatList)
				pScan->pNext = s_MemCategoryStats.pThreadMemStatList;
			s_MemCategoryStats.pThreadMemStatList = pScan;
			++s_MemCategoryStats.nThreads;


			if (ThreadIndex == 0)
			{
				TThreadManager::RegisterNotifyCallback(ThreadNotifyCallback);
			}
		}
	}


	return pScan;
}


// With true, counts the thread's new memory under "Strings" until the call with false, which restores the
// previous category. Only one earlier category is remembered, so the calls must not be nested.
void Mem_Cat_SetStrings(bool status) // FUNCTION: SHH 0x100fede0
{
	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	if (pThreadStats)
	{
		if (status)
		{
			if (!pThreadStats->pMemStrings)
			{
				Mem_PushCategory("Strings", MEMORYGROUP_PROGRAMMING);
				pThreadStats->pQuickBackup = 0;
				pThreadStats->pMemStrings = pThreadStats->pMemCategoryCur;
				Mem_PopCategory("Strings");
			}

			pThreadStats->pQuickBackup = pThreadStats->pMemCategoryCur;
			pThreadStats->pMemCategoryCur = pThreadStats->pMemStrings;
			pThreadStats->refinementSaved = pThreadStats->refinement;
			pThreadStats->refinement = 0;
		}
		else
		{
			pThreadStats->pMemCategoryCur = pThreadStats->pQuickBackup;
			pThreadStats->pQuickBackup = 0;
			pThreadStats->refinement = pThreadStats->refinementSaved;
		}
	}
}




// With true, counts the thread's new memory under "Strings(ID)" until the call with false, which restores the
// previous category. It shares the remembered category with Mem_Cat_SetStrings(), so the two must not be nested
// in each other.
void Mem_Cat_SetIdStrings(bool status) // FUNCTION: SHH 0x100feeb0
{
	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	if (pThreadStats)
	{
		if (status)
		{
			if (!pThreadStats->pMemIDStrings)
			{
				Mem_PushCategory("Strings(ID)", MEMORYGROUP_PROGRAMMING);
				pThreadStats->pQuickBackup = 0;
				pThreadStats->pMemIDStrings = pThreadStats->pMemCategoryCur;
				Mem_PopCategory("Strings(ID)");
			}

			pThreadStats->pQuickBackup = pThreadStats->pMemCategoryCur;
			pThreadStats->pMemCategoryCur = pThreadStats->pMemIDStrings;
			pThreadStats->refinementSaved = pThreadStats->refinement;
			pThreadStats->refinement = 0;
		}
		else
		{
			pThreadStats->pMemCategoryCur = pThreadStats->pQuickBackup;
			pThreadStats->pQuickBackup = 0;
			pThreadStats->refinement = pThreadStats->refinementSaved;
		}
	}
}























// Returns the budget group (art, audio, code and so on) of the category with this index. The index is not
// checked.
TMemoryGroup Mem_GetCategoryGroup(short CategoryIndex) // FUNCTION: SHH 0x100fd2d0
{
	return s_MemCategoryStats.dMemCategory_Buffer[CategoryIndex].group;
}


// Returns the name of the category with this index. The index is not checked.
const char* Mem_GetCategoryName(short CategoryIndex) // FUNCTION: SHH 0x100fd2f0
{
	return s_MemCategoryStats.dMemCategory_Buffer[CategoryIndex].pName;
}

// Returns the category that the calling thread's memory is now counted under, or "Uncategorized" if the thread
// could not be registered.
TMemoryCategory* Mem_GetCurrentCategory() // FUNCTION: SHH 0x100fd310
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();

	if (pThread)
		return pThread->pMemCategoryCur;

	return s_MemCategoryStats.dMemCategory_Buffer;


}

// Returns the calling thread's refinement number, which tells the memory of one loaded resource from that of
// another. 0 means none.
short Mem_GetCurrentRefinementCategory() // FUNCTION: SHH 0x100fd330
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();

	if (pThread)
		return pThread->refinement;

	return 0;
}
#include <stdlib.h>
static int s_numHeapTrackNodes = 0;
// FUNCTION: SHH 0x100fcc80 ??0MemHeapTracker@@QAE@XZ
// FUNCTION: SHH 0x100fedc0 ?IsInGlobalHeap@MemHeapTracker@@QAE_NPBX@Z

















// Makes a failed allocation return null instead of aborting the game. This is a simple switch, not a stack, so
// nested calls are not counted.
void Mem_PushIgnoreOutOfMemory() // FUNCTION: SHH 0x100fd880
{
	bIgnoreOutOfMemory = true;
}


// Makes a failed allocation abort the game again.
void Mem_PopIgnoreOutOfMemory() // FUNCTION: SHH 0x100fd890
{
	bIgnoreOutOfMemory = false;
}


// Sets a flag that nothing reads, so it has no effect.
void Mem_PushAssertOnFreeingMemoryFromOtherHeap() // FUNCTION: SHH 0x100fd8a0
{
	bAssertOnFreeingMemoryFromOtherHeap = true;
}


// Clears a flag that nothing reads, so it has no effect.
void Mem_PopAssertOnFreeingMemoryFromOtherHeap() // FUNCTION: SHH 0x100fd8b0
{
	bAssertOnFreeingMemoryFromOtherHeap = false;
}

// Starts the level part of the heap: memory allocated from now on counts as level memory, and everything that
// is already allocated as global.
void Mem_ActivateLevelHeap() // FUNCTION: SHH 0x100fefd0
{
	s_bAllocatingFromLevelHeap = true;
	g_MemHeapTracker.ActivateLevelHeap();
}



// Returns true if new memory now counts as level memory. Without the split into global and level memory this is
// always true.
bool Mem_IsInLevelHeap() // FUNCTION: SHH 0x100fd8c0
{
	bool bLevelHeap = true;
	if (s_bUseDualHeapScheme)
		bLevelHeap = s_bAllocatingFromLevelHeap;
	return bLevelHeap;



}


// Stores the limits of the heap. Nothing reads them.
void Mem_SetHeapBounds(unsigned int lowHeapBound, unsigned int highHeapBound) // FUNCTION: SHH 0x100fd8e0
{
	s_lowHeapBound = lowHeapBound;
	s_highHeapBound = highHeapBound;
}

// Frees the shared list of file paths, except for the parts that are in the global heap. The argument is
// ignored.
void Mem_ForceMemoryCleanup(bool disableMemoryRelease) // FUNCTION: SHH 0x100fd900
{
	IStandard->base.GetPathList()->CleanUp();
}

// Logs the category stack of every known thread, newest entry first. The category that is current now is not on
// the stack, so it is missing from the list.
void Mem_LogCategoryStack() // FUNCTION: SHH 0x100fd920
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	char buffer[512];
	TThreadMemCategoryStat* pThread = s_MemCategoryStats.pThreadMemStatList;
	while (pThread)
	{
		{
			sprintf(buffer, "BEGIN CATEGORY STACK, Thread #%d (Id:0x%x)", pThread->ThreadIndex, pThread->ThreadId);
			TErrorString message(buffer);
			Log(message);
		}
		for (int i = pThread->nMemCategoryStack; i != 0; )
			Log(TErrorString("  %s", pThread->MemCategoryStack[--i]->pName));
		{
			sprintf(buffer, "END CATEGORY STACK, Thread #%d (Id:0x%x)", pThread->ThreadIndex, pThread->ThreadId);
			TErrorString message(buffer);
			Log(message);
		}
		pThread = pThread->pNext;
	}
}
void Mem_SetArtificialCategory(const char* pBuffer, const char* pDisplayMessage, TMemoryGroup group, unsigned int currentByteTotal, int allocCount) // FUNCTION: SHH 0x100fdbe0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	TMemoryCategory* pCategory;
	for (pCategory = s_MemCategoryStats.dMemCategory_Buffer; pCategory; pCategory = pCategory->pNext)
	{
		if (group == pCategory->group && pCategory->pDisplayName[0] && StrCmp(pCategory->pName, pBuffer) == 0)
		{










			// R36: Updating an existing artificial category leaves its allocation count intact.
			pCategory->current = currentByteTotal;
			ASSERT(StrLen(pDisplayMessage) < 64);
			StrCpy(pCategory->pDisplayName, pDisplayMessage);
			return;
		}
	}
	pCategory = &s_MemCategoryStats.dMemCategory_Buffer[s_MemCategoryStats.nMemCategory_Buffer];
	pCategory->group = group;
	pCategory->current = currentByteTotal;
	pCategory->countAllocs = allocCount;
	pCategory->index = s_MemCategoryStats.nMemCategory_Buffer;
	pCategory->systemAlloc_bytes = pCategory->systemAlloc_count = 0;
	ASSERT(StrLen(pBuffer) < 64);
	ASSERT(StrLen(pDisplayMessage) < 64);
	StrCpy(pCategory->pName, pBuffer);
	StrCpy(pCategory->pDisplayName, pDisplayMessage);
	pCategory->pNext = 0;
	++s_MemCategoryStats.nMemCategory_Buffer;
	s_MemCategoryStats.pMemCategoryTail->pNext = pCategory;
	s_MemCategoryStats.pMemCategoryTail = pCategory;
}

// Returns the category with this name and group, and creates it if needed. Logs an error and returns null when
// all 256 categories are in use.
static TMemoryCategory* Mem_FindAMemoryCategory(const char* pBuffer, TMemoryGroup group) // FUNCTION: SHH 0x100fde10 static Mem_FindAMemoryCategory
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	TMemoryCategory* pScan = s_MemCategoryStats.dMemCategory_Buffer;

	while (pScan)
	{
		if (group == pScan->group && StrCmp(pScan->pName, pBuffer) == 0)
			break;

		pScan = pScan->pNext;
	}

	if (!pScan)
	{
		if (s_MemCategoryStats.nMemCategory_Buffer >= sizeof(s_MemCategoryStats.dMemCategory_Buffer) / sizeof(s_MemCategoryStats.dMemCategory_Buffer[0]))
		{
			Log(TErrorString("You are over the memory category limit of %d by %s", sizeof(s_MemCategoryStats.dMemCategory_Buffer) / sizeof(s_MemCategoryStats.dMemCategory_Buffer[0]), pBuffer));
			Mem_LogCategoryStack();
			ASSERTMSG(0, TErrorString("You are over the memory category limit of %d by %s", sizeof(s_MemCategoryStats.dMemCategory_Buffer) / sizeof(s_MemCategoryStats.dMemCategory_Buffer[0]), pBuffer));
			return 0;
		}

		pScan = &s_MemCategoryStats.dMemCategory_Buffer[s_MemCategoryStats.nMemCategory_Buffer++];
		pScan->group = group;
		pScan->current = 0;
		pScan->countAllocs = 0;
		pScan->index = s_MemCategoryStats.nMemCategory_Buffer - 1;
		pScan->systemAlloc_count = 0; pScan->systemAlloc_bytes = 0;
		ASSERT(StrLen(pBuffer) < 64);
		StrCpy(pScan->pName, pBuffer);
		pScan->pNext = 0;

		s_MemCategoryStats.pMemCategoryTail->pNext = pScan;
		s_MemCategoryStats.pMemCategoryTail = pScan;
	}

	return pScan;
}

// Returns the number of entries on the calling thread's category stack; it starts at 1. Returns 0 if the thread
// could not be registered.
int Mem_GetThreadMemStackDepth() // FUNCTION: SHH 0x100fe040
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread)
		return pThread->nMemCategoryStack;
	return 0;


}


// Returns the budget group that the calling thread's memory is now counted under, or the uncategorized group if
// there is none.
TMemoryGroup Mem_GetCategory() // FUNCTION: SHH 0x100fe060
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread && pThread->pMemCategoryCur)
		return pThread->pMemCategoryCur->group;
	return MEMORYGROUP_UNCATEGORIZED;
}
void Mem_PushCategory(const char* pBuffer, TMemoryGroup group) // FUNCTION: SHH 0x100fe090
{
	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	if (!pThreadStats || pThreadStats->currentCategoryLocked > 0)
		return;

	if (pThreadStats->nMemCategoryStack >= 64)
	{
		Log(TErrorString("Thread %d: Memory category stack overflow by %s", pThreadStats->ThreadIndex, pBuffer));
		Mem_LogCategoryStack();













		ASSERTMSG(0, TErrorString("Thread %d: Memory category stack overflow by %s", pThreadStats->ThreadIndex, pBuffer));
		++pThreadStats->currentCategoryLocked;
		return;
	}

	pThreadStats->MemCategoryStack[pThreadStats->nMemCategoryStack++] = pThreadStats->pMemCategoryCur;
	pThreadStats->pMemCategoryCur = Mem_FindAMemoryCategory(pBuffer, group);
	if (group >= MEMORYGROUP_PROGRAMMING)
	{
		pThreadStats->refinementBackup = pThreadStats->refinement;
		pThreadStats->refinement = 0;
	}
}
















// Ends the thread's current memory category and goes back to the one before it. pBuffer must be the name given
// to the matching push: a wrong name or an empty stack is logged and asserted, and changes nothing. While
// categories are locked, a wrong name only lowers the stack.
void Mem_PopCategory(const char* pBuffer) // FUNCTION: SHH 0x100fe230
{
	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	if (!pThreadStats)
		return;

	if (pThreadStats->nMemCategoryStack <= 0)
	{
		Log(TErrorString("Memory category stack underflow by %s", pBuffer));
		Mem_LogCategoryStack();







		ASSERTMSG(0, TErrorString("Memory category stack underflow by %s", pBuffer));
		return;
	}
	TMemoryCategory* pCategory = pThreadStats->pMemCategoryCur;
	if (strcmp(pCategory->pName, pBuffer) != 0)
	{
		if (pThreadStats->currentCategoryLocked > 0)
		{
			--pThreadStats->nMemCategoryStack;
			return;
		}
		Log(TErrorString("Memory category push/pop mismatch push=%s, pop=%s", pCategory->pName, pBuffer));
		Mem_LogCategoryStack();

		ASSERTMSG(0, TErrorString("Memory category push/pop mismatch push=%s, pop=%s", pThreadStats->pMemCategoryCur->pName, pBuffer));
		return;
	}

	if (pCategory->group >= MEMORYGROUP_PROGRAMMING)
		pThreadStats->refinement = pThreadStats->refinementBackup;
	pThreadStats->pMemCategoryCur = pThreadStats->MemCategoryStack[--pThreadStats->nMemCategoryStack];





	ASSERTMSG(pThreadStats->pMemCategoryCur, "Popping memory stack, NULL result!");
}





























// Does nothing. Hidden categories are not available in this build.
void Mem_BeginHiddenCategory(const char* pBuffer) // FUNCTION: SHH 0x100fe530
{










}


// Does nothing, like Mem_BeginHiddenCategory().
void Mem_EndHiddenCategory() // FUNCTION: SHH 0x100fe540
{



















}



































































// Does nothing. The console commands that list memory call it, but this build has no such report.
void Mem_LogCategory(const TMemoryCategory* pCat, bool bShowStacks) // FUNCTION: SHH 0x100fe550
{



























}

// Does nothing. The memory console command calls it for the group named in its argument; nothing is logged.
void Mem_LogGroup(TMemoryGroup group, const char* pDisplayName) // FUNCTION: SHH 0x100fe560
{









































}















// Does nothing; no allocations are logged.
void Mem_LogSequenceGroup(int seqNumber) // FUNCTION: SHH 0x100fe570
{













































































}

























const unsigned int MaxMemCategoryNum = 256;
// Sorts categories by group and, within a group, the largest first.
static int CompareCategories(const TMemoryCategory* pA, const TMemoryCategory* pB)
{
	if (pA->group < pB->group) return -1;
	if (pA->group > pB->group) return 1;
	if (pA->current == pB->current) return 0;
	return (pA->current > pB->current) ? -1 : 1;
}






























// Fills in a report on the memory in use: the totals, all categories sorted by group and size, and the sum for
// each group. The heap total includes the tracking header of every block; the sums per group do not add it.
void Mem_GetAllocationStats(MemReport& ReportInfo) // FUNCTION: SHH 0x100fe580
{
	ReportInfo.DebugBytesPerAlloc = sizeof(TMemCategoryNode);
	const TMemoryCategory* pCategory = s_MemCategoryStats.dMemCategory_Buffer;
	ReportInfo.TotalAllocations = 0;
	ReportInfo.TotalHeapInUse = 0;
	ReportInfo.NumCategories = 0;

	for (; pCategory; pCategory = pCategory->pNext)
	{
		ReportInfo.TotalHeapInUse += pCategory->current + pCategory->countAllocs * ReportInfo.DebugBytesPerAlloc;
		ReportInfo.TotalAllocations += pCategory->countAllocs;
	}

	ReportInfo.DebugBytesPerAlloc = sizeof(TMemCategoryNode); // R36: the original stores the per-allocation overhead a second time
	for (pCategory = s_MemCategoryStats.dMemCategory_Buffer; pCategory; pCategory = pCategory->pNext)
	{


		ASSERT(ReportInfo.NumCategories < MaxMemCategoryNum);
		ReportInfo.pCategory[ReportInfo.NumCategories++] = pCategory;
	}

	for (int i = 0; i < ReportInfo.NumCategories - 1; ++i)
	{
		for (int j = i + 1; j < ReportInfo.NumCategories; ++j)
		{
			const TMemoryCategory* pA = ReportInfo.pCategory[i];
			const TMemoryCategory* pB = ReportInfo.pCategory[j];
			if (CompareCategories(pA, pB) > 0)
			{
				ReportInfo.pCategory[i] = pB;
				ReportInfo.pCategory[j] = pA;
			}
		}
	}



	int group = MEMORYGROUP_MAX;
	while (group--)
	{
		ReportInfo.GroupStats[group].TotalAllocs = 0;
		ReportInfo.GroupStats[group].TotalBytes = 0;
		for (int i = 0; i < ReportInfo.NumCategories; ++i)
		{
			const TMemoryCategory* pCat = ReportInfo.pCategory[i];
			if (pCat->current && pCat->group == group)
			{
				ReportInfo.GroupStats[group].TotalAllocs += pCat->countAllocs;
				ReportInfo.GroupStats[group].TotalBytes += pCat->current;
			}
		}
	}


}










// Stores a size that only Mem_GetBaseMemory() returns.
void Mem_SetBaseMemory(unsigned int Size) // FUNCTION: SHH 0x100fe750
{
	s_baseMemorySize = Size;
}
// Returns the size stored by Mem_SetBaseMemory().
unsigned int Mem_GetBaseMemory() // FUNCTION: SHH 0x100fe760
{
	return s_baseMemorySize;
}

// The Xbox 360 debug build has both functions. On PC nothing calls them; retail keeps only the pointer's storage.
struct TRefinementTracker
{
	static bool Count(int _size, short refinement, short category, const char* pFile, int line)
	{
		s_pTracker->count++;
		s_pTracker->size += (_size + 15) & ~15;
		s_pTracker->category = category;
		return true;
	}
	static bool Output(int size, short refinement, short category, const char* pFile, int line)
	{
		char buffer[256];
		sprintf(buffer, "%s(%d) : ", pFile ? pFile : "<Unkown>", line);
		int len = StrLen(buffer);
		if (len < 70)
			MemSet(buffer + len, ' ', 70 - len);
		buffer[70] = 0;
		sprintf(buffer + StrLen(buffer), "%d bytes <%s>", size, G_GetMemoryGroupName(static_cast<TMemoryGroup>(category)));
		IStandard->base.pLog(buffer);
		return true;
	}
	TRefinementTracker() : count(0), size(0) {}

	int count;
	int size;
	int category;
};





// Sets the calling thread's refinement number. The resource manager gives each resource its own while loading,
// so that its memory can be reported separately.
void Mem_SetRefinementCategory(short index) // FUNCTION: SHH 0x100fe770
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread)
		pThread->refinement = index;



}

// Returns the calling thread's refinement number, or 0 if there is none.
short Mem_GetRefinementCategory() // FUNCTION: SHH 0x100fe790
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread)
		return pThread->refinement;
	return 0;


}

// Does nothing; no memory is logged.
void Mem_LogRefinementGroup(int seqNumber) // FUNCTION: SHH 0x100fe7b0
{



















}

// Locks the thread's category, so that pushes are ignored, or unlocks it. Locks are counted.
void Mem_LockCategory(bool status) // FUNCTION: SHH 0x100fe7c0
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread)
	{
		if (status)
			++pThread->currentCategoryLocked;
		else
			--pThread->currentCategoryLocked;
	}

}

// Returns the number of bytes in use now and the highest number so far.
void Mem_QueryTotal(unsigned int* pCurrent, unsigned int* pPeak) // FUNCTION: SHH 0x100fe7f0
{
	*pCurrent = s_MemCategoryStats.curMemory;
	*pPeak = s_MemCategoryStats.peakMemory;
}

// Returns the number of blocks in use now and the highest number so far.
void Mem_QueryCount(unsigned int* pCurrent, unsigned int* pPeak) // FUNCTION: SHH 0x100fe810
{
	*pCurrent = s_MemCategoryStats.curMemoryCount;
	*pPeak = s_MemCategoryStats.peakMemoryCount;
}

// Returns how many blocks have been allocated and how many have been freed since the start.
void Mem_QueryAllocations(unsigned int* pNews, unsigned int* pDeletes) // FUNCTION: SHH 0x100fe830
{
	*pNews = s_MemCategoryStats.nSequence;
	*pDeletes = s_MemCategoryStats.nDeletes;
}

// Lists the earlier categories on the thread's stack, newest first. The current one is not included.
bool G_GetMemoryStack(const char** dDesc, int& count, int maxCount) // FUNCTION: SHH 0x100fe850
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	count = 0;
	if (!pThread->pMemCategoryCur)
		return false;

	for (int i = pThread->nMemCategoryStack; i != 0; )
	{
		dDesc[count++] = pThread->MemCategoryStack[--i]->pName;
		if (count >= maxCount)
			break;
	}

	return true;




}



// Allocates ordinary memory with 16-byte alignment. There is no special physical memory in this version: the
// type, file and line are ignored.
void* Mem_PhysicalMem_Allocate(int size, char* pFile, int line, EPhysicalMemoryType type) // FUNCTION: SHH 0x100ff820
{
	return __Mem_Allocate(size, 16, "Unknown", 0);






}



// Does nothing. Memory cannot be write-protected here.
void Mem_PhysicalMem_Protect(int size, void* pData) // FUNCTION: SHH 0x100fe8c0
{
}

// Frees a block from Mem_PhysicalMem_Allocate().
void Mem_PhysicalMem_Free(void* pData) // FUNCTION: SHH 0x100feff0
{
	Mem_Free(pData);
}



















// Returns the name of a budget group in angle brackets, or "?" for an unknown value.
inline const char* G_GetMemoryGroupName(TMemoryGroup group) // FUNCTION: SHH 0x100fcbd0
{
	switch (group)
	{
	case MEMORYGROUP_ENVIRONMENT_ART: return "<EnvironmentArt>";
	case MEMORYGROUP_CHARACTER_ART: return "<CharacterArt>";
	case MEMORYGROUP_SCRIPT_ANIMATION: return "<Script/Animation>";
	case MEMORYGROUP_LEVEL_DESIGN: return "<LevelDesign>";
	case MEMORYGROUP_CINEMATIC: return "<Cinematic>";
	case MEMORYGROUP_FX_UI: return "<FX/UI>";
	case MEMORYGROUP_AUDIO: return "<Audio>";
	case MEMORYGROUP_PROGRAMMING: return "<Code>";
	case MEMORYGROUP_RENDERER_SYSTEM: return "<RendererSystem>";
	case MEMORYGROUP_FIXED_OVERHEAD: return "<FixedOverhead>";
	case MEMORYGROUP_UNCATEGORIZED: return "<Uncategorized>";
	default: return "?";
	}
}
// Runs at the first allocation: selects the low-fragmentation heap and sets the default alignment to 16.
void Mem_DebugInit() // FUNCTION: SHH 0x100fd350
{
	TStdOSMemory::SetHeapFeatures(TStdOSMemory::LowFragmentationHeap, true);
	g_DefaultAlignment = 16;
}
// Turns on the split into global and level memory. New memory counts as global at first.
void Mem_EnableDualHeapScheme() // FUNCTION: SHH 0x100fd370
{
	s_bAllocatingFromLevelHeap = false;
	s_bUseDualHeapScheme = true;
}
// Does nothing; the heap is not checked.
void Mem_Verify(const char*, int) {} // FUNCTION: SHH 0x100fd5e0
void Mem_Verify_Ext(const char*, int, const char*, int) {} // FUNCTION: SHH 0x100fd5f0
void Mem_SetTrackMemoryState(bool, bool) {} // FUNCTION: SHH 0x100fd600
void Mem_LogMemory(int) {} // FUNCTION: SHH 0x100fd610
void Mem_LogFragReport(TFragReport&) {} // FUNCTION: SHH 0x100fd620
void LogMemoryLeaks(int) {} // FUNCTION: SHH 0x100fd630
void Mem_ReportAndClearLevelHeapAllocations() {} // FUNCTION: SHH 0x100fd640
// Returns the first category of the linked list. count receives the tracking bytes per block, always 20.
const TMemoryCategory* Mem_QueryCategory(int& count) // FUNCTION: SHH 0x100fd830
{
	const int visibleCategoryCount = 20;
	count = visibleCategoryCount;
	return s_MemCategoryStats.dMemCategory_Buffer;
}
// Returns the category that the thread's memory is now counted under, or null if it is not registered.
const TMemoryCategory* Mem_QueryCurrentCategory() // FUNCTION: SHH 0x100fd850
{
	TThreadMemCategoryStat* pThread = GetThreadMemCategoryStatsPtr();
	if (pThread)
		return pThread->pMemCategoryCur;
	return 0;
}
// Always returns false: the file and line of an allocation are not recorded.
bool Mem_GetMemoryAllocInfo(void*, char*&, int&) // FUNCTION: SHH 0x100fd870
{
	return false;
}
// Counterpart of the operator new that takes a file and a line. The two are ignored.
void operator delete(void* pMem, const char*, int) // FUNCTION: SHH 0x100feda0
{
	Mem_Free(pMem);
}
// Sends every ordinary delete to Mem_Free().
void operator delete(void* pMem) // FUNCTION: SHH 0x100fedb0
{
	Mem_Free(pMem);
}
// FUNCTION: SHH 0x100fcc90 ?Trace@@YAXABVTErrorString@@@Z







// This PC build disables the optional tracking reports.
// Returns the size that was requested for a block, or 0 for null. Not valid for blocks from a memory pool.
unsigned int Mem_GetAllocationSize(void* pData) // FUNCTION: SHH 0x100fd5d0
{
	if (!pData)
		return 0;
	return (static_cast<TMemCategoryNode*>(pData) - 1)->size;
}
// Calls cbfn for each block with a refinement number in the range, until it returns false.
void Mem_QueryRefinementCategory(short minIndex, short maxIndex, bool (*cbfn)(int, short, short)) // FUNCTION: SHH 0x100fd650
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	for (TMemCategoryNode* pNode = pMemList; pNode; pNode = pNode->pNext)
	{
		if (pNode->refinementCategory >= minIndex && pNode->refinementCategory <= maxIndex)
		{
			TMemoryGroup group = s_MemCategoryStats.dMemCategory_Buffer[pNode->memoryCategory].group;
			if (!cbfn(pNode->size + pNode->padding, pNode->refinementCategory, group))
				return;
		}
	}
	StdSystemMemTracker::QueryRefinementCategory(minIndex, maxIndex, cbfn, 0);
}
// Like Mem_QueryRefinementCategory(), without system memory. File and line are always "?" and 0.
void Mem_QueryRefinementCategory_Extended(short minIndex, short maxIndex, bool (*cbfn)(int, short, short, const char*, int)) // FUNCTION: SHH 0x100fd740
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	for (TMemCategoryNode* pNode = pMemList; pNode; pNode = pNode->pNext)
	{
		if (pNode->refinementCategory >= minIndex && pNode->refinementCategory <= maxIndex)
		{
			TMemoryGroup group = s_MemCategoryStats.dMemCategory_Buffer[pNode->memoryCategory].group;
			if (!cbfn(pNode->size + pNode->padding, pNode->refinementCategory, group, "?", 0))
				return;
		}
	}
}

MemHeapTracker g_MemHeapTracker; // GLOBAL: SHH 0x11a6fb94
// Returns true if the data was allocated before the level heap started, so that it outlives the level.
bool Mem_DataIsInGlobalHeap(const void* ptr) // FUNCTION: SHH 0x100fef80
{
	if (!s_bUseDualHeapScheme)
		return false;
	if (!ptr || !s_bAllocatingFromLevelHeap)
		return true;
	return g_MemHeapTracker.IsInGlobalHeap(ptr);
}
// Frees the list of global memory ranges and the copy saved when the level heap started.
MemHeapTracker::~MemHeapTracker() // FUNCTION: SHH 0x100fe8d0
{
	TMemHeapTrackerNode* n = m_list;
	while (n)
	{
		TMemHeapTrackerNode* next = n->next;
		free(n);
		n = next;
	}
	if (m_savedList != m_list)
	{
		n = m_savedList;
		while (n)
		{
			TMemHeapTrackerNode* next = n->next;
			free(n);
			n = next;
		}
	}
	m_savedList = 0;
	m_list = 0;
}
// Adds a freed block back to the global range that ends where the block starts.
void MemHeapTracker::RemoveAllocation(unsigned int start, unsigned int size) // FUNCTION: SHH 0x100ff240
{
	TMemHeapTrackerNode* prev = 0;
	TMemHeapTrackerNode* node = GetPersistentNode(start, size, &prev);





















	ASSERTMSG(node == NULL, "Removing persistent allocation?");
	if (!prev)
		prev = m_list;
	if (prev)
	{
		TMemHeapTrackerNode* next = prev->next;
		if (prev->end == start)
			prev->end += size;
		if (next && prev->end == next->start)
		{
			static char szBuf[100];
			sprintf(szBuf, "Joining two heap track nodes. Now %i total nodes\n", --s_numHeapTrackNodes);
			IStandard->base.pLog(szBuf);
			prev->end = next->end;
			prev->next = next->next;
			free(next);
		}
	}
}
// Returns the global range that overlaps the block, or null. pPrev receives the range before it.
MemHeapTracker::TMemHeapTrackerNode* MemHeapTracker::GetPersistentNode(unsigned int start, unsigned int size, TMemHeapTrackerNode** pPrev) // FUNCTION: SHH 0x100fe940
{
	unsigned int end = start + size;
	TMemHeapTrackerNode* n = m_list;
	TMemHeapTrackerNode* prev = 0;
	while (n)
	{

















		ASSERTMSG(n->start < n->end, "");
		if (prev)
		{
			ASSERTMSG(prev->end < n->start, "");
		}
		if ((start > n->start && start < n->end) ||
			(end > n->start && end < n->end) ||
			(start < n->start && end > n->end))
			break;
		if (end < n->start)
		{
			n = 0;
			break;
		}
		prev = n;
		n = n->next;
	}
	if (pPrev)
		*pPrev = prev;
	return n;
}
// Saves the global ranges at the start of the level heap. May be called only once.
void MemHeapTracker::ActivateLevelHeap() // FUNCTION: SHH 0x100feb10
{



	ASSERTMSG(!m_savedList, "MemHeapTracker::ActivateLevelHeap called more than once.");
	if (!m_savedList)
	{
		m_savedList = m_list;
		TMemHeapTrackerNode* src = m_list;
		if (src)
		{
			TMemHeapTrackerNode* dst = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
			m_list = dst;
			*dst = *src;
			src = src->next;
			while (src)
			{
				dst->next = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
				dst = dst->next;
				*dst = *src;
				src = src->next;
			}
		}
	}
}
// Restores the global ranges as they were when the level heap started, for the next level.
void MemHeapTracker::ResetLevelHeap() // FUNCTION: SHH 0x100fec50
{



	ASSERTMSG(m_savedList, "MemHeapTracker::ResetLevelHeap called without a stored list");
	for (TMemHeapTrackerNode* n = m_list; n; n = m_list)
	{
		m_list = n->next;
		free(n);
	}
	TMemHeapTrackerNode* src = m_savedList;
	if (src)
	{
		TMemHeapTrackerNode* dst = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
		m_list = dst;
		*dst = *src;
		src = src->next;
		while (src)
		{
			dst->next = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
			dst = dst->next;
			*dst = *src;
			src = src->next;
		}
	}
}
// Before the level heap starts, adds the block to the global ranges; after that, cuts it out of them.
void MemHeapTracker::AddAllocation(unsigned int start, unsigned int size) // FUNCTION: SHH 0x100ff000
{
	unsigned int end = start + size;
	if (!s_bUseDualHeapScheme || s_bAllocatingFromLevelHeap)
	{
		TMemHeapTrackerNode* n = GetPersistentNode(start, size, 0);
		if (n)
		{
			if (start < n->start && end < n->end)
			{
				n->start = end;
			}
			else if (start > n->start && end < n->end)
			{
				TMemHeapTrackerNode* newNode = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
				newNode->start = end;
				newNode->end = n->end;
				newNode->next = n->next;
				++s_numHeapTrackNodes;
				n->end = start;
				n->next = newNode;
			}
			else if (start > n->start && end > n->end)
			{
				n->end = start;
			}
		}
		return;
	}

	if (!m_list)
	{
		m_list = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
		++s_numHeapTrackNodes;
		m_list->start = start;
		m_list->end = end;
		m_list->next = 0;
		return;
	}

	if (end + 0x200 < m_list->start)
	{
		TMemHeapTrackerNode* newNode = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
		++s_numHeapTrackNodes;
		newNode->start = start;
		newNode->end = end;
		newNode->next = m_list;
		m_list = newNode;
		return;
	}

	for (TMemHeapTrackerNode* n = m_list; n; n = n->next)
	{
		if (start > n->start && end < n->end)
			return;
		TMemHeapTrackerNode* next = n->next;
		if ((start < n->start && end > n->end) ||
			(start > n->start - 0x200 && start < n->end + 0x200) ||
			(end > n->start - 0x200 && end < n->end + 0x200))
		{
			n->start = (start < n->start) ? start : n->start;
			n->end = (end > n->end) ? end : n->end;
			if (next && next->start < n->end)
			{
				n->end = (next->end > n->end) ? next->end : n->end;
				n->next = next->next;
				free(next);
				--s_numHeapTrackNodes;
			}
			return;
		}
		if (!next || end + 0x200 < next->start)
		{
			TMemHeapTrackerNode* newNode = static_cast<TMemHeapTrackerNode*>(malloc(sizeof(TMemHeapTrackerNode)));
			++s_numHeapTrackNodes;
			newNode->start = start;
			newNode->end = end;
			newNode->next = next;
			n->next = newNode;
			return;
		}
	}
}

// Frees a block and updates the statistics, or returns it to its pool if the pool allows that. Ignores null.
void Mem_Free(void* pData) // FUNCTION: SHH 0x100fd390
{
	if (!pData)
		return;

	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	TTrivialMemoryPool* pOwningPool = 0;
	if (TTrivialMemoryPool::IsAllocationManaged(reinterpret_cast<unsigned int>(pData), &pOwningPool))
	{
		if (pOwningPool)
			pOwningPool->FreeFromPool(pData);
		return;
	}

	TMemCategoryNode* pNode = static_cast<TMemCategoryNode*>(pData) - 1;
	if (!pNode)
		return;

	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	++*IStandard->base.m_memFrees;
	++*IStandard->base.m_memFreeForTimers;
	s_MemCategoryStats.dMemCategory_Buffer[pNode->memoryCategory].current -=
		pNode->size + pNode->padding + g_DefaultAlignment;
	--s_MemCategoryStats.dMemCategory_Buffer[pNode->memoryCategory].countAllocs;
	if (pThreadStats && pThreadStats->pMemHidden)
		pThreadStats->bytesDuringHidden -= pNode->size + pNode->padding + g_DefaultAlignment;

	--s_MemCategoryStats.curMemoryCount;
	s_MemCategoryStats.curMemory -= pNode->size + pNode->padding + g_DefaultAlignment;
	++s_MemCategoryStats.nDeletes;

	if (pNode->pPrev)
		pNode->pPrev->pNext = pNode->pNext;
	else
	{
		if (pNode != pMemList)
			Abort(TErrorString("Memory tracking node list corrupted! (Freeing a memory tracking node (size=%d, category=%s) without prev pointer, but it is not head of list!)",
				pNode->size, s_MemCategoryStats.dMemCategory_Buffer[pNode->memoryCategory].pName));
		pMemList = pNode->pNext;
	}
	if (pNode->pNext)
		pNode->pNext->pPrev = pNode->pPrev;

	void* pAllocation = reinterpret_cast<char*>(pNode) - pNode->misaligned;
	// This PC wrapper declares the read size as a pointer and forwards it as an integer.
	if (!TStdOSMemory::IsBadReadPtr(pAllocation, reinterpret_cast<unsigned char*>(16)))
		free(pAllocation);
}
// Allocates a tracked block, or one from the active memory pool. Size 0 gives null; a failure normally aborts.
void* __Mem_Allocate(unsigned int size, unsigned int alignment, const char* pFileSource, int lineSource) // FUNCTION: SHH 0x100ff3b0
{
	if (size == 0)
		return 0;

	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_MEMORYMANAGER));
	if (TTrivialMemoryPool::GetActiveMemoryPool())
	{
		void* pPoolAllocation = TTrivialMemoryPool::Allocate(size, alignment);
		if (pPoolAllocation)
			return pPoolAllocation;
	}

	unsigned int allocSize = size + alignment + sizeof(TMemCategoryNode) - 1;
	void* pAllocatedMem = malloc(allocSize);
	if (!pAllocatedMem)
	{
		if (bIgnoreOutOfMemory)
			return 0;

		MemReport report;
		char buffer[512];
		Mem_GetAllocationStats(report);
		sprintf(buffer, "-----------------------------------------\n");
		IStandard->base.pLog(buffer);
		sprintf(buffer, "*** OUT OF MEMORY: Mem Stats to follow ***\n");
		IStandard->base.pLog(buffer);
		sprintf(buffer, "-----------------------------------------\n");
		IStandard->base.pLog(buffer);
		for (int i = 0; i < MEMORYGROUP_MAX; ++i)
		{
			sprintf(buffer, "Category %d - %20s : Total Allocs [%8lu] - Totaling [%10lu] bytes.\n",
				i, G_GetMemoryGroupName(static_cast<TMemoryGroup>(i)),
				report.GroupStats[i].TotalAllocs, report.GroupStats[i].TotalBytes);
			IStandard->base.pLog(buffer);
		}
		sprintf(buffer, "Failed to allocate memory! Size=%d MB (%d bytes), MemSoFar=%d MB (File %s, line %d)",
			size >> 20, size, s_MemCategoryStats.curMemory >> 20, pFileSource, lineSource);
		IStandard->base.pAbort(buffer);
	}

	unsigned char* pAlignedPtr = reinterpret_cast<unsigned char*>(
		(reinterpret_cast<unsigned int>(pAllocatedMem) + sizeof(TMemCategoryNode) + alignment - 1)
		& ~(alignment - 1));
	TMemCategoryNode* pNode = reinterpret_cast<TMemCategoryNode*>(pAlignedPtr) - 1;
	pNode->misaligned = reinterpret_cast<char*>(pNode) - static_cast<char*>(pAllocatedMem);
	pNode->padding = alignment - 1;
	pNode->size = size;

	TThreadMemCategoryStat* pThreadStats = GetThreadMemCategoryStatsPtr();
	if (pThreadStats)
	{
		pNode->memoryCategory = pThreadStats->pMemCategoryCur->index;
		pNode->refinementCategory = pThreadStats->refinement;
	}
	else
	{
		pNode->memoryCategory = 0;
		pNode->refinementCategory = 0;
	}

	pNode->pPrev = 0;
	pNode->pNext = pMemList;
	pNode->bIsFromLevelHeap = s_bAllocatingFromLevelHeap != 0;
	if (pMemList)
		pMemList->pPrev = pNode;
	else
		Mem_DebugInit();
	pMemList = pNode;
	g_MemHeapTracker.AddAllocation(reinterpret_cast<unsigned int>(pAllocatedMem), allocSize);

	if (!g_bAllocatingLevelHeap)
	{
		if (pThreadStats)
		{
			++pThreadStats->pMemCategoryCur->countAllocs;
			pThreadStats->pMemCategoryCur->current += pNode->size + pNode->padding + g_DefaultAlignment;
			if (pThreadStats->pMemHidden)
				pThreadStats->bytesDuringHidden += pNode->size + pNode->padding + g_DefaultAlignment;
		}
		++s_MemCategoryStats.nSequence;
		++s_MemCategoryStats.curMemoryCount;
		s_MemCategoryStats.curMemory += pNode->size + pNode->padding + g_DefaultAlignment;
		if (s_MemCategoryStats.curMemoryCount > s_MemCategoryStats.peakMemoryCount)
			s_MemCategoryStats.peakMemoryCount = s_MemCategoryStats.curMemoryCount;
		if (s_MemCategoryStats.curMemory > s_MemCategoryStats.peakMemory)
			s_MemCategoryStats.peakMemory = s_MemCategoryStats.curMemory;

		const unsigned int totalMemory = s_MemCategoryStats.curMemory + g_memoryPeakAllocation_Physical;
		// R36: The original checks the peak again after updating it.
		g_memoryPeakAllocation = totalMemory > g_memoryPeakAllocation ? totalMemory : g_memoryPeakAllocation;
		if (s_MemCategoryStats.curMemory + g_memoryPeakAllocation_Physical > g_memoryPeakAllocation)
			g_memoryPeakAllocation = s_MemCategoryStats.curMemory + g_memoryPeakAllocation_Physical;

		++*IStandard->base.m_memAllocs;
		++*IStandard->base.m_memAllocForTimers;
	}
	return pAlignedPtr;
}
