#include "TExceptionHandlerBase.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdMem_Helper.h"
#include <exception>
static TIF_Standard** s_ppStandard;
static unsigned char* s_hModule;
static char s_szBinPath[260];
static bool s_bExit = true;
static bool s_bEnableExceptionHandling = true;





TIF_Standard* TExceptionHandlerBase::GetExceptionStandard() // FUNCTION: SHH 0x10c1da80
{
	TIF_Standard* pStandard = IStandard;

	if (s_ppStandard && *s_ppStandard)
		pStandard = *s_ppStandard;



	return pStandard;
}

TEInterface* TExceptionHandlerBase::GetExceptionInterface() // FUNCTION: SHH 0x10c1dac0
{
	return GetExceptionStandard()->base.pIF;
}

void TExceptionHandlerBase::SetExceptionStandard(TIF_Standard** ppStandard) // FUNCTION: SHH 0x10c1dad0
{
	s_ppStandard = ppStandard;
}

void TExceptionHandlerBase::SetExceptionModule(unsigned char* hModule) // FUNCTION: SHH 0x10c1dae0
{
	s_hModule = hModule;
}

unsigned char* TExceptionHandlerBase::GetExceptionModule() // FUNCTION: SHH 0x10c1daf0
{
	return s_hModule;
}

void TExceptionHandlerBase::SetExceptionExit(bool bExit) // FUNCTION: SHH 0x10c1db00
{
	s_bExit = bExit;
}

bool TExceptionHandlerBase::IsExceptionExit() // FUNCTION: SHH 0x10c1db10
{
	return s_bExit;
}

void TExceptionHandlerBase::SetExceptionBinPath(const char* pszPath) // FUNCTION: SHH 0x10c1db20
{
	StrCpy(s_szBinPath, pszPath);
}

const char* TExceptionHandlerBase::GetExceptionBinPath() // FUNCTION: SHH 0x10c1db40
{
	return s_szBinPath;
}

bool TExceptionHandlerBase::IsExceptionHandlingEnabled() // FUNCTION: SHH 0x10c1db50
{
	return s_bEnableExceptionHandling;
}

void TExceptionHandlerBase::EnableExceptionHandling(bool bEnable) // FUNCTION: SHH 0x10c1db60
{
	s_bEnableExceptionHandling = bEnable;
}
