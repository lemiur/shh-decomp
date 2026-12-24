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
bool rootLocked = false;
// GLOBAL: SHH 0x119f62b0
char rootComponent[MAX_ROOT_PATH] = { 0 };
// GLOBAL: SHH 0x119f63f8
TIF_Standard InstStandard(0x10000, "Std (internal)", 0, sizeof(TIF_Standard));

// GLOBAL: SHH 0x119f63b0
TCrcPathList tfilenamePathList;
// GLOBAL: SHH 0x118e219c
TIF_Standard* IStandard = &InstStandard;






















// Default handler for errors that the player must see. Does nothing; the game installs its own at startup.
void _ErrorToUser(TErrorToUser errorCode, bool checkStandardFileCodes, const TString& userMessage) // FUNCTION: SHH 0x10097e50
{
}


// Default log function. Discards the text; the game installs its own at startup.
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




// Default handler for fatal errors: logs the message and ends the program with exit code -1. It never returns.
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





// Returns the root folder that the game's file names are relative to.
const char* _GetRoot() // FUNCTION: SHH 0x10097f40
{
	return rootComponent;
}
// Returns the length of the root folder's path.
int _GetRootLength() // FUNCTION: SHH 0x10097f50
{
	return rootLength;
}
// Sets the root folder of the game's files. The lock that could prevent this is never switched on.
void _SetRoot(const char* path) // FUNCTION: SHH 0x10097f60
{
	if (rootLocked)
		return;

	StrCpy(rootComponent, path);

	rootLength = StrLen(rootComponent);
}
// Returns the shared list that stores the text of all file paths.
TCrcPathList* _GetPathList() // FUNCTION: SHH 0x10097fa0
{
	return &tfilenamePathList;
}


// Switches the recording of crash descriptions on or off. Switching it while descriptions are active leaves the
// stack out of step.
void _EnableCrashStack(bool bEnable) // FUNCTION: SHH 0x10097fb0
{
	IStandard->base.m_bEnableCrashStack = bEnable;
}
// Adds a description to the crash stack, if that is switched on, and with bTrace also to the trace history.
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
// Removes a description from the crash stack. It need not be the newest, as all threads share the stack.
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
// Returns the number of descriptions on the crash stack.
int _GetCrashStackTotal() // FUNCTION: SHH 0x100982d0
{
	return IStandard->base.m_nCrashStackTotal;
}
// Returns a description from the crash stack; index 0 is the oldest.
TCrashDescriptionHelper* _GetCrashStackItem(int nIndex) // FUNCTION: SHH 0x100982e0
{
	ASSERT((nIndex >= 0) && (nIndex < IStandard->base.m_nCrashStackTotal));
	return IStandard->base.m_aCrashDescriptionStack[nIndex];
}
// Returns the position of the next entry in the trace history, a ring of 256, not the number of entries.
int _GetTraceStackTotal() // FUNCTION: SHH 0x10098360
{
	return IStandard->base.m_nTraceStackTotal;
}
// Returns an entry of the trace history by its position in the ring; it can be null.
const char* _GetTraceStackItem(int nIndex) // FUNCTION: SHH 0x10098370
{
	ASSERT((nIndex >= 0) && (nIndex < TIF_BaseGlobal::eTraceDescriptionStack));
	return IStandard->base.m_aTraceDescriptionStack[nIndex];
}

// The profiler entries exist only in the PC build: the X360 PDB has no lines for them, only this gap.
// Adds a profiler section to the list of all sections, which has room for 512.
void _PushProfilerDescription(TProfilerDescription* pDescription) // FUNCTION: SHH 0x100983e0
{
	ASSERT(IStandard->base.m_nProfilerListTotal < TIF_BaseGlobal::eTotalProfilerTreeSize);
	IStandard->base.unk8B8[IStandard->base.m_nProfilerListTotal] = pDescription;
	IStandard->base.m_nProfilerListTotal++;
}
// Returns the number of registered profiler sections.
int _GetProfilerDescriptionCount() // FUNCTION: SHH 0x10098450
{
	return IStandard->base.m_nProfilerListTotal;
}
// Returns a registered profiler section. The index is not checked.
TProfilerDescription* _GetProfilerDescription(int nIndex) // FUNCTION: SHH 0x10098460
{
	return IStandard->base.unk8B8[nIndex];
}
// Returns the profiler section that other sections are now recorded under, or null if none is set.
TProfilerDescription* _GetCurrentParentDescription() // FUNCTION: SHH 0x10098480
{
	return IStandard->base.unk10B8;
}
// Sets the profiler section that other sections are recorded under from now on; null for none.
void _SetCurrentParentDescription(TProfilerDescription* pDescription) // FUNCTION: SHH 0x10098490
{
	IStandard->base.unk10B8 = pDescription;
}



// Copies the interface with all its functions and data. The reserved pointer becomes null, and the lock flag is
// not initialized.
TIF_Standard::TIF_Standard(const TIF_Standard& source) // FUNCTION: SHH 0x100984b0
{
	StrCpy(desc, source.desc);
	version = source.version;
	flags = source.flags;
	size = source.size;
	pReserved = 0;

	memcpy(&base, &source.base, sizeof(base));
}

// Sets the name, version and size. The built-in instance also installs the default functions, except _NetLog().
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
// Nothing to release beyond the members.
TIF_Standard::~TIF_Standard() // FUNCTION: SHH 0x10098520
{
}



// Returns true if two interfaces have the same version, size and description, and so are compatible.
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

// Returns the interface in use, with the shared functions and data of the engine.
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
// Goes back to the built-in interface, installs the default functions and sets the counters to zero.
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

// Makes the whole engine library use another interface. It is not copied, so it must stay alive.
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










































































































// MD4 and (below) MD5 are Christopher R. Hertel's implementations (ubiqx, "Implementing CIFS"), with the type
// names changed to the engine's.
namespace STD_UNIQUEID_MD4
{
// The order in which rounds 2 and 3 read the message words.
static const unsigned char K[][16] =
{
	{ 0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15 },
	{ 0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15 }
};

// The left-rotation of each step, per round.
static const unsigned char S[][4] =
{
	{ 3, 7, 11, 19 },
	{ 3, 5, 9, 13 },
	{ 3, 9, 11, 15 }
};

#define md4F( X, Y, Z ) ( ((X) & (Y)) | ((~(X)) & (Z)) )
#define md4G( X, Y, Z ) ( ((X) & (Y)) | ((X) & (Z)) | ((Y) & (Z)) )
#define md4H( X, Y, Z ) ( (X) ^ (Y) ^ (Z) )

#define GetLongByte( L, idx ) ((unsigned char)(( L >> (((idx) & 0x03) << 3) ) & 0xFF))

























// Mixes one block of 64 bytes into the running MD4 state.
static void Permute(unsigned long* ABCD, const unsigned char* block) // FUNCTION: SHH 0x10099080 static STD_UNIQUEID_MD4::Permute
{
	int round;
	int i, j;
	unsigned char s;
	unsigned long a, b, c, d;
	unsigned long KeepABCD[4];
	unsigned long X[16];









	for (i = 0; i < 4; i++)
		KeepABCD[i] = ABCD[i];

	for (i = 0, j = 0; i < 16; i++)
	{
		X[i] = (unsigned long)block[j++];
		X[i] |= ((unsigned long)block[j++] << 8);
		X[i] |= ((unsigned long)block[j++] << 16);
		X[i] |= ((unsigned long)block[j++] << 24);
	}














	for (round = 0; round < 3; round++)
	{
		for (i = 0; i < 16; i++)
		{
			j = (4 - (i % 4)) & 0x3;
			s = S[round][i % 4];

			b = ABCD[(j + 1) & 0x3];
			c = ABCD[(j + 2) & 0x3];
			d = ABCD[(j + 3) & 0x3];




			switch (round)
			{
			case 0:

				a = md4F(b, c, d) + X[i];
				break;
			case 1:


				a = md4G(b, c, d) + X[K[0][i]] + 0x5A827999;
				break;
			default:


				a = md4H(b, c, d) + X[K[1][i]] + 0x6ED9EBA1;
				break;
			}
			a = 0xFFFFFFFF & (ABCD[j] + a);
			ABCD[j] = 0xFFFFFFFF & ((a << s) | (a >> (32 - s)));
		}
	}


	for (i = 0; i < 4; i++)
		ABCD[i] = 0xFFFFFFFF & (ABCD[i] + KeepABCD[i]);

}




































// Calculates the MD4 hash of len bytes and writes its 16 bytes to dst. Returns dst.
unsigned char* md4Sum(unsigned char* dst, const unsigned char* src, const unsigned long len) // FUNCTION: SHH 0x10099300
{
	unsigned char block[64];
	int j;
	unsigned long i;
	unsigned long l;
	unsigned long m;














	unsigned long ABCD[4] =
	{
		0x67452301,
		0xefcdab89,
		0x98badcfe,
		0x10325476
	};

	for (m = (len & ~(unsigned long)63), i = 0; i < m; i += 64)
	{
		Permute(ABCD, &src[i]);
	}


	j = 0;
	do {
		if (i < len)
			block[j] = src[i];
		else
			block[j] = (i == len)
				? 0x80 : 0;
		i++;
	} while (++j < 64);









	if ((i - len) <= 8)
	{
		Permute(ABCD, block);

		for (j = 0; j < 64; j++)
			block[j] = 0;
	}











	l = len << 3;
	for (j = 0; j < 4; j++)
		block[56 + j] |= GetLongByte(l, j);




	block[60] = ((GetLongByte(len, 3) & 0xE0) >> 5);
	Permute(ABCD, block);

	for (j = 0; j < 4; j++)
	{ dst[0 + j] = GetLongByte(ABCD[0], j); dst[4 + j] = GetLongByte(ABCD[1], j); dst[8 + j] = GetLongByte(ABCD[2], j); dst[12 + j] = GetLongByte(ABCD[3], j); }

	return dst;
}
}


































































































































































































namespace STD_UNIQUEID_MD5
{
// The order in which rounds 2 to 4 read the message words (round 1 reads them in order).
static const unsigned char K[][16] =
{
	{ 1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12 },
	{ 5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2 },
	{ 0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9 }
};

// The left-rotation of each step, per round.
static const unsigned char S[][4] =
{
	{ 7, 12, 17, 22 },
	{ 5, 9, 14, 20 },
	{ 4, 11, 16, 23 },
	{ 6, 10, 15, 21 }
};

// The sine-derived addends, per round.
static const unsigned long T[][16] =
{
	{
		0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE,
		0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501,
		0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE,
		0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821
	},
	{
		0xF61E2562, 0xC040B340, 0x265E5A51, 0xE9B6C7AA,
		0xD62F105D, 0x02441453, 0xD8A1E681, 0xE7D3FBC8,
		0x21E1CDE6, 0xC33707D6, 0xF4D50D87, 0x455A14ED,
		0xA9E3E905, 0xFCEFA3F8, 0x676F02D9, 0x8D2A4C8A
	},
	{
		0xFFFA3942, 0x8771F681, 0x6D9D6122, 0xFDE5380C,
		0xA4BEEA44, 0x4BDECFA9, 0xF6BB4B60, 0xBEBFBC70,
		0x289B7EC6, 0xEAA127FA, 0xD4EF3085, 0x04881D05,
		0xD9D4D039, 0xE6DB99E5, 0x1FA27CF8, 0xC4AC5665
	},
	{
		0xF4292244, 0x432AFF97, 0xAB9423A7, 0xFC93A039,
		0x655B59C3, 0x8F0CCC92, 0xFFEFF47D, 0x85845DD1,
		0x6FA87E4F, 0xFE2CE6E0, 0xA3014314, 0x4E0811A1,
		0xF7537E82, 0xBD3AF235, 0x2AD7D2BB, 0xEB86D391
	}
};

#define md5F( X, Y, Z ) ( ((X) & (Y)) | ((~(X)) & (Z)) )
#define md5G( X, Y, Z ) ( ((X) & (Z)) | ((Y) & (~(Z))) )
#define md5H( X, Y, Z ) ( (X) ^ (Y) ^ (Z) )
#define md5I( X, Y, Z ) ( (Y) ^ ((X) | (~(Z))) )

#define GetLongByte( L, idx ) ((unsigned char)(( L >> (((idx) & 0x03) << 3) ) & 0xFF))
















// Mixes one block of 64 bytes into the running MD5 state.
static void Permute(unsigned long* ABCD, const unsigned char* block) // FUNCTION: SHH 0x100994e0 static STD_UNIQUEID_MD5::Permute
{
	int round;
	int i, j;
	unsigned char s;
	unsigned long a, b, c, d;
	unsigned long KeepABCD[4];
	unsigned long X[16];









	for (i = 0; i < 4; i++)
		KeepABCD[i] = ABCD[i];

	for (i = 0, j = 0; i < 16; i++)
	{
		X[i] = (unsigned long)block[j++];
		X[i] |= ((unsigned long)block[j++] << 8);
		X[i] |= ((unsigned long)block[j++] << 16);
		X[i] |= ((unsigned long)block[j++] << 24);
	}













	for (round = 0; round < 4; round++)
	{
		for (i = 0; i < 16; i++)
		{
			j = (4 - (i % 4)) & 0x3;
			s = S[round][i % 4];

			b = ABCD[(j + 1) & 0x3];
			c = ABCD[(j + 2) & 0x3];
			d = ABCD[(j + 3) & 0x3];




			switch (round)
			{
			case 0:

				a = md5F(b, c, d) + X[i];
				break;
			case 1:

				a = md5G(b, c, d) + X[K[0][i]];
				break;
			case 2:

				a = md5H(b, c, d) + X[K[1][i]];
				break;
			default:

				a = md5I(b, c, d) + X[K[2][i]];
				break;
			}
			a = 0xFFFFFFFF & (ABCD[j] + a + T[round][i]);
			ABCD[j] = b + (0xFFFFFFFF & ((a << s) | (a >> (32 - s))));
		}
	}


	for (i = 0; i < 4; i++)
		ABCD[i] = 0xFFFFFFFF & (ABCD[i] + KeepABCD[i]);

}




















// State of an MD5 calculation whose input arrives in several pieces.
struct md5Ctx {
	unsigned long len; /* +0x000 */
	unsigned long ABCD[4]; /* +0x004 */
	int b_used; /* +0x014 */
	unsigned char block[64]; /* +0x018 */
}; // sizeof 0x58







// Prepares the state for a new MD5 calculation. Returns ctx.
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


















// Adds len bytes to an MD5 calculation. Can be called any number of times. Returns ctx.
md5Ctx* md5SumCtx(md5Ctx* ctx, const unsigned char* src, const unsigned long len) // FUNCTION: SHH 0x100997c0
{
	unsigned long i;








	ctx->len += len;

	for (i = 0; i < len; i++) {
		ctx->block[ctx->b_used] = src[i];
		(ctx->b_used)++;

		if (64 == ctx->b_used) {
			Permute(ctx->ABCD, ctx->block);
			ctx->b_used = 0;
		}
	}


	return ctx;
}


















// Finishes an MD5 calculation and writes the 16 bytes of the hash to dst. The state must be prepared again
// before it is used for another hash.
md5Ctx* md5CloseCtx(md5Ctx* ctx, unsigned char* dst) // FUNCTION: SHH 0x10099840
{
	int i;
	unsigned long l;






	ctx->block[ctx->b_used] = 0x80;
	(ctx->b_used)++;


	for (i = ctx->b_used; i < 64; i++)
		ctx->block[i] = 0;





	if (56 < ctx->b_used)
	{
		Permute(ctx->ABCD, ctx->block);
		for (i = 0; i < 64; i++)
			ctx->block[i] = 0;
	}






	l = ctx->len << 3;

	for (i = 0; i < 4; i++)

		ctx->block[56 + i] |= GetLongByte(l, i);
	ctx->block[60] = ((GetLongByte(ctx->len, 3) & 0xE0) >> 5);
	Permute(ctx->ABCD, ctx->block);



	for (i = 0; i < 4; i++)
	{

		dst[0 + i] = GetLongByte(ctx->ABCD[0], i); dst[4 + i] = GetLongByte(ctx->ABCD[1], i); dst[8 + i] = GetLongByte(ctx->ABCD[2], i); dst[12 + i] = GetLongByte(ctx->ABCD[3], i);
	}




	return ctx;
}

































// Calculates the MD5 hash of len bytes in one step and writes its 16 bytes to dst. Returns dst.
unsigned char* md5Sum(unsigned char* dst, const unsigned char* src, const unsigned long len) // FUNCTION: SHH 0x10099990
{
	md5Ctx ctx[1];


	md5SumCtx(md5InitCtx(ctx), src, len);
	md5CloseCtx(ctx, dst);

	return dst;
}
}

















// Returns a 32-bit ID for a text, made from its MD4 hash. The same text always gives the same ID; upper and
// lower case differ.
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
