// StdTimer.h -- the profiling timers. Partial: TTimerManager and TScopeTimer.
#ifndef STDTIMER_H
#define STDTIMER_H

enum ETimerGroup {
	TIMERCAT_INVALID = -1,
	TIMERCAT_UNCATEGORIZED = 0,
	TIMERCAT_SYSTEM = 1,
	TIMERCAT_RENDERING = 2,
	TIMERCAT_CHARACTER = 3,
	TIMERCAT_SCRIPT = 4,
	TIMERCAT_GAMEPLAY = 5,
	TIMERCAT_HAVOK = 6,
	TIMERCAT_FX = 7,
	TIMERCAT_ANIMENGINE = 8,
	TIMERCAT_DEBUG = 9,
	TIMERCAT_AI = 10,
	TIMERCAT_STREAMING = 11,
	TIMERCAT_THREAD_SYNCHRONIZATION = 12,
	TIMERCAT_AUDIO = 13,
	TIMERCAT_INIT = 14,
	TIMERCAT_RENDERTHREAD = 15,
	TIMERCAT_GPUTHREAD = 16,
	TIMERCAT_COUNT = 17,
}; // sizeof 0x4

// The X360 PDB records no line of this class in the header (every method is in stdos\stdtimer.cpp); it is placed
// above TScopeTimer, which uses it.
struct TTimer;
struct TFileName;
struct TTimerManagerContext;
struct TString;
struct TTimerManager {
private:
	TTimerManager();
	~TTimerManager();
public:
	static void Init(); // stdtimer.cpp:170
	static void Shutdown(); // stdtimer.cpp:189
	static void OnMapUnload(); // stdtimer.cpp:210
	static void OnHeapReset(); // stdtimer.cpp:278
	static void PushGroup(char* pFile, int line, ETimerGroup group); // stdtimer.cpp:353
	static void PopGroup(ETimerGroup group); // stdtimer.cpp:363
	static void PushTimer(char* pFile, int line, const char* pValue); // stdtimer.cpp:373
	static void XboxPushTimer(char* pFile, int line, const char* pValue); // stdtimer.cpp:383
	static void PopTimer(char* pFile, int line); // stdtimer.cpp:393
	static void XboxPopTimer(char* pFile, int line); // stdtimer.cpp:403
	static bool SetTimer(const char* pDesc); // stdtimer.cpp:413
	static void SetTimerExplicit(ETimerGroup group, const char* pDesc, int numHits, unsigned __int64 value, int contextIndex); // stdtimer.cpp:424
	static bool MakeTimerActive(TTimer* pTimer); // stdtimer.cpp:442
	static TTimer* GetCurrent(); // stdtimer.cpp:453
	static void LockGroup(bool locked); // stdtimer.cpp:464
	static TTimer* CacheTimer(ETimerGroup group, const char* pDesc); // stdtimer.cpp:474
	static void DisableGroup(ETimerGroup group); // stdtimer.cpp:485
	static void LogTimer(ETimerGroup group, const TFileName* pOutputFile); // stdtimer.cpp:495
	static void Update(int contextIndex); // stdtimer.cpp:505
	static void Clear(); // stdtimer.cpp:521
	static bool SetProfileTimerName(const char* pName); // stdtimer.cpp:531
	static bool IsProfiling(); // stdtimer.cpp:542
	static const char* GetProfileName(); // stdtimer.cpp:553
	static bool GetTimerStack(const char** dDesc, int& count, int maxCount); // stdtimer.cpp:564
	static TTimerManagerContext* GetTimerContext(); // stdtimer.cpp:575
	static TTimerManagerContext* GetOtherTimerContext(int index); // stdtimer.cpp:584
	static int GetTimerContextIndex();
	static unsigned __int64 ConvertMsToClocks(float ms); // stdtimer.cpp:608
	static float ConvertClocksToFrame(unsigned __int64 clocks, unsigned int fps); // stdtimer.cpp:616
	static unsigned __int64 GetClocksDelta(unsigned __int64 clocksStart); // stdtimer.cpp:625
	static float GetClocksDeltaAndConvertMs(unsigned __int64 clocksStart); // stdtimer.cpp:632
	static float ConvertDeltaClocksToMs(unsigned __int64 endTime, unsigned __int64 startTime); // stdtimer.cpp:642
	static float ConvertDeltaClocksToSec(unsigned __int64 endTime, unsigned __int64 startTime); // stdtimer.cpp:651
	static TString GetDate(); // stdtimer.cpp:660
	static float GetCPUClocksPerMillisecond(); // stdtimer.cpp:683
	static unsigned __int64 GetClocks(); // stdtimer.cpp:691
	static unsigned __int64 GetClocksPerSecond(); // stdtimer.cpp:696
	static float AdjustClocksForResolution(unsigned __int64 clocks); // stdtimer.cpp:712
	static float GetTimeStampInSec(); // stdtimer.cpp:717
	static float GetTimeStampInMS(); // stdtimer.cpp:724
	static float ConvertClocksToMs(unsigned __int64 clocks); // stdtimer.cpp:731
	static float ConvertClocksToSec(unsigned __int64 clocks); // stdtimer.cpp:739
	static unsigned __int64 GetTimeStamp(); // stdtimer.cpp:593
	static const char* CategoryEnumName(ETimerGroup group); // stdtimer.cpp:747
}; // sizeof 0x1




































































































































































































































































































struct TScopeTimer
{
	char* FILE; /* +0x000 */
	int LINE; /* +0x004 */
	TScopeTimer(char* pFile, int line, const char* pValue)
	{
		FILE = pFile;
		LINE = line;

		TTimerManager::PushTimer(FILE, LINE, pValue);




	}

	~TScopeTimer() // emitted out of line at 0x101b1920 (GameDecalManager.obj)
	{
		TTimerManager::PopTimer(FILE, LINE);
	}
}; // sizeof 0x8

#endif
