#include <windows.h>
#include <time.h>
#include "../Standard/StdTimer.h"
#include "../Standard/StdCriticalSection.h"
#include "StdDynArray.hpp"
#include "../Standard/StdSimple.h"
#include "../Standard/StdString.h"
#include "StdThreading.h"
#include "StdFile.h"
#include "../Standard/StdFileName.h"
enum { TIMER_CONTEXT_COUNT = 10 };
static TTimerManagerContext* s_timerManagerContext[TIMER_CONTEXT_COUNT];
float TTimerManager::s_cpuClocksPerSecond = 0.0f; // GLOBAL: SHH 0x11b7bd88
float TTimerManager::s_cpuClocksPerSecondRcp = 0.0f; // GLOBAL: SHH 0x11b7bd8c

float TTimerManager::s_cpuClocksPerMillisecond = 0.0f; // GLOBAL: SHH 0x11b7bd90

float TTimerManager::s_cpuClocksPerMillisecondRcp = 0.0f; // GLOBAL: SHH 0x11b7bd94

static bool s_bTimingEnabled = false;

static TTimerManagerContext* s_pManager = 0;

#include "../Standard/StdMemory.h"
#include "../Standard/StdAssert.h"

// The context macro name is descriptive.
#define CURRENT_TIMER_CONTEXT() (s_timerManagerContext[Threading_GetCurrentThreadIndex() + 1])
// Returns the calling thread's slot in the context table; slot 0 is left free for the GPU timings.
inline int TTimerManager::GetTimerContextIndex()
{
	return Threading_GetCurrentThreadIndex() + 1;
}
// Returns the current value of the high-resolution performance counter, in ticks.
inline unsigned __int64 TTimerManager::GetTimeStamp()
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);
	return counter.QuadPart;
}
































// Clock speed measurements that are kept in one shared object and made when that object is created.
struct TTimerManagerPersistent
{
	TTimerManagerPersistent()
	{
		cpuClocksPerSecond = 0.0f;
		cpuClocksPerMillisecond = 0.0f;
		cpuClocksPerMillisecondRcp = 0.0f;
		DetectCPUSpeed();
	}

	void DetectCPUSpeed();
	float cpuClocksPerSecond;
	float cpuClocksPerMillisecond;
	float cpuClocksPerMillisecondRcp;
};

// Reads the frequency of the performance counter and logs it as the CPU speed. It is not the real clock speed
// of the processor.
inline void TTimerManagerPersistent::DetectCPUSpeed() // FUNCTION: SHH 0x10c1d140
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	cpuClocksPerSecond = (float)frequency.QuadPart;
	cpuClocksPerMillisecond = (float)(frequency.QuadPart / 1000.0);
	cpuClocksPerMillisecondRcp = (float)(1000.0 / frequency.QuadPart);
	Log(TString("Measured CPU clock speed at %6.1f megahertz",
		TTimerManager::AdjustClocksForResolution((unsigned __int64)cpuClocksPerMillisecond) * 0.001f));
}






































































// Reads the counter frequency, creates 10 timer contexts (one for the GPU, nine for threads) and switches
// timing on. Calling it again discards all existing timers.
void TTimerManager::Init() // FUNCTION: SHH 0x10c18250
{
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	s_cpuClocksPerSecond = (float)freq.QuadPart;
	s_cpuClocksPerSecondRcp = (float)(1.0 / freq.QuadPart);
	s_cpuClocksPerMillisecond = (float)(freq.QuadPart / 1000.0);
	s_cpuClocksPerMillisecondRcp = (float)(1000.0 / freq.QuadPart);
	TPersistentData<TTimerManagerPersistent>::Init();

	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	Shutdown();
	for (int entry = 0; entry < TIMER_CONTEXT_COUNT; ++entry)
	{
		s_timerManagerContext[entry] = new TTimerManagerContext;
		s_timerManagerContext[entry]->m_threadIndex = entry - 1;
	}
	s_bTimingEnabled = true;
}
void TTimerManager::Shutdown() // FUNCTION: SHH 0x10c18380
{
	s_bTimingEnabled = false;
	Threading_Sleep(1.0f, false);

	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	int i = TIMER_CONTEXT_COUNT;
	while (i--)
	{
		delete s_timerManagerContext[i];
		s_timerManagerContext[i] = 0;
	}
}



































// Deletes every timer in the level heap and unlinks it from all contexts, but removes only the first of its
// entries on a timer stack. Must run before the level heap is reset, or the trees would point to freed memory.
void TTimerManager::OnMapUnload() // FUNCTION: SHH 0x10c18460 // The frame reservation and final cleanup temporary differ from retail.
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));

	for (unsigned int iContext = 0; iContext < TIMER_CONTEXT_COUNT; ++iContext)
	{
		TTimerManagerContext* pContext = s_timerManagerContext[iContext];

		for (unsigned int iGroup = 0; iGroup < TTimerManagerContext::TIMER_GROUP_COUNT; ++iGroup)
		{
			pContext->RemoveLevelHeapTimers(&pContext->dGroup[iGroup]);
		}
		pContext->RemoveLevelHeapTimers(&pContext->root);

		for (int iTimer = pContext->dAllocatedList.Length() - 1; iTimer >= 0; --iTimer)
		{
			TTimer* pAllocated = pContext->dAllocatedList[iTimer];
			if (!Mem_DataIsInGlobalHeap(pAllocated))
			{
				if (pAllocated == pContext->pCurrent)
					pContext->pCurrent = 0;

				// The PC build retains the outer index alongside the loop's unsigned index.
				int iStackIndex = -1;
				for (unsigned int iStackIndex = 0; iStackIndex < pContext->iTimerStackCount; ++iStackIndex)
				{
					if (pContext->dStack[iStackIndex] == pAllocated)
					{
						if (iStackIndex < TTimerManagerContext::TIMER_STACK_SIZE - 1)
						{
							pContext->dStack[iStackIndex] = pContext->dStack[iStackIndex + 1];
							pContext->dStack_File[iStackIndex] = pContext->dStack_File[iStackIndex + 1];
							pContext->dStack_Line[iStackIndex] = pContext->dStack_Line[iStackIndex + 1];
						}
						else
						{
							pContext->dStack[iStackIndex] = 0;
							pContext->dStack_File[iStackIndex] = "";
							pContext->dStack_Line[iStackIndex] = 0;
						}
						ASSERT(pContext->iTimerStackCount > 0);
						--pContext->iTimerStackCount;
						break;
					}
				}
				delete pAllocated;
			}
		}
		pContext->dAllocatedList.Reset();
	}
}































































// Moves the calling thread's current group, and the groups on its stacks, from Init to System. Called once the
// level heap has been reset on a map change.
void TTimerManager::OnHeapReset() // FUNCTION: SHH 0x10c18710
{
	TTimerManagerContext* pContext = CURRENT_TIMER_CONTEXT();
	if (pContext)
	{
		if (pContext->currentGroup == TIMERCAT_INIT)
			pContext->currentGroup = TIMERCAT_SYSTEM;

		for (unsigned int i = 0; i < pContext->iTimerStackCount; ++i)
		{
			if (pContext->dStack[i] && pContext->dStack[i]->group == TIMERCAT_INIT)
				pContext->dStack[i]->group = TIMERCAT_SYSTEM;
		}

		for (unsigned int i = 0; i < pContext->iTimerGroupStackCount; ++i)
		{
			if (pContext->dGroupStack[i] && pContext->dGroupStack[i] == TIMERCAT_INIT)
				pContext->dGroupStack[i] = TIMERCAT_SYSTEM;
		}
	}
}
// Unlinks level-heap timers below and next to pTimer. If the first child is one, all children are lost.
void TTimerManagerContext::RemoveLevelHeapTimers(TTimer* pTimer) // FUNCTION: SHH 0x10c18800
{
	TTimer* pChild = pTimer->pChild;
	if (pChild)
		RemoveLevelHeapTimers(pChild);

	TTimer* pSibling = pTimer->pSibling;
	TTimer* pPrev = 0;
	while (pSibling)
	{
		if (!Mem_DataIsInGlobalHeap(pSibling))
		{
			if (!pPrev)
				pTimer->pSibling = pSibling->pSibling;
			else
				pPrev->pSibling = pSibling->pSibling;
		}
		else
			pPrev = pSibling;
		pSibling = pSibling->pSibling;
	}

	if (!Mem_DataIsInGlobalHeap(pTimer->pChild))
		pTimer->pChild = 0;
}
// Makes this the calling thread's timer group until the matching PopGroup(). Does nothing if timing is off.
void TTimerManager::PushGroup(char* pFile, int line, ETimerGroup group) // FUNCTION: SHH 0x10c188b0
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->PushGroup(pFile, line, group);
	}
}
// Returns the calling thread to the group that was active before the matching PushGroup().
void TTimerManager::PopGroup(ETimerGroup group) // FUNCTION: SHH 0x10c188e0
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->PopGroup(group);
	}
}
// Remembers the calling thread's running timer and, if pValue is given, switches to the timer of that name.
void TTimerManager::PushTimer(char* pFile, int line, const char* pValue) // FUNCTION: SHH 0x10c18910
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->PushTimer(pFile, line, pValue);
	}
}
// Same as PushTimer() on PC.
void TTimerManager::XboxPushTimer(char* pFile, int line, const char* pValue) // FUNCTION: SHH 0x10c18940
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->XboxPushTimer(pFile, line, pValue);
	}
}
// Goes back to the timer that was running before the calling thread's last PushTimer().
void TTimerManager::PopTimer(char* pFile, int line) // FUNCTION: SHH 0x10c18970
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->PopTimer(pFile, line);
	}
}
// Same as PopTimer() on PC.
void TTimerManager::XboxPopTimer(char* pFile, int line) // FUNCTION: SHH 0x10c189a0
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->XboxPopTimer(pFile, line);
	}
}
// Switches the calling thread to the named timer, creating it if needed. Returns false if timing is off.
bool TTimerManager::SetTimer(const char* pDesc) // FUNCTION: SHH 0x10c189d0
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->SetTimer(pDesc);
	}
	return false;
}
// Stores a time measured elsewhere, in clock ticks. A negative contextIndex means the calling thread.
void TTimerManager::SetTimerExplicit(ETimerGroup group, const char* pDesc, int numHits, unsigned __int64 value, int contextIndex) // FUNCTION: SHH 0x10c18a00
{
	if (s_bTimingEnabled)
	{
		const int actualContextIndex = contextIndex < 0 ? GetTimerContextIndex() : contextIndex;
		if (group != TIMERCAT_INVALID)
		{
			s_timerManagerContext[actualContextIndex]->PushGroup("", 0, group);
		}
		s_timerManagerContext[actualContextIndex]->SetTimerExplicit(pDesc, numHits, value);
		if (group != TIMERCAT_INVALID)
		{
			s_timerManagerContext[actualContextIndex]->PopGroup(group);
		}
	}
}
// Switches the calling thread to a timer that is already known, without a search by name.
bool TTimerManager::MakeTimerActive(TTimer* pTimer) // FUNCTION: SHH 0x10c18a90
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->MakeTimerActive(pTimer);
	}
	return false;
}
// Returns the timer that is running on the calling thread, or null if timing is off.
TTimer* TTimerManager::GetCurrent() // FUNCTION: SHH 0x10c18ac0
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->GetCurrent();
	}
	return 0;
}
// While locked, PushGroup() and PopGroup() no longer change the group; used to count start-up as Init.
void TTimerManager::LockGroup(bool locked) // FUNCTION: SHH 0x10c18af0
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->LockGroup(locked);
	}
}
// Finds or creates a timer without starting it, for later use with MakeTimerActive().
TTimer* TTimerManager::CacheTimer(ETimerGroup group, const char* pDesc) // FUNCTION: SHH 0x10c18b20
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->CacheTimer(group, pDesc);
	}
	return 0;
}
// Leaves a timer group of the calling thread out of the totals. Setting a timer in that group then asserts.
void TTimerManager::DisableGroup(ETimerGroup group) // FUNCTION: SHH 0x10c18b50
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->DisableGroup(group);
	}
}
// Writes one group of the calling thread's timers to the log, or to pOutputFile, which must already exist.
void TTimerManager::LogTimer(ETimerGroup group, const TFileName* pOutputFile) // FUNCTION: SHH 0x10c18b80
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->LogTimer(group, pOutputFile);
	}
}
// Adds up a context's times and clears them for the next frame. A negative index means the calling thread.
void TTimerManager::Update(int contextIndex) // FUNCTION: SHH 0x10c18bb0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	if (s_bTimingEnabled)
	{
		const int actualContextIndex = contextIndex < 0 ? GetTimerContextIndex() : contextIndex;
		s_timerManagerContext[actualContextIndex]->Update();
		s_timerManagerContext[actualContextIndex]->Clear();
	}
}
// Sets the measured times of the calling thread's timers back to zero.
void TTimerManager::Clear() // FUNCTION: SHH 0x10c18c60
{
	if (s_bTimingEnabled)
	{
		CURRENT_TIMER_CONTEXT()->Clear();
	}
}
// Selects the timer to profile by name, in the current group. Returns false if there is no such timer.
bool TTimerManager::SetProfileTimerName(const char* pName) // FUNCTION: SHH 0x10c18c90
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->SetProfileTimerName(pName);
	}
	return false;
}
// Returns whether the calling thread profiles its selected timer: always false, as nothing starts profiling.
bool TTimerManager::IsProfiling() // FUNCTION: SHH 0x10c18cc0
{
	if (s_bTimingEnabled)
	{
		TTimerManagerContext* pContext = CURRENT_TIMER_CONTEXT();
		return pContext->IsProfiling();
	}
	return false;
}
// Returns the name of the timer selected for profiling, or null if there is none.
const char* TTimerManager::GetProfileName() // FUNCTION: SHH 0x10c18d00
{
	if (s_bTimingEnabled)
	{
		TTimerManagerContext* pContext = CURRENT_TIMER_CONTEXT();
		return pContext->GetProfileName();
	}
	return 0;
}
// Lists the names of the calling thread's active timers, for crash reports. Returns false if timing is off.
bool TTimerManager::GetTimerStack(const char** dDesc, int& count, int maxCount) // FUNCTION: SHH 0x10c18d50
{
	if (s_bTimingEnabled)
	{
		return CURRENT_TIMER_CONTEXT()->GetTimerStack(dDesc, count, maxCount);
	}
	return false;
}
// Returns the calling thread's timer context, or null before Init() and after Shutdown().
TTimerManagerContext* TTimerManager::GetTimerContext() // FUNCTION: SHH 0x10c18d90
{
	return s_timerManagerContext[Threading_GetCurrentThreadIndex() + 1];
}
// Returns the timer context in the given slot: 0 for the GPU, otherwise the thread index plus one.
TTimerManagerContext* TTimerManager::GetOtherTimerContext(int index) // FUNCTION: SHH 0x10c18db0
{
	return s_timerManagerContext[index];
}
// Returns today's date as text in the form MM/DD/YY.
TString TTimerManager::GetDate() // FUNCTION: SHH 0x10c18dc0
{
	char buf[128];
	TString ret;
	_strdate(&buf[0]);
	ret.Set("%s", buf);
	return ret;
}
// Returns the short display name of a timer group. Aborts if the group has no name.
const char* TTimerManager::CategoryEnumName(ETimerGroup group) // FUNCTION: SHH 0x10c18e60
{
	switch (group)
	{
		case TIMERCAT_UNCATEGORIZED: return "Uncat";
		case TIMERCAT_SYSTEM: return "System";
		case TIMERCAT_GAMEPLAY: return "Gameplay";
		case TIMERCAT_RENDERING: return "Rendering";
		case TIMERCAT_CHARACTER: return "Character";
		case TIMERCAT_FX: return "FX";
		case TIMERCAT_SCRIPT: return "Script";
		case TIMERCAT_DEBUG: return "Debug";
		case TIMERCAT_INIT: return "Init";
		case TIMERCAT_ANIMENGINE: return "AnimEngine";
		case TIMERCAT_HAVOK: return "Havok";
		case TIMERCAT_AI: return "AI";
		case TIMERCAT_STREAMING: return "Streaming";
		case TIMERCAT_THREAD_SYNCHRONIZATION: return "ThreadSync";
		case TIMERCAT_AUDIO: return "Audio";
		case TIMERCAT_RENDERTHREAD: return "GPUThread";
	}
	Abort("Name not defined!!!");
	return "";
}













































































// Clears the time and hit count but keeps the average and the peak values.
void TTimerInfo::Reset() // FUNCTION: SHH 0x10c18fd0
{
	time = 0.0f;
	count = 0;
}
// Creates an unnamed timer without a parent, as used for the groups and their default timers.
TTimer::TTimer() // FUNCTION: SHH 0x10c19000
{
	pChild = 0;
	pSibling = 0;
	hash = (unsigned int)-1;
	group = TIMERCAT_UNCATEGORIZED;
	enabled = true;
	depth = 0;
	StrCpy(desc, "?");
	allocCount = 0;
	freeCount = 0;
	loadByteCount = 0;
	loadCallCount = 0;
	results.Reset();
	ownedInfo.Reset();
}
// Hashes a timer name to a number from 0 to 100, ignoring upper and lower case, to speed up searches.
static unsigned int L_HashKey(const char* lpszKey) // FUNCTION: SHH 0x10c192e0 static L_HashKey
{
	const unsigned char* lpszTmp = reinterpret_cast<const unsigned char*>(lpszKey);
	unsigned int iHash = 0;
	for (; *lpszTmp; ++lpszTmp)
	{
		unsigned char lower = *lpszTmp >= 'A' && *lpszTmp <= 'Z' ? *lpszTmp + ('a' - 'A') : *lpszTmp;
		iHash = (iHash * 32 + lower) % 101;
	}
	return iHash;
}








// Creates a named timer and links it in as the first child of pParent. The name is cut to 63 characters.
TTimer::TTimer(TTimer* pParent, const char* pDesc, ETimerGroup _group) // FUNCTION: SHH 0x10c19160
{
	pChild = 0;
	pSibling = pParent->pChild;
	pParent->pChild = this;
	StrNCpy(desc, pDesc, sizeof(desc));
	desc[sizeof(desc) - 1] = 0;
	hash = L_HashKey(pDesc);
	group = _group;
	results.Reset();
	freeCount = 0;
	allocCount = 0;
	loadCallCount = 0;
	loadByteCount = 0;
	ownedInfo.Reset();
	enabled = true;
	depth = pParent->depth + 1;
}
// Does nothing; the check is a place for a breakpoint when the running timer is destroyed.
TTimer::~TTimer() // FUNCTION: SHH 0x10c19360
{
	if (TTimerManager::GetCurrent() == this)
	{
		// The debug PDB records this breakpoint local.
		int i = 1;
	}
}
// Totals the time of this timer and all timers below it, and lets the average follow it by 5% per update.
void TTimer::Update() // FUNCTION: SHH 0x10c19380
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	results.Reset();
	if (!enabled)
	{
		ownedInfo.Reset();
		return;
	}
	TTimer* pScan = pChild;
	while (pScan)
	{
		pScan->Update();
		results.Accumulate(pScan->results, false);
		pScan = pScan->pSibling;
	}
	results.Accumulate(ownedInfo, true);
	results.aveTime = results.aveTime * 0.95f + results.time * 0.05f;
}
// Clears the measured time and hit count of this timer and of all timers below it.
void TTimer::Clear() // FUNCTION: SHH 0x10c19500
{
	ownedInfo.Reset();
	for (TTimer* p = pChild; p; p = p->pSibling)
	{
		p->Clear();
	}
}
// Sorts the children by time, longest first, or by name. The group's default timer always comes first.
void TTimer::SortChildren(TTimerManagerContext* pManager, bool sortByTime) // FUNCTION: SHH 0x10c19540
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	if (!pChild || !pChild->pSibling) return;
	TArray<TTimer*> dChild;
	TTimer* pDefault = 0;
	for (TTimer* pScan = pChild; pScan; pScan = pScan->pSibling)
	{
		if (pScan == &pManager->dDefaultChild[group])
			pDefault = pScan;
		else
			dChild.Add(pScan);
	}
	if (!pDefault) pDefault = &pManager->dDefaultChild[group];
	for (int i = 0; i < dChild.Length() - 1; ++i)
	{
		for (int j = i + 1; j < dChild.Length(); ++j)
		{
			if ((sortByTime && dChild[i]->ownedInfo.time < dChild[j]->ownedInfo.time) || (!sortByTime && StrICmp(dChild[i]->desc, dChild[j]->desc) > 0))
			{
				TTimer* pTemp = dChild[i];
				dChild[i] = dChild[j];
				dChild[j] = pTemp;
			}
		}
	}
	ASSERT(pDefault);
	pChild = pDefault;
	pDefault->pSibling = 0;
	while (!dChild.IsEmpty())
	{
		TTimer* pTimer = dChild.Pop();
		pTimer->pSibling = pDefault->pSibling;
		pDefault->pSibling = pTimer;
	}
}
// Builds the timer tree of one thread: a root, the 16 groups and an "[Uncategorized]" timer in each.
TTimerManagerContext::TTimerManagerContext() // FUNCTION: SHH 0x10c19820
{
	trackLoadStats = true;
	currentGroup = TIMERCAT_UNCATEGORIZED;
	pCurrent = &dDefaultChild[0];
	timerMark = 0;
	suspend = 0;
	groupLocked = false;
	iTimerStackCount = 0;
	iTimerGroupStackCount = 0;
	StrCpy(root.desc, "ROOT");
	for (int i = 0; i < TIMER_GROUP_COUNT; ++i)
	{
		if (i)
			dGroup[i - 1].pSibling = &dGroup[i];
		else
			root.pChild = &dGroup[i];

		dGroup[i].depth = 1;
		StrCpy(dGroup[i].desc, TTimerManager::CategoryEnumName(static_cast<ETimerGroup>(i)));
		dGroup[i].pChild = &dDefaultChild[i];
		dGroup[i].group = static_cast<ETimerGroup>(i);
		StrCpy(dDefaultChild[i].desc, "[Uncategorized]");
	}

	isProfiling = false;
	pProfileTimer = 0;
	s_pManager = this;
	dAllocatedList.SetManagedFlags(TStdContainerManaged::MANAGED_Ignore);
	dAllocatedList.Reserve(300);
}









// Deletes the timers that were created by name; the groups and default timers are members.
TTimerManagerContext::~TTimerManagerContext() // FUNCTION: SHH 0x10c19aa0
{
	s_pManager = 0;
	ClearAndDelete(dAllocatedList);
}




















// Saves the current group and timer on the stacks and switches to the default timer of the new group. While the
// group is locked, it only saves them. Aborts if too many groups are on the stack.
void TTimerManagerContext::PushGroup(char* pFile, int line, ETimerGroup group) // FUNCTION: SHH 0x10c19b50
{
	if (iTimerGroupStackCount >= TIMER_STACK_SIZE)
	{
		TString msg("Too many timer GROUPS on the stack!  The first 16 are as follows:");
		for (int i = 0; i < iTimerGroupStackCount && i < 16; ++i)
			msg.Append(TString("\n%d", dGroupStack[i]));
		Abort(msg);
		return;
	}
	dGroupStack[iTimerGroupStackCount] = currentGroup;
	dStack[iTimerStackCount] = pCurrent;
	dStack_File[iTimerStackCount] = pFile;
	dStack_Line[iTimerStackCount] = line;
	iTimerStackCount++;
	iTimerGroupStackCount++;
	ASSERT(iTimerStackCount < 255);
	if (groupLocked) return;
	currentGroup = group;
	ActivateTimer(&dDefaultChild[currentGroup], true);
}




// Restores the group and timer saved by the matching PushGroup(). Asserts if another group is popped than the
// current one. While the group is locked, it only shortens the stacks.
void TTimerManagerContext::PopGroup(ETimerGroup group) // FUNCTION: SHH 0x10c19d90
{
	ASSERTMSG(iTimerGroupStackCount > 0, TString("Attempting to pop from empty timer GROUP stack!  Last set timer was %d", currentGroup));


	if (!groupLocked)
		ASSERTMSG(currentGroup == group, TString("Push group %d, but you popped group %d!", group, currentGroup));
	unsigned char iPrevGroup = iTimerGroupStackCount - 1;
	unsigned char iActiveTimer = iTimerStackCount - 1;
	ETimerGroup oldGrp = dGroupStack[iPrevGroup];
	TTimer* pCur = 0;
	if (iTimerStackCount > 0)
	{
		iTimerStackCount--;
		pCur = dStack[iTimerStackCount];
	}
	iTimerGroupStackCount--;
	if (groupLocked) return;
	currentGroup = oldGrp;
	ActivateTimer(pCur, false);
}
// Same as PushTimer().
void TTimerManagerContext::XboxPushTimer(char* pFile, int line, const char* pValue) // FUNCTION: SHH 0x10c1a000
{
	PushTimer(pFile, line, pValue);
}
// Saves the running timer on the stack and starts the named one, if any. Aborts if the stack is full.
void TTimerManagerContext::PushTimer(char* pFile, int line, const char* pValue) // FUNCTION: SHH 0x10c1a030
{
	if (iTimerStackCount >= TIMER_STACK_SIZE)
	{
		TString msg("Too many timers on the stack!  The first 16 are as follows:");
		for (int i = 0; i < iTimerStackCount && i < 16; ++i)
			msg.Append(TString("\n%s (file %s, line %d)", dStack[i]->desc, dStack_File[i], dStack_Line[i]));
		Abort(msg);
		return;
	}
	dStack[iTimerStackCount] = pCurrent;
	dStack_File[iTimerStackCount] = pFile;
	dStack_Line[iTimerStackCount] = line;
	iTimerStackCount++;
	if (pValue) SetTimer(pValue);
}
// Same as PopTimer().
void TTimerManagerContext::XboxPopTimer(char* pFile, int line) // FUNCTION: SHH 0x10c1a1f0
{
	PopTimer(pFile, line);
}





















































// Resumes the timer that was running before the matching PushTimer(). Asserts if the stack is empty, or if the
// push was made in a different source file.
void TTimerManagerContext::PopTimer(char* pFile, int line) // FUNCTION: SHH 0x10c1a210
{
	ASSERTMSG(iTimerStackCount > 0, TString("Attempting to pop from empty timer stack!  Last set timer was '%s'", pCurrent->desc));
	unsigned char idx = iTimerStackCount - 1;





	ASSERT(iTimerStackCount > 0);
	iTimerStackCount--;
	TTimer* pPrev = dStack[idx];
	int _line = dStack_Line[idx];
	char* _pFile = dStack_File[idx];





	ASSERTMSG(!_pFile || !StrICmp(pFile, _pFile), TString("Timer is being pushed and popped in different files!  (push in file %s, line %d) (pop in file %s, line %d)", _pFile, _line, pFile, line));
	ActivateTimer(pPrev, false);
}




// Switches to the named timer in the current group, creating it if needed. The time spent on the search is not
// charged to any timer. Asserts if the group is disabled. Always returns true.
bool TTimerManagerContext::SetTimer(const char* pDesc) // FUNCTION: SHH 0x10c1a470
{
	SuspendTimer();
	TTimer* pFind = Find(pDesc);
	TTimer* pGroupTimer = &dGroup[currentGroup];
	ASSERTMSG(pGroupTimer->enabled, TString("You are attempting to assign a timer '%s' to group '%s', but this group is disabled!", pDesc, pGroupTimer->desc));

	if (!pFind)
	{
		TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
		pFind = new TTimer(pGroupTimer, pDesc, currentGroup);
		dAllocatedList.Add(pFind);
	}

	ActivateTimer(pFind, true);
	return true;
}




// Overwrites the time and hit count of the named timer with values measured elsewhere, creating the timer if
// needed. delta is in clock ticks and is stored in milliseconds.
void TTimerManagerContext::SetTimerExplicit(const char* pDesc, int numHits, unsigned __int64 delta) // FUNCTION: SHH 0x10c1a640
{
	TTimer* pFind = Find(pDesc);
	TTimer* pGroupTimer = &dGroup[currentGroup];

	ASSERTMSG(pGroupTimer->enabled, TString("You are attempting to assign a timer '%s' to group '%s', but this group is disabled!", pDesc, pGroupTimer->desc));

	if (!pFind)
	{
		TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
		pFind = new TTimer(pGroupTimer, pDesc, currentGroup);
		dAllocatedList.Add(pFind);
	}

	pFind->ownedInfo.time = (float)delta * TPersistentData<TTimerManagerPersistent>::FastGet().cpuClocksPerMillisecondRcp;
	pFind->ownedInfo.count = numHits;
}





















// Switches to the given timer and counts a hit for it. Always returns true.
bool TTimerManagerContext::MakeTimerActive(TTimer* pTimer) // FUNCTION: SHH 0x10c1a840
{
	ActivateTimer(pTimer, true);
	return true;
}
// Returns the running timer, to which the elapsed time is being charged.
TTimer* TTimerManagerContext::GetCurrent() // FUNCTION: SHH 0x10c1a860
{
	return pCurrent;
}
// Locks or unlocks the current group; see TTimerManager::LockGroup().
void TTimerManagerContext::LockGroup(bool locked) // FUNCTION: SHH 0x10c1a880
{
	groupLocked = locked;
}
// Finds a timer in the given group, or creates it there, without starting it or changing the current group.
TTimer* TTimerManagerContext::CacheTimer(ETimerGroup group, const char* pDesc) // FUNCTION: SHH 0x10c1a8a0
{
	ETimerGroup previousGroup = currentGroup;
	currentGroup = group;
	TTimer* pRet = Find(pDesc);
	if (!pRet)
	{
		pRet = new TTimer(&dGroup[group], pDesc, group);
		dAllocatedList.Add(pRet);
	}
	currentGroup = previousGroup;
	return pRet;
}
// Marks the group as disabled, which leaves it out of the totals; there is no call to enable it again.
void TTimerManagerContext::DisableGroup(ETimerGroup group) // FUNCTION: SHH 0x10c1a980
{
	dGroup[group].enabled = false;
}
// Writes a group's timers, in seconds, to the log with a total line, or to a file that must already exist.
void TTimerManagerContext::LogTimer(ETimerGroup group, const TFileName* pOutputFile) // FUNCTION: SHH 0x10c1a9a0
{
	TTimer* pTimer = &dGroup[group];
	TArray<TTimer*> dTimer;
	if (pOutputFile)
	{
		const TStdFileHandle* fileHandle = StdFile::Open(WriteAccess, pOutputFile->GetFilePath(), false);
		if (!StdFile::GetError(fileHandle))
		{
			TString text("--> Logging timer info");
			StdFile::Serialize(fileHandle, text.Length(), (void*)text.GetBufPtr());
			text.Set("   ** times are in seconds");
			StdFile::Serialize(fileHandle, text.Length(), (void*)text.GetBufPtr());
			text.Set("   ** brackets define [mem allocations, mem frees]");
			StdFile::Serialize(fileHandle, text.Length(), (void*)text.GetBufPtr());
			text.Set("   ** braces define loads {# atomic load calls, bytes transferred, bytes-per-transfer}");
			StdFile::Serialize(fileHandle, text.Length(), (void*)text.GetBufPtr());
			if (pTimer) LogTimer(dTimer, pTimer, 1, &fileHandle);
			text.Set("--> Done logging timer info");
			StdFile::Serialize(fileHandle, text.Length(), (void*)text.GetBufPtr());
			StdFile::Close(fileHandle);
		}
	}
	else
	{
		Log(TString("--> Logging timer info"));
		Log(TString("   ** times are in seconds"));
		Log(TString("   ** brackets define [mem allocations, mem frees]"));
		Log(TString("   ** braces define loads {# atomic load calls, bytes transferred, bytes-per-transfer}"));
		if (pTimer)
		{
			pTimer->SortChildren(this, true);
			LogTimer(dTimer, pTimer, 1, 0);
		}
		int totalCalls = 0;
		int numBytes = 0;
		int totalAllocs = 0;
		int totalFrees = 0;
		float totalTime = 0.0f;
		for (int i = 0; i < dTimer.Length(); ++i)
		{
			totalCalls += dTimer[i]->loadCallCount;
			numBytes += dTimer[i]->loadByteCount;
			totalAllocs += dTimer[i]->allocCount;
			totalFrees += dTimer[i]->freeCount;
			totalTime += dTimer[i]->ownedInfo.time * 0.001f;
		}
		Log(TString("   -----------------------------------------------------------"));
		Log(TString("   [%6d,%6d] {%7d,%5dk,%6d}  %6.3f ----- TOTAL ----",
			totalAllocs, totalFrees, totalCalls, numBytes >> 10,
			totalCalls ? numBytes / totalCalls : 0, totalTime));
		Log(TString("   -----------------------------------------------------------"));
		Log(TString("--> Done logging timer info"));
	}
	trackLoadStats = false;
}
// Returns the time in milliseconds of all timers below pTimer, without the time of pTimer itself.
float TTimerManagerContext::SumChildrenTime(TTimer* pTimer) // FUNCTION: SHH 0x10c1b1e0
{
	float total = 0.0f;
	TTimer* pScan = pTimer->pChild;
	while (pScan)
	{
		total += pScan->ownedInfo.time + SumChildrenTime(pScan);
		pScan = pScan->pSibling;
	}
	return total;
}
// Writes an indented line for each timer from pTimer down that has any time, and adds them all to dOutTimer.
void TTimerManagerContext::LogTimer(TArray<TTimer*>& dOutTimer, TTimer* pTimer, int indent, const TStdFileHandle** pFileHandle) // FUNCTION: SHH 0x10c1b230
{
	TString display;
	dOutTimer.Add(pTimer);
	display.Append(TString("   [%6d,%6d] {%7d,%5dk,%6d}  ",
		pTimer->allocCount, pTimer->freeCount, pTimer->loadCallCount, pTimer->loadByteCount >> 10,
		pTimer->loadCallCount ? pTimer->loadByteCount / pTimer->loadCallCount : 0));
	for (int i = 0; i < indent; ++i)
		display.Append(TString("   "));
	float childrenTime = SumChildrenTime(pTimer);
	if (childrenTime != 0.0 || pTimer->ownedInfo.time != 0.0)
	{
		if (childrenTime != 0.0)
			display.Append(TString("%6.3f x%3d  (%6.3f uncategorized) '%s'",
				(pTimer->ownedInfo.time + childrenTime) * 0.001f, pTimer->ownedInfo.count,
				pTimer->ownedInfo.time * 0.001f, pTimer->desc));
		else
			display.Append(TString("%6.3f x%3d  '%s'",
				pTimer->ownedInfo.time * 0.001f, pTimer->ownedInfo.count, pTimer->desc));
		if (pFileHandle)
			StdFile::Serialize(*pFileHandle, display.Length(), (void*)display.GetBufPtr());
		else
			Log(display);
	}
	if (pTimer->pChild)
	{
		TTimer* pScan = pTimer->pChild;
		pScan->SortChildren(this, false);
		while (pScan)
		{
			LogTimer(dOutTimer, pScan, indent + 1, pFileHandle);
			pScan = pScan->pSibling;
		}
	}
}
// Charges the time up to now to the running timer and then totals the whole timer tree.
void TTimerManagerContext::Update() // FUNCTION: SHH 0x10c1b550
{
	ActivateTimer(pCurrent, true);
	root.Update();
}
// Clears the measured times and hit counts of the whole timer tree.
void TTimerManagerContext::Clear() // FUNCTION: SHH 0x10c1b580
{
	root.Clear();
}
// Selects the timer to profile and stops profiling if the choice changed. False if there is no such timer.
bool TTimerManagerContext::SetProfileTimerName(const char* pName) // FUNCTION: SHH 0x10c1b5a0
{
	TTimer* pTimer = Find(pName);
	if (pProfileTimer == pTimer)
	{
		return pProfileTimer != 0;
	}
	pProfileTimer = pTimer;
	if (isProfiling)
	{
		StopProfiling();
	}
	return pProfileTimer != 0;
}
// Lists the running timer and then the stacked ones, newest first, up to maxCount names. Returns true.
bool TTimerManagerContext::GetTimerStack(const char** dDesc, int& count, int maxCount) // FUNCTION: SHH 0x10c1b620
{
	count = 0;
	ASSERT(maxCount);
	if (pCurrent)
	{
		dDesc[count] = pCurrent->desc;
		++count;
	}
	for (int i = iTimerStackCount - 1; i >= 0 && count < maxCount; --i)
	{
		if (dStack[i])
		{
			dDesc[count] = dStack[i]->desc;
			++count;
		}
		else
		{
			dDesc[count] = "Invalid timer";
			++count;
		}
	}
	return true;
}







































































































// Returns the timer with this exact name in the current group, or null. The timer found moves to the front of
// the list, so that frequently used timers are found faster.
TTimer* TTimerManagerContext::Find(const char* pName) // FUNCTION: SHH 0x10c1b720
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	TTimer* pScan = dGroup[currentGroup].pChild;
	TTimer* pPrev = 0;
	unsigned int hash = L_HashKey(pName);
	while (pScan)
	{
		if (pScan->hash == hash && StrCmp(pScan->desc, pName) == 0)
		{
			if (pPrev)
			{
				pPrev->pSibling = pScan->pSibling;
				pScan->pSibling = dGroup[currentGroup].pChild;
				dGroup[currentGroup].pChild = pScan;
			}
			return pScan;
		}
		pPrev = pScan;
		pScan = pScan->pSibling;
	}
	return 0;
}
// Charges the time since the last switch to the running timer and makes pTimer the running one.
void TTimerManagerContext::ActivateTimer(TTimer* pTimer, bool incCounter) // FUNCTION: SHH 0x10c1b860
{
	float elapsed = 0.0f;
	unsigned __int64 timeStamp = TTimerManager::GetTimeStamp();
	if (timerMark)
	{
		unsigned __int64 delta;
		if (suspend)
		{
			delta = suspend - timerMark;
			suspend = 0;
		}
		else
		{
			delta = timeStamp - timerMark;
		}
		if (pCurrent)
		{
			pCurrent->ownedInfo.Accumulate(delta, TPersistentData<TTimerManagerPersistent>::FastGet().cpuClocksPerMillisecondRcp, false);
		}
	}
	timerMark = timeStamp;
	pCurrent = pTimer;
	if (pCurrent)
	{
		pCurrent->ownedInfo.count++;
		pCurrent->ownedInfo.count--;
	}
	if (incCounter)
	{
		pCurrent->ownedInfo.count++;
	}
}
// Stops charging time to the running timer from this moment until the next timer is activated.
void TTimerManagerContext::SuspendTimer() // FUNCTION: SHH 0x10c1ba30
{
	suspend = TTimerManager::GetTimeStamp();
}
// Only sets the flag that IsProfiling() returns.
void TTimerManagerContext::StartProfiling() // FUNCTION: SHH 0x10c1ba60
{
	if (isProfiling)
	{
		return;
	}

	isProfiling = true;
}
// Clears the flag that StartProfiling() sets.
void TTimerManagerContext::StopProfiling() // FUNCTION: SHH 0x10c1ba90
{
	if (!isProfiling)
	{
		return;
	}

	isProfiling = false;
}
// Converts milliseconds to ticks of the performance counter.
unsigned __int64 TTimerManager::ConvertMsToClocks(float ms) // FUNCTION: SHH 0x10c1bac0
{
	return (unsigned __int64)(ms * s_cpuClocksPerMillisecond);
}
// Converts clock ticks to frames at the given frame rate; 1.0 is one full frame.
float TTimerManager::ConvertClocksToFrame(unsigned __int64 clocks, unsigned int fps) // FUNCTION: SHH 0x10c1bae0
{
	return (float)clocks * fps * s_cpuClocksPerSecondRcp;
}
// Returns the number of clock ticks since clocksStart.
unsigned __int64 TTimerManager::GetClocksDelta(unsigned __int64 clocksStart) // FUNCTION: SHH 0x10c1bb40
{
	return GetTimeStamp() - clocksStart;
}
// Returns the number of milliseconds since clocksStart, which is in clock ticks.
float TTimerManager::GetClocksDeltaAndConvertMs(unsigned __int64 clocksStart) // FUNCTION: SHH 0x10c1bb60
{
	unsigned __int64 clocks = GetTimeStamp() - clocksStart;
	return (float)clocks * s_cpuClocksPerMillisecondRcp;
}
// Returns the time between two clock values in milliseconds.
float TTimerManager::ConvertDeltaClocksToMs(unsigned __int64 endTime, unsigned __int64 startTime) // FUNCTION: SHH 0x10c1bbd0
{
	unsigned __int64 clocks = endTime - startTime;
	return (float)clocks * s_cpuClocksPerMillisecondRcp;
}
// Returns the time between two clock values in seconds.
float TTimerManager::ConvertDeltaClocksToSec(unsigned __int64 endTime, unsigned __int64 startTime) // FUNCTION: SHH 0x10c1bc30
{
	unsigned __int64 clocks = endTime - startTime;
	return (float)clocks * s_cpuClocksPerSecondRcp;
}
// Returns the number of performance counter ticks per millisecond, not real CPU cycles.
float TTimerManager::GetCPUClocksPerMillisecond() // FUNCTION: SHH 0x10c1bc90
{
	return s_cpuClocksPerMillisecond;
}
// Returns the current time in clock ticks, for use with the conversion functions here.
unsigned __int64 TTimerManager::GetClocks() // FUNCTION: SHH 0x10c1bca0
{
	return GetTimeStamp();
}
// Returns 256 times the number of counter ticks per second, so it does not match the unit of GetClocks().
unsigned __int64 TTimerManager::GetClocksPerSecond() // FUNCTION: SHH 0x10c1bcc0
{
	return (unsigned __int64)(s_cpuClocksPerMillisecond * 1000.0 * 256.0);
}
// FUNCTION: SHH 0x10c1d020 ?Init@?$TPersistentData@UTTimerManagerPersistent@@@@SA_NXZ
float TTimerManager::AdjustClocksForResolution(unsigned __int64 clocks) // FUNCTION: SHH 0x10c1bce0
{
	return (float)clocks;
}
// FUNCTION: SHH 0x10c1d280 ?Reset@?$TArray@PAUTTimer@@@@QAEXXZ
float TTimerManager::GetTimeStampInSec() // FUNCTION: SHH 0x10c1bd20
{
	unsigned __int64 clocks = GetTimeStamp();
	return ConvertClocksToSec(clocks);
}
// FUNCTION: SHH 0x10c1d330 ?Add@?$TArray@PAUTTimer@@@@QAEHABQAUTTimer@@@Z
float TTimerManager::GetTimeStampInMS() // FUNCTION: SHH 0x10c1bd50
{
	unsigned __int64 clocks = GetTimeStamp();
	return ConvertClocksToMs(clocks);
}
// FUNCTION: SHH 0x10c1d490 ?Pop@?$TArray@PAUTTimer@@@@QAEPAUTTimer@@XZ
float TTimerManager::ConvertClocksToMs(unsigned __int64 clocks) // FUNCTION: SHH 0x10c1bd80
{
	return (float)clocks * s_cpuClocksPerMillisecondRcp;
}
// FUNCTION: SHH 0x10c1d4f0 ??$ClearAndDelete@U?$TArray@PAUTTimer@@@@@@YAXAAU?$TArray@PAUTTimer@@@@@Z
float TTimerManager::ConvertClocksToSec(unsigned __int64 clocks) // FUNCTION: SHH 0x10c1bdd0
{
	return (float)clocks * s_cpuClocksPerSecondRcp;
}
// FUNCTION: SHH 0x10c1d5d0 ?Clear@?$TArray@PAUTTimer@@@@QAEXXZ
void TProfiler::Begin() // FUNCTION: SHH 0x10c1be20
{
	clocks = TTimerManager::GetClocks();
}
// FUNCTION: SHH 0x10c1d650 ?Erase@?$TArray@PAUTTimer@@@@QAEXPAPAUTTimer@@0@Z
void TProfiler::End(bool advanceToNext) // FUNCTION: SHH 0x10c1be40
{
	unsigned __int64 delta = TTimerManager::GetClocks() - clocks;
	if (!cleared)
	{
		dMicroseconds[nQueue] = 0.0f;
		cleared = true;
	}
	dMicroseconds[nQueue] += TTimerManager::ConvertClocksToMs(delta) * 1000.0;
	if (advanceToNext && !manualAdvance)
	{
		Advance();
	}
}
// FUNCTION: SHH 0x10c1d730 ?SetAllocLength@?$TArray@PAUTTimer@@@@QAEXH@Z
void TProfiler::Skip() // FUNCTION: SHH 0x10c1bee0
{
	dMicroseconds[nQueue] = 0.0f;
	nQueue++;
	nQueue &= SAMPLE_COUNT - 1;
	execCounter++;
}
// FUNCTION: SHH 0x10c1d8e0 ?Expand@?$TArray@PAUTTimer@@@@AAEXH@Z
void TProfiler::Advance() // FUNCTION: SHH 0x10c1bf30
{
	if (execCounterUsed)
	{
		execCounter = 0;
		execCounterUsed = false;
	}
	if (!cleared)
		dMicroseconds[nQueue] = 0.0f;
	nQueue++;
	nQueue &= SAMPLE_COUNT - 1;
	cleared = false;
	execCounter++;
}
// FUNCTION: SHH 0x10c1d980 ?MoveToNewBuffer@?$TArray@PAUTTimer@@@@AAEXXZ
float TProfiler::GetMicroseconds() // FUNCTION: SHH 0x10c1bfb0
{
	float avg = 0.0f;
	for (int i = 0; i < SAMPLE_COUNT; ++i)
		avg += dMicroseconds[i];
	return avg * (1.0 / SAMPLE_COUNT);
}
// FUNCTION: SHH 0x10c1da30 ?Allocate@?$TArray@PAUTTimer@@@@CAPAPAUTTimer@@H@Z
float TProfiler::GetRecentMicroseconds() // FUNCTION: SHH 0x10c1c010
{
	int count = execCounter;
	if (count >= SAMPLE_COUNT)
		count = SAMPLE_COUNT - 1;
	execCounterUsed = true;
	float elapsed = 0.0f;
	for (int i = 0; i < count; ++i)
	{
		elapsed += dMicroseconds[(nQueue + SAMPLE_COUNT - 1 - i) & (SAMPLE_COUNT - 1)];
	}
	return elapsed;
}