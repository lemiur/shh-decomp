#include "RenderAPI.h"
#include "RndDirectory.h"
#include "../../../Standard/StdString.h"
#include "Slayer\Standard\StdHashString.h"
#include "../../../Standard/StdMem_Track.h"
#include "StdFile.h"
unsigned int TRndDirectory::m_numAddedDirectories;
unsigned int TRndDirectory::m_numAddedFilenames;
TString* TRndDirectory::m_pWorkingPath = 0;
THashString<TString, 1000>* TRndDirectory::m_pDirectoryHash = 0;
THashString<TRndDirectoryStatus, 1000>* TRndDirectory::m_pScannedDirectories = 0;
void* TRndDirectory::m_pTree = 0;
#include "StdDynArray.hpp"
#include "../../../StdOS/PC/pcStdFile.h"
#include "TXMLPropertyArchiveHandler.hpp"
// include: c:\slayer\PC
#include "../../../StdAssetManagement/AssetTree.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "../../../StdAssetManagement/PackageUtilities.h"
static bool gUseXMLFile = true; static bool gActuallyScanDirectories = true;
void TRndDirectory::Init() // FUNCTION: SHH 0x11149200
{
	ASSERTMSG(!m_pDirectoryHash && !m_pScannedDirectories, "The TRndDirectory subsystem was attempted to be initialized more than once");
	m_numAddedDirectories = 0;

	m_pDirectoryHash = new THashString<TString, 1000>;
	m_numAddedFilenames = 0;
	m_pScannedDirectories = new THashString<TRndDirectoryStatus, 1000>;

}

// Frees the scan results, the working path and the asset tree. The tree is deleted through a void pointer, so
// its destructor does not run.
void TRndDirectory::Shutdown() // FUNCTION: SHH 0x111493f0
{
	delete m_pDirectoryHash;
	m_pDirectoryHash = 0;
	delete m_pScannedDirectories;
	m_pScannedDirectories = 0;
	delete m_pWorkingPath;
	m_pWorkingPath = 0;
	if (m_pTree)
	{
		delete m_pTree;
		m_pTree = 0;
	}



}


// Does nothing; the class only has static members.
TRndDirectory::TRndDirectory() // FUNCTION: SHH 0x111494e0
{
}


// Does nothing; the class only has static members.
TRndDirectory::~TRndDirectory() // FUNCTION: SHH 0x11149500
{
}




// Chooses how files are found: through the asset tree's XML file, by scanning the folders on disk, or both. The
// folders are always scanned when the XML file is not used or no asset tree is loaded.
void TRndDirectory::SetScanningMethod(bool useXMLFile, bool actuallyScanDirectories) // FUNCTION: SHH 0x11149520
{
	gUseXMLFile = useXMLFile;
	gActuallyScanDirectories = actuallyScanDirectories;
}


// Returns whether time stamp a is later than b, down to the millisecond; false when both are equal.
bool AMostRecentThanB(SystemTimestamp& a, SystemTimestamp& b) // FUNCTION: SHH 0x11149540
{
	if (a.Year < b.Year)
	{
		return false;
	}
	if (a.Year > b.Year)
	{
		return true;
	}
	if (a.Month < b.Month)
	{
		return false;
	}
	if (a.Month > b.Month)
	{
		return true;
	}
	if (a.Day < b.Day)
	{
		return false;
	}
	if (a.Day > b.Day)
	{
		return true;
	}
	if (a.Hour < b.Hour)
	{
		return false;
	}
	if (a.Hour > b.Hour)
	{
		return true;
	}
	if (a.Minute < b.Minute)
	{
		return false;
	}
	if (a.Minute > b.Minute)
	{
		return true;
	}
	if (a.Second < b.Second)
	{
		return false;
	}
	if (a.Second > b.Second)
	{
		return true;
	}
	if (a.Milliseconds < b.Milliseconds)
	{
		return false;
	}
	if (a.Milliseconds > b.Milliseconds)
	{
		return true;
	}
	return false;
}

// Sets the root folder of the assets and loads the newest asset tree file found there (PC, Xenon or PS3). With
// no such file there is no asset tree.
void TRndDirectory::SetWorkingPath(const TString& workingPath) // FUNCTION: SHH 0x11149690
{
	char workingPathBuf[1024];
	StrCpy(workingPathBuf, *workingPath);

	if (workingPathBuf[strlen(workingPathBuf) - 1] == '\\' || workingPathBuf[strlen(workingPathBuf) - 1] == '/')
		workingPathBuf[strlen(workingPathBuf) - 1] = 0;

	if (m_pWorkingPath)
		delete m_pWorkingPath;
	m_pWorkingPath = new TString;
	*m_pWorkingPath = TString(workingPathBuf);

	if (m_pTree)
		delete m_pTree;
	m_pTree = 0;

	unsigned char newestIndex = 0xff;
	SystemTimestamp newestTime;
	memset(&newestTime, 0, sizeof(newestTime));
	FileData assetFileData;

	if (StdFile::Exists(*TString("%s\\assets_pc.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_pc.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 0;
		}
	}

	if (StdFile::Exists(*TString("%s\\assets_xenon.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_xenon.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 1;
		}
	}

	if (StdFile::Exists(*TString("%s\\assets_ps3.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_ps3.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 2;
		}
	}

	if (newestIndex == 0)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_pc.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}
	else if (newestIndex == 1)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_xenon.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}
	else if (newestIndex == 2)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_ps3.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}

















}


// Forgets all scanned folders and file names, so that the next search reads the disk again.
void TRndDirectory::InvalidateDirectories() // FUNCTION: SHH 0x11149fc0
{
	m_numAddedDirectories = 0;
	m_pScannedDirectories->Clear();
	m_numAddedFilenames = 0;
	m_pDirectoryHash->Clear();

}


// Checks that a file is still in the folder where it was found earlier. If not, it scans again from the
// original folder and stores the new place in foundDirectoryPath. Returns false when the file is gone.
bool TRndDirectory::FindIfFileExistsAndRescan(const TString& originalDirectoryPath, TString& foundDirectoryPath, const TString& filename) // FUNCTION: SHH 0x1114a000
{
	TString fullPath = foundDirectoryPath + filename;
	if (!StdFile::Exists(*fullPath, false))
	{
		InvalidateDirectories();
		if (ScanDirectoryForFilename(originalDirectoryPath, filename))
		{
			if (m_pDirectoryHash->Find(foundDirectoryPath, *filename))
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	return true;
}

// Searches a folder and its subfolders for a file and remembers the folder of every file it passes. Returns
// true if this scan finds it. A folder that was completely scanned before is skipped and gives false.
bool TRndDirectory::ScanDirectoryForFilename(const TString& directoryPath, const TString& filename) // FUNCTION: SHH 0x1114a100
{
	TString modifiedPath;
	modifiedPath = directoryPath;
	modifiedPath.ReplaceCharacter('/', '\\');
	modifiedPath = modifiedPath + TString("\\");

	TRndDirectoryStatus directoryStatus = RND_DIRECTORY_NOT_SCANNED;
	m_pScannedDirectories->Find(directoryStatus, *modifiedPath);
	if (directoryStatus != RND_DIRECTORY_SCANNED_FILENAMES_AND_DIRECTORIES)
	{
		TArray<TRefFile*> destList;
		TString scanPath = modifiedPath + TString("*.*");
		Dir_Find(destList, scanPath, true, true, false);
		if (directoryStatus != RND_DIRECTORY_SCANNED_FILENAMES)
		{
			bool found = false;
			for (unsigned int i = 0; i < (unsigned int)destList.Length(); ++i)
			{
				if (!(destList[i]->attr & TRefFile::Directory))
				{
					m_pDirectoryHash->Replace(destList[i]->name.GetBufPtr(), modifiedPath);
					++m_numAddedFilenames;
					if (StrICmp(destList[i]->name.GetBufPtr(), filename.GetBufPtr()) == 0)
						found = true;
				}
			}
			m_pScannedDirectories->Replace(*modifiedPath, RND_DIRECTORY_SCANNED_FILENAMES);
			if (found)
			{
				ClearAndDelete(destList);
				return true;
			}
		}

		for (unsigned int i = 0; i < (unsigned int)destList.Length(); ++i)
		{
			if (destList[i]->attr & TRefFile::Directory)
			{
				bool bFound = ScanDirectoryForFilename(modifiedPath + destList[i]->name, filename);
				if (bFound == true)
				{
					ClearAndDelete(destList);
					return true;
				}
			}
		}
		m_pScannedDirectories->Replace(*modifiedPath, RND_DIRECTORY_SCANNED_FILENAMES_AND_DIRECTORIES);
		++m_numAddedDirectories;
		ClearAndDelete(destList);
	}
	return false;
}

// Finds the folder of a file from its name: first in the asset tree (textures, materials, models and the like),
// then by scanning the working path. Returns false when the file is not found.
bool TRndDirectory::GetPathOfFilename(TString& returnedPath, const TString& filenameWithoutPath) // FUNCTION: SHH 0x1114a580
{
	if (m_pTree && gUseXMLFile)
	{
		TFileName filenameNoPath(filenameWithoutPath);
		TFileName returnedFilename;
		int resourceType = -1;
		if (StrICmp(filenameNoPath.GetExt(false), "syt") == 0 || StrICmp(filenameNoPath.GetExt(false), "x2_syt") == 0 || StrICmp(filenameNoPath.GetExt(false), "p3_syt") == 0)
			resourceType = 4;
		else if (StrICmp(filenameNoPath.GetExt(false), "mat") == 0)
			resourceType = 3;
		else if (StrICmp(filenameNoPath.GetExt(false), "mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "x2_mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "p3_mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "pc_mdl") == 0)
			resourceType = 2;
		else if (StrICmp(filenameNoPath.GetExt(false), "sct") == 0)
			resourceType = 1;
		else if (StrICmp(filenameNoPath.GetExt(false), "mys") == 0)
			resourceType = 0;

		if (resourceType != -1 && ((PackageSystem::TAssetTree*)m_pTree)->QueryAssetPath(filenameNoPath.GetFile(REMOVE_EXT), resourceType, returnedFilename))
		{
			TString fullFilename(returnedFilename.GetFullFilePath());
			if (resourceType == 2 && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
				fullFilename.Path_ReplaceExtension("pc_mdl");
			if (StdFile::Exists(fullFilename.GetBufPtr(), false))
			{
				const char* pPath = returnedFilename.GetFullPath(static_cast<AppendPathType>(0));
				returnedPath = TString(pPath);
				return true;
			}
		}
	}
	if (m_pTree && gUseXMLFile && !gActuallyScanDirectories)
		return false;

	TString path;
	if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
	{
		returnedPath = path;
		return FindIfFileExistsAndRescan(*m_pWorkingPath, returnedPath, filenameWithoutPath);
	}









	ASSERT(m_pWorkingPath);
	if (ScanDirectoryForFilename(*m_pWorkingPath, filenameWithoutPath) == true)
	{
		if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
		{
			returnedPath = path;
			return FindIfFileExistsAndRescan(*m_pWorkingPath, returnedPath, filenameWithoutPath);
		}
	}
	else
	{
		InvalidateDirectories();
		bool found = ScanDirectoryForFilename(*m_pWorkingPath, filenameWithoutPath);
		if (found)
		{
			if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
			{
				returnedPath = path;
				return true;
			}
		}
	}
	return false;































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1114b100 ??_ETRndDirectory@@UAEPAXI@Z
// FUNCTION: SHH 0x1114baa0 ??_G?$THashString@UTString@@$0DOI@@@UAEPAXI@Z
// FUNCTION: SHH 0x1114bba0 ??_G?$THashString@W4TRndDirectoryStatus@@$0DOI@@@UAEPAXI@Z

// FUNCTION: SHH 0x1114b140 ?Find@?$THashString@UTString@@$0DOI@@@QBE_NAAUTString@@PBD@Z
// FUNCTION: SHH 0x1114b4c0 ?Clear@?$THashString@UTString@@$0DOI@@@QAEXXZ
// FUNCTION: SHH 0x1114b950 ?Clear@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAEXXZ
// FUNCTION: SHH 0x1114bae0 ??1?$THashString@UTString@@$0DOI@@@UAE@XZ
// FUNCTION: SHH 0x1114bbe0 ??1?$THashString@W4TRndDirectoryStatus@@$0DOI@@@UAE@XZ
// FUNCTION: SHH 0x1114bca0 ?HashKey@?$THashString@UTString@@$0DOI@@@QBEIPBD@Z
// FUNCTION: SHH 0x1114bd70 ?HashKey@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBEIPBD@Z
// FUNCTION: SHH 0x1114be40 ??1?$THashAllocator@W4TRndDirectoryStatus@@@@QAE@XZ
// FUNCTION: SHH 0x1114bf60 ?Free@?$THashAllocator@W4TRndDirectoryStatus@@@@IAE?AU?$THashNode@W4TRndDirectoryStatus@@@@PAU2@@Z

// FUNCTION: SHH 0x1114b200 ?Replace@?$THashString@UTString@@$0DOI@@@QAEXPBDUTString@@@Z
// FUNCTION: SHH 0x1114b640 ?Find@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBE_NAAW4TRndDirectoryStatus@@PBD@Z
// FUNCTION: SHH 0x1114b700 ?Replace@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAEXPBDW4TRndDirectoryStatus@@@Z
// FUNCTION: SHH 0x1114bea0 ?Allocate@?$THashAllocator@W4TRndDirectoryStatus@@@@QAEPAU?$THashNode@W4TRndDirectoryStatus@@@@XZ
