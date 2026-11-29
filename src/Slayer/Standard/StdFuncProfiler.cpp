#include "StdFuncProfiler.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdTimer.h"



















TFunctionProfilers::TFunctionProfilers(const TTimerManagerContext* pTimerMgr) // FUNCTION: SHH 0x10094eb0
{








}



TFunctionProfilers::~TFunctionProfilers() // FUNCTION: SHH 0x10094ec0
{






}



void TFunctionProfilers::AdvanceFrame() // FUNCTION: SHH 0x10094ed0
{






}




TFunctionProfiler::TFunctionProfiler() : m_active(false), m_frozen(false), m_beginMs(0), m_totalTime(0.0f), m_curFrame(0), m_maxTimedFrames(0), m_nextEntry(0) // FUNCTION: SHH 0x10094ee0
{
	m_cpuClocksPerMillisecondRcp = 1.0f / TTimerManager::GetCPUClocksPerMillisecond();
}



TFunctionProfiler::~TFunctionProfiler() // FUNCTION: SHH 0x10095070
{
	Stop(true);
}



void TFunctionProfiler::Start(int maxFrames) // FUNCTION: SHH 0x100950c0
{












}



void TFunctionProfiler::Stop(bool logOutput) // FUNCTION: SHH 0x100950d0
{
	if (!m_active)
		return;
	m_active = false;
	if (logOutput)
		Output();
}




void TFunctionProfiler::AdvanceFrame() // FUNCTION: SHH 0x10095100
{
	if (!m_active)
		return;
	++m_curFrame;
	m_totalFrameTime = 0.0f;
	m_frameStack = 0;
	if (m_maxTimedFrames != RunUntilShutdown && m_curFrame >= m_maxTimedFrames)
		Stop(true);
}



bool TFunctionProfiler::BeginTimer(int id) // FUNCTION: SHH 0x10095170
{
	if (m_frozen)
		return false;
	if (!m_active)
		return false;
	if (m_maxTimedFrames != RunUntilShutdown && m_curFrame >= m_maxTimedFrames)
		return false;
	ASSERT(m_nextEntry <= MaxTimerEntries);
	unsigned __int64 ticks;
	TEntry* pEnt = &m_entries[id];
	ASSERT(pEnt);
	ticks = TTimerManager::GetClocks();
	if (m_curFrame != pEnt->m_frame)
	{
		pEnt->m_frameCount = 0;
		pEnt->m_frameMs = 0.0f;
	}
	pEnt->m_mark = ticks;
	pEnt->m_frame = m_curFrame;
	++m_frameStack;
	return true;


}




void TFunctionProfiler::EndTimer(int uid) // FUNCTION: SHH 0x100952b0
{
	if (!m_active)
		return;
	if (m_maxTimedFrames != RunUntilShutdown && m_curFrame >= m_maxTimedFrames)
		return;

	ASSERT(uid >= 0 && uid < MaxTimerEntries);
	unsigned __int64 ticks;
	TEntry* pEnt = &m_entries[uid];
	ticks = TTimerManager::GetClocks();
	float elapsedMs;
	unsigned __int64 delta = ticks - pEnt->m_mark;
	elapsedMs = delta * m_cpuClocksPerMillisecondRcp;
	pEnt->m_ms += elapsedMs;
	pEnt->m_frameMs += elapsedMs;
	if (elapsedMs > pEnt->m_high)
		pEnt->m_high = elapsedMs;
	m_totalTime += pEnt->m_ms;
	++pEnt->m_count;
	++pEnt->m_frameCount;
	--m_frameStack;
	if (!m_frameStack)
		m_totalFrameTime += elapsedMs;


}



int TFunctionProfiler::Insert(const char* name) // FUNCTION: SHH 0x10095470
{
	int id = 0;
	if (!m_entryIDHash.Find(id, name))
	{
		id = m_nextEntry;
		m_entryIDHash.Insert(name, id);
		TEntry* pEnt = &m_entries[m_nextEntry++];
		StrCpy(pEnt->m_name, name);
	}
	return id;
}



bool TFunctionProfiler::BeginTimer(const char* name) // FUNCTION: SHH 0x10095500
{
	return BeginTimer(Insert(name));
}



void TFunctionProfiler::EndTimer(const char* name) // FUNCTION: SHH 0x10095530
{
	EndTimer(Insert(name));
}



int TFunctionProfiler::SortEntries_ByTotal(TFunctionProfiler::TEntry* const* p1, TFunctionProfiler::TEntry* const* p2) // FUNCTION: SHH 0x10095560
{
	if ((*p1)->m_count == 0)
		return 1;
	else if ((*p2)->m_count == 0)
		return -1;
	float fSecond;
	float fFirst = (*p1)->m_ms / (*p1)->m_count;
	fSecond = (*p2)->m_ms / (*p2)->m_count;
	if (fFirst > fSecond)
		return -1;
	else if (fFirst < fSecond)
		return 1;
	return 0;
}

int TFunctionProfiler::SortEntries_ByFrame(TFunctionProfiler::TEntry* const* p1, TFunctionProfiler::TEntry* const* p2) // FUNCTION: SHH 0x10095610
{
	if ((*p1)->m_frameCount == 0)
		return 1;
	else if ((*p2)->m_frameCount == 0)
		return -1;
	float fSecond;
	float fFirst = (*p1)->m_frameMs / (*p1)->m_frameCount;
	fSecond = (*p2)->m_frameMs / (*p2)->m_frameCount;
	if (fFirst > fSecond)
		return -1;
	else if (fFirst < fSecond)
		return 1;
	return 0;
}

void TFunctionProfiler::GetSortedList(TArray<TFunctionProfiler::TEntry *>& sortedList, bool frameSort) // FUNCTION: SHH 0x100956c0
{
	sortedList.SetAllocLength(m_nextEntry);
	for (int i = 0; i < m_nextEntry; ++i)
	{
		TEntry* pEnt = &m_entries[i];
		sortedList.Add(pEnt);
	}
	sortedList.Sort(frameSort ? SortEntries_ByFrame : SortEntries_ByTotal);
}



void TFunctionProfiler::Output() // FUNCTION: SHH 0x10095750
{
	if (m_totalTime > 0.0f)
	{
		TArray<TEntry*> sortedList;
		sortedList.SetAllocLength(m_nextEntry);
		GetSortedList(sortedList, false);
		Log("-------------------");
		Log(TString("FUNCTION PROFILER - Sorted by average ms and profiled for %d frames", m_curFrame));
		Log("-------------------");
		for (int i = 0; i < sortedList.Length(); ++i)
		{
			TEntry* pEnt = sortedList[i];
			if (pEnt->m_count)
			{
				float fMean = pEnt->m_ms / pEnt->m_count;
				float fPercentOfTotal = pEnt->m_ms * 100.0f / m_totalTime;
				int avgCalls = pEnt->m_count / m_curFrame;
				Log(TString("[%s] [avg ms=%8.3f] [calls=%d] [avg calls=%d] [total ms=%8.3f] [avg total=%4.1f%%]",
					pEnt->m_name, fMean, pEnt->m_count, avgCalls, pEnt->m_ms, fPercentOfTotal));
			}
		}
		Log("-------------------");
	}
}

// FUNCTION: SHH 0x10095dc0 ??1?$THashString@H$0GF@@@UAE@XZ

// FUNCTION: SHH 0x10095e80 ?Find@?$THashString@H$0GF@@@QBE_NAAHPBD@Z

// STUB: SHH 0x10095f40 ?Insert@?$THashString@H$0GF@@@QAEXPBDH@Z // THashString::Insert in the shared header stages node and exception cleanup temporaries differently.

// FUNCTION: SHH 0x10096140 ?HashKey@?$THashString@H$0GF@@@QBEIPBD@Z

// FUNCTION: SHH 0x10096210 ?Clear@?$THashString@H$0GF@@@QAEXXZ

// FUNCTION: SHH 0x10096360 ??1?$THashAllocator@H@@QAE@XZ

// STUB: SHH 0x100963c0 ?Allocate@?$THashAllocator@H@@QAEPAU?$THashNode@H@@XZ // The shared THashAllocator::Allocate body differs at the assertion and free-list update.

// FUNCTION: SHH 0x10096480 ?Free@?$THashAllocator@H@@QAEPAU?$THashNode@H@@PAU2@@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10096100 ??_G?$THashString@H$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10096a30 ??_E?$TArray@PAUTEntry@TFunctionProfiler@@@@UAEPAXI@Z

// STUB: SHH 0x10096500 ??1?$TArray@PAUTEntry@TFunctionProfiler@@@@UAE@XZ // The shared TArray destructor emits a different sequence for the buffer cleanup.
// FUNCTION: SHH 0x100965f0 ?OnHeapSwitch@?$TArray@PAUTEntry@TFunctionProfiler@@@@UAEXXZ
// STUB: SHH 0x10096630 ?OnHeapReset@?$TArray@PAUTEntry@TFunctionProfiler@@@@UAEXXZ // The shared OnHeapReset body emits a different sequence for the buffer cleanup.
// STUB: SHH 0x100966f0 ?Add@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEHABQAUTEntry@TFunctionProfiler@@@Z // The shared TArray::Add body stages the appended entry pointer differently.
// STUB: SHH 0x10096850 ?SetAllocLength@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXH@Z // The shared SetAllocLength body differs on the buffer allocation and copy path.
// FUNCTION: SHH 0x10096a00 ?Sort@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXP6AHPBQAUTEntry@TFunctionProfiler@@0@Z@Z
// FUNCTION: SHH 0x10096a70 ?At@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEAAPAUTEntry@TFunctionProfiler@@H@Z
// FUNCTION: SHH 0x10096b60 ?Erase@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXPAPAUTEntry@TFunctionProfiler@@0@Z
// FUNCTION: SHH 0x10096c40 ?Sort@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXHHP6AHPBQAUTEntry@TFunctionProfiler@@0@Z@Z

// FUNCTION: SHH 0x10096e10 ?Expand@?$TArray@PAUTEntry@TFunctionProfiler@@@@AAEXH@Z
// STUB: SHH 0x10096eb0 ?Allocate@?$TArray@PAUTEntry@TFunctionProfiler@@@@CAPAPAUTEntry@TFunctionProfiler@@H@Z // The shared TArray allocator emits a different allocation expression.
// FUNCTION: SHH 0x10096f00 ?MoveToNewBuffer@?$TArray@PAUTEntry@TFunctionProfiler@@@@AAEXXZ
