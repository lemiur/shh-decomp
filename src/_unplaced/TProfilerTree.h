#ifndef TPROFILERTREE_H
#define TPROFILERTREE_H

#include <windows.h>

struct TProfilerTreeDescription;

struct TProfilerInstance
{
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
	unsigned int m_nThreadID;
	LARGE_INTEGER m_startTime;
	__int64 m_nDeltaTicks;
	__int64 m_nTotalTicks;
	__int64 m_nDeltaCalls;
	__int64 m_nTotalCalls;
};

#endif
