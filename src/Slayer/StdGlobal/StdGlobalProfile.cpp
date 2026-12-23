// flags: /O2 /Ob2
#include "StdGlobalProfile.h"
#include "StdDynArray.hpp"
#include "../Standard/StdSimple.h"
#include <intrin.h>
#include <string.h>
// Named cycle timers for profiling code by hand. The results go to the log.
struct TImpProfile : public TDebugProfile
{
	enum { CASE_COUNT = 16 };
	struct TTimer
	{
		const char* pData;
		bool enabled;
		bool isTiming;
		unsigned int count;
		unsigned int cycles;
		int saveTime;
		int disableCount;
		int _case[CASE_COUNT];
	};
	TTimer dummy;
	TArray<TTimer> dTimer;
	TTimer* pActive;

	TImpProfile();
	virtual void Enable(const char* pName);
	virtual void Disable(const char* pName);
	virtual void Case(const char* pName, int x);
	virtual void Begin(const char* pName);
	virtual void End(const char* pName, int abortCount);
	virtual void Summary(const char* pName);
	virtual void Close();
private:
	TTimer* Find(const char* pName, bool create);
};


// Starts with no timers. The active timer points to an unused dummy.
inline TImpProfile::TImpProfile() // FUNCTION: SHH 0x10f10fd0
{
	pActive = &dummy; dummy.pData = 0; }
inline void TImpProfile::Enable(const char* pName) // FUNCTION: SHH 0x10f11980
{
	TTimer* pTimer = Find(pName, true);
	pTimer->enabled = true;
}
// Stops a timer from counting and counts how often it was disabled. Creates the timer if needed.
inline void TImpProfile::Disable(const char* pName) // FUNCTION: SHH 0x10f119a0
{
	TTimer* pTimer = Find(pName, true);
	++pTimer->disableCount;
	pTimer->enabled = false;
}
// Counts one hit of a numbered case (0 to 15) under a timer, unless the timer is disabled.
inline void TImpProfile::Case(const char* pName, int x) // FUNCTION: SHH 0x10f119c0
{
	ASSERTMSG(x >= 0 && x < CASE_COUNT, TString("Can only track %d unique cases (you passed in %d)", CASE_COUNT, x));

	TTimer* pTimer = Find(pName, true);
	if (pTimer->enabled)
		++pTimer->_case[x];

}
// Stores the processor's cycle counter as the start time. Creates the timer if needed.
inline void TImpProfile::Begin(const char* pName) // FUNCTION: SHH 0x10f11ae0 // ORIGINAL-ASM: original PC inline __asm rdtsc into zero-init local (checked __rdtsc() under /O2 /Ob2: eliminates t=0 and stores eax directly; retail keeps dead mov [esp+4],0 + rdtsc + stack store/reload; X360 skips lines 76-88 and stores literal 0); needs owner ruling on counting ORIGINAL-ASM functions
{
	TTimer* pTimer = Find(pName, true);
	int t = 0;
	__asm {
		rdtsc
		mov t, eax
	}
	pTimer->saveTime = t;
	pTimer->isTiming = true;






















}
// If the timer is enabled, adds the cycles since Begin(). At abortCount runs, logs all timers and aborts.
inline void TImpProfile::End(const char* pName, int abortCount) // FUNCTION: SHH 0x10f11b20 // ORIGINAL-ASM: original PC inline __asm rdtsc into zero-init local (checked __rdtsc() under /O2 /Ob2: eliminates t=0 and stack round-trip; retail keeps dead mov [esp+18h],0 + rdtsc + stack store/reload; X360 skips lines 108-119 and accumulates 0 - saveTime); needs owner ruling on counting ORIGINAL-ASM functions
{
	TTimer* pTimer = Find(pName, true);
	if (pTimer->enabled)
	{
		int t = 0;
		__asm {
			rdtsc
			mov t, eax
		}
		pTimer->cycles += t - pTimer->saveTime;
		if (++pTimer->count == static_cast<unsigned int>(abortCount))
		{
			Close();
			Abort(TErrorString("Timer %s called abort!", pName));
		}
	}




















}
// Logs a timer's runs, average cycles and case counts; nothing if it never ran. Aborts on an unknown name.
inline void TImpProfile::Summary(const char* pName) // FUNCTION: SHH 0x10f11c00
{
	TTimer* pTimer = Find(pName, false);
	if (pTimer->count)
	{
		IStandard->base.pLog(TString("	%6d [%7d avg_cyc] [%4d disabled/enabled] : %s", pTimer->count,
			pTimer->cycles / pTimer->count, pTimer->disableCount, pTimer->pData).GetBufPtr());
		for (int i = 0; i < CASE_COUNT; ++i)
			if (pTimer->_case[i])
				IStandard->base.pLog(TString("		[case %d] %d count", i, pTimer->_case[i]).GetBufPtr());
	}


}
// Sorts the timers by name and logs a summary of each. The timers are kept.
inline void TImpProfile::Close() // FUNCTION: SHH 0x10f11280
{
	if (dTimer.Length() != 0)
	{
	IStandard->base.pLog(TString("==> Logging all timers").GetBufPtr());

	for (int i = 0; i < dTimer.Length() - 1; ++i)
		for (int j = i + 1; j < dTimer.Length(); ++j)
			if (StrCmp(dTimer[i].pData, dTimer[j].pData) > 0)
			{
				TTimer tmp = dTimer[i];
				dTimer[i] = dTimer[j];
				dTimer[j] = tmp;
			}

	for (int i = 0; i < dTimer.Length(); ++i)
		Summary(dTimer[i].pData);
	}




}

// Finds a timer by name. If there is none, adds an enabled one with zero counts, or aborts when create is
// false.
inline TImpProfile::TTimer* TImpProfile::Find(const char* pName, bool create) // FUNCTION: SHH 0x10f11820
{
	for (int i = 0; i < dTimer.Length(); ++i)
		if (strcmp(dTimer[i].pData, pName) == 0)
			return &dTimer[i];

	if (!create)
		Abort(TErrorString("Couldn't find timer '%s'", pName));

	TTimer timer;
	timer.pData = pName;
	timer.enabled = true;
	timer.isTiming = false;
	timer.count = 0;
	timer.cycles = 0;
	timer.disableCount = 0;
	MemSet(timer._case, 0, sizeof(timer._case));
	return &dTimer.At(dTimer.Add(timer));







}


// Creates the profiler. The caller owns the returned object.
TDebugProfile* TDebugProfile::Init() // FUNCTION: SHH 0x10f114b0
{
	return new TImpProfile;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f10e00 ??0TDebugProfile@@QAE@XZ
// FUNCTION: SHH 0x10f10fa0 ??_G?$TArray@UTTimer@TImpProfile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f10e10 ??0?$TArray@UTTimer@TImpProfile@@@@QAE@XZ
// FUNCTION: SHH 0x10f10e40 ?OnHeapSwitch@?$TArray@UTTimer@TImpProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10f10e60 ?Length@?$TArray@UTTimer@TImpProfile@@@@QBEHXZ
// FUNCTION: SHH 0x10f10e70 ?Begin@?$TArray@UTTimer@TImpProfile@@@@QAEPAUTTimer@TImpProfile@@XZ
// FUNCTION: SHH 0x10f10e80 ?End@?$TArray@UTTimer@TImpProfile@@@@QAEPAUTTimer@TImpProfile@@XZ
// FUNCTION: SHH 0x10f10e90 ??$DestroyOpt@PAUTTimer@TImpProfile@@@detail@opt@@YAXPAUTTimer@TImpProfile@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f10ea0 ??$Destroy@PAUTTimer@TImpProfile@@@opt@@YAXPAUTTimer@TImpProfile@@0@Z
// FUNCTION: SHH 0x10f10eb0 ??1?$TArray@UTTimer@TImpProfile@@@@UAE@XZ
// FUNCTION: SHH 0x10f10f50 ?OnHeapReset@?$TArray@UTTimer@TImpProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10f11020 ?IsPtrType@?$type_utils@UTTimer@TImpProfile@@@@SA_NXZ
// FUNCTION: SHH 0x10f11030 ?IsInGlobalHeap@?$type_utils@UTTimer@TImpProfile@@@@SA_NABUTTimer@TImpProfile@@@Z
// FUNCTION: SHH 0x10f11040 ?At@?$TArray@UTTimer@TImpProfile@@@@QAEAAUTTimer@TImpProfile@@H@Z
// FUNCTION: SHH 0x10f11100 ?Allocate@?$TArray@UTTimer@TImpProfile@@@@CAPAUTTimer@TImpProfile@@H@Z
// FUNCTION: SHH 0x10f11130 ??$placement_new@UTTimer@TImpProfile@@U12@@@YAPAUTTimer@TImpProfile@@PAXABU01@@Z
// FUNCTION: SHH 0x10f11160 ??A?$TArray@UTTimer@TImpProfile@@@@QAEAAUTTimer@TImpProfile@@H@Z
// FUNCTION: SHH 0x10f11170 ?Erase@?$TArray@UTTimer@TImpProfile@@@@QAEXPAUTTimer@TImpProfile@@0@Z
// FUNCTION: SHH 0x10f11200 ??$UninitializedCopyOpt@PAUTTimer@TImpProfile@@PAU12@@detail@opt@@YAXPAUTTimer@TImpProfile@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f11240 ??$MoveOpt@PAUTTimer@TImpProfile@@PAU12@@detail@opt@@YAXPAUTTimer@TImpProfile@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f11450 ??$UninitializedCopy@PAUTTimer@TImpProfile@@PAU12@@opt@@YAXPAUTTimer@TImpProfile@@00@Z
// FUNCTION: SHH 0x10f11480 ??$Move@PAUTTimer@TImpProfile@@PAU12@@opt@@YAXPAUTTimer@TImpProfile@@00@Z
// FUNCTION: SHH 0x10f11570 ?MoveToNewBuffer@?$TArray@UTTimer@TImpProfile@@@@AAEXXZ
// FUNCTION: SHH 0x10f115e0 ?SetAllocLength@?$TArray@UTTimer@TImpProfile@@@@QAEXH@Z
// FUNCTION: SHH 0x10f116d0 ?Expand@?$TArray@UTTimer@TImpProfile@@@@AAEXH@Z
// FUNCTION: SHH 0x10f11740 ?Add@?$TArray@UTTimer@TImpProfile@@@@QAEHABUTTimer@TImpProfile@@@Z

