#include "StdMem_Helper.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include <string.h>
#include <exception>
#pragma intrinsic(strcpy, strcat, strcmp, strlen, memcmp)





// Fills pLen bytes with a value. Null pointers assert, unless pLen is 0.
void MemSet(void* pDst, int pData, unsigned int pLen) // FUNCTION: SHH 0x100fac80
{
	if (!pLen)
		return;

	ASSERT(pDst);
	const size_t numBytes = pLen;
	memset(pDst, pData, numBytes);


















































}
// Fills numShorts 16-bit values. Its alignment test is the wrong way round, which only costs speed.
void MemSet2(void* pDst, unsigned short sData, unsigned int numShorts) // FUNCTION: SHH 0x100face0 // ORIGINAL-ASM: original PC inline __asm paired-short fill loop (checked __stosw and C under /Od /Ob1: __stosw emits rep stosw; retail manually pushes/pops ecx/eax/edx, emits redundant xor eax,eax, test edx,2/jnz bug, and 1-byte dec ecx loop; X360 skips lines 84-128 to a C loop); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (!numShorts)
		return;

	ASSERT(pDst);
	if (!pDst)
		return;

	unsigned int data = sData;
	ASSERTMSG(pDst != NULL, "MemSet2 destination parm is NULL");
	// The PC implementation fills paired shorts with an assembly loop: one short first when the destination is
	// not 4-byte aligned, then dwords, then the odd short left over.
	__asm
	{
		push ecx
		push eax
		push edx
		xor eax, eax
		mov ecx, numShorts
		mov eax, data
		mov edx, eax
		shl eax, 16
		or eax, edx
		mov edx, pDst
		test edx, 2
		jnz Aligned
		mov [edx], ax
		add edx, 2
		dec ecx
Aligned:
		push ecx
		shr ecx, 1
		jz Tail
FillLongs:
		mov [edx], eax
		add edx, 4
		dec ecx
		jnz FillLongs
Tail:
		pop ecx
		test ecx, 1
		jz Done
		mov [edx], ax
Done:
		pop edx
		pop eax
		pop ecx
	}








}





// Fills numLongs 32-bit values, counted in values and not in bytes. A null pointer asserts and is left alone.
void MemSet4(void* pDst, unsigned int data, unsigned int numLongs) // FUNCTION: SHH 0x100fae00 // ORIGINAL-ASM: original PC inline __asm dword fill loop (checked __stosd and C under /Od /Ob1: __stosd emits rep stosd; retail manually pushes/pops eax/ecx/edx and runs a 1-byte dec ecx register loop; X360 skips lines 147-166 to a C loop); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (!numLongs)
		return;

	ASSERT(pDst);
	if (!pDst)
		return;

	ASSERTMSG(pDst != NULL, "MemSet4 destination parm is NULL");
	// The PC implementation fills the dwords with an assembly loop.
	__asm
	{
		push eax
		push ecx
		push edx
		mov eax, data
		mov ecx, numLongs
		mov edx, pDst
FillLongs:
		mov [edx], eax
		add edx, 4
		dec ecx
		jnz FillLongs
		pop edx
		pop ecx
		pop eax
	}



}




// Version for a signed value; pLen also counts 32-bit values, not bytes.
void MemSet4(void* pDst, int pData, unsigned int pLen) // FUNCTION: SHH 0x100faef0
{
	if (!pLen)
		return;

	ASSERT(pDst);
	if (pDst) MemSet4(pDst, static_cast<unsigned int>(pData), pLen);
}


// Copies pLen bytes between blocks that don't overlap. Null pointers assert and nothing is copied.
void MemCpy(void* pDst, const void* pSrc, unsigned int pLen) // FUNCTION: SHH 0x100faf50
{































	if (!pLen)
		return;
	ASSERT(pSrc && pDst);
	if (pSrc && pDst)
		memcpy(pDst, pSrc, pLen);
}


// Copies pLen bytes between blocks that may overlap. Null pointers assert and nothing is copied.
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

// Appends a string; pDst must have room for it. Null pointers assert and nothing is copied.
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
// Finds a string within another one, ignoring case. Returns null when it is not there.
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
// Returns the first occurrence of a character, or null. Searching for 0 finds the end of the string.
char* StrChr(const char* ps1, int ch) // FUNCTION: SHH 0x100fb710
{
	ASSERT(ps1);
	return const_cast<char*>(strchr(ps1, ch));
}
// Returns the last occurrence of a character, or null.
char* StrRChr(const char* ps1, int ch) // FUNCTION: SHH 0x100fb760
{
	ASSERT(ps1);
	return const_cast<char*>(strrchr(ps1, ch));
}
// Returns true for the digits 0 to 9.
bool IsDigit(char c) // FUNCTION: SHH 0x100fb7b0
{
	return c >= '0' && c <= '9';
}
// Returns true for the letters a to z and A to Z; accented letters don't count.
bool IsAlpha(char c) // FUNCTION: SHH 0x100fb7e0
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}
// Returns true for the letters a to z and A to Z and the digits 0 to 9.
bool IsAlphaNumeric(char c) // FUNCTION: SHH 0x100fb820
{
	return IsDigit(c) || IsAlpha(c);
}
// Returns a pointer to the first character that is not a space. Tabs are kept, and nothing is copied.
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
