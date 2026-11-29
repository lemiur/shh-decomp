#ifndef STDFUNCPROFILER_H
#define STDFUNCPROFILER_H

#include "StdDynArray.h"
#include "StdHashString.h"

struct TTimerManagerContext;

struct TFunctionProfiler
{
	enum { RunUntilShutdown = 0 };

	struct TEntry
	{
		TEntry() : m_count(0), m_mark(0), m_ms(0.0f), m_high(0.0f), m_frame(0), m_frameCount(0), m_frameMs(0.0f)
		{
			m_name[0] = 0;
		}

		char m_name[48];
		int m_count;
		unsigned __int64 m_mark;
		float m_ms;
		float m_high;
		int m_frame;
		int m_frameCount;
		float m_frameMs;
	};

	TFunctionProfiler();
	~TFunctionProfiler();
	void Start(int maxFrames);
	void Stop(bool logOutput);
	void AdvanceFrame();
	void Output();
	bool IsActive() const { return m_active; }
	void SetMaxTimedFrames(int);
	int GetCurrentFrame() const { return m_curFrame; }
	int GetMaxTimedFrames() const { return m_maxTimedFrames; }
	float GetTotalFrameTime() const { return m_totalFrameTime; }
	void GetSortedList(TArray<TEntry*>& sortedList, bool frameSort);
	int Insert(const char* name);
	bool BeginTimer(const char* name);
	void EndTimer(const char* name);

private:
	bool BeginTimer(int id);
	void EndTimer(int uid);
	static int SortEntries_ByTotal(TEntry* const* p1, TEntry* const* p2);
	static int SortEntries_ByFrame(TEntry* const* p1, TEntry* const* p2);

	enum { MaxTimerEntries = 1 };
	typedef THashString<int, 101> TEntryIDHash;
	bool m_active;
	bool m_frozen;
	unsigned int m_beginMs;
	unsigned int m_lastID;
	float m_totalTime;
	int m_frameStack;
	float m_totalFrameTime;
	TEntryIDHash m_entryIDHash;
	TEntry m_entries[MaxTimerEntries];
	int m_curFrame;
	int m_maxTimedFrames;
	int m_nextEntry;
	float m_cpuClocksPerMillisecondRcp;
};

struct TFunctionProfilers
{
	TFunctionProfilers(const TTimerManagerContext* pTimerMgr);
	~TFunctionProfilers();
	void AdvanceFrame();
	TFunctionProfiler* GetScriptFuncProfiler() { return m_pScriptFuncProfiler; }
	TFunctionProfiler* GetGenericProfiler() { return m_pGenericProfiler; }

private:
	TFunctionProfiler* m_pScriptFuncProfiler;
	TFunctionProfiler* m_pGenericProfiler;
};

#endif
