#ifndef STDMEM_HELPER_H
#define STDMEM_HELPER_H

// Partial: the string helpers of stdmem_helper.cpp that this tree calls so far.
void MemSet4(void* pDst, unsigned int data, unsigned int numLongs);
void MemSet(void* pDst, int pData, unsigned int pLen);
void MemCpy(void* pDst, const void* pSrc, unsigned int pLen);
void MemMove(void* pDst, const void* pSrc, unsigned int pLen);
int MemCmp(const void* pDst, const void* pSrc, unsigned int pLen);
unsigned int StrLen(const char* pSrc);
void StrCpy(char* pDst, const char* pSrc);
void StrNCpy(char* pDst, const char* pSrc, unsigned int len);
void StrCat(char* pDst, const char* pSrc);
int StrCmp(const char* pDst, const char* pSrc);
int StrICmp(const char* pDst, const char* pSrc);
int StrNCmp(const char* pDst, const char* pSrc, unsigned int len);
int StrNICmp(const char* pDst, const char* pSrc, unsigned int len);
char* StrStr(const char* pString, const char* pSearch);
char* StrIStr(const char* fullString, const char* containedString);
char* StrChr(const char* ps1, int ch);
char* StrRChr(const char* ps1, int ch);

char* StripLeadingSpaces(const char* pSrc);
bool IsDigit(char c);
#endif
