#ifndef SHELLINCLUDE_H
#define SHELLINCLUDE_H

#include "StdAssert.h"
// The command line, split into at most 192 parameters that are stored one after another in a buffer.
struct TParameterList
{
	char buffer[4096];
	char* dParam[192];
	int nParam;
	int offset;

	TParameterList();
	void Set(int argc, char* argv[]);
	void Set(const char* pList);
	void AddParam(const char* pParam);
};

void ShellUserMessage(const char* pMessage);
#include "StdTypes.h"
#include "StdString.h"
#include "StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
#include <stdio.h>














// Starts with no parameters.
inline TParameterList::TParameterList() // FUNCTION: SHH 0x1118bfd0
{
	offset = 0;
	nParam = 0;
	buffer[0] = 0;
}
// Copies the parameters of main(). Stops the game if they fill more than 3500 characters.
inline void TParameterList::Set(int argc, char* argv[]) // FUNCTION: SHH 0x1118bff0
{
	static char crashInfo[256];
	sprintf(crashInfo, "TParameterList::Set (argc=%d)", argc);
	TCrashDataContext context;
	if (IStandard->base.pIF)
		context = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, 0, crashInfo));
	nParam = 0;
	offset = 0;
	for (int i = 0; i < argc; i++)
	{
		if (offset >= 3500) { buffer[1800] = 0; IStandard->base.pAbort(TErrorString("Parameter list getting too long!  Values so far: %s", buffer).GetBuffer()); }
		char* pDst = &buffer[offset];
		StrCpy(pDst, argv[i]);
		dParam[nParam++] = pDst;
		offset += StrLen(pDst) + 1;
	}
	if (IStandard->base.pIF)
		IStandard->base.pIF->PopCrashDataContext(context);
}

// Splits a command line at its spaces. Quotes have no effect; a double space gives an empty parameter.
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
// Appends one parameter. Asserts if there are more than 192, or if the buffer passes 3072 characters.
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
