#include "StdMem_CallstackHelper.h"
#include "StdMem_Helper.h"
#include "StdString.h"
#include "StdAssert.h"
#include <windows.h>
#include <dbghelp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HANDLE m_thread;
HANDLE m_process;
HMODULE m_dbgHelp;
bool s_bCallstackWalkInitialized = false;
bool s_bInitializationAttempted = false;

static BOOL (WINAPI *pSymInitialize)(HANDLE, PCSTR, BOOL);
static BOOL (WINAPI *pStackWalk64)(DWORD, HANDLE, HANDLE, LPSTACKFRAME64, PVOID, PREAD_PROCESS_MEMORY_ROUTINE64, PFUNCTION_TABLE_ACCESS_ROUTINE64, PGET_MODULE_BASE_ROUTINE64, PTRANSLATE_ADDRESS_ROUTINE64);
static PVOID (WINAPI *pSymFunctionTableAccess64)(HANDLE, DWORD64);
static BOOL (WINAPI *pSymFromAddr)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO);
static BOOL (WINAPI *pSymGetLineFromAddr64)(HANDLE, DWORD64, PDWORD, PIMAGEHLP_LINE64);
static BOOL (WINAPI *pSymCleanup)(HANDLE);
static DWORD (WINAPI *pSymSetOptions)(DWORD);
static DWORD64 (WINAPI *pSymGetModuleBase64)(HANDLE, DWORD64);



























































void TStdMem_CallstackHelper::GetCurrentCallstackAsString(char* szBuffer, unsigned int nMaxLen, unsigned int nSkip) // FUNCTION: SHH 0x10cb4170
{
	void* pAddresses[15];
	MemSet(pAddresses, 0, sizeof(pAddresses));
	SaveStackTrace(pAddresses, sizeof(pAddresses) / sizeof(*pAddresses), nSkip);
	GetCallstackAsString(pAddresses, sizeof(pAddresses) / sizeof(*pAddresses), szBuffer, nMaxLen);
}

void TStdMem_CallstackHelper::GetCallstackAsString(void** pAddresses, unsigned int nCallstackLevels, char* szBuffer, unsigned int nMaxLen) // FUNCTION: SHH 0x10cb3f10
{
	SYMBOL_INFO* pSymbol = 0;
	char* funcName = 0;
	unsigned int nLine = 0;
	const char* szFile = 0;
	IMAGEHLP_LINE64 lineInfo;
	DWORD lineDisplacement;
	DWORD64 displacement;
	char szLine[512];

	szBuffer[0] = 0;
	for (unsigned int i = 0; i < nCallstackLevels; ++i)
	{
		if (!pAddresses[i])
			break;
		DWORD64 addr = reinterpret_cast<int>(pAddresses[i]);
		nLine = 0;
		szFile = 0;
		funcName = 0;
		if (pSymGetLineFromAddr64(m_process, addr, &lineDisplacement, &lineInfo))
		{
			if (strstr(lineInfo.FileName, "afxmem.cpp") ||
				strstr(lineInfo.FileName, "dbgheap.c") ||
				strstr(lineInfo.FileName, "new.cpp") ||
				strstr(lineInfo.FileName, "vld.cpp"))
				continue;
			nLine = lineInfo.LineNumber;
			szFile = lineInfo.FileName;
			if (!szFile)
				continue;
		}
		if (pSymFromAddr(m_process, addr, &displacement, pSymbol))
			funcName = pSymbol->Name;
		sprintf(szLine, "\t%08X: %s - %s(%d)\r\n", static_cast<unsigned int>(addr),
			funcName ? funcName : "(function not available)",
			szFile ? szFile : "(filename not available)",
			nLine);
		if (StrLen(szBuffer) + StrLen(szLine) > nMaxLen)
			break;
		StrCat(szBuffer, szLine);
	}
}

void TStdMem_CallstackHelper::GetCurrentCallstackAddresses(unsigned int* pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // FUNCTION: SHH 0x10cb41c0
{
	SaveStackTrace(reinterpret_cast<void**>(pAddresses), nCallstackLevels, nSkip);
}







































































































void TStdMem_CallstackHelper::SaveStackTrace(void** pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // FUNCTION: SHH 0x10cb4200 // ORIGINAL-ASM: original VLD inline __asm reading [ebp+4] and ebp (checked _ReturnAddress/_AddressOfReturnAddress and VC8 intrin.h under /Od /Ob1: no IA32 intrinsic emits mov [ebp-8],ebp; X360 uses StdMem_CallstackHelper_Xbox.cpp:92-101); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (!s_bInitializationAttempted)
	{
		m_process = GetCurrentProcess();
		m_thread = GetCurrentThread();
		m_dbgHelp = LoadLibraryA("dbghelp.dll");
		if (m_dbgHelp)
		{
			pStackWalk64 = reinterpret_cast<BOOL (WINAPI *)(DWORD, HANDLE, HANDLE, LPSTACKFRAME64, PVOID, PREAD_PROCESS_MEMORY_ROUTINE64, PFUNCTION_TABLE_ACCESS_ROUTINE64, PGET_MODULE_BASE_ROUTINE64, PTRANSLATE_ADDRESS_ROUTINE64)>(GetProcAddress(m_dbgHelp, "StackWalk64"));
			ASSERT(pStackWalk64);
			pSymFunctionTableAccess64 = reinterpret_cast<PVOID (WINAPI *)(HANDLE, DWORD64)>(GetProcAddress(m_dbgHelp, "SymFunctionTableAccess64"));
			ASSERT(pSymFunctionTableAccess64);

			pSymGetModuleBase64 = reinterpret_cast<DWORD64 (WINAPI *)(HANDLE, DWORD64)>(GetProcAddress(m_dbgHelp, "SymGetModuleBase64"));
			ASSERT(pSymGetModuleBase64);

			pSymCleanup = reinterpret_cast<BOOL (WINAPI *)(HANDLE)>(GetProcAddress(m_dbgHelp, "SymCleanup"));
			ASSERT(pSymCleanup);

			pSymFromAddr = reinterpret_cast<BOOL (WINAPI *)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO)>(GetProcAddress(m_dbgHelp, "SymFromAddr"));
			ASSERT(pSymFromAddr);

			pSymGetLineFromAddr64 = reinterpret_cast<BOOL (WINAPI *)(HANDLE, DWORD64, PDWORD, PIMAGEHLP_LINE64)>(GetProcAddress(m_dbgHelp, "SymGetLineFromAddr64"));
			ASSERT(pSymGetLineFromAddr64);

			pSymSetOptions = reinterpret_cast<DWORD (WINAPI *)(DWORD)>(GetProcAddress(m_dbgHelp, "SymSetOptions"));
			ASSERT(pSymSetOptions);

			pSymInitialize = reinterpret_cast<BOOL (WINAPI *)(HANDLE, PCSTR, BOOL)>(GetProcAddress(m_dbgHelp, "SymInitialize"));
			ASSERT(pSymInitialize);

			pSymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
			if (!pSymInitialize(m_process, BuildSymbolPath(), TRUE))
			{
				ASSERT(0);
			}
			s_bCallstackWalkInitialized = true;
		}
		s_bInitializationAttempted = true;
	}
	if (!s_bCallstackWalkInitialized)
		return;

	unsigned int count = 0;
	DWORD architecture = IMAGE_FILE_MACHINE_I386;
	unsigned int programcounter;
	unsigned int framePointer;
	__asm
	{
		mov eax, [ebp + 4]
		mov programcounter, eax
		mov framePointer, ebp
	}
	STACKFRAME64 sf;
	memset(&sf, 0, sizeof(sf));
	sf.AddrPC.Offset = programcounter;
	sf.AddrPC.Mode = AddrModeFlat;
	sf.AddrFrame.Offset = framePointer;
	sf.AddrFrame.Mode = AddrModeFlat;
	CONTEXT context;
	unsigned int nWritten = 0;
	while (count < nCallstackLevels + nSkip)
	{
		if (!pStackWalk64(architecture, m_process, m_thread, &sf, &context, 0, pSymFunctionTableAccess64, pSymGetModuleBase64, 0))
			break;
		++count;
		if (count <= nSkip)
			continue;
		if (sf.AddrFrame.Offset == 0)
			break;
		pAddresses[nWritten] = reinterpret_cast<void*>(static_cast<unsigned int>(sf.AddrPC.Offset));
		++nWritten;
	}
}


















void TStdMem_CallstackHelper::WriteNodeStackTrace(void* hFile, TMemCategoryNode* pNode) // FUNCTION: SHH 0x10cb4600
{
	ASSERT(hFile);
	ASSERT(pNode);

	SYMBOL_INFO* pSymbol = 0;
	char* funcName = 0;
	unsigned int nLine = 0;
	const char* szFile = 0;
	char szText[512] = { 0 };
	DWORD writeCount = 0;
	char symMem[sizeof(SYMBOL_INFO) + 255];
	pSymbol = reinterpret_cast<SYMBOL_INFO*>(symMem);
	memset(pSymbol, 0, sizeof(symMem));
	pSymbol->SizeOfStruct = sizeof(SYMBOL_INFO);
	pSymbol->MaxNameLen = 256;
	IMAGEHLP_LINE64 lineInfo;
	memset(&lineInfo, 0, sizeof(lineInfo));
	lineInfo.SizeOfStruct = sizeof(IMAGEHLP_LINE64);
	DWORD lineDisplacement;
	DWORD64 ullDisplacement;

	sprintf(szText, "Seq id 0, Cat n/a, Call stack with %d entries:\r\n", 15);
	WriteFile(hFile, szText, StrLen(szText), &writeCount, 0);

	for (unsigned int i = 0; i < 15; ++i)
	{
		if (!pNode->GetCallstackData().callstackAddresses[i])
			break;
		DWORD64 addr = reinterpret_cast<int>(pNode->GetCallstackData().callstackAddresses[i]);
		nLine = 0;
		szFile = 0;
		funcName = 0;
		if (pSymGetLineFromAddr64(m_process, addr, &lineDisplacement, &lineInfo))
		{
			if (strstr(lineInfo.FileName, "afxmem.cpp") ||
				strstr(lineInfo.FileName, "dbgheap.c") ||
				strstr(lineInfo.FileName, "new.cpp") ||
				strstr(lineInfo.FileName, "vld.cpp"))
				continue;
			nLine = lineInfo.LineNumber;
			szFile = lineInfo.FileName;
			if (!szFile)
				continue;
		}
		if (pSymFromAddr(m_process, addr, &ullDisplacement, pSymbol))
			funcName = pSymbol->Name;
		MemSet(szText, 0, sizeof(szText));
		sprintf(szText, "\t%08X: %s - %s(%d)\r\n", static_cast<unsigned int>(addr),
			funcName ? funcName : "(function not available)",
			szFile ? szFile : "(filename not available)",
			nLine);
		WriteFile(hFile, szText, StrLen(szText), &writeCount, 0);
	}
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
	unsigned int k; static char s_szSymbolPath[MAX_PATH];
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
