#include "TProfilerTree.h"
#include "StdHash.h"

float TProfilerInstance::GetTotalTime() // FUNCTION: SHH 0x10cbfb70
{
	return m_nTotalTicks / GetFrequency();
}

float TProfilerInstance::GetDeltaTime() // FUNCTION: SHH 0x10cbfba0
{
	return m_nDeltaTicks / GetFrequency();
}

float TProfilerInstance::GetAverageTime() // FUNCTION: SHH 0x10cbfbd0
{
	return m_nTotalCalls ? GetTotalTime() / m_nTotalCalls : 0.0;
}

float TProfilerInstance::GetAverageDeltaTime() // FUNCTION: SHH 0x10cbfc20
{
	return m_nDeltaCalls ? GetDeltaTime() / m_nDeltaCalls : 0.0;
}

void TProfilerInstance::ResetDelta() // FUNCTION: SHH 0x10cbfc70
{
	m_nDeltaTicks = 0;
	m_nDeltaCalls = 0;
}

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

void TProfilerInstance::BeginProfiler() // FUNCTION: SHH 0x10cbfd30
{
	QueryPerformanceCounter(&m_startTime);
	++m_nDeltaCalls;
	++m_nTotalCalls;
}

void TProfilerInstance::EndProfiler() // FUNCTION: SHH 0x10cbfd80
{
	LARGE_INTEGER elapsed;
	QueryPerformanceCounter(&elapsed);
	elapsed.QuadPart -= m_startTime.QuadPart;
	m_nDeltaTicks += elapsed.QuadPart;
	m_nTotalTicks += elapsed.QuadPart;
}

// STUB: SHH 0x10cbfde0 ?CleanUp@TProfilerTreeDescription@@SAXXZ // Needs the original profiler description and placement-owned hash lifetime.
// STUB: SHH 0x10cbfe40 ?UpdateProfilerInstanceCache@TProfilerTreeDescription@@IAEXXZ // Needs the original profiler description and thread-local engine interface.

// FUNCTION: SHH 0x10cc00e0 ??0iterator@?$THash@PAUTProfilerInstance@@@@QAE@PBU1@@Z
template THash<TProfilerInstance*>::iterator::iterator(const THash<TProfilerInstance*>*);
// FUNCTION: SHH 0x10cc0130 ??Eiterator@?$THash@PAUTProfilerInstance@@@@QAE?AU01@H@Z
template THash<TProfilerInstance*>::iterator THash<TProfilerInstance*>::iterator::operator++(int);
// FUNCTION: SHH 0x10cc01a0 ??Eiterator@?$THash@PAUTProfilerInstance@@@@QAEAAU01@XZ
template THash<TProfilerInstance*>::iterator& THash<TProfilerInstance*>::iterator::operator++();
// STUB: SHH 0x10cc0270 ?Insert@?$THash@PAUTProfilerInstance@@@@QAE_NIPAUTProfilerInstance@@@Z // The shared hash inserts in a different instruction order.
template bool THash<TProfilerInstance*>::Insert(unsigned int, TProfilerInstance*);
// STUB: SHH 0x10cc0300 ?FindItem@?$THash@PAUTProfilerInstance@@@@QBE?AUiterator@1@I@Z // The shared hash lookup has a different loop and return shape.
template THash<TProfilerInstance*>::iterator THash<TProfilerInstance*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x10cc03c0 ?Clear@?$THash@PAUTProfilerInstance@@@@QAEXXZ
template void THash<TProfilerInstance*>::Clear();
// STUB: SHH 0x10cc0460 ?AllocNode@?$THash@PAUTProfilerInstance@@@@IAEPAUTHashNode@1@XZ // The shared hash allocation path differs from this object.
template THash<TProfilerInstance*>::THashNode* THash<TProfilerInstance*>::AllocNode();
// FUNCTION: SHH 0x10cc04e0 ?FreeNode@?$THash@PAUTProfilerInstance@@@@IAEXPAUTHashNode@1@@Z
template void THash<TProfilerInstance*>::FreeNode(THash<TProfilerInstance*>::THashNode*);
