// Exceptions.cpp -- Windows exception filtering, map symbols and stack reports.
#define _WIN32_WINNT 0x0501
#include "Exceptions.h"
#include <imagehlp.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdFile.h"
#include "../../Standard/StdSimple.h"
#include "../../Standard/StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
struct TDllInfo
{
	TString Name;
};

struct TFunctionInfo
{
	char Name[128];
	unsigned int Address;
	unsigned int DllIndex;
	unsigned int Section;
	unsigned int Offset;
};

TArray<TDllInfo> MapFileModules; // GLOBAL: SHH 0x11b7b74c
TArray<TFunctionInfo> MapFileFunctions; // GLOBAL: SHH 0x11b7b76c

static LPTOP_LEVEL_EXCEPTION_FILTER s_previousFilter;
static BOOL (WINAPI* s_symCleanup)(HANDLE);
static BOOL (WINAPI* s_stackWalk)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE,
	PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE);
static PFUNCTION_TABLE_ACCESS_ROUTINE s_symFunctionTableAccess;
static PGET_MODULE_BASE_ROUTINE s_symGetModuleBase;
static BOOL (WINAPI* s_symGetSymFromAddr)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL);
static BOOL (WINAPI* s_symInitialize)(HANDLE, PCSTR, BOOL);

long GetDllModuleIndex(char* moduleName);
long GetFuncIndex(unsigned int section, unsigned int offset, unsigned int dllIndex);
long GetFuncIndex(unsigned long address);
void LoadMapFile(char* filename);
void ImagehlpStackWalk(CONTEXT* context);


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






















TString LogFunctionName(TString MingleName) // FUNCTION: SHH 0x10c0ca70
{











	char functionName[256];
	return UnDecorateSymbolName(*MingleName, functionName, sizeof(functionName), UNDNAME_COMPLETE)
		? TString(functionName) : MingleName;





















}







long GetDllModuleIndex(char* moduleName) // FUNCTION: SHH 0x10c0cb90
{
	for (int i = 0; i < MapFileModules.Length(); ++i)
	{
		if (MapFileModules[i].Name == moduleName)
			return i;
	}
	return -1;
}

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

void LoadMapFile(char* filename) // STUB: SHH 0x10c0cdb0 // The PC map tokenizer and loaded-module address adjustment are incomplete.
{
	FILE* mapFile = fopen(filename, "rb");
	if (!mapFile)
	{
		IStandard->base.pLog(TErrorString("LoadMapFile, can't open %s", filename).GetBuffer());
		return;
	}

	char drive[_MAX_DRIVE], directory[_MAX_DIR], moduleName[_MAX_FNAME], extension[_MAX_EXT];
	_splitpath(filename, drive, directory, moduleName, extension);
	HMODULE module = GetModuleHandleA(moduleName);
	if (!module)
	{
		char path[MAX_PATH];
		char imageMap[MAX_PATH];
		GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandler::GetExceptionModule()), path, sizeof(path));
		_splitpath(path, drive, directory, moduleName, extension);
		_makepath(imageMap, drive, directory, moduleName, "map");
		if (_stricmp(filename, imageMap) != 0)
		{
			Log(TString("  Not a DLL or current executable"));
			fclose(mapFile);
			return;
		}
	}

	TDllInfo dll;
	dll.Name = TString("%s", moduleName);
	MapFileModules.Add(dll);

	char line[4096];
	unsigned int preferredAddress = 0;
	bool inPublics = false;
	while (fgets(line, sizeof(line), mapFile))
	{
		if (sscanf(line, " Preferred load address is %x", &preferredAddress) == 1)
		{
			Log(TString("  DLL prefered address %x", preferredAddress));
		}
		char column[128];
		char symbol[128];
		unsigned int section, offset, address;
		if (sscanf(line, " %x:%x %127s %x", &section, &offset, symbol, &address) == 4 && inPublics)
		{
			TFunctionInfo function;
			function.Address = address;
			function.DllIndex = MapFileModules.Length() - 1;
			function.Section = section;
			function.Offset = offset;
			StrNCpy(function.Name, symbol, sizeof(function.Name));
			MapFileFunctions.Add(function);
		}
		else if (sscanf(line, " Address %127s", column) == 1 && _stricmp(column, "Publics") == 0)
		{
			inPublics = true;
		}
	}
	TFunctionInfo end;
	end.Address = end.Section = end.Offset = static_cast<unsigned int>(-1);
	end.DllIndex = MapFileModules.Length() - 1;
	StrNCpy(end.Name, "***", sizeof(end.Name));
	MapFileFunctions.Add(end);
	fclose(mapFile);
}

void LoadAllMapFiles() // STUB: SHH 0x10c0de50 // The local buffer offsets and the file enumeration loop differ from retail.
{
	static bool loaded = false;
	if (loaded)
		return;
	loaded = true;

	Log(TString("\n||||||||||||||||||||||||||||||||||||"));
	Log(TString("===================================="));
	Log(TString("||||||||||||||||||||||||||||||||||||\n"));

	char path[MAX_PATH];
	char drive[_MAX_DRIVE];
	char directory[_MAX_DIR];
	GetModuleFileNameA(reinterpret_cast<HMODULE>(TExceptionHandlerBase::GetExceptionModule()), path, sizeof(path));
	_splitpath(path, drive, directory, 0, 0);
	_makepath(path, drive, directory, "*", "map");

	_finddata64i32_t findData;
	int handle = StdFile::FindFirst(path, &findData);
	if (handle == -1)
		return;
	do
	{
		Log(TString("Loading map file %s", findData.name));
		_makepath(path, drive, directory, findData.name, 0);
		LoadMapFile(path);
	} while (StdFile::FindNext(handle, &findData) == 0);
	StdFile::FindClose(handle);
}

void ShowLastError(char* title) // FUNCTION: SHH 0x10c0e5b0
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, title, MB_ICONINFORMATION);
	LocalFree(message);
}

void FailInfo() // FUNCTION: SHH 0x10c0e630
{
	char* message;
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<char*>(&message), 0, 0);
	if (TExceptionHandlerBase::GetExceptionInterface() ? !TExceptionHandlerBase::GetExceptionInterface()->bIgnoreExceptionMsg : true)
		MessageBoxA(0, message, "Error", MB_ICONINFORMATION);
	LocalFree(message);
}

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

BOOL GetLogicalAddress(void* address, char* moduleName, DWORD length, DWORD& section, DWORD& offset) // STUB: SHH 0x10c0ea20 // The PE section walk and crash stack logging use different temporary lifetimes.
{
	MEMORY_BASIC_INFORMATION mbi;
	if (!VirtualQuery(address, &mbi, sizeof(mbi)))
		return FALSE;

	DWORD moduleBase = reinterpret_cast<DWORD>(mbi.AllocationBase);
	if (!GetModuleFileNameA(reinterpret_cast<HMODULE>(moduleBase), moduleName, length))
		return FALSE;

	IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(moduleBase);
	if (!dos)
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
		const char* memory[2];
		int count;
		G_GetMemoryStack(memory, count, 2);
		for (int i = 0; i < count; ++i)
			message.Append(TString("  MEM %s\n", memory[i]));
		IStandard->base.pAbort(TErrorString(message).GetBuffer());
	}

	IMAGE_NT_HEADERS* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(moduleBase + dos->e_lfanew);
	IMAGE_SECTION_HEADER* header = IMAGE_FIRST_SECTION(nt);
	DWORD rva = reinterpret_cast<DWORD>(address) - moduleBase;
	for (unsigned int i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++header)
	{
		DWORD start = header->VirtualAddress;
		DWORD end = start + max(header->SizeOfRawData, header->Misc.VirtualSize);
		if (rva >= start && rva <= end)
		{
			section = i + 1;
			offset = rva - start;
			return TRUE;
		}
	}
	return FALSE;
}

void ImagehlpStackWalk(CONTEXT* context) // STUB: SHH 0x10c0ece0 // The symbolic and map-file fallback branches of the stack walk are incomplete.
{
	if (!InitImagehlpFunctions())
		return;

	STACKFRAME frame;
	memset(&frame, 0, sizeof(frame));
	frame.AddrPC.Offset = context->Eip;
	frame.AddrPC.Mode = AddrModeFlat;
	frame.AddrFrame.Offset = context->Ebp;
	frame.AddrFrame.Mode = AddrModeFlat;
	frame.AddrStack.Offset = context->Esp;
	frame.AddrStack.Mode = AddrModeFlat;

	Log("---------------------------------------------------------");
	Log("IMAGE HELP STACK");
	Log("---------------------------------------------------------");

	while (s_stackWalk(IMAGE_FILE_MACHINE_I386, GetCurrentProcess(), GetCurrentThread(), &frame, context,
		0, s_symFunctionTableAccess, s_symGetModuleBase, 0) && frame.AddrFrame.Offset)
	{
		char symbolBuffer[sizeof(IMAGEHLP_SYMBOL) + 256];
		PIMAGEHLP_SYMBOL symbol = reinterpret_cast<PIMAGEHLP_SYMBOL>(symbolBuffer);
		symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
		symbol->MaxNameLength = 256;
		DWORD displacement;
		if (s_symGetSymFromAddr(GetCurrentProcess(), frame.AddrPC.Offset, &displacement, symbol))
		{
			Log(TErrorString("%hs+%X", symbol->Name, displacement));
		}
		else
		{
			char moduleName[MAX_PATH];
			memset(moduleName, 0, sizeof(moduleName));
			DWORD section, offset;
			GetLogicalAddress(reinterpret_cast<void*>(frame.AddrPC.Offset), moduleName, sizeof(moduleName), section, offset);
			long moduleIndex = GetDllModuleIndex(moduleName);
			long functionIndex = GetFuncIndex(section, offset, moduleIndex);
			if (functionIndex >= 0)
			{
				TString function = LogFunctionName(TString(MapFileFunctions[functionIndex].Name));
				Log(TString("%04X:%08X %s [%s]", section, offset, *function, moduleName));
			}
			else
			{
				Log(TErrorString("%04X:%08X %s", section, offset, moduleName));
			}
		}
	}
	Log("---------------------------------------------------------");
	s_symCleanup(GetCurrentProcess());
}







































































































































































































































































































































































































































































































































































































































































































































































































































































































void LogCallStack(unsigned long CrashPtr, void* ESP_MAX, unsigned int ExceptionCode) // STUB: SHH 0x10c0e230 // The PC stack scan and fallback formatting are incomplete.
{



	long foundCrashFunction = GetFuncIndex(CrashPtr);
	if (foundCrashFunction == -1)
	{
		Log(TString("EXCEPTION AT UNDEFINED FUNCTION!!!"));
	}

	char callStack[1024] = "";
	unsigned long* stack_ptr = static_cast<unsigned long*>(ESP_MAX);
	for (int traceDepth = 0; traceDepth < 20 && stack_ptr; ++traceDepth)
	{
		unsigned long address = *stack_ptr++;
		long functionIndex = GetFuncIndex(address);
		if (functionIndex == -1)
			continue;

		TFunctionInfo& function = MapFileFunctions[functionIndex];
		TString name = LogFunctionName(TString(function.Name));
		Log(TString("[%8x] %s (%s) [%s]", address, *name, function.Name, *MapFileModules[function.DllIndex].Name));
		strncat(callStack, *name, sizeof(callStack) - 1);
		strncat(callStack, "\n", sizeof(callStack) - 1);
		if (_memicmp(function.Name, "_WinMain", 8) == 0)
			break;
	}







}

















































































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

void TestExceptionHandler() // STUB: SHH 0x10c0fa10 // Retail reads the caller's x86 register state directly, while this body uses RtlCaptureContext.
{
	EXCEPTION_RECORD* record = new EXCEPTION_RECORD;
	CONTEXT context;
	RtlCaptureContext(&context);
	record->ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
	record->ExceptionFlags = 0;
	record->ExceptionAddress = reinterpret_cast<void*>(context.Eip);
	_except_handler(record, record->ExceptionAddress, &context, 0);
	delete record;




















}






unsigned char* TExceptionHandler::GetExceptionHandler() // FUNCTION: SHH 0x10c0fac0
{
	return reinterpret_cast<unsigned char*>(_except_handler);
}


bool TExceptionHandler::IsDebuggerPresent() // FUNCTION: SHH 0x10c0fad0
{
	return ::IsDebuggerPresent();



}






void TSlayerDefaultExceptionHandler::InitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fae0
{
	s_previousFilter = SetUnhandledExceptionFilter(SlayerExceptionHandler);
}

void TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler() // FUNCTION: SHH 0x10c0fb00
{
	if (s_previousFilter)
	{
		SetUnhandledExceptionFilter(s_previousFilter);
		s_previousFilter = 0;
	}
}

























// FUNCTION: SHH 0x10c107f0 (no PDB evidence: ??1TDllInfo@@QAE@XZ)

// STUB: SHH 0x10c10810 (no PDB evidence: ?Add@?$TArray@UTFunctionInfo@@@@QAEHABUTFunctionInfo@@@Z) // The function-record array's Add expands its POD copy path differently.

// STUB: SHH 0x10c109e0 (no PDB evidence: ?Add@?$TArray@UTDllInfo@@@@QAEHABUTDllInfo@@@Z) // The DLL-record array's Add differs in TString lifetime and unwind cleanup.

// FUNCTION: SHH 0x10c10bb0 (no PDB evidence: ?At@?$TArray@UTFunctionInfo@@@@QAEAAUTFunctionInfo@@H@Z)

// FUNCTION: SHH 0x10c10cb0 (no PDB evidence: ?Expand@?$TArray@UTFunctionInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10d50 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTFunctionInfo@@@@AAEXXZ)

// FUNCTION: SHH 0x10c10e30 (no PDB evidence: ?At@?$TArray@UTDllInfo@@@@QAEAAUTDllInfo@@H@Z)

// FUNCTION: SHH 0x10c10f20 (no PDB evidence: ?Expand@?$TArray@UTDllInfo@@@@AAEXH@Z)

// FUNCTION: SHH 0x10c10fc0 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTDllInfo@@@@AAEXXZ)

// STUB: SHH 0x10c11040 (no PDB evidence: ?SetAllocLength@?$TArray@UTFunctionInfo@@@@QAEXH@Z) // The function-record array's SetAllocLength differs in its POD buffer copy.

// STUB: SHH 0x10c11290 (no PDB evidence: ?Allocate@?$TArray@UTFunctionInfo@@@@CAPAUTFunctionInfo@@H@Z) // The function-record array's conditional allocator needs a separate return temporary.

// STUB: SHH 0x10c112e0 (no PDB evidence: ?SetAllocLength@?$TArray@UTDllInfo@@@@QAEXH@Z) // The DLL-record array's SetAllocLength differs in allocation and copy emission.

// STUB: SHH 0x10c11450 (no PDB evidence: ?Allocate@?$TArray@UTDllInfo@@@@CAPAUTDllInfo@@H@Z) // The DLL-record array's conditional allocator needs a separate return temporary.

// FUNCTION: SHH 0x10c114a0 (no PDB evidence: ??$UninitializedCopy@PAUTDllInfo@@PAU1@@opt@@YAXPAUTDllInfo@@00@Z)

// FUNCTION: SHH 0x10c11560 (no PDB evidence: ?Erase@?$TArray@UTFunctionInfo@@@@QAEXPAUTFunctionInfo@@0@Z)

// FUNCTION: SHH 0x10c11680 (no PDB evidence: ?Erase@?$TArray@UTDllInfo@@@@QAEXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c11760 (no PDB evidence: ??$Destroy@PAUTDllInfo@@@opt@@YAXPAUTDllInfo@@0@Z)

// FUNCTION: SHH 0x10c117c0 (no PDB evidence: ??$MoveOpt@PAUTDllInfo@@PAU1@@detail@opt@@YAXPAUTDllInfo@@00U?$IsPODTag@$0A@@01@@Z)

// FUNCTION: SHH 0x10c11890 (no PDB evidence: ??0?$TArray@UTFunctionInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11910 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTFunctionInfo@@@@UAEXXZ)

// STUB: SHH 0x10c11950 (no PDB evidence: ?OnHeapReset@?$TArray@UTFunctionInfo@@@@UAEXXZ) // The function-record array's heap reset differs in cleanup temporaries.

// STUB: SHH 0x10c11a70 (no PDB evidence: ??1?$TArray@UTFunctionInfo@@@@UAE@XZ) // The function-record array destructor differs in cleanup temporaries.

// FUNCTION: SHH 0x10c11b80 (no PDB evidence: ??0?$TArray@UTDllInfo@@@@QAE@XZ)

// FUNCTION: SHH 0x10c11c00 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTDllInfo@@@@UAEXXZ)

// STUB: SHH 0x10c11c40 (no PDB evidence: ?OnHeapReset@?$TArray@UTDllInfo@@@@UAEXXZ) // The DLL-record array's heap reset differs in cleanup temporaries.

// STUB: SHH 0x10c11d50 (no PDB evidence: ??1?$TArray@UTDllInfo@@@@UAE@XZ) // The DLL-record array destructor differs in cleanup temporaries.


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c11a30 ??_E?$TArray@UTFunctionInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c11d10 ??_G?$TArray@UTDllInfo@@@@UAEPAXI@Z
void ReportCallStack() // FUNCTION: SHH 0x10c0f900
{
	CONTEXT context;
	RtlCaptureContext(&context);
	LoadAllMapFiles();
	Log(TErrorString("---------------------------------------------------------"));
	ImagehlpStackWalk(&context);
	Log(TErrorString("---------------------------------------------------------"));
}
