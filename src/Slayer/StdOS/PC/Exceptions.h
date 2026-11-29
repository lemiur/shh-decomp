#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <windows.h>
#include "../TExceptionHandlerBase.h"

struct TExceptionHandler : public TExceptionHandlerBase
{
	static unsigned char* GetExceptionHandler();
	static bool IsDebuggerPresent();
};

struct TSlayerDefaultExceptionHandler
{
	static void InitDefaultExceptionHandler();
	static void DeinitDefaultExceptionHandler();
};

void LoadAllMapFiles();
void ReportCallStack();
long WINAPI SlayerExceptionHandler(EXCEPTION_POINTERS* ExceptionInfo);

#endif
