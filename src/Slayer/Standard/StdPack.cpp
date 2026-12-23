// StdPack.cpp -- packed-file header processing and lookup.
// flags: /O2 /Ob2
#include "StdPack.h"
#include "StdAssert.h"
#include "StdEndian.h"
#include "StdMem_Helper.h"
#include "StdPhoneme.h"
#include <exception>









// Converts a pack that was written with the other byte order: the header, the file table and, in a phoneme pack
// ("PHN"), the data of each file.
void TPackFile::SwapEndian() // FUNCTION: SHH 0x10c9eca0
{
	TPackHeader* pHeader = GetHeader();
	::SwapEndian(pHeader->m_version);
	::SwapEndian(pHeader->m_count);

	TFileHeader* pFileHeader = GetFileHeader(0);
	for (unsigned int i = 0; i < pHeader->m_count; ++i, ++pFileHeader)
	{
		::SwapEndian(pFileHeader->m_nameIndex);
		::SwapEndian(pFileHeader->m_offset);
		::SwapEndian(pFileHeader->m_size);
	}

	if (StrNCmp(pHeader->m_ext, "PHN", 3) == 0)
	{
		for (unsigned int i = 0; i < pHeader->m_count; ++i)
		{
			static_cast<TPhonemeData*>(GetData(i))->SwapEndian();
		}
	}
}



// Returns the index of a file, or -1 if it is not in the pack. Upper and lower case are the same. The search
// relies on the names being sorted.
int TPackFile::GetIndex(const char* fileName) // FUNCTION: SHH 0x10c9edc0
{
	int low = 0;
	int high = GetHeader()->m_count - 1;
	while (low <= high)
	{
		int mid = low + ((high - low) >> 1);
		int cmp = StrICmp(fileName, GetName(mid));
		if (cmp == 0)
			return mid;
		if (cmp > 0)
			low = mid + 1;
		else
			high = mid - 1;
	}
	return -1;
}



// Returns the data of the file with this name, or null if it is not in the pack.
void* TPackFile::GetData(const char* fileName) // FUNCTION: SHH 0x10c9ee30
{
	int index = GetIndex(fileName);
	if (index == -1)
		return 0;

	return GetData(static_cast<unsigned int>(index));
}


// Asserts that the pack contains at least one file.
void TPackFile::VerifyData() // FUNCTION: SHH 0x10c9ee70
{
	TPackHeader* pHeader = GetHeader();



	ASSERTMSG(pHeader->m_count > 0, TString("PHP file loaded incorrectly!"));
}
