#include "StdMem_CallstackHelper.h"
#include "StdMem_Helper.h"
#include "StdString.h"
#include <windows.h>
#include <stdlib.h>

static char s_szSymbolPath[2048];

























































void TStdMem_CallstackHelper::GetCurrentCallstackAsString(char* szBuffer, unsigned int nMaxLen, unsigned int nSkip) // FUNCTION: SHH 0x10cb4170
{
	void* pAddresses[15];
	MemSet(pAddresses, 0, sizeof(pAddresses));
	SaveStackTrace(pAddresses, sizeof(pAddresses) / sizeof(*pAddresses), nSkip);
	GetCallstackAsString(pAddresses, sizeof(pAddresses) / sizeof(*pAddresses), szBuffer, nMaxLen);
}

void TStdMem_CallstackHelper::GetCallstackAsString(void** pAddresses, unsigned int nCallstackLevels, char* szBuffer, unsigned int nMaxLen) // STUB: SHH 0x10cb3f10 // Needs the PC symbol path, stack walker, or map-file formatting.
{








}

void TStdMem_CallstackHelper::GetCurrentCallstackAddresses(unsigned int* pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // FUNCTION: SHH 0x10cb41c0
{
	SaveStackTrace(reinterpret_cast<void**>(pAddresses), nCallstackLevels, nSkip);
}

void TStdMem_CallstackHelper::SaveStackTrace(void** pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // STUB: SHH 0x10cb4200 // Needs the PC symbol path, stack walker, or map-file formatting.
{








}































































































void TStdMem_CallstackHelper::WriteNodeStackTrace(void* hFile, TMemCategoryNode* pNode) // STUB: SHH 0x10cb4600 // Needs the PC symbol path, stack walker, or map-file formatting.
{




































}

void TStdMem_CallstackHelper::LogLoadedModules() // FUNCTION: SHH 0x10cb49b0
{




















































}

TStdMem_CallstackHelper::TStdMem_CallstackHelper() // FUNCTION: SHH 0x10cb4990
{

}

TStdMem_CallstackHelper::~TStdMem_CallstackHelper() // FUNCTION: SHH 0x10cb49a0
{
}

char* BuildSymbolPath() // FUNCTION: SHH 0x10cb3d80
{
	unsigned int pos = 0;
	HMODULE hModule = GetModuleHandleA(0);
	unsigned int k;
	GetModuleFileNameA(hModule, s_szSymbolPath, 260);
	StrCat(s_szSymbolPath, ";.\\");
	char* szEnv = getenv("SYSTEMROOT");
	if (szEnv)
	{
		StrCat(s_szSymbolPath, ";");
		StrCat(s_szSymbolPath, szEnv);
		StrCat(s_szSymbolPath, ";");
		StrCat(s_szSymbolPath, szEnv);
		StrCat(s_szSymbolPath, "\\system32");
	}
	szEnv = getenv("_NT_SYMBOL_PATH");
	if (szEnv)
	{
		StrCat(s_szSymbolPath, ";");
		StrCat(s_szSymbolPath, szEnv);
	}
	szEnv = getenv("_NT_ALT_SYMBOL_PATH");
	if (szEnv)
	{
		StrCat(s_szSymbolPath, ";");
		StrCat(s_szSymbolPath, szEnv);
	}
	pos = 0;
	unsigned int length = StrLen(s_szSymbolPath);
	while (pos < length)
	{
		if (s_szSymbolPath[pos] == '"')
		{
			for (k = pos; k < length; ++k)
				s_szSymbolPath[k] = s_szSymbolPath[k + 1];
		}
		++pos;
	}
	return s_szSymbolPath;
}


void WriteAddressData(void*, int, int, int, void**) // FUNCTION: SHH 0x10cb41f0
{
}
