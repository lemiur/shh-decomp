#ifndef PCSTDFILE_H
#define PCSTDFILE_H

#include "../../Standard/StdString.h"

struct TFileName;

struct TRefFile
{
	enum
	{
		Hidden = 1,
		ReadOnly = 2,
		Archive = 4,
		Directory = 8
	};

	TString name;
	unsigned int attr;
	unsigned int size;
};

bool Dir_SetRoot(const char* pszRoot);
bool Dir_Create(const TFileName& dir);
bool Dir_Delete(const TFileName& dir);
bool Dir_Change(const TFileName& dir);
bool Dir_Find(TArray<TRefFile*>& dDstList, const TFileName& filespec, bool getFiles, bool getDirs, bool getHidden);
bool Dir_FindSorted(TArray<TRefFile*>& dDstList, const TString& filespec, bool getFiles, bool getDirs, bool getHidden);
bool Dir_GetCurrent(TString& dir);

#endif
