// flags: /O2 /Ob2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "StdSimple.h"
#include "StdAssert.h"
#include "StdCrcPathList.h"
#include "StdCriticalSection.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include "StdStringManage.h"
#include "../StdOS/StdThreading.h"

#define MAX_ROOT_PATH 256 // the name is not recorded; invented

// GLOBAL: SHH 0x118e2170
const char* WARNING_CATEGORY_NAMES[WARNING_Count] =
{
	"Animation",
	"Audio",
	"Cinematics",
	"Character_Art",
	"Design",
	"Environmental_Art",
	"FX_Art",
	"Scripting",
	"Level_Design",
	"Misc_Art",
	"Programming",
};

// GLOBAL: SHH 0x119f62a8
int rootLength;
// GLOBAL: SHH 0x119f62ac
bool rootLocked;
// GLOBAL: SHH 0x119f62b0
char rootComponent[MAX_ROOT_PATH];
// GLOBAL: SHH 0x119f63b0
TCrcPathList tfilenamePathList;

// GLOBAL: SHH 0x119f63f8
TIF_Standard InstStandard(1, "Std (internal)", 0, sizeof(TIF_Standard));
// GLOBAL: SHH 0x118e219c
TIF_Standard* IStandard = &InstStandard;























void _ErrorToUser(TErrorToUser errorCode, bool checkStandardFileCodes, const TString& userMessage) // FUNCTION: SHH 0x10097e50
{
}



void _Log(const char* pDesc) // FUNCTION: SHH 0x10097e60
{
}
void _Trace(const char* pDesc) // FUNCTION: SHH 0x10097e70
{
}
void _Error(const char* pDesc) // FUNCTION: SHH 0x10097e80
{
}
void _Warning(TWarningCategory, const char* pDesc) // FUNCTION: SHH 0x10097e90
{
}
void _NetLog(const char* category, const char* pDesc) // FUNCTION: SHH 0x10097ea0
{
}





bool _Abort(const char* pMessage) // FUNCTION: SHH 0x10097eb0
{
	char buffer[256];
	if (StrLen(pMessage) < 220)
	{
		sprintf(buffer, "(FATAL ERROR) %s", pMessage);
		IStandard->base.pLog(buffer);
	}
	else
	{
		IStandard->base.pLog("(FATAL ERROR)");
		IStandard->base.pLog(pMessage);
	}

	exit(-1);

	return true;
}






const char* _GetRoot() // FUNCTION: SHH 0x10097f40
{
	return rootComponent;
}

int _GetRootLength() // FUNCTION: SHH 0x10097f50
{
	return rootLength;
}

void _SetRoot(const char* path) // FUNCTION: SHH 0x10097f60
{
	if (rootLocked)
		return;

	StrCpy(rootComponent, path);

	rootLength = StrLen(rootComponent);
}

TCrcPathList* _GetPathList() // FUNCTION: SHH 0x10097fa0
{
	return &tfilenamePathList;
}




void _EnableCrashStack(bool bEnable) // FUNCTION: SHH 0x10097fb0
{
	IStandard->base.m_bEnableCrashStack = bEnable;
}

void _PushCrashDescription(TCrashDescriptionHelper* pCrashDescriptionHelper, const char* pszDesc, bool bTrace) // FUNCTION: SHH 0x10097fd0
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (IStandard->base.m_bEnableCrashStack)
	{
		ASSERT(IStandard->base.m_nCrashStackTotal < 256);

		pCrashDescriptionHelper->m_pszDesc = pszDesc;

		pCrashDescriptionHelper->m_nThreadID = GetCurrentThreadId();

		pCrashDescriptionHelper->m_nIndex = IStandard->base.m_nCrashStackTotal;








		IStandard->base.m_aCrashDescriptionStack[IStandard->base.m_nCrashStackTotal] = pCrashDescriptionHelper; IStandard->base.m_nCrashStackTotal++;

		if (bTrace)
		{
			IStandard->base.m_aTraceDescriptionStack[IStandard->base.m_nTraceStackTotal] = pszDesc; IStandard->base.m_nTraceStackTotal++; IStandard->base.m_nTraceStackTotal %= TIF_BaseGlobal::eTraceDescriptionStack; IStandard->base.m_aTraceDescriptionStack[IStandard->base.m_nTraceStackTotal] = 0;
		}
	}
}

void _PopCrashDescription(TCrashDescriptionHelper* pCrashDescriptionHelper) // FUNCTION: SHH 0x10098160
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	if (IStandard->base.m_bEnableCrashStack)
	{
		IStandard->base.m_nCrashStackTotal--;
		ASSERT(IStandard->base.m_nCrashStackTotal >= 0);

		if (IStandard->base.m_nCrashStackTotal != pCrashDescriptionHelper->m_nIndex)
		{
			ASSERT(IStandard->base.m_nCrashStackTotal > pCrashDescriptionHelper->m_nIndex);

			for (int i = pCrashDescriptionHelper->m_nIndex, nTotal = IStandard->base.m_nCrashStackTotal; i < nTotal; i++)
			{
				IStandard->base.m_aCrashDescriptionStack[i] = IStandard->base.m_aCrashDescriptionStack[i + 1];
				IStandard->base.m_aCrashDescriptionStack[i]->m_nIndex = i;
			}
		}
	}
}

int _GetCrashStackTotal() // FUNCTION: SHH 0x100982d0
{
	return IStandard->base.m_nCrashStackTotal;
}

TCrashDescriptionHelper* _GetCrashStackItem(int nIndex) // FUNCTION: SHH 0x100982e0
{
	ASSERT((nIndex >= 0) && (nIndex < IStandard->base.m_nCrashStackTotal));
	return IStandard->base.m_aCrashDescriptionStack[nIndex];
}

int _GetTraceStackTotal() // FUNCTION: SHH 0x10098360
{
	return IStandard->base.m_nTraceStackTotal;
}

const char* _GetTraceStackItem(int nIndex) // FUNCTION: SHH 0x10098370
{
	ASSERT((nIndex >= 0) && (nIndex < TIF_BaseGlobal::eTraceDescriptionStack));
	return IStandard->base.m_aTraceDescriptionStack[nIndex];
}

// The profiler entries exist only in the PC build: the X360 PDB has no lines for them, only this gap.

void _PushProfilerDescription(TProfilerDescription* pDescription) // FUNCTION: SHH 0x100983e0
{
	ASSERT(IStandard->base.m_nProfilerListTotal < TIF_BaseGlobal::eTotalProfilerTreeSize);
	IStandard->base.unk8B8[IStandard->base.m_nProfilerListTotal] = pDescription;
	IStandard->base.m_nProfilerListTotal++;
}

int _GetProfilerDescriptionCount() // FUNCTION: SHH 0x10098450
{
	return IStandard->base.m_nProfilerListTotal;
}

TProfilerDescription* _GetProfilerDescription(int nIndex) // FUNCTION: SHH 0x10098460
{
	return IStandard->base.unk8B8[nIndex];
}

TProfilerDescription* _GetCurrentParentDescription() // FUNCTION: SHH 0x10098480
{
	return IStandard->base.unk10B8;
}

void _SetCurrentParentDescription(TProfilerDescription* pDescription) // FUNCTION: SHH 0x10098490
{
	IStandard->base.unk10B8 = pDescription;
}





TIF_Standard::TIF_Standard(const TIF_Standard& source) // FUNCTION: SHH 0x100984b0
{
	StrCpy(desc, source.desc);
	version = source.version;
	flags = source.flags;
	size = source.size;
	pReserved = 0;

	memcpy(&base, &source.base, sizeof(base));
}


TIF_Standard::TIF_Standard(int _version, const char* _desc, unsigned int _flags, int strucSize) : fInterfaceLock(false) // FUNCTION: SHH 0x10099c70
{
	ASSERTMSG(StrLen(_desc) < sizeof(desc), TString("Desc too long!"));
	StrCpy(desc, _desc);
	version = _version;
	flags = _flags;
	size = strucSize;
	pReserved = 0;

	if (this == &InstStandard)
		StdInterfaceReset();
}

TIF_Standard::~TIF_Standard() // FUNCTION: SHH 0x10098520
{
}




bool CmpInterface(const TIF_Standard* i1, const TIF_Standard* i2) // FUNCTION: SHH 0x10098530
{
	if (i1->version != i2->version)
		return false;
	if (i1->size != i2->size)
		return false;
	return StrCmp(i1->desc, i2->desc) == 0;
}
bool CmpInterface(const TIF_Standard* i1, const char* pDesc, int size, int ver) // FUNCTION: SHH 0x10098570
{
	if (i1->version != ver)
		return false;
	if (i1->size != size)
		return false;
	return StrCmp(i1->desc, pDesc) == 0;
}


const TIF_Standard* StdGetInterface() // FUNCTION: SHH 0x100985b0
{
	return IStandard;
}
TIF_Standard* StdDupInterface() // FUNCTION: SHH 0x100985c0
{
	return new TIF_Standard(*IStandard);
}
void StdInterfaceLock(bool fLock) // FUNCTION: SHH 0x10098650
{
	IStandard->fInterfaceLock = fLock;
}
void StdInterfaceAssign(const TIF_BaseGlobal& source) // FUNCTION: SHH 0x10098670
{
	IStandard->base.m_threadId = Threading_GetCurrentThreadId();

	if (!IStandard->fInterfaceLock)
	{
		if (source.pIF) IStandard->base.pIF = source.pIF;





		IStandard->base.m_memAllocForTimers = source.m_memAllocForTimers;
		IStandard->base.m_memFreeForTimers = source.m_memFreeForTimers;
		IStandard->base.m_memBytesLoaded = source.m_memBytesLoaded;
		IStandard->base.m_memAtomsLoaded = source.m_memAtomsLoaded;
		IStandard->base.m_memBytesLoaded_2 = source.m_memBytesLoaded_2;
		IStandard->base.m_memAtomsLoaded_2 = source.m_memAtomsLoaded_2;
		IStandard->base.m_memAllocs = source.m_memAllocs;
		IStandard->base.m_memFrees = source.m_memFrees;
		IStandard->base.m_timeDiskSerialize = source.m_timeDiskSerialize;

		if (source.pLog) IStandard->base.pLog = source.pLog;
		if (source.pTrace) IStandard->base.pTrace = source.pTrace;
		if (source.pError) IStandard->base.pError = source.pError;
		if (source.pWarning) IStandard->base.pWarning = source.pWarning;
		if (source.pAbort) IStandard->base.pAbort = source.pAbort;
		if (source.pNetLog) IStandard->base.pNetLog = source.pNetLog;
		if (source.pRelaunch) IStandard->base.pRelaunch = source.pRelaunch;





		if (source.ErrorToUser) IStandard->base.ErrorToUser = source.ErrorToUser;

		if (source.IndicateStringUse) IStandard->base.IndicateStringUse = source.IndicateStringUse;
		if (source.RegisterString) IStandard->base.RegisterString = source.RegisterString;
		if (source.AddStringRef) IStandard->base.AddStringRef = source.AddStringRef;
		if (source.UnregisterString) IStandard->base.UnregisterString = source.UnregisterString;
		if (source.QueryStringAllocs) IStandard->base.QueryStringAllocs = source.QueryStringAllocs;
		if (source.LogStrings) IStandard->base.LogStrings = source.LogStrings;
		if (source.ClearStringUseCounts) IStandard->base.ClearStringUseCounts = source.ClearStringUseCounts;


		if (source.EnableCrashStack) IStandard->base.EnableCrashStack = source.EnableCrashStack;
		if (source.PushCrashDescription) IStandard->base.PushCrashDescription = source.PushCrashDescription;
		if (source.PopCrashDescription) IStandard->base.PopCrashDescription = source.PopCrashDescription;
		if (source.GetCrashStackTotal) IStandard->base.GetCrashStackTotal = source.GetCrashStackTotal;
		if (source.GetCrashStackItem) IStandard->base.GetCrashStackItem = source.GetCrashStackItem;
		if (source.GetTraceStackTotal) IStandard->base.GetTraceStackTotal = source.GetTraceStackTotal;
		if (source.GetTraceStackItem) IStandard->base.GetTraceStackItem = source.GetTraceStackItem;

		// PC only: the X360 PDB has no lines for these, only this gap.
		if (source.unk5C) IStandard->base.unk5C = source.unk5C;
		if (source.unk60) IStandard->base.unk60 = source.unk60;
		if (source.unk64) IStandard->base.unk64 = source.unk64;
		if (source.unk68) IStandard->base.unk68 = source.unk68;
		if (source.unk6C) IStandard->base.unk6C = source.unk6C;




		if (source.GetRoot) IStandard->base.GetRoot = source.GetRoot;
		if (source.SetRoot) IStandard->base.SetRoot = source.SetRoot;
		if (source.GetRootLength) IStandard->base.GetRootLength = source.GetRootLength;
		if (source.GetPathList) IStandard->base.GetPathList = source.GetPathList;
	}
}

void StdInterfaceReset() // FUNCTION: SHH 0x10098a20
{










	IStandard = &InstStandard;

	*IStandard->base.m_memFreeForTimers = 0;
	*IStandard->base.m_memAllocForTimers = 0;
	*IStandard->base.m_memAtomsLoaded = 0;
	*IStandard->base.m_memBytesLoaded = 0;
	*IStandard->base.m_memAtomsLoaded_2 = 0;
	*IStandard->base.m_memBytesLoaded_2 = 0;
	*IStandard->base.m_memFrees = 0;
	*IStandard->base.m_memAllocs = 0;
	*IStandard->base.m_timeDiskSerialize = 0.0f;
	IStandard->base.pLog = _Log;
	IStandard->base.pTrace = _Trace;
	IStandard->base.pError = _Error;
	IStandard->base.pWarning = _Warning;
	IStandard->base.pAbort = _Abort;
	IStandard->base.RegisterString = StringsManager::RegisterString;
	IStandard->base.AddStringRef = StringsManager::AddStringRef;
	IStandard->base.UnregisterString = StringsManager::UnregisterString;
	IStandard->base.QueryStringAllocs = StringsManager::QueryStringAllocs;
	IStandard->base.LogStrings = StringsManager::LogStrings;
	IStandard->base.ClearStringUseCounts = StringsManager::ClearStringUseCounts;
	IStandard->base.EnableCrashStack = _EnableCrashStack;
	IStandard->base.PushCrashDescription = _PushCrashDescription;
	IStandard->base.PopCrashDescription = _PopCrashDescription;
	IStandard->base.GetCrashStackTotal = _GetCrashStackTotal;
	IStandard->base.GetCrashStackItem = _GetCrashStackItem;
	IStandard->base.GetTraceStackTotal = _GetTraceStackTotal;
	IStandard->base.GetTraceStackItem = _GetTraceStackItem;
	IStandard->base.unk5C = _PushProfilerDescription;
	IStandard->base.unk60 = _GetProfilerDescriptionCount;
	IStandard->base.unk64 = _GetProfilerDescription;
	IStandard->base.unk68 = _GetCurrentParentDescription;
	IStandard->base.unk6C = _SetCurrentParentDescription;
	IStandard->base.ErrorToUser = _ErrorToUser;
	IStandard->base.GetRoot = _GetRoot;
	IStandard->base.SetRoot = _SetRoot;
	IStandard->base.GetRootLength = _GetRootLength;
	IStandard->base.GetPathList = _GetPathList;
}


void StdSetInterface(TIF_Standard* pSrc) // FUNCTION: SHH 0x10098ce0
{
	ASSERTMSG(pSrc != NULL, TString("Can't have NULL pointer"));
	IStandard = pSrc;
}



































































































namespace STD_UNIQUEID_BJ9000
{
// Bob Jenkins' lookup2 hash (public domain).
#define mix(a,b,c) { a -= b; a -= c; a ^= (c>>13); b -= c; b -= a; b ^= (a<<8); c -= a; c -= b; c ^= (b>>13); a -= b; a -= c; a ^= (c>>12); b -= c; b -= a; b ^= (a<<16); c -= a; c -= b; c ^= (b>>5); a -= b; a -= c; a ^= (c>>3); b -= c; b -= a; b ^= (a<<10); c -= a; c -= b; c ^= (b>>15); }
unsigned long hash(unsigned char* k, unsigned long length, unsigned long initval) // FUNCTION: SHH 0x10098df0
{
	register unsigned long a,b,c,len;

	/* Set up the internal state */

	len = length; a = b = 0x9e3779b9; c = initval;

	/*---------------------------------------- handle most of the key */
	while (len >= 12)
	{
		a += (k[0] +((unsigned long)k[1]<<8) +((unsigned long)k[2]<<16) +((unsigned long)k[3]<<24));
		b += (k[4] +((unsigned long)k[5]<<8) +((unsigned long)k[6]<<16) +((unsigned long)k[7]<<24));
		c += (k[8] +((unsigned long)k[9]<<8) +((unsigned long)k[10]<<16)+((unsigned long)k[11]<<24));
		mix(a,b,c);
		k += 12; len -= 12;
	}

	/*------------------------------------- handle the last 11 bytes */
	c += length;
	switch(len)              /* all the case statements fall through */
	{
	case 11: c+=((unsigned long)k[10]<<24);
	case 10: c+=((unsigned long)k[9]<<16);
	case 9 : c+=((unsigned long)k[8]<<8);
		/* the first byte of c is reserved for the length */
	case 8 : b+=((unsigned long)k[7]<<24);
	case 7 : b+=((unsigned long)k[6]<<16);
	case 6 : b+=((unsigned long)k[5]<<8);
	case 5 : b+=k[4];
	case 4 : a+=((unsigned long)k[3]<<24);
	case 3 : a+=((unsigned long)k[2]<<16);
	case 2 : a+=((unsigned long)k[1]<<8);
	case 1 : a+=k[0];
		/* case 0: nothing left to add */
	}
	mix(a,b,c);
	return c;
}
}
















































































































































































































































































namespace STD_UNIQUEID_MD4
{
unsigned char* md4Sum(unsigned char* dst, const unsigned char* src, const unsigned long len);
}







































































































































































































































































































































































































































































namespace STD_UNIQUEID_MD5
{
struct md5Ctx {
	unsigned long len; /* +0x000 */
	unsigned long ABCD[4]; /* +0x004 */
	int b_used; /* +0x014 */
	unsigned char block[64]; /* +0x018 */
}; // sizeof 0x58

md5Ctx* md5SumCtx(md5Ctx* ctx, const unsigned char* src, const unsigned long len);
md5Ctx* md5CloseCtx(md5Ctx* ctx, unsigned char* dst);



md5Ctx* md5InitCtx(md5Ctx* ctx) // FUNCTION: SHH 0x10099780
{
	ctx->len = 0;
	ctx->b_used = 0;

	ctx->ABCD[0] = 0x67452301;
	ctx->ABCD[1] = 0xefcdab89;
	ctx->ABCD[2] = 0x98badcfe;
	ctx->ABCD[3] = 0x10325476;








	return ctx;
}

























































































































































unsigned char* md5Sum(unsigned char* dst, const unsigned char* src, const unsigned long len) // FUNCTION: SHH 0x10099990
{
	md5Ctx ctx[1];


	md5SumCtx(md5InitCtx(ctx), src, len);
	md5CloseCtx(ctx, dst);

	return dst;
}
}



















unsigned int StdCreateUniqueId(const char* szInput) // FUNCTION: SHH 0x10099dc0
{
	return StdCreateUniqueId((const unsigned char*)szInput, (int)strlen(szInput));
}

#define TUniqueIdInvalid 0xFFFFFFFF // the name is from the assert below; its home is not known
unsigned int StdCreateUniqueId(const unsigned char* pInput, int nLength) // FUNCTION: SHH 0x10099a10
{
	unsigned int destination[4];
















	STD_UNIQUEID_MD4::md4Sum((unsigned char*)destination, pInput, nLength);
	unsigned int uniqueid = destination[0] ^ destination[1] ^ destination[2] ^ destination[3];
	ASSERT(uniqueid != TUniqueIdInvalid);
	return uniqueid;














}

// FUNCTION: SHH 0x10099b30 ??_ETCrc32@@UAEPAXI@Z
// FUNCTION: SHH 0x10099c10 ??_GTCrcPathList@@UAEPAXI@Z
// FUNCTION: SHH 0x10099c40 ??_ETIF_Standard@@UAEPAXI@Z
