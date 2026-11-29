#include "AssetTree.h"
#include "AssetConfiguration.h"
#include "DirectoryTree.h"
#include "ScanContext.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdHashMulti.h"
#include "../Standard/StdTrivialMemoryPool.h"
#include "../Standard/TXMLPropertyFormatter.hpp"
#include <stdio.h>
#include "../Standard/StdTimer.h"
#include <algorithm>

using namespace PackageSystem;
using namespace PackageSystem::Helpers;

namespace PackageSystem
{
	// GLOBAL: SHH 0x11b7a2c0
	unsigned char* memoryBuffer1;
	// GLOBAL: SHH 0x11b7a2c4
	unsigned char* memoryBuffer2;
	struct TDuplicateTracker
	{
		const char* pName;
		TArray<const char*> dLocation;
	};

	bool AreFilesDifferent(TDuplicateTracker* pEntry);
}

namespace
{
	enum { FILE_COMPARISON_BUFFER_SIZE = 1024 * 1024 };
	const unsigned int ASSET_TREE_HEADER_MAGICNUM = 0xa55e14ee;
	const unsigned int ASSET_TREE_FOOTER_MAGICNUM = 0xa55e1f00;
	const unsigned int ASSET_TREE_FILENAMES_HEADER = 0xa55e1f14;
	const unsigned int ASSET_TREE_GROUP_MAGICNUM = 0xa55e1546;
	const unsigned int ASSET_TREE_FILEDIR_MAGICNUM = 0xa55e1f7e;
	const unsigned int ASSET_TREE_DIRECTORY_MAGICNUM = 0xa55e1d14;
}
TAssetTree::TAssetTree()
	: m_foundDuplicates(false), m_dSubdirectory(0), m_nSubdirectory(0),
	  m_timeAndDateSerialized(0), m_fileStringTable(2048, 64) // STUB: SHH 0x10bceca0 // The constructor body has the retail length but its exception frame and unwind offsets differ.
{

	m_pHashAllocator = new THashAllocator<unsigned short>(0);


	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
		m_dGroup[i].m_pHash = &m_groupHashes[i];
}



TAssetTree::~TAssetTree() // STUB: SHH 0x10bcee20 // The destructor body has the retail length but its exception frame and unwind offsets differ.
{
	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
	{
		m_groupHashes[i].Clear();
		if (m_dGroup[i].m_pDirectoryHash)
			delete m_dGroup[i].m_pDirectoryHash;
	}

	if (m_dSubdirectory)
		delete[] m_dSubdirectory;
	delete m_pHashAllocator;
	m_pHashAllocator = 0;
}

bool TAssetTree::QueryAssetExists(const char* pName, unsigned int type) const // FUNCTION: SHH 0x10bcefc0
{
	ASSERTMSG(type<RESOURCETYPE_COUNT_SAFETYMARGIN, "Resource type out of range!");

	if (!m_dGroup[type].m_pHash)
		return false;

	unsigned short idx;
	if (m_dGroup[type].m_pHash->Find(idx, pName))
		return true;
	return false;
}

bool TAssetTree::QueryAssetPath(const char* pName, unsigned int type, TFileName& output) const // FUNCTION: SHH 0x10bcf0a0
{
	ASSERTMSG(type<RESOURCETYPE_COUNT_SAFETYMARGIN, "Resource type out of range!");

	if (!m_dGroup[type].m_pHash)
		return false;

	unsigned short index;
	if (m_dGroup[type].m_pHash->Find(index, pName))
	{
		TTrivialMemoryPool::PushMemoryPool(0);
		char* pPath = BuildSubPath(index, 0);

		output.SetPath(pPath);
		output.SetFile(pName);
		output.SetExt(QueryAssetExt(type));
		delete[] pPath;
		TTrivialMemoryPool::PopMemoryPool();

		return true;
	}
	return false;
}

void TAssetTree::QueryWildcards(const char* pName, unsigned int type, TArray<TFileName>& dName) const // STUB: SHH 0x10bcf1e0 // The wildcard prefix selection and file ordering still differ from retail.
{
	dName.Clear();
	unsigned int length = StrLen(pName);
	if (length == 0 || pName[length - 1] != '*')
	{
		if (QueryAssetExists(pName, type))
		{
			TFileName filename;
			QueryAssetPath(pName, type, filename);
			dName.Add(filename);
		}
		return;
	}

	char compare[256];
	StrCpy(compare, pName);
	compare[--length] = 0;

	TArray<const char*> dCharName;
	m_dGroup[type].m_pHash->AccumulateNames(dCharName);
	TFileName temp;
	for (int i = 0; i < dCharName.Length(); ++i)
	{
		QueryAssetPath(dCharName[i], type, temp);
		if (StrNICmp(temp.GetFilePath(REMOVE_EXT), compare, length) == 0)
		{
			ASSERTMSG(QueryAssetExists(dCharName[i], type), TString("The file-list XML file claims that file '%s%s' exists, but it was not found!", dCharName[i], QueryAssetExt(type)));
			dName.Add(temp);
		}
	}

	for (int i = 0; i < dName.Length(); ++i)
	{
		for (int j = i + 1; j < dName.Length(); ++j)
		{
			char compare2[256];
			StrCpy(compare, dName[i].GetFilePath(KEEP_EXT));
			StrCpy(compare2, dName[j].GetFilePath(KEEP_EXT));
			if (StrICmp(compare, compare2) > 0)
			{
				TFileName filename = dName[i];
				dName[i] = dName[j];
				dName[j] = filename;
			}
		}
	}
}






void TAssetTree::QueryAll(TArray<const char*>& dOutput, unsigned int type) const // FUNCTION: SHH 0x10bcf760
{
	m_dGroup[type].m_pHash->AccumulateNames(dOutput);
}


































































unsigned int TAssetTree::QueryAssetTimestamp(const char* pName, unsigned int type) const // FUNCTION: SHH 0x10bcfa90
{
	ASSERTMSG(type<RESOURCETYPE_COUNT_SAFETYMARGIN, "Resource type out of range!");
	ASSERTMSG(QueryAssetExists(pName, type), "Resource does not exist!");

	unsigned short idx;
	if (m_dGroup[type].m_pHash->Find(idx, pName))
		return m_dGroup[type].m_timeStamps[idx];
	return 0;
}


const char* TAssetTree::QueryAssetDesc(unsigned int type) const // FUNCTION: SHH 0x10bcfc00
{
	ASSERTMSG(type<RESOURCETYPE_COUNT_SAFETYMARGIN, "Resource type out of range!");
	return m_dGroup[type].m_typeDescription;
}

const char* TAssetTree::QueryAssetExt(unsigned int type) const // FUNCTION: SHH 0x10bcfcb0
{
	ASSERTMSG(type<RESOURCETYPE_COUNT_SAFETYMARGIN, "Resource type out of range!");
	return m_dGroup[type].m_typeExtension;
}

bool TAssetTree::QueryTypeExt(const char* pszExt, unsigned int& outResType) const // FUNCTION: SHH 0x10bcfd60
{
	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
	{
		if (StrICmp(m_dGroup[i].m_typeExtension, pszExt) == 0)
		{
			outResType = i;
			return true;
		}
	}
	return false;
}


char* TAssetTree::BuildSubPath(const short index, const unsigned int strLength) const // FUNCTION: SHH 0x10bcfdc0
{

	char* pPath;
	if (index == TDirectoryTree::TInvalidParent)
	{
		pPath = new char[strLength + 1];
		pPath[0] = 0;
		return pPath;
	}

	pPath = BuildSubPath(static_cast<short>(m_dSubdirectory[index].m_idxParent), StrLen(m_dSubdirectory[index].m_name) + strLength + 1);
	if (StrCmp(m_dSubdirectory[index].m_name, "."))
	{
		StrCat(pPath, m_dSubdirectory[index].m_name);
		StrCat(pPath, "/");
	}
	return pPath;
}







void TAssetTree::SerializeBinary(TArchive& archive) // STUB: SHH 0x10bcfeb0 // Filename block serialization still differs in stack temporaries and position tracking.
{
	unsigned int filesPosition;
	unsigned int magicNum = ASSET_TREE_HEADER_MAGICNUM;


	archive << magicNum;
	if (archive.IsReading())
		ASSERTMSG(magicNum == ASSET_TREE_HEADER_MAGICNUM, "Invalid header for asset tree!");



	archive << m_timeAndDateSerialized;
	archive << m_nSubdirectory;

	filesPosition = archive.Pos();

	archive << m_nTotalFiles;
	if (archive.IsReading())
		m_dSubdirectory = new TSubdirectory[m_nSubdirectory];

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_nSubdirectory); ++i)
	{
		m_dSubdirectory[i].SerializeBinary(archive, this);
		m_dSubdirectory[i].m_idx = i;
	}

	unsigned int magicNumFilenames = ASSET_TREE_FILENAMES_HEADER;
	archive << magicNumFilenames;
	if (!archive.IsReading())
	{
		int nSize = m_fileStringTable.CharCountUsed();
		archive << nSize;
		archive.Pos();
		unsigned int i = 0;
		unsigned int nStrings = m_fileStringTable.StringCount();
		for (; i < nStrings; ++i)
		{
			const char* pName = m_fileStringTable[i];
			archive.Serialize(const_cast<char*>(pName), StrLen(pName) + 1);
		}
	}
	else
	{








		ASSERTMSG(magicNumFilenames == ASSET_TREE_FILENAMES_HEADER, "Invalid header for filename string block.");
		int nSize = 0;
		archive << nSize;
		m_pStringData = new char[nSize];
		archive.Serialize(m_pStringData, nSize);
	}

	if (archive.IsReading())
		m_pHashAllocator = new THashAllocator<unsigned short>(m_nTotalFiles);

	unsigned int nFiles = 0;
	for (unsigned int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
		nFiles += m_dGroup[i].SerializeBinary(archive, this, m_pHashAllocator);

	if (!archive.IsReading())
	{
		unsigned int end = archive.Pos();
		archive.SeekPosition(filesPosition);
		archive << nFiles;
		archive.SeekPosition(end);
	}

	magicNum = ASSET_TREE_FOOTER_MAGICNUM;
	archive << magicNum;














	if (archive.IsReading())
		ASSERTMSG(magicNum == ASSET_TREE_FOOTER_MAGICNUM, "Invalid footer for asset tree!");
}


int TAssetTree::TAssetGroup::SerializeBinary(TArchive& archive, TAssetTree* pParentTree, THashAllocator<unsigned short>* pAllocator) // STUB: SHH 0x10bd0510 // Group serialization still differs in filename, timestamp and hash population.
{
	unsigned int magicNum = ASSET_TREE_GROUP_MAGICNUM;
	archive << magicNum;
	if (archive.IsReading())
		ASSERTMSG(magicNum == ASSET_TREE_GROUP_MAGICNUM, "Invalid header for asset tree group!");

	archive.Serialize(m_typeDescription, sizeof(m_typeDescription));
	archive.Serialize(m_typeExtension, sizeof(m_typeExtension));
	archive << m_nBaseFileIdx;
	TFileDirPairList fileList;
	if (!archive.IsReading())
	{
		int nStringCount = m_stringTable.StringCount();
		archive << nStringCount;
		for (int i = 0; i < nStringCount; ++i)
		{
			TFileDirPair item;
			item.m_szFilename = m_stringTable[i];
			item.m_Timestamp = m_timeStamps[i];
			item.m_Index = m_pHash->Find(item.m_szFilename);
			fileList.Add(item);
		}
		for (int i = 0; i < fileList.Length(); ++i)
			fileList[i].SerializeBinary(archive, pParentTree, m_nBaseFileIdx + i);
		return fileList.Length();
	}

	m_pHash->m_pAllocator = pAllocator;
	m_pDirectoryHash = new THashMulti<const char*>;
	m_pDirectoryHash->SetDivisor(pParentTree->m_nSubdirectory);
	int nFileDirPairs = 0;
	archive << nFileDirPairs;
	m_timeStamps.SetAllocLength(nFileDirPairs);
	for (int i = 0; i < nFileDirPairs; ++i)
	{
		TFileDirPair item;
		item.SerializeBinary(archive, pParentTree, 0);
		m_timeStamps.Add(item.m_Timestamp);
		m_pHash->Insert(item.m_szFilename, static_cast<unsigned short>(item.m_Index));
		m_pDirectoryHash->Insert(item.m_Index, item.m_szFilename);
	}
	return nFileDirPairs;
}






























void TAssetTree::TFileDirPair::SerializeBinary(TArchive& archive, TAssetTree* pParentTree, unsigned short iFileIdx) // FUNCTION: SHH 0x10bd09f0
{
	unsigned int magicNum = ASSET_TREE_FILEDIR_MAGICNUM;
	archive << magicNum;


	if (archive.IsReading())
		ASSERTMSG(magicNum == ASSET_TREE_FILEDIR_MAGICNUM, "Invalid header for asset FileDir pair!");

	if (!archive.IsReading())
		m_FilenameOffset = pParentTree->GetFileStringTable()[iFileIdx] - pParentTree->GetFileStringTable().GetBuffer();

	archive << m_FilenameOffset;
	archive << m_Timestamp;
	archive << m_Index;
	if (archive.IsReading())
		m_szFilename = pParentTree->GetStringData() + m_FilenameOffset;
}







void TAssetTree::TSubdirectory::SerializeBinary(TArchive& archive, TAssetTree* pParentTree) // FUNCTION: SHH 0x10bd0ba0
{
	unsigned int magicNum = ASSET_TREE_DIRECTORY_MAGICNUM;
	archive << magicNum;


	if (archive.IsReading())
		ASSERTMSG(magicNum == ASSET_TREE_DIRECTORY_MAGICNUM, "Invalid header for Asset Treeet Subdir entry!");

	archive.Serialize(m_name, sizeof(m_name));
	archive << m_idxParent;
}


void TAssetTree::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x10bd0ca0 // The fixed-array XML formatter and temporary layout differ from retail.
{
	if (formatter.XML_IsReading())
	{
		for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
			m_dGroup[i].m_pHash = 0;
	}

	formatter.XML_Attr("TimeStamp", m_timeAndDateSerialized);
	formatter.XML_ChildValue("DirectoryCount", m_nSubdirectory);
	int nElements;
	if (formatter.XML_IsReading())
		m_dSubdirectory = new TSubdirectory[m_nSubdirectory];

	nElements = m_nSubdirectory;
	formatter.XML_ElementList("Directory", m_dSubdirectory, nElements, m_nSubdirectory);
	for (int i = 0; i < m_nSubdirectory; ++i)
		m_dSubdirectory[i].m_idx = i;

	nElements = RESOURCETYPE_COUNT_SAFETYMARGIN;
	formatter.XML_ElementList("Group", m_dGroup, nElements, RESOURCETYPE_COUNT_SAFETYMARGIN);
}





void TAssetTree::TAssetGroup::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x10bd0ee0 // The XML group reader and writer still differ in file-index and directory-hash setup.
{
	TString extension(static_cast<const char*>(m_typeExtension));
	TString description(static_cast<const char*>(m_typeDescription));
	formatter.XML_Attr("Extension", extension);
	formatter.XML_Attr("Description", description);
	StrCpy(m_typeExtension, *extension);
	StrCpy(m_typeDescription, *description);

	TFileDirPairList fileList;
	if (!formatter.XML_IsReading())
	{
		for (int i = 0; i < m_stringTable.StringCount(); ++i)
		{
			TFileDirPair item;
			item.m_Filename = m_stringTable[i];
			item.m_Timestamp = m_timeStamps[i];
			item.m_Index = m_pHash->Find(*item.m_Filename);
			fileList.Add(item);
		}
	}
	formatter.XML_ElementList("FileIndex", fileList, INT_MAX);
	if (formatter.XML_IsReading())
	{
		for (int i = 0; i < fileList.Length(); ++i)
		{
			m_stringTable.Insert(*fileList[i].m_Filename, false);
			m_timeStamps.Add(fileList[i].m_Timestamp);
		}
		if (!m_pHash)
			m_pHash = new THashString<unsigned short, 317>(false);
		m_pDirectoryHash = new THashMulti<const char*>;
		m_pDirectoryHash->SetDivisor(fileList.Length());
		for (int i = 0; i < fileList.Length(); ++i)
		{
			TFileDirPair& item = fileList[i];
			m_pHash->Insert(m_stringTable[i], static_cast<unsigned short>(item.m_Index));
			m_pDirectoryHash->Insert(item.m_Index, reinterpret_cast<const char*>(i));
		}
	}
}


























void TAssetTree::TSubdirectory::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x10bd1490 // The XML branches agree in length but still differ in this and condition temporary offsets.
{
	if (formatter.XML_IsReading())
	{
		TString name;
		formatter.XML_Attr("Name", name);
		StrCpy(m_name, *name);
	}
	else
	{
		TString name(m_name);
		formatter.XML_Attr("Name", name);
	}
	formatter.XML_Attr("Parent", m_idxParent);
}



void TAssetTree::TFileDirPair::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x10bd1580 // The attribute calls agree, but the stack reservation and this offset differ.
{
	formatter.XML_Attr("Name", m_Filename);
	formatter.XML_Attr("Timestamp", m_Timestamp);
	formatter.XML_Attr("DirectoryIndex", m_Index);
}








































bool TAssetTree::Scan(TScanContext& context) // STUB: SHH 0x10bd15d0 // The scan wrapper's temporary layout and unwind offsets differ.
{
	bool result = false;
	TString previousRoot(TFileName::GetRoot());
	TFileName::InitRoot(*context.m_BasePath, true);
	printf("Setting root: %s\n", *context.m_BasePath);

	do
	{
		TAssetConfiguration configuration(context.m_Platform);
		if (!ReadConfiguration(context))
			break;
		if (!ScanTree(context))
			break;
		if (!ConvertContext(context))
			break;
		result = true;
	} while (false);

	if (previousRoot.Length())
		TFileName::InitRoot(*previousRoot, true);
	return result;
}









bool TAssetTree::ReadConfiguration(TScanContext& context) const // STUB: SHH 0x10bd1750 // The configuration enumeration and error callback temporaries differ.
{
	TAssetConfiguration configuration(context.m_Platform);
	if (StdFile::Exists(TFileName("Resource.cfg", LOWERCASE).GetFilePath(KEEP_EXT), false))
	{
		if (configuration.Read("Resource.cfg"))
		{
			TAssetConfiguration::TAssetTypeList types;
			if (!configuration.EnumerateEntries(context.m_Platform, types))
			{
				context.OutputError("No resources to scan for the given platform!.");
				return false;
			}

			for (const TAssetConfiguration::TAssetType* pType = types.Begin(); pType != types.End(); ++pType)
			{
				TAssetGroupProcessor& group = context.m_dGroup[pType->m_Type];
				StrCpy(group.m_typeDescription, *pType->m_Description);
				StrCpy(group.m_typeExtension, *pType->m_Extension);
			}
			return true;
		}
		context.OutputError("Error in resource configuration file!");
		return false;
	}
	context.OutputError("Resource configuration file not found!");
	return false;
}







bool TAssetTree::ScanTree(TScanContext& context) const // STUB: SHH 0x10bd1a40 // Scan progress, warning and duplicate-report branches still differ.
{
	TArray<TPathFilePair> fileList;
	printf("\n");
	TTimerManager::GetClocks();
	TDirectoryTree::CreateFileList(".");
	int totalFiles = 0;
	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
	{
		TAssetGroupProcessor& group = context.m_dGroup[i];
		if (!group.m_typeExtension[0])
			continue;

		printf("(%2d) %s ", i, group.m_typeExtension);
		TDirectoryTree::GetFilesInTreeFast(".", group.m_typeExtension, group.m_PathFiles, i);
		std::sort(group.m_PathFiles.Begin(), group.m_PathFiles.End());

		int nFiles = 0;
		for (int j = 0; j < group.m_PathFiles.Length(); ++j)
		{
			std::sort(group.m_PathFiles[j].m_FileList.Begin(), group.m_PathFiles[j].m_FileList.End());
			nFiles += group.m_PathFiles[j].m_FileList.Length();
		}
		context.OutputLog(TString("  Found %d assets in %d directories of type %s, %s.\n", nFiles, group.m_PathFiles.Length(), group.m_typeDescription, group.m_typeExtension), 1);
		printf("\t %d files found\n", nFiles);
		totalFiles += nFiles;
		FindDuplicates(context, i, group.m_PathFiles);
		TDirectoryTree::GetTimestamps(group.m_PathFiles);
	}

	if (s_dNameTooLong.Length())
	{
		printf("\n");
		if (s_isScanningPCPlatform)
			printf("You have %d assets whose filenames are invalid (contain spaces!)\nor are too long (%d-character limit on X360, which means possible %d limit on PC)\n", s_dNameTooLong.Length(), s_maxFilenameLength, s_maxFilenameLength);
		else
			printf("You have %d assets whose filenames are invalid (contain spaces!)\nor are too long (%d-character limit)\n", s_dNameTooLong.Length(), s_maxFilenameLength);
		context.LogDuplicate("\n");
		context.LogDuplicate(TString("You have %d assets whose filenames are invalid (contain spaces!) or are too long (%d-character limit)", s_dNameTooLong.Length(), s_maxFilenameLength));
		for (int i = 0; i < s_dNameTooLong.Length(); ++i)
		{
			TString entry;
			entry.SetToChar(' ', 2);
			entry.Append(s_dNameTooLong[i]);
			entry.Append(TString(" (%d chars)", s_dNameTooLong[i].Length()));
			context.LogDuplicate(entry);
			entry.Append("\n");
			printf("%s", *entry);
		}
	}

	if (s_dZeroByteFiles.Length())
	{
		printf("\n");
		printf("You have %d assets that are 0-bytes in length, these will be IGNORED\n", s_dZeroByteFiles.Length());
		context.LogDuplicate("\n");
		context.LogDuplicate(TString("Ignoring %d assets that are 0-bytes in length", s_dZeroByteFiles.Length()));
		for (int i = 0; i < s_dZeroByteFiles.Length(); ++i)
		{
			printf("  %s\n", *s_dZeroByteFiles[i]);
			TString entry;
			entry.SetToChar(' ', 2);
			entry.Append(s_dZeroByteFiles[i]);
			context.LogDuplicate(entry);
		}
	}
	printf("\n");
	printf("=> %d files found\n", totalFiles);
	if (context.m_BasePath.Length() == 0)
	{
		printf("Couldn't find any directories.\n");
		return false;
	}
	return true;
}

























































bool PackageSystem::AreFilesDifferent(TDuplicateTracker* pEntry) // STUB: SHH 0x10bd2330 // The comparison loop has the retail extent, but its locals and exception unwind differ.
{
	if (!memoryBuffer1)
	{
		memoryBuffer1 = new unsigned char[FILE_COMPARISON_BUFFER_SIZE];
		memoryBuffer2 = new unsigned char[FILE_COMPARISON_BUFFER_SIZE];
	}

	TString root(TFileName::GetRoot());
	for (int i = 1; i < pEntry->dLocation.Length(); ++i)
	{
		TString file1("%s/%s/%s", *root, pEntry->dLocation[0], pEntry->pName);
		TString file2("%s/%s/%s", *root, pEntry->dLocation[i], pEntry->pName);
		if (StdFile::Length(*file1) != StdFile::Length(*file2))
			return true;

		int length = StdFile::Length(*file1);
		const TStdFileHandle* pFirst = StdFile::Open(ReadAccess, *file1, false);
		const TStdFileHandle* pSecond = StdFile::Open(ReadAccess, *file2, false);
		bool different = false;
		for (int offset = 0; offset < length; offset += FILE_COMPARISON_BUFFER_SIZE)
		{
			int count = length - offset;
			if (count > FILE_COMPARISON_BUFFER_SIZE)
				count = FILE_COMPARISON_BUFFER_SIZE;
			StdFile::Serialize(pFirst, count, memoryBuffer1);
			StdFile::Serialize(pSecond, count, memoryBuffer2);
			if (MemCmp(memoryBuffer1, memoryBuffer2, count))
			{
				different = true;
				break;
			}
		}
		StdFile::Close(pFirst);
		StdFile::Close(pSecond);
		if (different)
			return true;
	}
	return false;
}




bool TAssetTree::FindDuplicates(TScanContext& context, int typeIndex, TArray<TPathFilePair>& allFilesOfType) const // STUB: SHH 0x10bd2610 // Duplicate tracker traversal and formatted report construction differ.
{
	THashString<TDuplicateTracker*, 317> hFile(false);
	for (int i = 0; i < allFilesOfType.Length(); ++i)
	{
		TPathFilePair& path = allFilesOfType[i];
		for (int j = 0; j < path.m_FileList.Length(); ++j)
		{
			const char* pName = *path.m_FileList[j].m_Filename;
			TDuplicateTracker* pData;
			if (!hFile.Find(pData, pName))
			{
				pData = new TDuplicateTracker;
				pData->pName = pName;
				hFile.Insert(pName, pData);
			}
			const char* pPath = *allFilesOfType[i].m_Path;
			if (!StrNCmp(pPath, "./", 2))
				pPath += 2;
			pData->dLocation.Add(pPath);
		}
	}

	TArray<TDuplicateTracker*> dList;
	for (int i = 0; i < hFile.m_iSize; ++i)
	{
		for (THashString<TDuplicateTracker*, 317>::TNode* pNode = hFile.m_rglpNodes[i]; pNode; pNode = pNode->m_lpNext)
			dList.Add(pNode->m_lpData);
	}

	TArray<TString> dDisplay;
	const char* extension = context.m_dGroup[typeIndex].m_typeExtension;
	for (int i = 0; i < dList.Length(); ++i)
	{
		if (dList[i]->dLocation.Length() > 1)
		{
			TString outputString("\t%s %s\r\n", dList[i]->pName, AreFilesDifferent(dList[i]) ? "different" : "identical");
			for (int j = 0; j < dList[i]->dLocation.Length(); ++j)
				outputString.Append(TString("\t\tat %s\r\n", dList[i]->dLocation[j]));
			dDisplay.Add(outputString);
		}
	}
	ClearAndDelete(dList);
	if (dDisplay.IsEmpty())
		return false;
	dDisplay.Sort(TArray<TString>::Sort_CmpProc_LessThan);
	context.LogDuplicate("\n");
	context.LogDuplicate(TString("***** Duplicates for resource type %d, extension %s (%d duplicates) *****\n", typeIndex, extension, dDisplay.Length()));
	for (int i = 0; i < dDisplay.Length(); ++i)
		context.LogDuplicate(*dDisplay[i]);
	return true;
}






bool TAssetTree::ConvertContext(TScanContext& context) // STUB: SHH 0x10bd2d70 // Context conversion still differs in directory ordering and filename deduplication.
{
	TDirectoryTree directoryTree;
	TArray<TString> pathList;
	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
	{
		TArray<TPathFilePair>& paths = context.m_dGroup[i].m_PathFiles;
		for (TPathFilePair* pPath = paths.Begin(); pPath != paths.End(); ++pPath)
			pathList.Add(pPath->m_Path);
	}
	std::sort(pathList.Begin(), pathList.End());
	pathList.Erase(std::unique(pathList.Begin(), pathList.End()), pathList.End());
	for (TString* pPath = pathList.Begin(); pPath != pathList.End(); ++pPath)
		directoryTree.AddDirectory(*pPath);
	if (!directoryTree.BuildSubdirectoryArray(m_dSubdirectory, m_nSubdirectory))
	{
		printf("Failed to build subdirectory array\n");
		return false;
	}

	for (int i = 0; i < RESOURCETYPE_COUNT_SAFETYMARGIN; ++i)
	{
		TAssetGroupProcessor& source = context.m_dGroup[i];
		TAssetGroup& group = m_dGroup[i];
		ASSERT(StrLen(context.m_dGroup[i].m_typeDescription) < sizeof(group.m_typeDescription));
		StrCpy(group.m_typeDescription, source.m_typeDescription);
		StrCpy(group.m_typeExtension, source.m_typeExtension);
		group.m_nBaseFileIdx = static_cast<unsigned short>(m_fileStringTable.StringCount());

		for (TPathFilePair* pPath = source.m_PathFiles.Begin(); pPath != source.m_PathFiles.End(); ++pPath)
		{
			for (TFileTimePair* pFile = pPath->m_FileList.Begin(); pFile != pPath->m_FileList.End(); ++pFile)
			{
				TString name(*pFile->m_Filename);
				name.Path_StripExt();
				if (name.Length())
				{
					m_fileStringTable.Insert(*name, false);
					group.m_stringTable.Insert(*name, false);
					group.m_timeStamps.Add(pFile->m_Timestamp);
				}
				else
					context.OutputWarning(TString("Ignoring file: %s.  \".\"'s can not be resource names.", *pFile->m_Filename), 1);
			}
		}

		for (TPathFilePair* pPath = source.m_PathFiles.Begin(); pPath != source.m_PathFiles.End(); ++pPath)
		{
			short directory = directoryTree.FindDirectoryIndex(pPath->m_Path);
			for (TFileTimePair* pFile = pPath->m_FileList.Begin(); pFile != pPath->m_FileList.End(); ++pFile)
			{
				TString name(*pFile->m_Filename);
				name.Path_StripExt();
				if (!name.Length())
					continue;
				unsigned short fileIdx;
				if (group.m_stringTable.Find(*name, fileIdx))
					group.m_pHash->Insert(group.m_stringTable[fileIdx], directory);
			}
		}
	}
	return true;
}























































void TAssetTree::SlayEd_QueryTypeTree(TAssetSubtree& output, unsigned int type) const // FUNCTION: SHH 0x10bcf790
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(m_nSubdirectory); ++i)
	{
		TSubdirectory* pSubdirectory = &m_dSubdirectory[i];
		if (pSubdirectory->m_idxParent == 0)
		{
			TAssetSubtree::TSubEntry entry;
			entry.pSubDir = pSubdirectory;
			if (SlayEd_QueryTypeSubtree(type, entry))
				output.dRootDirectories.Add(entry);
		}
	}
}


bool TAssetTree::SlayEd_QueryTypeSubtree(unsigned int type, TAssetSubtree::TSubEntry& entry) const // STUB: SHH 0x10bcf880 // Subtree lookup still differs in string-table conversion and recursion setup.
{
	bool found = false;
	TSubdirectory* pSubDir = entry.pSubDir;
	const TAssetGroup& group = m_dGroup[type];
	THashNodeMulti<const char*>* pNode = group.m_pDirectoryHash->Find(pSubDir->m_idx);
	while (pNode)
	{
		const char* pName = 0;
		unsigned int index = reinterpret_cast<unsigned int>(pNode->Get());
		// The editor stores string-table indices or direct name pointers in this hash.
		if (index < 500000)
			pName = group.m_stringTable[static_cast<unsigned short>(index)];
		else
			pName = reinterpret_cast<const char*>(index);
		entry.dFiles.Add(pName);
		found = true;
		pNode = pNode->GetNextWithKey(pSubDir->m_idx);
	}

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_nSubdirectory); ++i)
	{
		TSubdirectory* pChild = &m_dSubdirectory[i];
		TSubdirectory* pParent = &m_dSubdirectory[pChild->m_idxParent];
		if (pParent == pSubDir)
		{
			TAssetSubtree::TSubEntry child;
			child.pSubDir = pChild;
			if (SlayEd_QueryTypeSubtree(type, child))
			{
				entry.dChildDirs.Add(child);
				found = true;
			}
		}
	}
	return found;
}




TAssetTree::TAssetGroup::TAssetGroup() : m_pHash(0), m_stringTable(256, 64), m_pDirectoryHash(0) // STUB: SHH 0x10bd4bc0 // Group construction still differs in initializer scheduling and exception unwind.
{
	m_typeDescription[0] = 0;
	m_typeExtension[0] = 0;
}

TAssetTree::TAssetGroup::~TAssetGroup() // STUB: SHH 0x10bd4c90 // Group destruction still differs in this and unwind offsets.
{
	m_pHash = 0;
}




void TScanContext::LogDuplicate(const TString& duplicate) // STUB: SHH 0x10bd4e60 // Duplicate logging still differs in newline conversion and warning dispatch.
{
	if (m_DuplicateFile.Length())
	{
		if (!m_pDuplicateFile)
		{
			m_pDuplicateFile = StdFile::Open(CreateAccess, *m_DuplicateFile, false);
			if (StdFile::GetError(m_pDuplicateFile))
			{
				OutputWarning("Failed to open duplicate file!", 0);
				m_DuplicateFile.Empty();
			}
		}
		if (m_pDuplicateFile)
		{
			char convertedString[4096];
			int output = 0;
			for (int i = 0; i < duplicate.Length(); ++i)
			{
				char ch = duplicate[i];
				if (ch == '\n' && (i == 0 || duplicate[i - 1] != '\r'))
					convertedString[output++] = '\r';
				if (ch == '\t')
				{
					convertedString[output++] = ' ';
					convertedString[output++] = ' ';
				}
				else
					convertedString[output++] = ch;
			}
			convertedString[output] = 0;
			StdFile::Serialize(m_pDuplicateFile, StrLen(convertedString), convertedString);
		}
	}
	OutputWarning(duplicate, 2);
}

inline TStrTable& TAssetTree::GetFileStringTable()
{
	return m_fileStringTable;
}

inline char* TAssetTree::GetStringData()
{
	return m_pStringData;
}

bool TAssetTree::FoundDuplicates() const
{
	return m_foundDuplicates;
}

// FUNCTION: SHH 0x10bd4d10 ??_F?$THashString@G$0BDN@@@QAEXXZ
// FUNCTION: SHH 0x10bd4d90 ??1TSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bd4e40 ??1TFileDirPair@TAssetTree@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bd53c0 ??1?$THashString@G$0BDN@@@UAE@XZ
// FUNCTION: SHH 0x10bd5480 ?AccumulateNames@?$THashString@G$0BDN@@@QBEXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH 0x10bd54f0 ?Find@?$THashString@G$0BDN@@@QBEGPBD@Z
// FUNCTION: SHH 0x10bd55b0 ?Find@?$THashString@G$0BDN@@@QBE_NAAGPBD@Z
// STUB: SHH 0x10bd5670 ?Insert@?$THashString@G$0BDN@@@QAEXPBDG@Z // The hash insertion path still differs in node and copied-string temporaries.
// FUNCTION: SHH 0x10bd5830 ?Clear@?$THashString@G$0BDN@@@QAEXXZ
// FUNCTION: SHH 0x10bd5980 ??1?$THashAllocator@G@@QAE@XZ
// FUNCTION: SHH 0x10bd59e0 ??1?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@UAE@XZ
// FUNCTION: SHH 0x10bd5aa0 ?Find@?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@QBE_NAAPAUTDuplicateTracker@PackageSystem@@PBD@Z
// STUB: SHH 0x10bd5b60 ?Insert@?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@QAEXPBDPAUTDuplicateTracker@PackageSystem@@@Z // The hash insertion path still differs in node and copied-string temporaries.
// FUNCTION: SHH 0x10bd5d20 ??_G?$THashString@G$0BDN@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd5d60 ??_G?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd5da0 ?HashKey@?$THashString@G$0BDN@@@QBEIPBD@Z
// STUB: SHH 0x10bd5e70 ?Allocate@?$THashAllocator@G@@QAEPAU?$THashNode@G@@XZ // Allocation and free-list setup still differ in inlined assertion and node temporaries.
// FUNCTION: SHH 0x10bd5f30 ?Free@?$THashAllocator@G@@QAEPAU?$THashNode@G@@PAU2@@Z
// STUB: SHH 0x10bd5fb0 ?PreAllocate@?$THashAllocator@G@@QAEXH@Z // Allocation and free-list setup still differ in inlined assertion and node temporaries.
// FUNCTION: SHH 0x10bd61b0 ?HashKey@?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@QBEIPBD@Z
// FUNCTION: SHH 0x10bd6280 ?Clear@?$THashString@PAUTDuplicateTracker@PackageSystem@@$0BDN@@@QAEXXZ
// FUNCTION: SHH 0x10bd63d0 ??1?$THashAllocator@PAUTDuplicateTracker@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd6430 ?Allocate@?$THashAllocator@PAUTDuplicateTracker@PackageSystem@@@@QAEPAU?$THashNode@PAUTDuplicateTracker@PackageSystem@@@@XZ // Allocation and free-list setup still differ in inlined assertion and node temporaries.
// FUNCTION: SHH 0x10bd64f0 ?Free@?$THashAllocator@PAUTDuplicateTracker@PackageSystem@@@@QAEPAU?$THashNode@PAUTDuplicateTracker@PackageSystem@@@@PAU2@@Z
// FUNCTION: SHH 0x10bd6570 ?Sort_CmpProc_LessThan@?$TArray@UTString@@@@SAHPBUTString@@0@Z
// STUB: SHH 0x10bd6600 ??1?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd6700 ?OnHeapSwitch@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd6740 ?OnHeapReset@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd6810 ??0?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd6890 ??1?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd6990 ?OnHeapSwitch@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd69d0 ?OnHeapReset@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bd6aa0 ?Add@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEHABUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@Z // Array growth or copy still differs in inlined element and heap handling.
// FUNCTION: SHH 0x10bd6d70 ??0?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd6df0 ??1?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd6f00 ?OnHeapSwitch@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd6f40 ?OnHeapReset@?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd7020 ??0?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd70a0 ??1?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd71a0 ?OnHeapSwitch@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd71e0 ?OnHeapReset@?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bd72b0 ??0?$THashMulti@PBD@@QAE@XZ // Hash bucket or node allocation still emits a different inline sequence.
// FUNCTION: SHH 0x10bd7310 ??1?$THashMulti@PBD@@QAE@XZ
// STUB: SHH 0x10bd7360 ?SetDivisor@?$THashMulti@PBD@@QAEXI@Z // The function bytes agree, but the assert refers to a differently spelled include path.
// STUB: SHH 0x10bd74a0 ?Find@?$THashMulti@PBD@@QBEPAU?$THashNodeMulti@PBD@@I@Z // The function bytes agree, but the assert refers to a differently spelled include path.
// STUB: SHH 0x10bd7540 ?Insert@?$THashMulti@PBD@@QAEXIPBD@Z // Hash bucket or node allocation still emits a different inline sequence.
// FUNCTION: SHH 0x10bd7600 ?Clear@?$TArray@UTFileName@@@@QAEXXZ
// FUNCTION: SHH 0x10bd76c0 ?GetNextWithKey@?$THashNodeMulti@PBD@@QAEPAU1@I@Z
// FUNCTION: SHH 0x10bd7710 ??0?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd7790 ??1?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd7890 ?OnHeapSwitch@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd78d0 ?OnHeapReset@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bd79a0 ?Add@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAEHABUTFileDirPair@TAssetTree@PackageSystem@@@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bd7b60 ??$XML_ElementList@UTSubdirectory@TAssetTree@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDPAUTSubdirectory@TAssetTree@PackageSystem@@AAHH@Z // XML list dispatch and binary size serialization differ.
// STUB: SHH 0x10bd7d70 ??$XML_ElementList@UTAssetGroup@TAssetTree@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDPAUTAssetGroup@TAssetTree@PackageSystem@@AAHH@Z // XML list dispatch and binary size serialization differ.
// STUB: SHH 0x10bd7f80 ??$XML_ElementList@UTFileDirPair@TAssetTree@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@H@Z // XML list dispatch and binary size serialization differ.
// FUNCTION: SHH 0x10bd8180 ??0?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bd8200 ??1?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd8300 ?OnHeapSwitch@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd8340 ?OnHeapReset@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bd8410 ??1?$TArray@PAUTDuplicateTracker@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd8500 ?OnHeapSwitch@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd8540 ?OnHeapReset@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bd8600 ?Add@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@QAEHABQAUTDuplicateTracker@PackageSystem@@@Z // Array growth or copy still differs in inlined element and heap handling.
// FUNCTION: SHH 0x10bd8760 ??$ClearAndDelete@U?$TArray@PAUTDuplicateTracker@PackageSystem@@@@@@YAXAAU?$TArray@PAUTDuplicateTracker@PackageSystem@@@@@Z
// FUNCTION: SHH 0x10bd8840 ??_E?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8880 ??_G?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd88c0 ??_E?$TArray@UTSubdirectory@TAssetTree@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8900 ??_G?$TArray@UTSubDirPair@TDirectoryTree@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8940 ??_E?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8980 ??0TFileDirPair@TAssetTree@PackageSystem@@QAE@ABU012@@Z
// FUNCTION: SHH 0x10bd8a00 ??_G?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8a40 ??_E?$TArray@PAUTDuplicateTracker@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8a80 ?At@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEAAUTFileTimePair@Helpers@PackageSystem@@H@Z
// FUNCTION: SHH 0x10bd8b70 ?At@?$TArray@UTPathFilePair@Helpers@PackageSystem@@@@QAEAAUTPathFilePair@Helpers@PackageSystem@@H@Z
// FUNCTION: SHH 0x10bd8c60 ??$Destroy@PAUTPathFilePair@Helpers@PackageSystem@@@opt@@YAXPAUTPathFilePair@Helpers@PackageSystem@@0@Z
// STUB: SHH 0x10bd8d10 ??1?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@UAE@XZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd8e10 ?OnHeapSwitch@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bd8e50 ?OnHeapReset@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@UAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bd8f20 ??_G?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bd8f60 ??$Destroy@PAUTFileTimePair@Helpers@PackageSystem@@@opt@@YAXPAUTFileTimePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bd8fc0 ??0?$TArray@PBD@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10bd9090 ??0?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10bd9160 ?Expand@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bd9200 ?MoveToNewBuffer@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10bd92c0 ??$Destroy@PAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@opt@@YAXPAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bd9370 ??$Destroy@PAUTSubDirPair@TDirectoryTree@PackageSystem@@@opt@@YAXPAUTSubDirPair@TDirectoryTree@PackageSystem@@0@Z
// STUB: SHH 0x10bd93d0 ?GetNewNode@?$THashMulti@PBD@@AAEPAU?$THashNodeMulti@PBD@@XZ // Hash bucket or node allocation still emits a different inline sequence.
// FUNCTION: SHH 0x10bd9480 ?At@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAEAAUTFileDirPair@TAssetTree@PackageSystem@@H@Z
// FUNCTION: SHH 0x10bd9570 ?Expand@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bd9610 ?MoveToNewBuffer@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10bd9690 ??$Destroy@PAUTFileDirPair@TAssetTree@PackageSystem@@@opt@@YAXPAUTFileDirPair@TAssetTree@PackageSystem@@0@Z
// STUB: SHH 0x10bd9700 ??$XML_ElementList@UTSubdirectory@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDPAUTSubdirectory@TAssetTree@PackageSystem@@AAHH@Z // XML reader dispatch and element construction differ.
// STUB: SHH 0x10bd97c0 ??$XML_ElementList@UTSubdirectory@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDPAUTSubdirectory@TAssetTree@PackageSystem@@AAHH@Z // XML writer child construction and stream state differ.
// STUB: SHH 0x10bd9980 ??$XML_ElementList@UTAssetGroup@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDPAUTAssetGroup@TAssetTree@PackageSystem@@AAHH@Z // XML reader dispatch and element construction differ.
// STUB: SHH 0x10bd9a40 ??$XML_ElementList@UTAssetGroup@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDPAUTAssetGroup@TAssetTree@PackageSystem@@AAHH@Z // XML writer child construction and stream state differ.
// STUB: SHH 0x10bd9c00 ??$XML_ElementList@UTFileDirPair@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@H@Z // XML reader dispatch and element construction differ.
// STUB: SHH 0x10bd9da0 ??$XML_ElementList@UTFileDirPair@TAssetTree@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@H@Z // XML reader dispatch and element construction differ.
// STUB: SHH 0x10bd9ec0 ??$XML_ElementList@UTFileDirPair@TAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@H@Z // XML writer child construction and stream state differ.
// FUNCTION: SHH 0x10bda090 ?Clear@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@QAEXXZ
// FUNCTION: SHH 0x10bda110 ?At@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@QAEAAPAUTDuplicateTracker@PackageSystem@@H@Z
// FUNCTION: SHH 0x10bda200 ?Expand@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bda2a0 ?MoveToNewBuffer@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@AAEXXZ
// STUB: SHH 0x10bda350 ?Add@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEXABU1@@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bda3e0 ?SetAllocLength@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEXH@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bda5d0 ?Allocate@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@CAPAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@H@Z // The allocation-size calculation still differs in the shared array template.
// FUNCTION: SHH 0x10bda620 ?Clear@?$THashMulti@PBD@@QAEXXZ
// FUNCTION: SHH 0x10bda6d0 ?SetLength@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAEXHABUTFileDirPair@TAssetTree@PackageSystem@@@Z
// STUB: SHH 0x10bda810 ?SetAllocLength@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAEXH@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bda980 ?Allocate@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@CAPAUTFileDirPair@TAssetTree@PackageSystem@@H@Z // The allocation-size calculation still differs in the shared array template.
// FUNCTION: SHH 0x10bda9d0 ??$UninitializedCopy@PAUTFileDirPair@TAssetTree@PackageSystem@@PAU123@@opt@@YAXPAUTFileDirPair@TAssetTree@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdaa90 ??$_Sort@PAUTPathFilePair@Helpers@PackageSystem@@H@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@0H@Z
// FUNCTION: SHH 0x10bdac50 ??$_Sort@PAUTFileTimePair@Helpers@PackageSystem@@H@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@0H@Z
// STUB: SHH 0x10bdadf0 ?SetAllocLength@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@QAEXH@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bdafa0 ?Allocate@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@CAPAPAUTDuplicateTracker@PackageSystem@@H@Z // The allocation-size calculation still differs in the shared array template.
// FUNCTION: SHH 0x10bdaff0 ??$_Sort@PAUTString@@H@std@@YAXPAUTString@@0H@Z
// FUNCTION: SHH 0x10bdb170 ?Erase@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEXPAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdb280 ??$Add@PBUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEXPBUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdb2c0 ?FreeNode@?$THashMulti@PBD@@AAEXPAU?$THashNodeMulti@PBD@@@Z
// FUNCTION: SHH 0x10bdb360 ?Erase@?$TArray@UTFileDirPair@TAssetTree@PackageSystem@@@@QAEXPAUTFileDirPair@TAssetTree@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdb450 ??$_Unguarded_partition@PAUTPathFilePair@Helpers@PackageSystem@@@std@@YA?AU?$pair@PAUTPathFilePair@Helpers@PackageSystem@@PAU123@@0@PAUTPathFilePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdb8c0 ??1TPathFilePair@Helpers@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bdb920 ??$_Unguarded_partition@PAUTFileTimePair@Helpers@PackageSystem@@@std@@YA?AU?$pair@PAUTFileTimePair@Helpers@PackageSystem@@PAU123@@0@PAUTFileTimePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdbd00 ?Erase@?$TArray@PAUTDuplicateTracker@PackageSystem@@@@QAEXPAPAUTDuplicateTracker@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdbde0 ??$_Unguarded_partition@PAUTString@@@std@@YA?AU?$pair@PAUTString@@PAU1@@0@PAUTString@@0@Z
// FUNCTION: SHH 0x10bdc300 ??4TFileDirPair@TAssetTree@PackageSystem@@QAEAAU012@ABU012@@Z
// STUB: SHH 0x10bdc370 ??4?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEAAU0@ABU0@@Z // Array growth or copy still differs in inlined element and heap handling.
// FUNCTION: SHH 0x10bdc450 ??$MoveOpt@PAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@PAU1234@@detail@opt@@YAXPAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10bdc510 ??$placement_new@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@U1234@@@YAPAUTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@PAXABU0123@@Z
// FUNCTION: SHH 0x10bdc5d0 ??$MoveOpt@PAUTFileDirPair@TAssetTree@PackageSystem@@PAU123@@detail@opt@@YAXPAUTFileDirPair@TAssetTree@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10bdc6a0 ??$_Median@PAUTPathFilePair@Helpers@PackageSystem@@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00@Z
// STUB: SHH 0x10bdc7c0 ??$_Make_heap@PAUTPathFilePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@0PAH0@Z // The VC8 STL instantiation still differs in inlined comparison, copy or frame layout.
// FUNCTION: SHH 0x10bdc8a0 ??$_Sort_heap@PAUTPathFilePair@Helpers@PackageSystem@@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdc920 ??$_Insertion_sort1@PAUTPathFilePair@Helpers@PackageSystem@@U123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdcad0 ??$_Median@PAUTFileTimePair@Helpers@PackageSystem@@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdcbe0 ??$_Make_heap@PAUTFileTimePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@0PAH0@Z
// FUNCTION: SHH 0x10bdcc80 ??$_Sort_heap@PAUTFileTimePair@Helpers@PackageSystem@@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdccf0 ??$_Insertion_sort1@PAUTFileTimePair@Helpers@PackageSystem@@U123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdceb0 ??1TFileTimePair@Helpers@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bdced0 ??$_Median@PAUTString@@@std@@YAXPAUTString@@00@Z
// FUNCTION: SHH 0x10bdcfe0 ??$_Make_heap@PAUTString@@HU1@@std@@YAXPAUTString@@0PAH0@Z
// FUNCTION: SHH 0x10bdd060 ??$_Sort_heap@PAUTString@@@std@@YAXPAUTString@@0@Z
// FUNCTION: SHH 0x10bdd0d0 ??$_Insertion_sort1@PAUTString@@U1@@std@@YAXPAUTString@@00@Z
// FUNCTION: SHH 0x10bdd210 ??0TPathFilePair@Helpers@PackageSystem@@QAE@ABU012@@Z
// FUNCTION: SHH 0x10bdd290 ??4TPathFilePair@Helpers@PackageSystem@@QAEAAU012@ABU012@@Z
// STUB: SHH 0x10bdd2d0 ?Reset@?$TArray@UTSubEntry@TAssetSubtree@TAssetTree@PackageSystem@@@@QAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// FUNCTION: SHH 0x10bdd390 ??$_Med3@PAUTPathFilePair@Helpers@PackageSystem@@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdd430 ??$swap@UTPathFilePair@Helpers@PackageSystem@@@std@@YAXAAUTPathFilePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdd510 ??$_Adjust_heap@PAUTPathFilePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10bdd6e0 ??$unchecked_copy_backward@PAUTPathFilePair@Helpers@PackageSystem@@PAU123@@stdext@@YAPAUTPathFilePair@Helpers@PackageSystem@@PAU123@00@Z
// FUNCTION: SHH 0x10bdd740 ??$_Med3@PAUTFileTimePair@Helpers@PackageSystem@@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdd7d0 ??$swap@UTFileTimePair@Helpers@PackageSystem@@@std@@YAXAAUTFileTimePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bdd880 ??$_Adjust_heap@PAUTFileTimePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10bdda10 ??$_Med3@PAUTString@@@std@@YAXPAUTString@@00@Z
// FUNCTION: SHH 0x10bddb70 ??$_Adjust_heap@PAUTString@@HU1@@std@@YAXPAUTString@@HHU1@@Z
// FUNCTION: SHH 0x10bddcb0 ??$unchecked_copy_backward@PAUTString@@PAU1@@stdext@@YAPAUTString@@PAU1@00@Z
// FUNCTION: SHH 0x10bddd70 ??0?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAE@ABU0@@Z
// STUB: SHH 0x10bdde40 ??4?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEAAU0@ABU0@@Z // Array growth or copy still differs in inlined element and heap handling.
// FUNCTION: SHH 0x10bddf20 ??$_Push_heap@PAUTPathFilePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10bde050 ??$_Pop_heap_0@PAUTPathFilePair@Helpers@PackageSystem@@U123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bde100 ??$_Copy_backward_opt@PAUTPathFilePair@Helpers@PackageSystem@@PAU123@@std@@YAPAUTPathFilePair@Helpers@PackageSystem@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH 0x10bde1b0 ??$_Push_heap@PAUTFileTimePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@HHU123@@Z
// FUNCTION: SHH 0x10bde2c0 ??$_Pop_heap_0@PAUTFileTimePair@Helpers@PackageSystem@@U123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bde330 ??$_Copy_backward_opt@PAUTFileTimePair@Helpers@PackageSystem@@PAU123@@std@@YAPAUTFileTimePair@Helpers@PackageSystem@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH 0x10bde3d0 ??$_Push_heap@PAUTString@@HU1@@std@@YAXPAUTString@@HHU1@@Z
// FUNCTION: SHH 0x10bde4b0 ??$_Pop_heap_0@PAUTString@@U1@@std@@YAXPAUTString@@00@Z
// STUB: SHH 0x10bde560 ?Reset@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEXXZ // The array destruction or heap reset still uses different inlined temporary offsets.
// STUB: SHH 0x10bde620 ?Add@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEXABU1@@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bde6b0 ?Add@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEHABUTFileTimePair@Helpers@PackageSystem@@@Z // Array growth or copy still differs in inlined element and heap handling.
// FUNCTION: SHH 0x10bde8a0 ?Erase@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEXPAUTFileTimePair@Helpers@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bde990 ??$_Pop_heap@PAUTPathFilePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTPathFilePair@Helpers@PackageSystem@@00U123@PAH@Z
// FUNCTION: SHH 0x10bdea80 ??$_Pop_heap@PAUTFileTimePair@Helpers@PackageSystem@@HU123@@std@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00U123@PAH@Z
// FUNCTION: SHH 0x10bdeb40 ?Expand@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bdebe0 ?MoveToNewBuffer@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10bdec60 ??$Add@PBUTFileTimePair@Helpers@PackageSystem@@@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEXPBUTFileTimePair@Helpers@PackageSystem@@0@Z
// STUB: SHH 0x10bdeca0 ?SetAllocLength@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@QAEXH@Z // Array growth or copy still differs in inlined element and heap handling.
// STUB: SHH 0x10bdee10 ?Allocate@?$TArray@UTFileTimePair@Helpers@PackageSystem@@@@CAPAUTFileTimePair@Helpers@PackageSystem@@H@Z // The allocation-size calculation still differs in the shared array template.
// FUNCTION: SHH 0x10bdee60 ??$UninitializedCopy@PAUTFileTimePair@Helpers@PackageSystem@@PAU123@@opt@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bdef30 ??$MoveOpt@PAUTFileTimePair@Helpers@PackageSystem@@PAU123@@detail@opt@@YAXPAUTFileTimePair@Helpers@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// STUB: SHH 0x10bd3790 static ValidateName // The retail assertion embeds the uppercase Standard include path.

template void THashString<unsigned short, 317>::AccumulateNames(TArray<const char*>&) const;
template unsigned short THashString<unsigned short, 317>::Find(const char*) const;
template bool THashString<unsigned short, 317>::Find(unsigned short&, const char*) const;
template void THashString<unsigned short, 317>::Insert(const char*, unsigned short);
template void THashString<unsigned short, 317>::Clear();
template bool THashString<PackageSystem::TDuplicateTracker*, 317>::Find(PackageSystem::TDuplicateTracker*&, const char*) const;
template void THashString<PackageSystem::TDuplicateTracker*, 317>::Insert(const char*, PackageSystem::TDuplicateTracker*);
template unsigned int THashString<unsigned short, 317>::HashKey(const char*) const;
template THashNode<unsigned short>* THashAllocator<unsigned short>::Allocate();
template THashNode<unsigned short>* THashAllocator<unsigned short>::Free(THashNode<unsigned short>*);
template void THashAllocator<unsigned short>::PreAllocate(int);
template unsigned int THashString<PackageSystem::TDuplicateTracker*, 317>::HashKey(const char*) const;
template void THashString<PackageSystem::TDuplicateTracker*, 317>::Clear();
template THashNode<PackageSystem::TDuplicateTracker*>* THashAllocator<PackageSystem::TDuplicateTracker*>::Allocate();
template THashNode<PackageSystem::TDuplicateTracker*>* THashAllocator<PackageSystem::TDuplicateTracker*>::Free(THashNode<PackageSystem::TDuplicateTracker*>*);
template int TArray<TString>::Sort_CmpProc_LessThan(TString const*, TString const*);
template void TArray<PackageSystem::Helpers::TPathFilePair>::OnHeapSwitch();
template void TArray<PackageSystem::Helpers::TPathFilePair>::OnHeapReset();
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::OnHeapSwitch();
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::OnHeapReset();
template int TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Add(PackageSystem::TAssetTree::TAssetSubtree::TSubEntry const&);
template void TArray<PackageSystem::TAssetTree::TSubdirectory>::OnHeapSwitch();
template void TArray<PackageSystem::TAssetTree::TSubdirectory>::OnHeapReset();
template void TArray<PackageSystem::TDirectoryTree::TSubDirPair>::OnHeapSwitch();
template void TArray<PackageSystem::TDirectoryTree::TSubDirPair>::OnHeapReset();
template void THashMulti<const char*>::SetDivisor(unsigned int);
template THashNodeMulti<const char*>* THashMulti<const char*>::Find(unsigned int) const;
template void THashMulti<const char*>::Insert(unsigned int, const char*);
template void TArray<TFileName>::Clear();
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::OnHeapSwitch();
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::OnHeapReset();
template int TArray<PackageSystem::TAssetTree::TFileDirPair>::Add(PackageSystem::TAssetTree::TFileDirPair const&);
template void TArray<PackageSystem::TAssetConfiguration::TAssetType>::OnHeapSwitch();
template void TArray<PackageSystem::TAssetConfiguration::TAssetType>::OnHeapReset();
template void TArray<PackageSystem::TDuplicateTracker*>::OnHeapSwitch();
template void TArray<PackageSystem::TDuplicateTracker*>::OnHeapReset();
template int TArray<PackageSystem::TDuplicateTracker*>::Add(PackageSystem::TDuplicateTracker* const&);
template PackageSystem::Helpers::TFileTimePair& TArray<PackageSystem::Helpers::TFileTimePair>::At(int);
template PackageSystem::Helpers::TPathFilePair& TArray<PackageSystem::Helpers::TPathFilePair>::At(int);
template void TArray<PackageSystem::Helpers::TFileTimePair>::OnHeapSwitch();
template void TArray<PackageSystem::Helpers::TFileTimePair>::OnHeapReset();
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Expand(int);
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::MoveToNewBuffer();
template THashNodeMulti<const char*>* THashMulti<const char*>::GetNewNode();
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::Expand(int);
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::MoveToNewBuffer();
template void TArray<PackageSystem::TDuplicateTracker*>::Clear();
template PackageSystem::TDuplicateTracker*& TArray<PackageSystem::TDuplicateTracker*>::At(int);
template void TArray<PackageSystem::TDuplicateTracker*>::Expand(int);
template void TArray<PackageSystem::TDuplicateTracker*>::MoveToNewBuffer();
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Add(const TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>&);
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::SetAllocLength(int);
template PackageSystem::TAssetTree::TAssetSubtree::TSubEntry* TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Allocate(int);
template void THashMulti<const char*>::Clear();
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::SetLength(int, PackageSystem::TAssetTree::TFileDirPair const&);
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::SetAllocLength(int);
template void TArray<PackageSystem::TDuplicateTracker*>::SetAllocLength(int);
template PackageSystem::TDuplicateTracker** TArray<PackageSystem::TDuplicateTracker*>::Allocate(int);
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Erase(PackageSystem::TAssetTree::TAssetSubtree::TSubEntry*, PackageSystem::TAssetTree::TAssetSubtree::TSubEntry*);
template void THashMulti<const char*>::FreeNode(THashNodeMulti<const char*>*);
template void TArray<PackageSystem::TAssetTree::TFileDirPair>::Erase(PackageSystem::TAssetTree::TFileDirPair*, PackageSystem::TAssetTree::TFileDirPair*);
template void TArray<PackageSystem::TDuplicateTracker*>::Erase(PackageSystem::TDuplicateTracker**, PackageSystem::TDuplicateTracker**);
template void TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry>::Reset();
template void TArray<PackageSystem::Helpers::TFileTimePair>::Reset();
template void TArray<PackageSystem::Helpers::TFileTimePair>::Add(const TArray<PackageSystem::Helpers::TFileTimePair>&);
template int TArray<PackageSystem::Helpers::TFileTimePair>::Add(PackageSystem::Helpers::TFileTimePair const&);
template void TArray<PackageSystem::Helpers::TFileTimePair>::Erase(PackageSystem::Helpers::TFileTimePair*, PackageSystem::Helpers::TFileTimePair*);
template void TArray<PackageSystem::Helpers::TFileTimePair>::Expand(int);
template void TArray<PackageSystem::Helpers::TFileTimePair>::MoveToNewBuffer();
template void TArray<PackageSystem::Helpers::TFileTimePair>::SetAllocLength(int);
template PackageSystem::Helpers::TFileTimePair* TArray<PackageSystem::Helpers::TFileTimePair>::Allocate(int);
