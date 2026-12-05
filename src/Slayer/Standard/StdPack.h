#ifndef STDPACK_H
#define STDPACK_H
#include "StdAssert.h"
struct TArchive;
struct TFileName;

struct TPackFile
{
	struct TPackHeader
	{
		unsigned int m_version;
		unsigned int m_count;
		char m_ext[4];
	};

	struct TFileHeader
	{
		unsigned int m_nameIndex;
		unsigned int m_offset;
		unsigned int m_size;
	};

	int GetIndex(const char* fileName);
	void* GetData(const char* fileName);
	void* GetData(unsigned int index);
	void VerifyData();
	void SwapEndian();
	TPackHeader* GetHeader();
	TFileHeader* GetFileHeader(unsigned int index);
	unsigned int GetSize(unsigned int index);
	const char* GetName(unsigned int index);
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
};

inline TPackFile::TPackHeader* TPackFile::GetHeader() // FUNCTION: SHH 0x10c9ec50
{
	return reinterpret_cast<TPackHeader*>(this);
}

inline void* TPackFile::GetData(unsigned int index) // FUNCTION: SHH 0x10c9ec60 // MATCH-PENDING: R4, stored byte offsets are relative to the pack file base
{
	// File offsets are relative to the beginning of this serialized pack.
	return reinterpret_cast<unsigned char*>(this) + GetFileHeader(index)->m_offset;
}

inline const char* TPackFile::GetName(unsigned int index) // FUNCTION: SHH 0x10c9ec80
{
	return reinterpret_cast<const char*>(this) + GetFileHeader(index)->m_nameIndex;
}



























inline TPackFile::TFileHeader* TPackFile::GetFileHeader(unsigned int index) // STUB: SHH 0x101336a0 // retail __FILE__ spells the folder lowercase (Slayer/standard), from the includer
{
	ASSERTMSG(index >= 0 && index < GetHeader()->m_count, TString("Pack file index out of bounds."));
	return reinterpret_cast<TFileHeader*>(GetHeader() + 1) + index;
}

#endif
