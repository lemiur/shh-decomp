#ifndef SHELLINCLUDE_H
#define SHELLINCLUDE_H

#include "StdAssert.h"

struct TParameterList
{
	char buffer[4096];
	char* dParam[192];
	int nParam;
	int offset;

	TParameterList();
	void Set(int argc, char** argv);
	void Set(const char* pList);
	void AddParam(const char* pParam);
};

void ShellUserMessage(const char* pMessage);
#include "StdTypes.h"
#include "StdString.h"
#include "StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
















inline TParameterList::TParameterList() // FUNCTION: SHH 0x1118bfd0
{
	offset = 0;
	nParam = 0;
	buffer[0] = 0;
}























inline void TParameterList::Set(const char* pList) // FUNCTION: SHH 0x1118d8a0
{

	TCrashDataContext context;

	if (IStandard->base.pIF)
	{ context = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, 0, "TParamaterList::Set()")); IStandard->base.pIF->SetCrashInfo(CRASH_USER, "TParamaterList::Set()", StrLen(pList)); }


	ASSERTMSG(StrLen(pList) < 4000, "Parameter list length greater than 4000 characters!");

	nParam = offset = 0;
	for (const char* pScan = pList; pScan && *pScan; )
	{
		ASSERTMSG((Slong)pScan < ((Slong)pList + 1900), "Parameter list length greater than 4000 characters!");

		char temp[1024];
		char* pDst = temp;
		while (*pScan && *pScan != ' ')
			*pDst++ = *pScan++;


		*pDst = 0;

		AddParam(temp);
		if (*pScan) pScan++;
	}
	if (IStandard->base.pIF)
		IStandard->base.pIF->PopCrashDataContext(context);
}

inline void TParameterList::AddParam(const char* pParam) // FUNCTION: SHH 0x1118c1c0
{
	ASSERTMSG(nParam < 192, "Overrun on parameter count! (192)");
	char* pDst = &buffer[offset];
	offset += StrLen(pParam) + 1;
	ASSERTMSG(offset < 3072, "Overrun on parameter list!");
	dParam[nParam++] = pDst;
	StrCpy(pDst, pParam);
}



#endif
