#ifndef DIRECTORYTREE_H
#define DIRECTORYTREE_H

#include "AssetTree.h"

namespace PackageSystem
{
extern TArray<TString> s_dNameTooLong;
extern TArray<TString> s_dZeroByteFiles;

namespace Helpers
{
	struct TFileTimePair
	{
		bool operator<(const TFileTimePair& other) const { return m_Filename < other.m_Filename; }
		bool operator<(const TString& name) const;
		bool operator==(const TString& name) const;

		TString m_Filename;
		unsigned int m_Timestamp;
	};

	struct TPathFilePair
	{
		bool operator<(const TPathFilePair& other) { return m_Path < other.m_Path; }

		TString m_Path;
		TArray<TFileTimePair> m_FileList;
	};
}
// Finds asset files on disk, and turns directory paths into an indexed list where each entry knows its parent.
struct TDirectoryTree
{
	enum { TInvalidParent = -1 };
	// Starts without any directories.
	TDirectoryTree() : m_TopIndex(TInvalidParent) {} // FUNCTION: SHH 0x10bd52b0
	~TDirectoryTree() {} // FUNCTION: SHH 0x10bd5340
	static void CreateFileList(const char* path);
	static void GetFilesInTreeFast(const TString& path, const char* const extension, TArray<Helpers::TPathFilePair>& outList, unsigned int type);
	static void GetFilesInTree(const TString& path, const char* const extension, TArray<Helpers::TPathFilePair>& outList, unsigned int type);
	static void GetTimestamps(TArray<Helpers::TPathFilePair>& fileList);
	void AddDirectory(const TString& inDirectory);
	short FindDirectoryIndex(const TString& inDirectory) const;
	bool BuildSubdirectoryArray(TAssetTree::TSubdirectory*& outArray, int& outCount);

	struct TSubDirPair
	{
		bool operator<(const TSubDirPair& other) const { return m_FullDirectory < other.m_FullDirectory; }
		bool operator==(const TString& name) const { return m_FullDirectory == name; }

		TString m_FullDirectory;
		unsigned short m_SubDirIndex;
	};

	typedef TArray<TSubDirPair> TSubDirList;
	typedef TArray<TString> TPathStack;

private:
	const TPathStack ToStack(const TString& inDirectory);
	short AddStack(const TPathStack& stack);
	short MatchCount(const TPathStack& stack);
	short BuildSubDir(const TPathStack& stack, const short start);

	short m_TopIndex;
	TArray<TAssetTree::TSubdirectory> m_dSubDirectories;
	TSubDirList m_dDirectoryMap;
	TPathStack m_CurrentStack;
};
}

#endif
