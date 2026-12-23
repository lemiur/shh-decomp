// Exceptions.cpp -- Windows exception filtering, map symbols and stack reports.
#define _WIN32_WINNT 0x0501
#include "Exceptions.h"
#include <imagehlp.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "../../Standard/StdSimple.h"
#include "../../Standard/StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
struct TDllInfo
{
	TDllInfo(char* name) : Name(name) {}
	TString Name;
};
// One function from a map file: its decorated name, its address, and its section and offset in the module.
struct TFunctionInfo
{
	TFunctionInfo(const char* name, unsigned int address, unsigned int dllIndex, unsigned int section, unsigned int offset)
	{
		Address = address;
		DllIndex = dllIndex;
		Section = section;
		Offset = offset;
		StrNCpy(Name, name, sizeof(Name));
		Name[sizeof(Name) - 1] = 0;
	}
	char Name[128];
	unsigned int Address;
	unsigned int DllIndex;
	unsigned int Section;
	unsigned int Offset;
};

TArray<TFunctionInfo> MapFileFunctions; // GLOBAL: SHH 0x11b7b76c
TArray<TDllInfo> MapFileModules; // GLOBAL: SHH 0x11b7b74c

static PFUNCTION_TABLE_ACCESS_ROUTINE s_symFunctionTableAccess = 0;
static BOOL (WINAPI* s_symCleanup)(HANDLE);
static BOOL (WINAPI* s_stackWalk)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE,
	PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE);
static PGET_MODULE_BASE_ROUTINE s_symGetModuleBase = 0;
static BOOL (WINAPI* s_symGetSymFromAddr)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL) = 0;
static BOOL (WINAPI* s_symInitialize)(HANDLE, PCSTR, BOOL) = 0;
static char s_callStack[4096] = { 0 };
static LPTOP_LEVEL_EXCEPTION_FILTER s_previousFilter = 0;
long GetDllModuleIndex(char* moduleName);
long GetFuncIndex(unsigned int section, unsigned int offset, unsigned int dllIndex);
long GetFuncIndex(unsigned long address);
void LoadMapFile(char* filename);
void ImagehlpStackWalk(CONTEXT* context);
extern "C" void* _ReturnAddress(); // <intrin.h>
#pragma intrinsic(_ReturnAddress)
// Returns the constant name of a Windows exception code, or "Unknown exception".
char* GetExceptionName(unsigned int Code) // FUNCTION: SHH 0x10c0c820
{
	switch (Code)
	{
	case EXCEPTION_ACCESS_VIOLATION: return const_cast<char*>("EXCEPTION_ACCESS_VIOLATION");
	case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return const_cast<char*>("EXCEPTION_ARRAY_BOUNDS_EXCEEDED");
	case EXCEPTION_BREAKPOINT: return const_cast<char*>("EXCEPTION_BREAKPOINT");
	case EXCEPTION_DATATYPE_MISALIGNMENT: return const_cast<char*>("EXCEPTION_DATATYPE_MISALIGNMENT");
	case EXCEPTION_FLT_DENORMAL_OPERAND: return const_cast<char*>("EXCEPTION_FLT_DENORMAL_OPERAND");
	case EXCEPTION_FLT_DIVIDE_BY_ZERO: return const_cast<char*>("EXCEPTION_FLT_DIVIDE_BY_ZERO");
	case EXCEPTION_FLT_INEXACT_RESULT: return const_cast<char*>("EXCEPTION_FLT_INEXACT_RESULT");
	case EXCEPTION_FLT_INVALID_OPERATION: return const_cast<char*>("EXCEPTION_FLT_INVALID_OPERATION");
	case EXCEPTION_FLT_OVERFLOW: return const_cast<char*>("EXCEPTION_FLT_OVERFLOW");
	case EXCEPTION_FLT_STACK_CHECK: return const_cast<char*>("EXCEPTION_FLT_STACK_CHECK");
	case EXCEPTION_FLT_UNDERFLOW: return const_cast<char*>("EXCEPTION_FLT_UNDERFLOW");
	case EXCEPTION_ILLEGAL_INSTRUCTION: return const_cast<char*>("EXCEPTION_ILLEGAL_INSTRUCTION");
	case EXCEPTION_IN_PAGE_ERROR: return const_cast<char*>("EXCEPTION_IN_PAGE_ERROR");
	case EXCEPTION_INT_DIVIDE_BY_ZERO: return const_cast<char*>("EXCEPTION_INT_DIVIDE_BY_ZERO");
	case EXCEPTION_INT_OVERFLOW: return const_cast<char*>("EXCEPTION_INT_OVERFLOW");
	case EXCEPTION_INVALID_DISPOSITION: return const_cast<char*>("EXCEPTION_INVALID_DISPOSITION");
	case EXCEPTION_NONCONTINUABLE_EXCEPTION: return const_cast<char*>("EXCEPTION_NONCONTINUABLE_EXCEPTION");
	case EXCEPTION_PRIV_INSTRUCTION: return const_cast<char*>("EXCEPTION_PRIV_INSTRUCTION");
	case EXCEPTION_SINGLE_STEP: return const_cast<char*>("EXCEPTION_SINGLE_STEP");
	case EXCEPTION_STACK_OVERFLOW: return const_cast<char*>("EXCEPTION_STACK_OVERFLOW");
	default: return const_cast<char*>("Unknown exception");
	}
}











// Returns the readable C++ form of a decorated function name, or the name itself when it can't be decoded.
TString LogFunctionName(TString MingleName) // FUNCTION: SHH 0x10c0ca70
{











	char functionName[256];
	return UnDecorateSymbolName(*MingleName, functionName, sizeof(functionName), UNDNAME_COMPLETE)
		? TString(functionName) : MingleName;





















}
// Returns the index of the module with this name among those with a loaded map file, or -1.
long GetDllModuleIndex(char* moduleName) // FUNCTION: SHH 0x10c0cb90
{
	for (int i = 0; i < MapFileModules.Length(); ++i)
	{
		if (MapFileModules[i].Name == moduleName)
			return i;
	}
	return -1;
}
// Returns the index of the function at this section and offset of a module, or -1. Misses a section's last one.
long GetFuncIndex(unsigned int section, unsigned int offset, unsigned int dllIndex) // FUNCTION: SHH 0x10c0cbf0
{
	int i;
	if (MapFileFunctions.Length() > 0)
	{
		unsigned int lowerBound = MapFileFunctions.At(MapFileFunctions.Length() - 1).Offset;
		unsigned int upperBound = MapFileFunctions.At(0).Offset;
		for (i = 0; i < MapFileFunctions.Length() - 1; ++i)
		{
			lowerBound = upperBound;
			upperBound = MapFileFunctions.At(i + 1).Offset;
			if (upperBound == static_cast<unsigned int>(-1))
				continue;
			if (offset >= lowerBound && offset < upperBound && section == MapFileFunctions[i].Section && dllIndex == MapFileFunctions[i].DllIndex)
				return i;
		}
	}
	return -1;
}
// Returns the function that contains an address, or -1. Never finds the last function of a map file.
long GetFuncIndex(unsigned long address) // FUNCTION: SHH 0x10c0ccf0
{
	int i;
	if (MapFileFunctions.Length() > 0)
	{
		unsigned int lowerBound = MapFileFunctions.At(MapFileFunctions.Length() - 1).Address;
		unsigned int upperBound = MapFileFunctions.At(0).Address;
		for (i = 0; i < MapFileFunctions.Length() - 1; ++i)
		{
			lowerBound = upperBound;
			upperBound = MapFileFunctions.At(i + 1).Address;
			if (upperBound == static_cast<unsigned int>(-1))
				continue;
			if (address >= lowerBound && address < upperBound)
				return i;
		}
	}
	return -1;
}
// Adds the functions of a map file, if it belongs to a loaded module or to the exception module itself.
void LoadMapFile(char* filename) // FUNCTION: SHH 0x10c0cdb0
{
	unsigned int moduleBase = 0;
	FILE* file = fopen(filename, "rb");
	if (!file)
		Abort(TErrorString("LoadMapFile, can't open %s", filename)); // the original goes on reading the unopened file

	char buffer[1024];
	HMODULE handle;
	strncpy(buffer, filename, sizeof(buffer));
	strcpy(buffer + strlen(buffer) - 4, ".dll");
	handle = GetModuleHandleA(buffer);
	if (handle)
	{
		Log(TString("  DLL name is [%s]", buffer));
		Log(TString("  DLL handle is %8x", handle));
		moduleBase = reinterpret_cast<unsigned int>(handle);
		MapFileModules.Add(TDllInfo(buffer));
	}
	else
	{
		strncpy(buffer, filename, sizeof(buffer));
		strcpy(buffer + strlen(buffer) - 4, ".sgl");
		handle = GetModuleHandleA(buffer);
		if (handle)
		{
			Log(TString("  DLL name is [%s]", buffer));
			Log(TString("  DLL handle is %8x", handle));
			moduleBase = reinterpret_cast<unsigned int>(handle);
			MapFileModules.Add(TDllInfo(buffer));
		}
		else
		{
			strncpy(buffer, filename, sizeof(buffer));
			strcpy(buffer + strlen(buffer) - 4, ".mll");
			handle = GetModuleHandleA(buffer);
			if (handle)
			{
				Log(TString("  DLL name is [%s]", buffer));
				Log(TString("  DLL handle is %8x", handle));
				moduleBase = reinterpret_cast<unsigned int>(handle);
				MapFileModules.Add(TDllInfo(buffer));
			}
			else
			{
				char szPath[MAX_PATH];
				char szDrive[_MAX_DRIVE];
				char szDir[_MAX_DIR];
				char szFname[_MAX_FNAME];
				GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandlerBase::GetExceptionModule()), szPath, sizeof(szPath));
				_splitpath(szPath, szDrive, szDir, szFname, 0);
				_makepath(szPath, szDrive, szDir, szFname, "map");
				Log(TString("  Module not in memory"));
				Log(TString("  Compare %s with %s", filename, szPath));
				if (_stricmp(szPath, filename))
				{
					Log(TString("  Not a DLL or current executable"));
					fclose(file);
					return;
				}
				moduleBase = 0;
				MapFileModules.Add(TDllInfo(filename));
			}
		}
	}

	char tokens[64][256];
	int numTokens;
	int publics = 0;
	int foundStart = 0;
	unsigned int segment, offset, address;
	char* src;
	char* dst;
	while (!feof(file))
	{
		if (fgets(buffer, sizeof(buffer), file))
		{
			src = buffer;
			numTokens = 0;
			while (*src)
			{
				while (*src == ' ' || *src == '\t' || *src == '\r' || *src == '\n')
					src++;
				if (isalpha(*src) || *src == '_' || *src == '\\' || *src == '$' || *src == '?' || *src == '@')
				{
					dst = tokens[numTokens];
					while (*src != ' ' && (isalnum(*src) || *src == '_' || *src == '@' || *src == '\\' || *src == '$' || *src == '?'))
						*dst++ = *src++;
					*dst++ = 0;
					numTokens++;
				}
				else if (isdigit(*src))
				{
					dst = tokens[numTokens];
					while (isalnum(*src))
						*dst++ = *src++;
					*dst++ = 0;
					numTokens++;
				}
				else if (*src)
				{
					dst = tokens[numTokens++];
					*dst++ = *src++;
					*dst++ = 0;
				}
			}
			if (publics)
			{
				if (numTokens == 0)
					publics--;
				else
				{
					sscanf(tokens[0], "%x", &segment);
					sscanf(tokens[2], "%x", &offset);
					sscanf(tokens[4], "%x", &address);
					MapFileFunctions.Add(TFunctionInfo(tokens[3], address, MapFileModules.Length() - 1, segment, offset));
				}
			}
			else if (numTokens > 2)
			{
				if (_stricmp(tokens[0], "Preferred") == 0 && _stricmp(tokens[1], "load") == 0)
				{
					if (moduleBase)
					{
						sscanf(tokens[4], "%x", &address);
						Log(TString("  DLL prefered address %x", address));
						moduleBase -= address; // computed, but the original never applies it to the addresses
					}
				}
				else if (_stricmp(tokens[0], "Address") == 0 && _stricmp(tokens[1], "Publics") == 0)
					publics = 2; // the blank line after the header, then the symbol lines
				else if (_stricmp(tokens[0], "Start") == 0)
					foundStart = 1; // the original never reads it
			}
		}
	}
	MapFileFunctions.Add(TFunctionInfo("***", -1, MapFileModules.Length() - 1, -1, -1));
	fclose(file);
}
// Loads all map files next to the exception module (by default the program), on the first call only.
void LoadAllMapFiles() // FUNCTION: SHH 0x10c0de50
{
	static bool loaded = false;
	if (loaded)
		return;
	loaded = true;

	Log(TString("\n||||||||||||||||||||||||||||||||||||"));
	Log(TString("===================================="));
	Log(TString("||||||||||||||||||||||||||||||||||||\n"));

	char fullPath[MAX_PATH];
	char szDrive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandlerBase::GetExceptionModule()), fullPath, sizeof(fullPath));
	_splitpath(fullPath, szDrive, dir, 0, 0);
	_makepath(fullPath, szDrive, dir, "*", "map");

	_finddata64i32_t find;
	int fileHandle = StdFile::FindFirst(fullPath, &find);
	if (fileHandle != -1)
	{
		do
		{
			Log(TString("Loading map file %s", find.name));
			_makepath(fullPath, szDrive, dir, find.name, 0);
			LoadMapFile(fullPath);
		} while (StdFile::FindNext(fileHandle, &find) == 0);
		StdFile::FindClose(fileHandle);
	}
}











































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// Searches the raw stack from here up to ESP_MAX for addresses in known functions, and logs up to 5 of them. It
// starts to log where the crashed function turns up for the second time, or at once when CrashPtr is in no
// known function. Stops after WinMain. ExceptionCode is not used.
void LogCallStack(unsigned long CrashPtr, void* ESP_MAX, unsigned int ExceptionCode) // FUNCTION: SHH 0x10c0e230 // ORIGINAL-ASM: original PC inline __asm reading esp (checked _alloca(0), _AddressOfReturnAddress and VC8 intrin.h under /Od /Ob1: none emits mov [ebp-1ch],esp; X360 Exceptions.cpp:1330-1364 captures PPC r1 for PPC frame walk); needs owner ruling on counting ORIGINAL-ASM functions
{
	unsigned long* stack_ptr;
	__asm mov stack_ptr, esp
	unsigned long* stackTop = static_cast<unsigned long*>(ESP_MAX);
	int linesToAdd = 2;
	bool firstHit = true;
	long crash_index = GetFuncIndex(CrashPtr);
	if (crash_index == -1)
	{
		Log(TString("EXCEPTION AT UNDEFINED FUNCTION!!!"));
	}

	int frames = 0;
	long funcIdx;
	while (stack_ptr < stackTop)
	{
		funcIdx = GetFuncIndex(*stack_ptr);
		if (funcIdx != -1)
		{
			if (funcIdx == crash_index)
			{
				if (firstHit)
					firstHit = false;
				else
					crash_index = -1;
			}
			if (crash_index == -1)
			{
				Log(TString("[%8x] %s {%s} [%s]", MapFileFunctions[funcIdx].Address, *LogFunctionName(MapFileFunctions[funcIdx].Name),
					MapFileFunctions[funcIdx].Name, *MapFileModules[MapFileFunctions[funcIdx].DllIndex].Name));
				if (--linesToAdd > 0)
				{
					strncat(s_callStack, *LogFunctionName(MapFileFunctions[funcIdx].Name), sizeof(s_callStack));
					strncat(s_callStack, "\n", sizeof(s_callStack));
				}
				if (++frames == 5)
					break;
				if (_memicmp(MapFileFunctions[funcIdx].Name, "_WinMain", 8) == 0)
					break;
			}
		}
		stack_ptr++;
	}
}
// Shows the text of the last Windows error in a message box, unless exception messages are switched off.
void ShowLastError(char* title) // FUNCTION: SHH 0x10c0e5b0
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, title, MB_ICONINFORMATION);
	LocalFree(message);
}
// Shows the text of the last Windows error in an "Error" box, unless exception messages are switched off.
void FailInfo() // FUNCTION: SHH 0x10c0e630
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, "Error", MB_ICONINFORMATION);
	LocalFree(message);
}
// Loads the ImageHlp functions that walk the stack. Logs what is missing and returns false on failure.
bool InitImagehlpFunctions() // FUNCTION: SHH 0x10c0e6b0
{
	HMODULE imageHelp = LoadLibraryA("IMAGEHLP.DLL");
	if (!imageHelp)
	{
		Log("No ImageHlp.Dll");
		return false;
	}
	s_symInitialize = reinterpret_cast<BOOL (WINAPI*)(HANDLE, PCSTR, BOOL)>(GetProcAddress(imageHelp, "SymInitialize"));
	if (!s_symInitialize)
	{
		Log("No SymInitialize");
		return false;
	}
	s_symCleanup = reinterpret_cast<BOOL (WINAPI*)(HANDLE)>(GetProcAddress(imageHelp, "SymCleanup"));
	if (!s_symCleanup)
	{
		Log("No SymCleanup");
		return false;
	}
	s_stackWalk = reinterpret_cast<BOOL (WINAPI*)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE,
		PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE)>(GetProcAddress(imageHelp, "StackWalk"));
	if (!s_stackWalk)
	{
		Log("No _StackWalk");
		return false;
	}
	s_symFunctionTableAccess = reinterpret_cast<PFUNCTION_TABLE_ACCESS_ROUTINE>(GetProcAddress(imageHelp, "SymFunctionTableAccess"));
	if (!s_symFunctionTableAccess)
	{
		Log("No SymFunctionTableAccess");
		return false;
	}
	s_symGetModuleBase = reinterpret_cast<PGET_MODULE_BASE_ROUTINE>(GetProcAddress(imageHelp, "SymGetModuleBase"));
	if (!s_symGetModuleBase)
	{
		Log("No SynGetModuleBase");
		return false;
	}
	s_symGetSymFromAddr = reinterpret_cast<BOOL (WINAPI*)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL)>(GetProcAddress(imageHelp, "SymGetSymFromAddr"));
	if (!s_symGetSymFromAddr)
	{
		Log("No SymGetSymFromAddr");
		return false;
	}
	if (!s_symInitialize(GetCurrentProcess(), ".", TRUE))
	{
		Log("SymInitialize fails");
		FailInfo();
		return false;
	}
	return true;
}
// Finds which module file holds an address, and turns the address into a section number and an offset.
BOOL GetLogicalAddress(void* address, char* moduleName, DWORD length, DWORD& section, DWORD& offset) // FUNCTION: SHH 0x10c0ea20
{
	MEMORY_BASIC_INFORMATION mbi;
	if (!VirtualQuery(address, &mbi, sizeof(mbi)))
		return FALSE;

	DWORD hMod = reinterpret_cast<DWORD>(mbi.AllocationBase);
	if (!GetModuleFileNameA(reinterpret_cast<HMODULE>(hMod), moduleName, length))
		return FALSE;

	IMAGE_DOS_HEADER* pDosHdr = reinterpret_cast<IMAGE_DOS_HEADER*>(hMod);
	if (!pDosHdr)
	{
		TString message("Call stack could not be traced - crash appears to have occurred within system code...(mem at 0x%08X)\n", address);
		if (TTimerManager::GetTimerContext())
		{
			const char* timers[3];
			int count;
			TTimerManager::GetTimerStack(timers, count, 3);
			for (int i = 0; i < count; ++i)
				message.Append(TString("  TMR %s\n", timers[i]));
		}
		{
			const char* memory[2];
			int count;
			G_GetMemoryStack(memory, count, 2);
			for (int i = 0; i < count; ++i)
				message.Append(TString("  MEM %s\n", memory[i]));
		}
		Abort(message);
	}

	IMAGE_NT_HEADERS* pNtHdr = reinterpret_cast<IMAGE_NT_HEADERS*>(hMod + pDosHdr->e_lfanew);
	IMAGE_SECTION_HEADER* pSection = IMAGE_FIRST_SECTION(pNtHdr);
	DWORD rva = reinterpret_cast<DWORD>(address) - hMod;
	for (unsigned int i = 0; i < pNtHdr->FileHeader.NumberOfSections; ++i, ++pSection)
	{
		DWORD sectionStart = pSection->VirtualAddress;
		DWORD sectionEnd = sectionStart + max(pSection->SizeOfRawData, pSection->Misc.VirtualSize);
		if (rva >= sectionStart && rva <= sectionEnd)
		{
			section = i + 1;
			offset = rva - sectionStart;
			return TRUE;
		}
	}
	return FALSE;
}
// Logs the call stack of a thread context, with function names from ImageHlp or else from the map files.
void ImagehlpStackWalk(CONTEXT* context) // FUNCTION: SHH 0x10c0ece0 // Follows the ImagehlpStackWalk of Matt Pietrek's MSJEXHND sample (MSJ, April 1997).
{
	if (!InitImagehlpFunctions())
		return;

	STACKFRAME sf;
	memset(&sf, 0, sizeof(sf));
	sf.AddrPC.Offset = context->Eip;
	sf.AddrPC.Mode = AddrModeFlat;
	sf.AddrStack.Offset = context->Esp;
	sf.AddrStack.Mode = AddrModeFlat;
	sf.AddrFrame.Offset = context->Ebp;
	sf.AddrFrame.Mode = AddrModeFlat;

	strcat(s_callStack, "\nIMAGE HELP STACK:\n");
	Log(TErrorString("---------------------------------------------------------"));
	Log(TErrorString("IMAGE HELP STACK"));
	Log(TErrorString("---------------------------------------------------------"));

	int nFrames = 0;
	while (true)
	{
		if (!s_stackWalk(IMAGE_FILE_MACHINE_I386, GetCurrentProcess(), GetCurrentThread(), &sf, context,
			0, s_symFunctionTableAccess, s_symGetModuleBase, 0))
			break;

		if (sf.AddrFrame.Offset == 0)
			break;

		BYTE symbolBuffer[sizeof(IMAGEHLP_SYMBOL) + 512];
		PIMAGEHLP_SYMBOL pSymbol = reinterpret_cast<PIMAGEHLP_SYMBOL>(symbolBuffer);
		pSymbol->SizeOfStruct = sizeof(symbolBuffer);
		pSymbol->MaxNameLength = 512;

		DWORD symDisplacement = 0;
		if (s_symGetSymFromAddr(GetCurrentProcess(), sf.AddrPC.Offset, &symDisplacement, pSymbol))
		{
			Log(TErrorString("%hs+%X", pSymbol->Name, symDisplacement));
			strcat(s_callStack, TString("%hs+%X\n", pSymbol->Name, symDisplacement).GetBufPtr());
		}
		else
		{
			char szModule[MAX_PATH] = "";
			DWORD section = 0, offset = 0;
			GetLogicalAddress(reinterpret_cast<void*>(sf.AddrPC.Offset), szModule, sizeof(szModule), section, offset);
			long functionIndex = GetFuncIndex(section, offset, GetDllModuleIndex(szModule));
			if (functionIndex != -1)
			{
				TString line("%04X:%08X %s [%s]", section, offset, szModule, *LogFunctionName(MapFileFunctions[functionIndex].Name));
				Log(line);
				line += "\n";
				strcat(s_callStack, *line);
			}
			else
			{
				Log(TErrorString("%04X:%08X %s", section, offset, szModule));
				strcat(s_callStack, TString("%04X:%08X %s\n", section, offset, szModule).GetBufPtr());
			}
		}
	}
	Log(TErrorString("---------------------------------------------------------"));
	s_symCleanup(GetCurrentProcess());
}
// Logs the exception and its call stack, tells the user to send in message.log, and ends the program.
EXCEPTION_DISPOSITION __cdecl _except_handler(EXCEPTION_RECORD* record, void*, CONTEXT* context, void*) // FUNCTION: SHH 0x10c0f550
{
	LoadAllMapFiles();
	Log("---------------------------------------------------------");
	Log(TErrorString("EXCEPTION %x %s", record->ExceptionCode, GetExceptionName(record->ExceptionCode)));
	Log("---------------------------------------------------------");
	ImagehlpStackWalk(context);
	Log("---------------------------------------------------------");
	MessageBoxA(0, "Exception encountered!  Make sure you send the message.log file to the developers.", "Error", MB_ICONERROR);
	Sleep(1000);
	exit(1);
	return ExceptionContinueSearch;
}
// Reports most kinds of crash and ends the program, unless a debugger is attached or handling is off.
long WINAPI SlayerExceptionHandler(EXCEPTION_POINTERS* ExceptionInfo) // FUNCTION: SHH 0x10c0f680
{
	static bool active = false;
	if (active)
	{
		printf("!!! EXCEPTION HANDLER LOOP !!!");
		while (true) {}
	}
	active = true;
	printf("!!! EXCEPTION HANDLER STARTED !!!");
	IStandard->base.pLog(TErrorString("!!! EXCEPTION HANDLER STARTED !!!").GetBuffer());

	if (!TExceptionHandler::IsDebuggerPresent() && TExceptionHandler::IsExceptionHandlingEnabled())
	{
		bool wasEnabled = TExceptionHandler::IsExceptionHandlingEnabled();
		TExceptionHandler::EnableExceptionHandling(false);
		switch (ExceptionInfo->ExceptionRecord->ExceptionCode)
		{
		case EXCEPTION_ACCESS_VIOLATION:
		case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
		case EXCEPTION_DATATYPE_MISALIGNMENT:
		case EXCEPTION_FLT_DENORMAL_OPERAND:
		case EXCEPTION_FLT_DIVIDE_BY_ZERO:
		case EXCEPTION_FLT_INEXACT_RESULT:
		case EXCEPTION_FLT_INVALID_OPERATION:
		case EXCEPTION_FLT_OVERFLOW:
		case EXCEPTION_FLT_STACK_CHECK:
		case EXCEPTION_FLT_UNDERFLOW:
		case EXCEPTION_GUARD_PAGE:
		case EXCEPTION_ILLEGAL_INSTRUCTION:
		case EXCEPTION_IN_PAGE_ERROR:
		case EXCEPTION_INT_DIVIDE_BY_ZERO:
		case EXCEPTION_INT_OVERFLOW:
		case EXCEPTION_INVALID_DISPOSITION:
		case EXCEPTION_NONCONTINUABLE_EXCEPTION:
		case EXCEPTION_INVALID_HANDLE:
		case EXCEPTION_PRIV_INSTRUCTION:
		case EXCEPTION_SINGLE_STEP:
		case EXCEPTION_STACK_OVERFLOW:
			_except_handler(ExceptionInfo->ExceptionRecord, ExceptionInfo->ExceptionRecord->ExceptionAddress, ExceptionInfo->ContextRecord, 0);
			break;
}
		TExceptionHandler::EnableExceptionHandling(wasEnabled);
	}
	return EXCEPTION_CONTINUE_SEARCH;
}
// Logs the current call stack and carries on.
void ReportCallStack() // FUNCTION: SHH 0x10c0f900
{
	CONTEXT context;
	RtlCaptureContext(&context);
	LoadAllMapFiles();
	Log(TErrorString("---------------------------------------------------------"));
	ImagehlpStackWalk(&context);
	Log(TErrorString("---------------------------------------------------------"));
}
// Fakes an access violation in the caller to try out the crash report. Its context pointer is never set.
void TestExceptionHandler() // FUNCTION: SHH 0x10c0fa10 // ORIGINAL-ASM: original PC inline __asm reading esp/ebp with uninitialized ctx bug (checked _alloca(0), _AddressOfReturnAddress and VC8 intrin.h under /Od /Ob1: none emits mov [ebp-18h],esp or mov [ebp-8],ebp; X360 Exceptions.cpp:1508-1537 uses GetThreadContext); needs owner ruling on counting ORIGINAL-ASM functions
{
	EXCEPTION_RECORD* record = new EXCEPTION_RECORD;
	DWORD callSite = reinterpret_cast<DWORD>(_ReturnAddress());
	DWORD faultAddress = callSite;
	DWORD savedEsp;
	DWORD savedEbp;
	__asm mov savedEsp, esp
	__asm mov savedEbp, ebp
	CONTEXT* ctx;
	record->ExceptionAddress = reinterpret_cast<void*>(callSite);
	record->ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
	record->ExceptionFlags = 0;
	ctx->Ebp = savedEbp;
	ctx->Eip = reinterpret_cast<DWORD>(record->ExceptionAddress);
	ctx->Esp = savedEsp;
	_except_handler(record, record->ExceptionAddress, ctx, 0);
	delete record;
}
// Returns the address of the handler that logs a crash and ends the program.
unsigned char* TExceptionHandler::GetExceptionHandler() // FUNCTION: SHH 0x10c0fac0
{
	return reinterpret_cast<unsigned char*>(_except_handler);
}
// Returns true while the program runs under a debugger.
bool TExceptionHandler::IsDebuggerPresent() // FUNCTION: SHH 0x10c0fad0
{
	return ::IsDebuggerPresent();



}
// Installs the crash handler for the whole process and remembers the handler it replaces.
void TSlayerDefaultExceptionHandler::InitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fae0
{
	s_previousFilter = SetUnhandledExceptionFilter(SlayerExceptionHandler);
}
// Puts back the previous crash handler; when there was none, the current one stays installed.
void TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fb00
{
	if (s_previousFilter)
	{
		SetUnhandledExceptionFilter(s_previousFilter);
		s_previousFilter = 0;
	}
}











// FUNCTION: SHH 0x10c107f0 (no PDB evidence: ??1TDllInfo@@QAE@XZ)





// FUNCTION: SHH 0x10c10bb0 (no PDB evidence: ?At@?$TArray@UTFunctionInfo@@@@QAEAAUTFunctionInfo@@H@Z)

// FUNCTION: SHH 0x10c10cb0 (no PDB evidence: ?Expand@?$TArray@UTFunctionInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10d50 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTFunctionInfo@@@@AAEXXZ)

// FUNCTION: SHH 0x10c10e30 (no PDB evidence: ?At@?$TArray@UTDllInfo@@@@QAEAAUTDllInfo@@H@Z)

// FUNCTION: SHH 0x10c10f20 (no PDB evidence: ?Expand@?$TArray@UTDllInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10fc0 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTDllInfo@@@@AAEXXZ)









// FUNCTION: SHH 0x10c114a0 (no PDB evidence: ??$UninitializedCopy@PAUTDllInfo@@PAU1@@opt@@YAXPAUTDllInfo@@00@Z)

// FUNCTION: SHH 0x10c11560 (no PDB evidence: ?Erase@?$TArray@UTFunctionInfo@@@@QAEXPAUTFunctionInfo@@0@Z)

// FUNCTION: SHH 0x10c11680 (no PDB evidence: ?Erase@?$TArray@UTDllInfo@@@@QAEXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c11760 (no PDB evidence: ??$Destroy@PAUTDllInfo@@@opt@@YAXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c117c0 (no PDB evidence: ??$MoveOpt@PAUTDllInfo@@PAU1@@detail@opt@@YAXPAUTDllInfo@@00U?$IsPODTag@$0A@@01@@Z)

// FUNCTION: SHH 0x10c11890 (no PDB evidence: ??0?$TArray@UTFunctionInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11910 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTFunctionInfo@@@@UAEXXZ)





// FUNCTION: SHH 0x10c11b80 (no PDB evidence: ??0?$TArray@UTDllInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11c00 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTDllInfo@@@@UAEXXZ)






// Compiler-generated in this object:

// FUNCTION: SHH 0x10c10810 ?Add@?$TArray@UTFunctionInfo@@@@QAEHABUTFunctionInfo@@@Z
// FUNCTION: SHH 0x10c109e0 ?Add@?$TArray@UTDllInfo@@@@QAEHABUTDllInfo@@@Z
// FUNCTION: SHH 0x10c11040 ?SetAllocLength@?$TArray@UTFunctionInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10c11290 ?Allocate@?$TArray@UTFunctionInfo@@@@CAPAUTFunctionInfo@@H@Z
// FUNCTION: SHH 0x10c112e0 ?SetAllocLength@?$TArray@UTDllInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10c11450 ?Allocate@?$TArray@UTDllInfo@@@@CAPAUTDllInfo@@H@Z
// FUNCTION: SHH 0x10c11950 ?OnHeapReset@?$TArray@UTFunctionInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10c11a70 ??1?$TArray@UTFunctionInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10c11c40 ?OnHeapReset@?$TArray@UTDllInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10c11d50 ??1?$TArray@UTDllInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10c11a30 ??_E?$TArray@UTFunctionInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c11d10 ??_G?$TArray@UTDllInfo@@@@UAEPAXI@Z
