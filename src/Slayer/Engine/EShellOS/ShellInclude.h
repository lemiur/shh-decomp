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




















inline TParameterList::TParameterList() // STUB: SHH 0x1118bfd0 // The reconstructed Windows startup path does not emit this inline parameter-list constructor.
{
	offset = 0;
	nParam = 0;
	buffer[0] = 0;
}






















































inline void TParameterList::AddParam(const char* pParam) // STUB: SHH 0x1118c1c0 // The command-line parsing caller that emits AddParam remains open.
{
	ASSERTMSG(nParam < 192, "Overrun on parameter count! (192)");

	char* pDst = &buffer[offset];
	offset += StrLen(pParam) + 1;
	ASSERTMSG(offset < 3072, "Overrun on parameter list!");

	dParam[nParam++] = pDst;
	StrCpy(pDst, pParam);
}

#endif
