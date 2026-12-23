// StdPack.cpp -- packed-file header processing and lookup.
// flags: /O2 /Ob2
#include "StdPack.h"
#include "StdAssert.h"
#include "StdEndian.h"
#include "StdMem_Helper.h"
#include "StdPhoneme.h"
#include <exception>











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




void* TPackFile::GetData(const char* fileName) // FUNCTION: SHH 0x10c9ee30
{
	int index = GetIndex(fileName);
	if (index == -1)
		return 0;

	return GetData(static_cast<unsigned int>(index));
}



void TPackFile::VerifyData() // FUNCTION: SHH 0x10c9ee70
{
	TPackHeader* pHeader = GetHeader();



	ASSERTMSG(pHeader->m_count > 0, TString("PHP file loaded incorrectly!"));
}
