#ifndef TPROFILERTREE_H
#define TPROFILERTREE_H

#include <windows.h>
#include "StdHash.h"

struct TProfilerTreeDescription;

struct TProfilerInstance
{
	TProfilerInstance(TProfilerTreeDescription* pDescription, TProfilerInstance* pParent)
	{
		m_pDescription = pDescription;
		m_pParent = pParent;
		m_startTime.QuadPart = 0;
		m_nDeltaTicks = 0;
		m_nTotalTicks = 0;
		m_nDeltaCalls = 0;
		m_nTotalCalls = 0;
	}
	float GetTotalTime();
	float GetDeltaTime();
	float GetAverageTime();
	float GetAverageDeltaTime();
	void ResetDelta();
	static float GetFrequency();

protected:
	void BeginProfiler();
	void EndProfiler();

private:
	// Member names describe their use in the PC counter and cache routines.
	TProfilerTreeDescription* m_pDescription;
	TProfilerInstance* m_pParent;
	LARGE_INTEGER m_startTime;
	__int64 m_nDeltaTicks;
	__int64 m_nTotalTicks;
	__int64 m_nDeltaCalls;
	__int64 m_nTotalCalls;
};

// The entry the standard interface keeps a stack of (TIF_BaseGlobal::unk8B8). Only the member the PC routines
// read is known.
struct TProfilerDescription
{
	int unk0;
	int unk4;
	int unk8;
	TProfilerInstance* m_pCurrentInstance; /* +0xC */
};

// A description that keeps one instance per parent instance, so the same profiler reports each call path apart.
struct TProfilerTreeDescription : TProfilerDescription
{
	static void CleanUp();

protected:
	void UpdateProfilerInstanceCache();

	int unk10;
	TProfilerInstance* m_pCurrentParent; /* +0x14, the parent instance m_pCurrentInstance belongs to */
	THash<TProfilerInstance*> m_dInstances; /* +0x18, keyed by the parent instance */
	TProfilerTreeDescription* m_pNext; /* +0x34 */
	static TProfilerTreeDescription* sm_pFirst;
};

#endif
