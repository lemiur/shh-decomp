#include "TProfilerTree.h"
#include "StdHash.h"
#include "StdSimple.h"
#include <exception>
float TProfilerInstance::GetTotalTime() // FUNCTION: SHH 0x10cbfb70
{
	return m_nTotalTicks / GetFrequency();
}
// Returns the time measured since the last ResetDelta, in seconds.
float TProfilerInstance::GetDeltaTime() // FUNCTION: SHH 0x10cbfba0
{
	return m_nDeltaTicks / GetFrequency();
}
// Returns the average time per call in seconds, over all calls, or 0 if there were none.
float TProfilerInstance::GetAverageTime() // FUNCTION: SHH 0x10cbfbd0
{
	return m_nTotalCalls ? GetTotalTime() / m_nTotalCalls : 0.0;
}
// Returns the average time per call since the last ResetDelta, in seconds, or 0 if there were none.
float TProfilerInstance::GetAverageDeltaTime() // FUNCTION: SHH 0x10cbfc20
{
	return m_nDeltaCalls ? GetDeltaTime() / m_nDeltaCalls : 0.0;
}
// Starts a new measuring period for the delta time and call count. The totals stay as they are.
void TProfilerInstance::ResetDelta() // FUNCTION: SHH 0x10cbfc70
{
	m_nDeltaTicks = 0;
	m_nDeltaCalls = 0;
}
// Returns the performance counter ticks per second. The system is asked only once.
float TProfilerInstance::GetFrequency() // FUNCTION: SHH 0x10cbfca0
{
	struct TInline
	{
		static __int64 GetFrequencyPrim() // FUNCTION: SHH 0x10cbfd10 ?GetFrequencyPrim@TInline@?1??GetFrequency@TProfilerInstance@@SAMXZ@SA_JXZ
		{
			LARGE_INTEGER frequency;
			QueryPerformanceFrequency(&frequency);
			return frequency.QuadPart;
		}
	};

	static float s_fFrequency = static_cast<float>(TInline::GetFrequencyPrim());
	return s_fFrequency;
}
// Starts timing one call and counts it. A nested call on the same instance restarts the timing.
void TProfilerInstance::BeginProfiler() // FUNCTION: SHH 0x10cbfd30
{
	QueryPerformanceCounter(&m_startTime);
	++m_nDeltaCalls;
	++m_nTotalCalls;
}
// Ends the timing started by BeginProfiler and adds it to the delta and total times.
void TProfilerInstance::EndProfiler() // FUNCTION: SHH 0x10cbfd80
{
	LARGE_INTEGER elapsed;
	QueryPerformanceCounter(&elapsed);
	elapsed.QuadPart -= m_startTime.QuadPart;
	m_nDeltaTicks += elapsed.QuadPart;
	m_nTotalTicks += elapsed.QuadPart;
}

// GLOBAL: SHH 0x11de6464
TProfilerTreeDescription* TProfilerTreeDescription::sm_pFirst;
// Empties the instance table of every profiler. The instances themselves are not deleted, so they leak.
void TProfilerTreeDescription::CleanUp() // FUNCTION: SHH 0x10cbfde0
{
	for (TProfilerTreeDescription* pDescription = sm_pFirst; pDescription; pDescription = pDescription->m_pNext)
		pDescription->m_dInstances.Purge();
}
// Returns the profiler instance that is running around the caller, or null if there is none.
static inline TProfilerInstance* GetParentProfilerInstance()
{
	TProfilerDescription* pParentDescription = IStandard->base.unk68();
	return pParentDescription ? pParentDescription->m_pCurrentInstance : 0;
}
// Selects the instance for the current parent profiler and creates it at first use, so each parent has its own.
void TProfilerTreeDescription::UpdateProfilerInstanceCache() // FUNCTION: SHH 0x10cbfe40
{
	TProfilerInstance* pInstance = 0;
	TProfilerInstance* pParent = GetParentProfilerInstance();
	THash<TProfilerInstance*>::iterator it = m_dInstances.FindItem((unsigned int)pParent);
	if (it == m_dInstances.end())
	{
		pInstance = new TProfilerInstance(this, pParent);
		m_dInstances.Insert((unsigned int)pParent, pInstance);
	}
	else
		pInstance = it.second();
	m_pCurrentInstance = pInstance;
	m_pCurrentParent = pParent;
}

// FUNCTION: SHH 0x10cc00e0 ??0iterator@?$THash@PAUTProfilerInstance@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10cc0130 ??Eiterator@?$THash@PAUTProfilerInstance@@@@QAE?AU01@H@Z

// FUNCTION: SHH 0x10cc01a0 ??Eiterator@?$THash@PAUTProfilerInstance@@@@QAEAAU01@XZ

// FUNCTION: SHH 0x10cc0270 ?Insert@?$THash@PAUTProfilerInstance@@@@QAE_NIPAUTProfilerInstance@@@Z

// FUNCTION: SHH 0x10cc0300 ?FindItem@?$THash@PAUTProfilerInstance@@@@QBE?AUiterator@1@I@Z

// FUNCTION: SHH 0x10cc03c0 ?Clear@?$THash@PAUTProfilerInstance@@@@QAEXXZ

// FUNCTION: SHH 0x10cc0460 ?AllocNode@?$THash@PAUTProfilerInstance@@@@IAEPAUTHashNode@1@XZ

// FUNCTION: SHH 0x10cc04e0 ?FreeNode@?$THash@PAUTProfilerInstance@@@@IAEXPAUTHashNode@1@@Z

