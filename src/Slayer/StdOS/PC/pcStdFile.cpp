#include "pcStdFile.h"
#include "../../Standard/StdFile.h"
#include "../../Standard/StdFileName.h"
#include "../../Standard/StdMem_Track.h"
#include <direct.h>
#include <io.h>
#include <stdlib.h>



























































bool Dir_SetRoot(const char* pszRoot) // FUNCTION: SHH 0x10c15ad0
{

	char szRoot[_MAX_PATH];

	_fullpath(szRoot, pszRoot, sizeof(szRoot));











	TFileName::InitRoot(static_cast<const char*>(szRoot), true);
	StdFile::SetRoot(szRoot);

	return true;
}

bool Dir_Create(const TFileName& dir) // FUNCTION: SHH 0x10c15b70
{
	return _mkdir(dir.GetFullFilePath()) == 0;
}

bool Dir_Delete(const TFileName& dir) // FUNCTION: SHH 0x10c15b90
{
	return _rmdir(dir.GetFullFilePath()) == 0;
}

bool Dir_Change(const TFileName& dir) // FUNCTION: SHH 0x10c15bb0
{




	return _chdir(dir.GetFullFilePath()) == 0;

}











































































































bool Dir_Find(TArray<TRefFile *>& dDstList, const TFileName& filespec, bool getFiles, bool getDirs, bool getHidden) // FUNCTION: SHH 0x10c15bd0
{
	ClearAndDelete(dDstList);

	_finddata64i32_t info;
	int handle = StdFile::FindFirst(filespec.GetFullFilePath(), &info);
	if (handle == -1)
		return false;

	do
	{
		bool include = true;
		if ((info.attrib & _A_HIDDEN) && !getHidden)
			include = false;
		if (!(info.attrib & _A_SUBDIR) && !getFiles)
			include = false;
		if ((info.attrib & _A_SUBDIR) && (!getDirs || !StrCmp(info.name, ".") || !StrCmp(info.name, "..")))
			include = false;
		if (include)
		{
			TRefFile* pRef = new TRefFile;
			pRef->name = info.name;
			pRef->attr = 0;
			pRef->size = info.size;
			if (info.attrib & _A_HIDDEN)
				pRef->attr |= TRefFile::Hidden;
			if (info.attrib & _A_RDONLY)
				pRef->attr |= TRefFile::ReadOnly;
			if (info.attrib & _A_SUBDIR)
				pRef->attr |= TRefFile::Directory;
			if (info.attrib & _A_ARCH)
				pRef->attr |= TRefFile::Archive;
			dDstList.Add(pRef);
		}
	} while (StdFile::FindNext(handle, &info) == 0);

	StdFile::FindClose(handle);
	return dDstList.Length() != 0;



}

bool Dir_FindSorted(TArray<TRefFile *>& dDstList, const TString& filespec, bool getFiles, bool getDirs, bool getHidden) // STUB: SHH 0x10c15e40 // Open. The sort loop and temporary TFileName still differ in stack layout and branching.
{
	bool found;
	{
		TFileName spec(filespec, LOWERCASE);
		found = Dir_Find(dDstList, spec, getFiles, getDirs, getHidden);
	}
	if (found)
	{
		bool swapped = true;
		while (swapped)
		{
			swapped = false;
			for (unsigned int i = 0, n = dDstList.Length() - 1; i < n; i++)
			{
				int order = StrICmp(*dDstList[i]->name, *dDstList[i + 1]->name);
				if (order > 0)
				{
					swapped = true;
					TRefFile* pRef = dDstList[i];
					dDstList[i] = dDstList[i + 1];
					dDstList[i + 1] = pRef;
				}
			}
		}
	}
	return found;
}

bool Dir_GetCurrent(TString& dir) // FUNCTION: SHH 0x10c15fc0
{
	char path[256];
	_getcwd(path, sizeof(path));
	dir = path;
	return true;





}

#include <StdDynArray.hpp>

// STUB: SHH 0x10c16140 ?Add@?$TArray@PAUTRefFile@@@@QAEHABQAUTRefFile@@@Z // Open. The shared TArray Add uses a different growth path.
// FUNCTION: SHH 0x10c162a0 ?Expand@?$TArray@PAUTRefFile@@@@AAEXH@Z
// FUNCTION: SHH 0x10c16340 ?MoveToNewBuffer@?$TArray@PAUTRefFile@@@@AAEXXZ
// STUB: SHH 0x10c163f0 ?SetAllocLength@?$TArray@PAUTRefFile@@@@QAEXH@Z // Open. The shared TArray SetAllocLength uses a different resize branch.
// STUB: SHH 0x10c165a0 ?Allocate@?$TArray@PAUTRefFile@@@@CAPAPAUTRefFile@@H@Z // Open. The shared TArray Allocate differs in the allocation-size check.
// FUNCTION: SHH 0x10c165f0 ?Erase@?$TArray@PAUTRefFile@@@@QAEXPAPAUTRefFile@@0@Z

template void TArray<TRefFile*>::Erase(TRefFile** first, TRefFile** last);
