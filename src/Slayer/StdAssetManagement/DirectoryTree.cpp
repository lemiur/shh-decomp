#include "DirectoryTree.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdFile.h"
#include <algorithm>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AssetConfiguration.h"
#include "../StdOS/PC/pcStdFile.h"

using namespace PackageSystem;




// FUNCTION: SHH 0x10be3ac0 ??$swap@UTSubDirPair@TDirectoryTree@PackageSystem@@@std@@YAXAAUTSubDirPair@TDirectoryTree@PackageSystem@@0@Z























































// FUNCTION: SHH 0x10be1d30 ??$find@PBUTSubDirPair@TDirectoryTree@PackageSystem@@UTString@@@std@@YAPBUTSubDirPair@TDirectoryTree@PackageSystem@@PBU123@0ABUTString@@@Z










































































































































































void PackageSystem::TDirectoryTree::GetFilesInTree(const TString& path, const char* const extension, TArray<PackageSystem::Helpers::TPathFilePair>& outList, unsigned int type) // FUNCTION: SHH 0x10bdf830
{
	TArray<TRefFile*> dirList;
	TFileName dirMask;
	dirMask.SetFile("*");
	TString sourcePath = path + "/*";
	Dir_Find(dirList, sourcePath, false, true, false);
	if (dirList.Length() > 0)
	{
		TRefFile** it = dirList.Begin();
		while (it != dirList.End())
		{
			TRefFile* pRef = *it;
			TString childPath = path + "/" + pRef->name;
			GetFilesInTree(childPath, extension, outList, type);
			++it;
		}
		ClearAndDelete(dirList);
	}
	TArray<TRefFile*> files;
	TString extensionMask = path + "/*" + extension;
	Dir_Find(files, extensionMask, true, false, false);
	if (files.Length() > 0)
	{
		Helpers::TPathFilePair pathFiles;
		pathFiles.m_Path = path;
		TRefFile** it = files.Begin();
		while (it != files.End())
		{
			Helpers::TFileTimePair pair;
			pair.m_Filename = (*it)->name;
			TString pathFile = path + "/" + pair.m_Filename;
			pair.m_Timestamp = StdFile::TimeAndDate(*pathFile);
			int limit = s_maxFilenameLength;
			if (s_dIsMultiPlatformType[type] && s_isScanningPCPlatform)
				limit -= 3;
			if (pair.m_Filename.Length() > limit)
				s_dNameTooLong.Add(pair.m_Filename);
			else if (StrICmp(extension, ".txt") != 0 && StdFile::Length(*pathFile) == 0)
			{
				if (!s_dZeroByteFiles.Contains(pathFile))
					s_dZeroByteFiles.Add(pathFile);
			}
			else
				pathFiles.m_FileList.Add(pair);
			++it;
		}
		outList.Add(pathFiles);
		ClearAndDelete(files);
	}
}
















void PackageSystem::TDirectoryTree::GetTimestamps(TArray<PackageSystem::Helpers::TPathFilePair>& fileList) // FUNCTION: SHH 0x10bdfd90
{
	for (Helpers::TPathFilePair* pPath = fileList.Begin(); pPath != fileList.End(); ++pPath)
	{
		TArray<Helpers::TFileTimePair>& files = pPath->m_FileList;
		TString path = pPath->m_Path + "/";
		for (Helpers::TFileTimePair* pFile = files.Begin(); pFile != files.End(); ++pFile)
		{
			TString filePath = path + pFile->m_Filename;
			pFile->m_Timestamp = StdFile::TimeAndDate(*filePath);
		}
	}
}


void PackageSystem::TDirectoryTree::AddDirectory(const TString& inDirectory) // FUNCTION: SHH 0x10bdfea0
{
	TPathStack stack = ToStack(inDirectory);

	TSubDirPair pair;
	pair.m_FullDirectory = inDirectory;
	pair.m_SubDirIndex = AddStack(stack);
	m_dDirectoryMap.Add(pair);
}
short PackageSystem::TDirectoryTree::FindDirectoryIndex(const TString& inDirectory) const // FUNCTION: SHH 0x10bdff40
{
	const TSubDirPair* pDir = std::find(m_dDirectoryMap.Begin(), m_dDirectoryMap.End(), inDirectory);
	if (pDir != m_dDirectoryMap.End())
		return pDir->m_SubDirIndex;
	return TInvalidParent;
}

bool PackageSystem::TDirectoryTree::BuildSubdirectoryArray(PackageSystem::TAssetTree::TSubdirectory*& outArray, int& outCount) // FUNCTION: SHH 0x10bdffc0 // Parent remapping and local instruction order differ.
{
	if (m_dSubDirectories.Length() > 0)
	{
		outArray = new TAssetTree::TSubdirectory[m_dSubDirectories.Length()];
		if (outArray)
		{
			for (int i = 0; i < m_dSubDirectories.Length(); ++i)
				outArray[i] = m_dSubDirectories[i];

			outCount = m_dSubDirectories.Length();
			m_dSubDirectories.Reset();
		}
		else
			outCount = 0;

		std::sort(m_dDirectoryMap.Begin(), m_dDirectoryMap.End());
	}
	else
		outArray = 0;
	return outArray != 0;
}

const TArray<TString> PackageSystem::TDirectoryTree::ToStack(const TString& inDirectory) // FUNCTION: SHH 0x10be01f0
{

	int begin = 0;
	int end = inDirectory.FindNext("/", begin, false);
	TPathStack stack;
	while (end != -1)
	{
		stack.Add(inDirectory.Mid(begin, end - begin));
		begin = end + 1;
		end = inDirectory.FindNext("/", begin, false);
	}
	stack.Add(inDirectory.Right(inDirectory.Length() - begin));
	return stack;
}

short PackageSystem::TDirectoryTree::AddStack(const TArray<TString>& stack) // FUNCTION: SHH 0x10be0350
{
	short count = MatchCount(stack);
	if (count == 0)
		m_TopIndex = BuildSubDir(stack, 0);
	else
	{
		for (int i = 0; i < m_CurrentStack.Length() - count; ++i)
			m_TopIndex = m_dSubDirectories[m_TopIndex].m_idxParent;
		m_TopIndex = BuildSubDir(stack, count);
	}
	return m_TopIndex;





}

short PackageSystem::TDirectoryTree::MatchCount(const TArray<TString>& stack) // FUNCTION: SHH 0x10be0400
{

	short count = 0;
	TString* pOld = m_CurrentStack.Begin();
	const TString* pNew = stack.Begin();

	while (pOld != m_CurrentStack.End() && pNew != stack.End() && *pOld == *pNew)
	{
		++count;
		++pOld;
		++pNew;
	}
	return count;
}
short PackageSystem::TDirectoryTree::BuildSubDir(const TArray<TString>& stack, const short start) // FUNCTION: SHH 0x10be04e0
{
	if (start == 0)
		m_TopIndex = TInvalidParent;
	m_CurrentStack = stack;

	short idxParent = m_TopIndex;
	for (int i = start; i < stack.Length(); ++i)
	{
		if (StrLen(*stack[i]) < TAssetTree::TSubdirectory::MAX_NAME_LENGTH)
		{
			TAssetTree::TSubdirectory subDir;
			subDir.m_idxParent = idxParent;
			StrCpy(subDir.m_name, *stack[i]);
			idxParent = m_dSubDirectories.Length();
			m_dSubDirectories.Add(subDir);
		}
		else
			printf("Could not add subdirectory %s. Longer than 34 characters\n", *stack[i]);
	}
	return idxParent;

}

// FUNCTION: SHH 0x10be3d10 ??$_Push_heap@PAUTSubDirPair@TDirectoryTree@PackageSystem@@HU123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10be3b70 ??$_Adjust_heap@PAUTSubDirPair@TDirectoryTree@PackageSystem@@HU123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10be3f40 ??$_Pop_heap@PAUTSubDirPair@TDirectoryTree@PackageSystem@@HU123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00U123@PAH@Z
// FUNCTION: SHH 0x10be3e30 ??$_Pop_heap_0@PAUTSubDirPair@TDirectoryTree@PackageSystem@@U123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be3760 ??$_Make_heap@PAUTSubDirPair@TDirectoryTree@PackageSystem@@HU123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@0PAH0@Z
// FUNCTION: SHH 0x10be3800 ??$_Sort_heap@PAUTSubDirPair@TDirectoryTree@PackageSystem@@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be3ea0 ??$_Copy_backward_opt@PAUTSubDirPair@TDirectoryTree@PackageSystem@@PAU123@@std@@YAPAUTSubDirPair@TDirectoryTree@PackageSystem@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH 0x10be3870 ??$_Insertion_sort1@PAUTSubDirPair@TDirectoryTree@PackageSystem@@U123@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be3a30 ??$_Med3@PAUTSubDirPair@TDirectoryTree@PackageSystem@@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be3650 ??$_Median@PAUTSubDirPair@TDirectoryTree@PackageSystem@@@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be3010 ??$_Unguarded_partition@PAUTSubDirPair@TDirectoryTree@PackageSystem@@@std@@YA?AU?$pair@PAUTSubDirPair@TDirectoryTree@PackageSystem@@PAU123@@0@PAUTSubDirPair@TDirectoryTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be27f0 ??$_Sort@PAUTSubDirPair@TDirectoryTree@PackageSystem@@H@std@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@0H@Z
// FUNCTION: SHH 0x10be0b80 ??1TTreeFileListEntry@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10be1380 ?Clear@?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAEXXZ
// FUNCTION: SHH 0x10be1430 ?Add@?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAEHABUTTreeFileListEntry@PackageSystem@@@Z
// FUNCTION: SHH 0x10be1620 ??0TTreeFileListEntry@PackageSystem@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10be1b20 ?At@?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAEAAUTTreeFileListEntry@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be1c10 ?Expand@?$TArray@UTTreeFileListEntry@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be1cb0 ?MoveToNewBuffer@?$TArray@UTTreeFileListEntry@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be2580 ?SetAllocLength@?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10be26e0 ?Allocate@?$TArray@UTTreeFileListEntry@PackageSystem@@@@CAPAUTTreeFileListEntry@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be2730 ??$UninitializedCopy@PAUTTreeFileListEntry@PackageSystem@@PAU12@@opt@@YAXPAUTTreeFileListEntry@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be2e20 ?Erase@?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAEXPAUTTreeFileListEntry@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be2f40 ??$Move@PAUTTreeFileListEntry@PackageSystem@@PAU12@@opt@@YAXPAUTTreeFileListEntry@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be33f0 ??4TTreeFileListEntry@PackageSystem@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10be4000 ??0?$TArray@UTTreeFileListEntry@PackageSystem@@@@QAE@XZ
// FUNCTION: SHH 0x10be4080 ?OnHeapSwitch@?$TArray@UTTreeFileListEntry@PackageSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10be40c0 ?OnHeapReset@?$TArray@UTTreeFileListEntry@PackageSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10be41f0 ??1?$TArray@UTTreeFileListEntry@PackageSystem@@@@UAE@XZ
// Compiler-generated in this object:
// FUNCTION: SHH 0x10be0bf0 ??1TSubDirPair@TDirectoryTree@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10be2990 ??_GTTreeFileListEntry@PackageSystem@@QAEPAXI@Z
// FUNCTION: SHH 0x10be41b0 ??_E?$TArray@UTTreeFileListEntry@PackageSystem@@@@UAEPAXI@Z
namespace PackageSystem
{

// Member names for this PC-only entry are descriptive.
struct TTreeFileListEntry
{
	TString m_Path;
	TString m_Filename;
	unsigned int m_Timestamp;
	TString m_Extension;
	unsigned int m_Size;
};



TArray<TTreeFileListEntry> g_TreeFileList; // GLOBAL: SHH 0x11b7a328

void ProcessFile(const char* pFilename, _finddata64i32_t* pInfo) // STUB: SHH 0x10bdf010 // 427/427 (99.5%): only drive buffer slot (-0x114 vs -0x22c) differs.
{
	char disk[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char ext[_MAX_EXT];
	_splitpath(pFilename, disk, dir, fname, ext);

	char* cur = dir;
	while (*cur)
	{
		if (*cur == '\\')
		{
			if (cur[1] == 0)
				*cur = 0;
			else
				*cur = '/';
		}
		++cur;
	}

	TTreeFileListEntry entry;
	entry.m_Path = dir;
	entry.m_Filename = fname;
	entry.m_Filename.Append(ext);
	entry.m_Timestamp = pInfo->time_write;
	entry.m_Extension = ext;
	entry.m_Size = pInfo->size;
	g_TreeFileList.Add(entry);
}

void ProcessDir(const char* pPath, const char* pExtension, void (*pProcess)(const char*, _finddata64i32_t*)) // STUB: SHH 0x10bdf1c0 // Path trimming and recursive CRT enumeration branch layout differ.
{
	char dir[_MAX_PATH];
	char filespec[_MAX_PATH];
	_finddata64i32_t info;

	strncpy(dir, pPath, sizeof(dir) - 1);
	dir[sizeof(dir) - 1] = 0;
	if (strlen(dir) && dir[strlen(dir) - 1] == '\\')
		dir[strlen(dir) - 1] = 0;

	sprintf(filespec, "%s\\%s", dir, pExtension);
	int handle = StdFile::FindFirst(filespec, &info);
	if (handle != -1)
	{
		do
		{
			if (!(info.attrib & _A_SUBDIR))
			{
				char filename[_MAX_PATH];
				sprintf(filename, "%s\\%s", dir, info.name);
				pProcess(filename, &info);
			}
		} while (!StdFile::FindNext(handle, &info));
		StdFile::FindClose(handle);
	}

	sprintf(filespec, "%s\\*.*", dir);
	handle = StdFile::FindFirst(filespec, &info);
	if (handle != -1)
	{
		do
		{
			if ((info.attrib & _A_SUBDIR) && info.name[0] != '.')
			{
				char subdir[_MAX_PATH];
				sprintf(subdir, "%s\\%s", dir, info.name);
				ProcessDir(subdir, pExtension, pProcess);
			}
		} while (!StdFile::FindNext(handle, &info));
		StdFile::FindClose(handle);
	}
}
}

void TDirectoryTree::CreateFileList(const char* path) // FUNCTION: SHH 0x10bdf400
{
	g_TreeFileList.Clear();
	ProcessDir(path, "*.*", ProcessFile);
}

void TDirectoryTree::GetFilesInTreeFast(const TString& path, const char* const extension, TArray<Helpers::TPathFilePair>& outList, unsigned int type) // STUB: SHH 0x10bdf430 // Filename-validation branches and temporary cleanup in the two bucket paths differ.
{
	for (int i = 0; i < g_TreeFileList.Length(); ++i)
	{
		if (StrICmp(*g_TreeFileList.At(i).m_Extension, extension) != 0)
			continue;

		bool found = false;
		for (int j = 0; j < outList.Length(); ++j)
		{
			if (StrICmp(*outList.At(j).m_Path, *g_TreeFileList.At(i).m_Path) == 0)
			{
				Helpers::TFileTimePair file;
				file.m_Filename = g_TreeFileList.At(i).m_Filename;
				file.m_Timestamp = g_TreeFileList.At(i).m_Timestamp;
				if (file.m_Filename.Length() > s_maxFilenameLength)
					s_dNameTooLong.Add(file.m_Filename);
				else
				{
					const char* filename = *file.m_Filename;
					bool hasSpace = false;
					int length = file.m_Filename.Length();
					for (int k = 0; k < length; ++k)
					{
						if (filename[k] == ' ')
						{
							hasSpace = true;
							break;
						}
					}
					if (hasSpace)
						s_dNameTooLong.Add(file.m_Filename);
					else if (g_TreeFileList.At(i).m_Size == 0)
					{
						TString fullname = g_TreeFileList.At(i).m_Path + g_TreeFileList.At(i).m_Filename;
						if (!s_dZeroByteFiles.Contains(fullname))
							s_dZeroByteFiles.Add(fullname);
					}
					else
						outList.At(j).m_FileList.Add(file);
				}
				found = true;
			}
		}

		if (!found)
		{
			Helpers::TFileTimePair file;
			file.m_Filename = g_TreeFileList.At(i).m_Filename;
			file.m_Timestamp = g_TreeFileList.At(i).m_Timestamp;
			Helpers::TPathFilePair newPath;
			newPath.m_FileList.Add(file);
			newPath.m_Path = g_TreeFileList.At(i).m_Path;
			if (file.m_Filename.Length() > s_maxFilenameLength)
				s_dNameTooLong.Add(file.m_Filename);
			else if (g_TreeFileList.At(i).m_Size == 0)
			{
				TString fullname = g_TreeFileList.At(i).m_Path + g_TreeFileList.At(i).m_Filename;
				if (!s_dZeroByteFiles.Contains(fullname))
					s_dZeroByteFiles.Add(fullname);
			}
			else
				outList.Add(newPath);
		}
	}
}

template int TArray<Helpers::TPathFilePair>::Add(const Helpers::TPathFilePair&);
template void TArray<Helpers::TPathFilePair>::Erase(Helpers::TPathFilePair*, Helpers::TPathFilePair*);
template TArray<Helpers::TFileTimePair>::TArray();
template void TArray<TAssetTree::TSubdirectory>::Erase(TAssetTree::TSubdirectory*, TAssetTree::TSubdirectory*);
template void TArray<TDirectoryTree::TSubDirPair>::Erase(TDirectoryTree::TSubDirPair*, TDirectoryTree::TSubDirPair*);
template void TArray<TTreeFileListEntry>::Erase(TTreeFileListEntry*, TTreeFileListEntry*);
// FUNCTION: SHH 0x10be0c10 ??0?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAE@XZ
// FUNCTION: SHH 0x10be0c90 ?Add@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@QAEHABUTPathFilePair@Helpers@PackageSystem@@@Z
// FUNCTION: SHH 0x10be0ed0 ?Reset@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAEXXZ
// FUNCTION: SHH 0x10be0fa0 ?Add@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAEHABUTSubdirectory@TAssetTree@PackageSystem@@@Z
// FUNCTION: SHH 0x10be1180 ?Add@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@QAEHABUTSubDirPair@TDirectoryTree@PackageSystem@@@Z
// FUNCTION: SHH 0x10be16d0 ?Expand@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be1770 ?MoveToNewBuffer@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be17f0 ?At@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAEAAUTSubdirectory@TAssetTree@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be18e0 ?Expand@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be1980 ?MoveToNewBuffer@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be1a00 ?Expand@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be1aa0 ?MoveToNewBuffer@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be1de0 ?SetAllocLength@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10be1f50 ?Allocate@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@CAPAUTPathFilePair@Helpers@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be1fa0 ??$UninitializedCopy@PAUTPathFilePair@Helpers@PackageSystem@@PAU123@@opt@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be2080 ?SetAllocLength@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10be21e0 ?Allocate@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@CAPAUTSubdirectory@TAssetTree@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be2230 ??$UninitializedCopy@PAUTSubdirectory@TAssetTree@PackageSystem@@PAU123@@opt@@YAXPAUTSubdirectory@TAssetTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be22f0 ?SetAllocLength@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10be2460 ?Allocate@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@CAPAUTSubDirPair@TDirectoryTree@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be24b0 ??$UninitializedCopy@PAUTSubDirPair@TDirectoryTree@PackageSystem@@PAU123@@opt@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be2a20 ?Erase@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@QAEXPAUTPathFilePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be2b20 ?Erase@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAEXPAUTSubdirectory@TAssetTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be2c70 ??$Move@PAUTSubdirectory@TAssetTree@PackageSystem@@PAU123@@opt@@YAXPAUTSubdirectory@TAssetTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10be2d30 ?Erase@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@QAEXPAUTSubDirPair@TDirectoryTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be3460 ??$MoveOpt@PAUTPathFilePair@Helpers@PackageSystem@@PAU123@@detail@opt@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10be3570 ??$MoveOpt@PAUTSubDirPair@TDirectoryTree@PackageSystem@@PAU123@@detail@opt@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
