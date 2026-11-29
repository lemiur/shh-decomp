#ifndef TEXCEPTIONHANDLERBASE_H
#define TEXCEPTIONHANDLERBASE_H

struct TIF_Standard;
struct TEInterface;

struct TExceptionHandlerBase
{
	static void SetExceptionStandard(TIF_Standard** ppStandard);
	static TIF_Standard* GetExceptionStandard();
	static TEInterface* GetExceptionInterface();
	static void SetExceptionModule(unsigned char* hModule);
	static unsigned char* GetExceptionModule();
	static void SetExceptionExit(bool bExit);
	static bool IsExceptionExit();
	static void SetExceptionBinPath(const char* pszPath);
	static const char* GetExceptionBinPath();
	static bool IsExceptionHandlingEnabled();
	static void EnableExceptionHandling(bool bEnable);
};

#endif
