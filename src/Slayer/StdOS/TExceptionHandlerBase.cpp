#include "TExceptionHandlerBase.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdMem_Helper.h"
#include <exception>
static TIF_Standard** s_ppStandard;
static unsigned char* s_hModule;
static char s_szBinPath[260];
static bool s_bExit = true;
static bool s_bEnableExceptionHandling = true;



// Returns the engine services that the crash handler should use: the ones registered with
// SetExceptionStandard(), or this module's own if there are none.
TIF_Standard* TExceptionHandlerBase::GetExceptionStandard() // FUNCTION: SHH 0x10c1da80
{
	TIF_Standard* pStandard = IStandard;

	if (s_ppStandard && *s_ppStandard)
		pStandard = *s_ppStandard;



	return pStandard;
}
// Returns the engine interface that the crash handler should use, taken from the same services.
TEInterface* TExceptionHandlerBase::GetExceptionInterface() // FUNCTION: SHH 0x10c1dac0
{
	return GetExceptionStandard()->base.pIF;
}
// Registers another module's engine services for the crash handler. The pointer must stay valid.
void TExceptionHandlerBase::SetExceptionStandard(TIF_Standard** ppStandard) // FUNCTION: SHH 0x10c1dad0
{
	s_ppStandard = ppStandard;
}
// Sets the module whose folder and name lead the crash handler to its .map symbol files.
void TExceptionHandlerBase::SetExceptionModule(unsigned char* hModule) // FUNCTION: SHH 0x10c1dae0
{
	s_hModule = hModule;
}
// Returns the module set by SetExceptionModule(), or null, which Windows treats as the main program.
unsigned char* TExceptionHandlerBase::GetExceptionModule() // FUNCTION: SHH 0x10c1daf0
{
	return s_hModule;
}
// Stores the exit-on-exception flag, true by default. Nothing reads it: the crash handler always exits.
void TExceptionHandlerBase::SetExceptionExit(bool bExit) // FUNCTION: SHH 0x10c1db00
{
	s_bExit = bExit;
}
// Returns the exit-on-exception flag set with SetExceptionExit().
bool TExceptionHandlerBase::IsExceptionExit() // FUNCTION: SHH 0x10c1db10
{
	return s_bExit;
}
// Stores a path to the program binaries, shorter than 260 characters. The crash handler does not use it.
void TExceptionHandlerBase::SetExceptionBinPath(const char* pszPath) // FUNCTION: SHH 0x10c1db20
{
	StrCpy(s_szBinPath, pszPath);
}
// Returns the path set by SetExceptionBinPath(), or an empty string.
const char* TExceptionHandlerBase::GetExceptionBinPath() // FUNCTION: SHH 0x10c1db40
{
	return s_szBinPath;
}
// Returns whether the engine's crash handler reacts to exceptions; it does by default.
bool TExceptionHandlerBase::IsExceptionHandlingEnabled() // FUNCTION: SHH 0x10c1db50
{
	return s_bEnableExceptionHandling;
}
// Switches the crash handler on or off, for example around system calls that may raise harmless exceptions.
void TExceptionHandlerBase::EnableExceptionHandling(bool bEnable) // FUNCTION: SHH 0x10c1db60
{
	s_bEnableExceptionHandling = bEnable;
}
