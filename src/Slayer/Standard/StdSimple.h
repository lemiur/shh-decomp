#ifndef STDSIMPLE_H
#define STDSIMPLE_H

#include "StdString.h"
#include "StdMemory.h"
#include "StdCriticalSection.h"

struct TEInterface;

enum TWarningCategory {
	WARNING_Animation = 0,
	WARNING_Audio = 1,
	WARNING_Cinematics = 2,
	WARNING_CharacterArt = 3,
	WARNING_Design = 4,
	WARNING_EnvironmentalArt = 5,
	WARNING_FXArt = 6,
	WARNING_Scripting = 7,
	WARNING_LevelDesign = 8,
	WARNING_MiscArt = 9,
	WARNING_Programming = 10,
	WARNING_Count = 11,
}; // sizeof 0x4

enum TErrorToUser {
	ERROR_BADDISK_CANTCONTINUE = 0,
	ERROR_BADDISK_ALLOWCONTINUE = 1,
	ERROR_COUNT = 2,
}; // sizeof 0x4

struct TEInterface;
struct TString;
struct TCrcPathList;
struct TProfilerDescription;

// One entry of the crash-description stack (TIF_BaseGlobal::m_aCrashDescriptionStack).
struct TCrashDescriptionHelper {
	TCrashDescriptionHelper(const char* pszDesc, bool bTrace); // stdsimple.h:277
	~TCrashDescriptionHelper(); // stdsimple.h:278
	const char* m_pszDesc; /* +0x000 */
	unsigned int m_nThreadID; /* +0x004 */
	int m_nIndex; /* +0x008 */
}; // sizeof 0xC

// The offsets are the PC ones. The PC build has the profiler entries (unk5C to unk6C, m_nProfilerListTotal,
// unk8B8, unk10B8), which the X360 PDB does not record: their names are open, except m_nProfilerListTotal,
// which an assert names.
struct TIF_BaseGlobal {
	enum EProfilerData {
		eTotalProfilerTreeSize = 512,
	}; // sizeof 0x4
	enum ETraceDescriptStack {
		eTraceDescriptionStack = 256,
	}; // sizeof 0x4
	TEInterface* pIF; /* +0x000 */
	void (*pLog)(const char*); /* +0x004 */
	void (*pTrace)(const char*); /* +0x008 */
	void (*pError)(const char*); /* +0x00C */
	void (*pWarning)(TWarningCategory, const char*); /* +0x010 */
	bool (*pAbort)(const char*); /* +0x014 */
	void (*pRelaunch)(const TString&); /* +0x018 */
	void (*pNetLog)(const char*, const char*); /* +0x01C */
	void (*ErrorToUser)(TErrorToUser, bool, const TString&); /* +0x020 */
	const char*(*RegisterString)(const char*); /* +0x024 */
	void (*AddStringRef)(char*); /* +0x028 */
	void (*UnregisterString)(char*); /* +0x02C */
	void (*IndicateStringUse)(char*); /* +0x030 */
	void (*QueryStringAllocs)(int&, bool); /* +0x034 */
	void (*ClearStringUseCounts)(); /* +0x038 */
	void (*LogStrings)(); /* +0x03C */
	void (*EnableCrashStack)(bool); /* +0x040 */
	void (*PushCrashDescription)(TCrashDescriptionHelper*, const char*, bool); /* +0x044 */
	void (*PopCrashDescription)(TCrashDescriptionHelper*); /* +0x048 */
	int (*GetCrashStackTotal)(); /* +0x04C */
	TCrashDescriptionHelper*(*GetCrashStackItem)(int); /* +0x050 */
	int (*GetTraceStackTotal)(); /* +0x054 */
	const char*(*GetTraceStackItem)(int); /* +0x058 */
	void (*unk5C)(TProfilerDescription*); /* +0x05C, set to _PushProfilerDescription */
	int (*unk60)(); /* +0x060, set to _GetProfilerDescriptionCount */
	TProfilerDescription*(*unk64)(int); /* +0x064, set to _GetProfilerDescription */
	TProfilerDescription*(*unk68)(); /* +0x068, set to _GetCurrentParentDescription */
	void (*unk6C)(TProfilerDescription*); /* +0x06C, set to _SetCurrentParentDescription */
	const char*(*GetRoot)(); /* +0x070 */
	int (*GetRootLength)(); /* +0x074 */
	void (*SetRoot)(const char*); /* +0x078 */
	TCrcPathList*(*GetPathList)(); /* +0x07C */














































	// Starts without any functions, so that StdInterfaceAssign() takes over only those that the caller fills
	// in. The counter pointers refer to the global counters of the memory system.
	TIF_BaseGlobal() // FUNCTION: SHH 0x10097c00
	{
		pIF = 0;
		m_threadId = 0;

		pLog = 0;
		pTrace = 0;
		pError = 0;
		pWarning = 0;
		pNetLog = 0;
		pAbort = 0;
		pRelaunch = 0;

		AddStringRef = 0;
		RegisterString = 0;
		UnregisterString = 0;
		QueryStringAllocs = 0;
		IndicateStringUse = 0;
		LogStrings = 0;
		ClearStringUseCounts = 0;

		GetRoot = 0;
		SetRoot = 0;
		GetRootLength = 0;
		GetPathList = 0;

		ErrorToUser = 0;

		EnableCrashStack = 0;
		PushCrashDescription = 0;
		PopCrashDescription = 0;
		GetCrashStackTotal = 0;
		GetCrashStackItem = 0;
		GetTraceStackTotal = 0;
		GetTraceStackItem = 0;

		m_nCrashStackTotal = 0;
		m_nTraceStackTotal = 0;

		m_memAllocForTimers = &g_memAllocForTimers;
		m_memFreeForTimers = &g_memFreeForTimers;
		m_memBytesLoaded = &g_memBytesLoaded;
		m_memAtomsLoaded = &g_memAtomsLoaded;
		m_memBytesLoaded_2 = &g_memBytesLoaded_2;
		m_memAtomsLoaded_2 = &g_memAtomsLoaded_2;
		m_memAllocs = &g_memAllocs;
		m_memFrees = &g_memFrees;
		m_timeDiskSerialize = &g_timeDiskSerialize;

		m_bEnableCrashStack = true;

		for (int i = 0; i < eTraceDescriptionStack; i++) m_aTraceDescriptionStack[i] = 0;

		unk5C = 0;
		unk60 = 0;
		unk64 = 0;
		unk68 = 0;
		unk6C = 0;
		m_nProfilerListTotal = 0;
		unk10B8 = 0;












	}

	int* m_memAllocForTimers; /* +0x080 */
	int* m_memFreeForTimers; /* +0x084 */
	int* m_memBytesLoaded; /* +0x088 */
	int* m_memAtomsLoaded; /* +0x08C */
	int* m_memBytesLoaded_2; /* +0x090 */
	int* m_memAtomsLoaded_2; /* +0x094 */
	int* m_memAllocs; /* +0x098 */
	int* m_memFrees; /* +0x09C */
	float* m_timeDiskSerialize; /* +0x0A0 */
	unsigned int m_threadId; /* +0x0A4 */
	bool m_bEnableCrashStack; /* +0x0A8 */
	int m_nCrashStackTotal; /* +0x0AC */
	TCrashDescriptionHelper* m_aCrashDescriptionStack[eTraceDescriptionStack]; /* +0x0B0 */
	int m_nTraceStackTotal; /* +0x4B0 */
	const char* m_aTraceDescriptionStack[eTraceDescriptionStack]; /* +0x4B4 */
	int m_nProfilerListTotal; /* +0x8B4 */
	TProfilerDescription* unk8B8[eTotalProfilerTreeSize]; /* +0x8B8 */
	TProfilerDescription* unk10B8; /* +0x10B8, the profiler's current parent description */
}; // sizeof 0x10BC
// The shared functions and data of the engine (log, strings, crash stack, root folder), with a version.
struct TIF_Standard {
	int version; /* +0x004 */
	unsigned int flags; /* +0x008 */
	char desc[32]; /* +0x00C */
	int size; /* +0x02C */
	void* pReserved; /* +0x030 */
	bool fInterfaceLock; /* +0x034 */
	TIF_BaseGlobal base; /* +0x038 */
	TIF_Standard(int _version, const char* _desc, unsigned int _flags, int strucSize); // stdsimple.cpp:273
	TIF_Standard(const TIF_Standard& source); // stdsimple.cpp:261
	virtual ~TIF_Standard(); // vtbl slot 0, stdsimple.cpp:286
}; // sizeof 0x10F4

extern TIF_Standard* IStandard;
// Puts a description of the current work on the crash stack for as long as this object exists.
inline TCrashDescriptionHelper::TCrashDescriptionHelper(const char* pszDesc, bool bTrace)
{
	IStandard->base.PushCrashDescription(this, pszDesc, bTrace);
}
// Takes the description off the crash stack again.
inline TCrashDescriptionHelper::~TCrashDescriptionHelper()
{
	IStandard->base.PopCrashDescription(this);
}

// The macro's name is unrecorded. The PDB retains the generated local names.
#define CRASH_TRACE_LOCAL2(prefix, n) prefix##n
#define CRASH_TRACE_LOCAL(prefix, n) CRASH_TRACE_LOCAL2(prefix, n)
#define CRASH_TRACE_STRING2(n) #n
#define CRASH_TRACE_STRING(n) CRASH_TRACE_STRING2(n)
#define CRASH_TRACE() TCrashDescriptionHelper CRASH_TRACE_LOCAL(aCrashDescriptionHelperA_, __LINE__)(__FILE__ "(" CRASH_TRACE_STRING(__LINE__) ") : " __FUNCTION__, true)
#define CRASH_TRACE_LABEL(pDesc) TCrashDescriptionHelper CRASH_TRACE_LOCAL(aCrashDescriptionHelperB_, __LINE__)(pDesc, false)

extern int g_numEngineWarnings; // StdAssert.cpp

bool CmpInterface(const TIF_Standard* i1, const TIF_Standard* i2); // stdsimple.cpp:293
bool CmpInterface(const TIF_Standard* i1, const char* pDesc, int size, int ver); // stdsimple.cpp:301
const TIF_Standard* StdGetInterface(); // stdsimple.cpp:311
TIF_Standard* StdDupInterface(); // stdsimple.cpp:315
void StdInterfaceLock(bool fLock); // stdsimple.cpp:319
void StdInterfaceAssign(const TIF_BaseGlobal& source); // stdsimple.cpp:323
void StdInterfaceReset(); // stdsimple.cpp:393
void StdSetInterface(TIF_Standard* pSrc); // stdsimple.cpp:447
unsigned int StdCreateUniqueId(const char* szInput); // stdsimple.cpp:1542
unsigned int StdCreateUniqueId(const unsigned char* pInput, int nLength); // stdsimple.cpp:1548

// The home of the message helpers is not recorded (the X360 build inlines them all); they are kept with
// the interface they call.
class TErrorString;
// Emitted out of line at 0x1007ed30 (StdMathMatrix.obj).
inline void Log(const TErrorString& msg)
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	IStandard->base.pLog(msg.GetBuffer());
}
// Sends a message to the trace output; only one thread at a time can do so.
inline void Trace(const TErrorString& msg)
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	IStandard->base.pTrace(msg.GetBuffer());
}
// Passes a fatal error to the installed handler. The default handler ends the program.
inline bool Abort(const TErrorString& msg) // FUNCTION: SHH 0x10094cc0
{
	return IStandard->base.pAbort(msg.GetBuffer());
}
// Counts a warning and passes it to the installed handler with the area of the game that it concerns.
inline void Warning(TWarningCategory category, const TErrorString& msg) // FUNCTION: SHH 0x100b6ae0
{
	g_numEngineWarnings++;
	IStandard->base.pWarning(category, msg.GetBuffer());
}

extern const char* WARNING_CATEGORY_NAMES[WARNING_Count]; // StdSimple.cpp






















// Rectangle stored as one corner with a width and a height.
struct TRectangle
{
	float x; /* +0x000 */
	float y; /* +0x004 */
	float width; /* +0x008 */
	float height; /* +0x00C */
	TRectangle() {}
	TRectangle(const TRectangle& pSrc) { x = pSrc.x; y = pSrc.y; width = pSrc.width; height = pSrc.height; } // emitted out of line at 0x11075b60
	TRectangle(float pX, float pY, float pW, float pH) { x = pX; y = pY; width = pW; height = pH; } // emitted out of line at 0x11145b60
	void Set(const TRectangle&);
	void Set(float pX, float pY, float pW, float pH) { x = pX; y = pY; width = pW; height = pH; }
	bool Constrain(const TRectangle&);
	void Extend(const TRectangle&);
	bool operator==(const TRectangle&) const;
	bool operator!=(const TRectangle&) const;
}; // sizeof 0x10

#endif
