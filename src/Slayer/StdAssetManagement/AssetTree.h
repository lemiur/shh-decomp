#ifndef ASSETTREE_H
#define ASSETTREE_H

#include "../Standard/StdDynArray.h"
#include "StdHashString.h"
#include "../Standard/StdString.h"
#include "../Standard/StdStringTable.h"

struct TFileName;
struct TXMLPropertyFormatter;
struct TArchive;
struct TTrivialMemoryPool;
template <class T> struct THashMulti;
namespace PackageSystem { namespace Helpers { struct TScanContext; struct TPathFilePair; } }

namespace PackageSystem {
enum { RESOURCETYPE_COUNT_SAFETYMARGIN = 61 };

struct TAssetTree {
	TAssetTree(); // assettree.cpp:47
	~TAssetTree(); // assettree.cpp:59
	bool QueryAssetExists(const char* pName, unsigned int type) const; // assettree.cpp:74
	bool QueryAssetPath(const char* pName, unsigned int type, TFileName& output) const; // assettree.cpp:87
	unsigned int QueryAssetTimestamp(const char* pName, unsigned int type) const; // assettree.cpp:235
	const char* QueryAssetDesc(unsigned int type) const; // assettree.cpp:247
	const char* QueryAssetExt(unsigned int type) const; // assettree.cpp:253
	bool QueryTypeExt(const char* pszExt, unsigned int& outResType) const; // assettree.cpp:259
	void QueryWildcards(const char* pName, unsigned int type, TArray<TFileName>& dName) const; // assettree.cpp:111
	void QueryAll(TArray<char const *>& dOutput, unsigned int type) const; // assettree.cpp:165
	struct TSubdirectory {
		// vfptr /* +0x000 */, 1-slot vtable
		virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10bd4e00
		static const char* XML_GetName() { return "Subdirectory"; } // assettree.h:61
		TSubdirectory() : m_idxParent(-1), m_idx(-1) { m_name[0] = 0; } // assettree.h:62
		enum { MAX_NAME_LENGTH = 34 }; // Capacity named for the directory builder's bound.
		char m_name[MAX_NAME_LENGTH]; /* +0x004 */
		unsigned int m_idxParent; /* +0x028 */
		unsigned int m_idx; /* +0x02C */
		void XML_Serialize(TXMLPropertyFormatter& formatter); // assettree.cpp:601
		void SerializeBinary(TArchive& archive, PackageSystem::TAssetTree* pParentTree); // assettree.cpp:493
	}; // sizeof 0x30
	struct TAssetSubtree {
		struct TSubEntry {
			PackageSystem::TAssetTree::TSubdirectory* pSubDir; /* +0x000 */
			TArray<char const *> dFiles; /* +0x004 */
			TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry> dChildDirs; /* +0x024 */
			TSubEntry() : pSubDir(0) {}
		}; // sizeof 0x44
		TArray<PackageSystem::TAssetTree::TAssetSubtree::TSubEntry> dRootDirectories; /* +0x000 */
	}; // sizeof 0x20
	void SlayEd_QueryTypeTree(TAssetSubtree& output, unsigned int type) const;
	void XML_Serialize(TXMLPropertyFormatter& formatter); // assettree.cpp:507
	void SerializeBinary(TArchive& archive); // assettree.cpp:299
	bool Scan(PackageSystem::Helpers::TScanContext& context); // assettree.cpp:665
	bool FoundDuplicates() const { return m_foundDuplicates; }
	TStrTable& GetFileStringTable(); // assettree.h:100
	char* GetStringData(); // assettree.h:101
protected:
	mutable bool m_foundDuplicates; /* +0x000 */
	struct TAssetGroup {
		// vfptr /* +0x000 */, 1-slot vtable
		virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10bd4c70
		static const char* XML_GetName() { return "Group"; }
		TAssetGroup(); // assettree.h:118
		~TAssetGroup(); // assettree.h:124
		char m_typeDescription[32]; /* +0x004 */
		char m_typeExtension[16]; /* +0x024 */
		unsigned short m_nBaseFileIdx; /* +0x034 */
		THashString<unsigned short,317>* m_pHash; /* +0x038 */
		TStrTable m_stringTable; /* +0x03C */
		TArray<unsigned int> m_timeStamps; /* +0x094 */
		void XML_Serialize(TXMLPropertyFormatter& formatter); // assettree.cpp:534
		int SerializeBinary(TArchive& archive, PackageSystem::TAssetTree* pParentTree, THashAllocator<unsigned short>* pAllocator); // assettree.cpp:394
		void BuildHash(THashAllocator<unsigned short>*);
		THashMulti<const char*>* m_pDirectoryHash; /* +0x0B4 */ // PC-only index keyed by directory. Name inferred.
	}; // sizeof 0xB8
	PackageSystem::TAssetTree::TAssetGroup m_dGroup[RESOURCETYPE_COUNT_SAFETYMARGIN]; /* +0x004 */
	THashString<unsigned short,317> m_groupHashes[RESOURCETYPE_COUNT_SAFETYMARGIN]; /* +0x2BDC */
	PackageSystem::TAssetTree::TSubdirectory* m_dSubdirectory; /* +0x15DD0 */
	int m_nSubdirectory; /* +0x15DD4 */
	int m_nTotalFiles; /* +0x15DD8 */
	THashAllocator<unsigned short>* m_pHashAllocator; /* +0x15DDC */
	unsigned int m_timeAndDateSerialized; /* +0x15DE0 */
private:
	bool SlayEd_QueryTypeSubtree(unsigned int type, TAssetSubtree::TSubEntry& entry) const;
	bool ReadConfiguration(PackageSystem::Helpers::TScanContext& context) const; // assettree.cpp:697
	bool ScanTree(PackageSystem::Helpers::TScanContext& context) const; // assettree.cpp:732
	bool FindDuplicates(PackageSystem::Helpers::TScanContext& context, int typeIndex, TArray<PackageSystem::Helpers::TPathFilePair>& allFilesOfType) const; // assettree.cpp:908
	bool ConvertContext(PackageSystem::Helpers::TScanContext& context); // assettree.cpp:966
	struct TFileDirPair {
		// vfptr /* +0x000 */, 1-slot vtable
		virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10bd4e20
		static const char* XML_GetName() { return "TPairFileDir"; }
		void XML_Serialize(TXMLPropertyFormatter& formatter); // assettree.cpp:619
		void SerializeBinary(TArchive& archive, PackageSystem::TAssetTree* pParentTree, unsigned short iFileIdx); // assettree.cpp:468
		unsigned int m_FilenameOffset; /* +0x004 */
		const char* m_szFilename; /* +0x008 */
		TString m_Filename; /* +0x00C */
		unsigned int m_Timestamp; /* +0x010 */
		unsigned int m_Index; /* +0x014 */
	}; // sizeof 0x18
	typedef TArray<PackageSystem::TAssetTree::TFileDirPair> TFileDirPairList;
	TTrivialMemoryPool* m_pSerializeMemPool; /* +0x15DE4 */
	TStrTable m_fileStringTable; /* +0x15DE8 */
	char* m_pStringData; /* +0x15E40 */
	char* BuildSubPath(const short index, const unsigned int strLength) const; // assettree.cpp:273
}; // sizeof 0x15E44
} // namespace PackageSystem

#endif
