#include "StdMem_Helper.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include <string.h>

#pragma intrinsic(strcpy, strcat, strcmp, strlen, memcmp)






void MemSet(void* pDst, int pData, unsigned int pLen) // FUNCTION: SHH 0x100fac80
{
	if (!pLen)
		return;

	ASSERT(pDst);
	const size_t numBytes = pLen;
	memset(pDst, pData, numBytes);


















































}

void MemSet2(void* pDst, unsigned short sData, unsigned int numShorts) // STUB: SHH 0x100face0 // Open. Retail uses an x86 paired-short assembly loop, and the C++ body emits different code.
{
	if (!numShorts)
		return;

	ASSERT(pDst);

	// The PC implementation writes paired shorts using an assembly loop.
	ASSERTMSG(pDst != NULL, "MemSet2 destination parm is NULL");
	unsigned short* pShort = static_cast<unsigned short*>(pDst);
	while (numShorts--)
		*pShort++ = sData;













































}






void MemSet4(void* pDst, unsigned int data, unsigned int numLongs) // STUB: SHH 0x100fae00 // Open. Retail uses an x86 word-fill assembly loop, and the C++ body emits different code.
{
	if (!numLongs)
		return;

	ASSERT(pDst);

	// The PC implementation writes words using an assembly loop.
	ASSERTMSG(pDst != NULL, "MemSet4 destination parm is NULL");
	unsigned int* pLong = static_cast<unsigned int*>(pDst);
	while (numLongs--)
		*pLong++ = data;



















}





void MemSet4(void* pDst, int pData, unsigned int pLen) // FUNCTION: SHH 0x100faef0
{
	if (!pLen)
		return;

	ASSERT(pDst);
	if (pDst) MemSet4(pDst, static_cast<unsigned int>(pData), pLen);
}



void MemCpy(void* pDst, const void* pSrc, unsigned int pLen) // FUNCTION: SHH 0x100faf50
{































	if (!pLen)
		return;
	ASSERT(pSrc && pDst);
	if (pSrc && pDst)
		memcpy(pDst, pSrc, pLen);
}



void MemMove(void* pDst, const void* pSrc, unsigned int pLen) // FUNCTION: SHH 0x100fafc0
{
	if (pLen > 1000000) {
		int breakpoint = 1; // NOTE: original dead store for a debugger breakpoint (R36).
	}
	if (!pLen)
		return;
	ASSERT(pSrc && pDst);
	if (pSrc && pDst)
		memmove(pDst, pSrc, pLen);
}
int MemCmp(const void* pDst, const void* pSrc, unsigned int pLen) // FUNCTION: SHH 0x100fb040
{
	if (!pLen)
		return 0;

	ASSERT(pSrc && pDst);
	return memcmp(pDst, pSrc, pLen);
}
void StrCpy(char* pDst, const char* pSrc) // FUNCTION: SHH 0x100fb170
{
	ASSERT(pSrc && pDst);
	if (pSrc == reinterpret_cast<const char*>(0xfefefefe))
	{
		int breakpoint = 1; // NOTE: original dead store for a debugger breakpoint (R36).
	}
	if (pSrc && pDst) strcpy(pDst, pSrc);
}
char* StrNew(const char* pSrc) // FUNCTION: SHH 0x100fb210
{
	ASSERT(pSrc);

	if (!pSrc)
		return 0;

	char* pDst = new char[StrLen(pSrc) + 1];

	StrCpy(pDst, pSrc);
	return pDst;
}
void StrNCpy(char* pDst, const char* pSrc, unsigned int len) // FUNCTION: SHH 0x100fb2a0
{
	if (!len)
		return;

	ASSERT(pSrc && pDst);
	if (pSrc && pDst)
		strncpy(pDst, pSrc, len);
}


void StrCat(char* pDst, const char* pSrc) // FUNCTION: SHH 0x100fb310
{
	ASSERT(pSrc && pDst);
	if (pSrc && pDst)
		strcat(pDst, pSrc);
}
int StrCmp(const char* pDst, const char* pSrc) // FUNCTION: SHH 0x100fb3c0
{
	ASSERT(pDst && pSrc);
	return strcmp(pDst, pSrc);
}
int StrICmp(const char* pDst, const char* pSrc) // FUNCTION: SHH 0x100fb460
{
	ASSERT(pDst && pSrc);



	return _stricmp(pDst, pSrc);

}
int StrNCmp(const char* pS1, const char* pS2, unsigned int pLen) // FUNCTION: SHH 0x100fb4b0
{
	if (!pLen)
		return 0;

	ASSERT(pS1 && pS2);
	return strncmp(pS1, pS2, pLen);
}
int StrNICmp(const char* pS1, const char* pS2, unsigned int pLen) // FUNCTION: SHH 0x100fb510
{
	if (!pLen)
		return 0;

	ASSERT(pS1 && pS2);




	return _strnicmp(pS1, pS2, pLen);
}
unsigned int StrLen(const char* pSrc) // FUNCTION: SHH 0x100fb570
{
	ASSERT(pSrc);
	return strlen(pSrc);
}
char* StrStr(const char* fullString, const char* containedString) // FUNCTION: SHH 0x100fb5e0
{
	ASSERT(fullString && containedString);
	return const_cast<char*>(strstr(fullString, containedString));
}

char* StrIStr(const char* fullString, const char* containedString) // FUNCTION: SHH 0x100fb630
{
	ASSERT(fullString && containedString);
	int sourceLength = strlen(fullString);
	int searchLength = strlen(containedString);
	while (sourceLength >= searchLength)
	{
		if (!StrNICmp(fullString, containedString, searchLength))
			return const_cast<char*>(fullString);
		fullString++;
		sourceLength--;
	}
	return 0;

}

char* StrChr(const char* ps1, int ch) // FUNCTION: SHH 0x100fb710
{
	ASSERT(ps1);
	return const_cast<char*>(strchr(ps1, ch));
}

char* StrRChr(const char* ps1, int ch) // FUNCTION: SHH 0x100fb760
{
	ASSERT(ps1);
	return const_cast<char*>(strrchr(ps1, ch));
}

bool IsDigit(char c) // FUNCTION: SHH 0x100fb7b0
{
	return c >= '0' && c <= '9';
}

bool IsAlpha(char c) // FUNCTION: SHH 0x100fb7e0
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool IsAlphaNumeric(char c) // FUNCTION: SHH 0x100fb820
{
	return IsDigit(c) || IsAlpha(c);
}

char* StripLeadingSpaces(const char* pSrc) // FUNCTION: SHH 0x100fb870
{
	ASSERT(pSrc);
	int len = strlen(pSrc);
	if (!len)
		return const_cast<char*>(pSrc);
	int i = 0;
	while (i < len)
	{
		if (pSrc[i] != ' ')
			break;
		i++;
	}
	return const_cast<char*>(pSrc + i);
}
