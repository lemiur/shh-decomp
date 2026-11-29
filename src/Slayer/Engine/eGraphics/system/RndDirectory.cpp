#include "RndDirectory.h"
#include "../../../Standard/StdString.h"
#include "../../../Standard/StdHashString.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdFile.h"
unsigned int TRndDirectory::m_numAddedDirectories;
unsigned int TRndDirectory::m_numAddedFilenames;
TString* TRndDirectory::m_pWorkingPath;
THashString<TString, 1000>* TRndDirectory::m_pDirectoryHash;
THashString<TRndDirectoryStatus, 1000>* TRndDirectory::m_pScannedDirectories;
void* TRndDirectory::m_pTree;

static bool gUseXMLFile = true;
static bool gActuallyScanDirectories = true;








void TRndDirectory::Init() // FUNCTION: SHH 0x11149200
{
	ASSERTMSG(!m_pDirectoryHash && !m_pScannedDirectories, "The TRndDirectory subsystem was attempted to be initialized more than once");
	m_numAddedDirectories = 0;

	m_pDirectoryHash = new THashString<TString, 1000>;
	m_numAddedFilenames = 0;
	m_pScannedDirectories = new THashString<TRndDirectoryStatus, 1000>;

}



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



TRndDirectory::TRndDirectory() // FUNCTION: SHH 0x111494e0
{
}



TRndDirectory::~TRndDirectory() // FUNCTION: SHH 0x11149500
{
}






void TRndDirectory::SetScanningMethod(bool useXMLFile, bool actuallyScanDirectories) // FUNCTION: SHH 0x11149520
{
	gUseXMLFile = useXMLFile;
	gActuallyScanDirectories = actuallyScanDirectories;
}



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



void TRndDirectory::SetWorkingPath(const TString& workingPath) // STUB: SHH 0x11149690 // The working-directory setup still needs the XML asset-root loading and cache population.
{


















































































}



void TRndDirectory::InvalidateDirectories() // FUNCTION: SHH 0x11149fc0
{
	m_numAddedDirectories = 0;
	m_pScannedDirectories->Clear();
	m_numAddedFilenames = 0;
	m_pDirectoryHash->Clear();

}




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



bool TRndDirectory::ScanDirectoryForFilename(const TString& directoryPath, const TString& filename) // STUB: SHH 0x1114a100 // The recursive directory search still needs the Dir_Find iteration and cached status updates.
{
	return false;
































































}



bool TRndDirectory::GetPathOfFilename(TString& returnedPath, const TString& filenameWithoutPath) // STUB: SHH 0x1114a580 // The asset-directory lookup still needs the suffix routing, path normalization and search fallbacks.
{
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
// STUB: SHH 0x1114bd70 ?HashKey@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBEIPBD@Z // The directory cache's lookup path does not yet emit the status hash specialization.
// FUNCTION: SHH 0x1114be40 ??1?$THashAllocator@W4TRndDirectoryStatus@@@@QAE@XZ
// FUNCTION: SHH 0x1114bf60 ?Free@?$THashAllocator@W4TRndDirectoryStatus@@@@IAE?AU?$THashNode@W4TRndDirectoryStatus@@@@PAU2@@Z

// STUB: SHH 0x1114b200 ?Replace@?$THashString@UTString@@$0DOI@@@QAEXPBDUTString@@@Z // The directory cache's update paths do not yet emit this string hash specialization.
// STUB: SHH 0x1114b640 ?Find@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBE_NAAW4TRndDirectoryStatus@@PBD@Z // The directory cache's lookup path does not yet emit the status hash specialization.
// STUB: SHH 0x1114b700 ?Replace@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAEXPBDW4TRndDirectoryStatus@@@Z // The directory cache's update paths do not yet emit this status hash specialization.
// STUB: SHH 0x1114bea0 ?Allocate@?$THashAllocator@W4TRndDirectoryStatus@@@@QAEPAU?$THashNode@W4TRndDirectoryStatus@@@@XZ // The directory cache's update paths do not yet emit this status hash specialization.
