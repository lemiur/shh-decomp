#ifndef STDSIMPLE_H
#define STDSIMPLE_H

#include "StdString.h"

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
struct TCrashDescriptionHelper;
struct TCrcPathList;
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
	// The PC build has 5 more pointers somewhere between pAbort and GetRoot (GetRoot is at +0x070). Their
	// place is not pinned; the offsets in the comments from here on are the X360 ones.
	void* unk5C[5];
	const char*(*GetRoot)(); /* +0x05C */
	int (*GetRootLength)(); /* +0x060 */
	void (*SetRoot)(const char*); /* +0x064 */
	TCrcPathList*(*GetPathList)(); /* +0x068 */
	TIF_BaseGlobal(); // stdsimple.h:135
	int* m_memAllocForTimers; /* +0x06C */
	int* m_memFreeForTimers; /* +0x070 */
	int* m_memBytesLoaded; /* +0x074 */
	int* m_memAtomsLoaded; /* +0x078 */
	int* m_memBytesLoaded_2; /* +0x07C */
	int* m_memAtomsLoaded_2; /* +0x080 */
	int* m_memAllocs; /* +0x084 */
	int* m_memFrees; /* +0x088 */
	float* m_timeDiskSerialize; /* +0x08C */
	unsigned int m_threadId; /* +0x090 */
	bool m_bEnableCrashStack; /* +0x094 */
	int m_nCrashStackTotal; /* +0x098 */
	TCrashDescriptionHelper* m_aCrashDescriptionStack[256]; /* +0x09C */
	int m_nTraceStackTotal; /* +0x49C */
	const char* m_aTraceDescriptionStack[256]; /* +0x4A0 */
}; // sizeof 0x8A0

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
}; // sizeof 0x8D8

extern TIF_Standard* IStandard;
extern int g_numEngineWarnings;

// The home of the message helpers is not recorded (the X360 build inlines them all); they are kept with
// the interface they call.
class TErrorString;
void Log(const TErrorString& msg);

inline bool Abort(const TErrorString& msg) // FUNCTION: SHH 0x10094cc0
{
	return IStandard->base.pAbort(msg.GetBuffer());
}

inline void Warning(TWarningCategory category, const TErrorString& msg) // FUNCTION: SHH 0x100b6ae0
{
	g_numEngineWarnings++;
	IStandard->base.pWarning(category, msg.GetBuffer());
}

#endif
