#ifndef RNDDIRECTORY_H
#define RNDDIRECTORY_H

struct TString;
template<class T, int N> struct THashString;

enum TRndDirectoryStatus
{
	RND_DIRECTORY_NOT_SCANNED,
	RND_DIRECTORY_SCANNED_FILENAMES,
	RND_DIRECTORY_SCANNED_FILENAMES_AND_DIRECTORIES
};

struct SystemTimestamp
{
	short Year;
	short Month;
	short DayOfWeek;
	short Day;
	short Hour;
	short Minute;
	short Second;
	short Milliseconds;
};

struct TRndDirectory
{
	TRndDirectory();
	virtual ~TRndDirectory();
	static bool GetPathOfFilename(TString& returnedPath, const TString& filenameWithoutPath);
	static void Init();
	static void Shutdown();
	static void SetWorkingPath(const TString& workingPath);
	static void SetScanningMethod(bool useXMLFile, bool actuallyScanDirectories);
	static void InvalidateDirectories();

private:
	static void* m_pTree;
	static TString* m_pWorkingPath;
	static THashString<TString, 1000>* m_pDirectoryHash;
	static THashString<TRndDirectoryStatus, 1000>* m_pScannedDirectories;
	static unsigned int m_numAddedDirectories;
	static unsigned int m_numAddedFilenames;
	static bool ScanDirectoryForFilename(const TString& directoryPath, const TString& filename);
	static bool FindIfFileExistsAndRescan(const TString& originalDirectoryPath, TString& foundDirectoryPath, const TString& filename);
};

#endif
