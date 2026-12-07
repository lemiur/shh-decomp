// include: c:\slayer\PC
#include "Slayer/standard/StdStringTable.h"
#include "csvtable.h"
#include "StdDynArray.hpp"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "StdIDString.hpp"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

void TCSVTable::GetReaderParams(TTextReaderParams& output) // FUNCTION: SHH 0x10700430
{
	output.strSeparators = ",";
	output.bReturnSeparators = false;
	output.bReturnDelimiters = false;
	output.bReturnBlankEntries = true;
}

bool TCSVTable::LoadTable(const TString& filename) // STUB: SHH 0x10700460 // Retail stores the GetResource result into m_pResBase before the TIDString temporary of the inline TFileName overload is destroyed; ours keeps it in a temporary first.
{
	TTextReaderParams params(",", "'\"", " \t", "#");
	GetReaderParams(params);

	ASSERTMSG(!pTableFile.IsPtrValid(), "You should not be reloading a CSV table.");


	pTableFile.m_pResBase = IEngine()->Res()->GetResource(filename, RESOURCETYPE_CSVFILE);


	IEngine()->Res()->Lock(pTableFile.m_pResBase, &params);
	if (!pTableFile.IsPtrValid())
		return false;

	row = 0;
	return true;
}
TCSVTable::~TCSVTable() // FUNCTION: SHH 0x107006a0
{
	if (pTableFile.IsPtrValid()) IEngine()->Res()->Unlock(pTableFile.m_pResBase, false, false);
}


bool TCSVTable::ReadRow(TArray<const char*>& dString) // FUNCTION: SHH 0x10700710
{
	ASSERTMSG(pTableFile.IsPtrValid(), "CSV file has not been loaded.");

	if (row >= pTableFile->nStrings)
		return false;

	for (int i = 0; i < pTableFile->GetLineStringCount(row); i++)
	{
		const char* str = pTableFile->GetLineString(row, i);
		if (str[0] == '/' && str[1] == '/')
			break;
		dString.Add(str);
	}

	row++;

	return true;
}

bool TCSVTable::SeekTo(const char* marker) // FUNCTION: SHH 0x10700880
{
	ASSERTMSG(pTableFile.IsPtrValid(), "CSV file has not been loaded.");

	while (row < pTableFile->nLines)
	{
		if (pTableFile->GetLineStringCount(row) > 0 &&
			StrCmp(marker, pTableFile->GetLineString(row, 0)) == 0)
		{
			return true;
		}

		row++;
	}
	return false;
}




TCSVStringTable::TCSVStringTable() // FUNCTION: SHH 0x107009c0
{
	m_table.TrackNullString();
}
TCSVStringTable::~TCSVStringTable() // FUNCTION: SHH 0x10700a20
{
}
unsigned short TCSVStringTable::Insert(const char* pSource, bool toLowercase) // FUNCTION: SHH 0x10700a40
{
	if (*pSource == 0)
		return 0;
	int sourceLen;
	char buffer[256];
	const char* pKey = pSource;

	char* pAllocated = NULL;
	if (toLowercase)
	{
		sourceLen = StrLen(pSource);
		if (sourceLen >= 256)
		{
			pAllocated = new char[sourceLen + 1];
			StrCpy(pAllocated, pSource);
			pKey = pAllocated;
		}
		else
		{
			StrCpy(buffer, pSource);
			pKey = buffer;
		}
		// The original lowercases the stack buffer even when the string went to the heap copy.
		TOpCharArray::ToLower(buffer);
	}
	int tableSize = m_table.StringCount();

	for (int i = 0; i < tableSize; i++)
	{
		if (StrICmp(pKey, m_table[i]) == 0)
		{
			// The original releases its new[] copy with scalar delete.
			if (pAllocated)
				delete pAllocated;
			return i;
		}
	}

	unsigned short index = m_table.Insert(pKey, false);

	if (pAllocated)
		delete pAllocated;

	return index;
}
unsigned short TCSVStringTable::Insert(const TString& source, bool toLowercase) // FUNCTION: SHH 0x10700c10
{	return Insert(*source, false);
}


int TCSVStringTable::GetCompactedLength() const // FUNCTION: SHH 0x10700c40
{

	int length = m_table.CharCountUsed();

	length += m_table.StringCount() * 2 * sizeof(unsigned short);
	return (length + 3) & ~3;
}
struct TStaticStringSort
{
	static TStrTable* s_pTable;

	static int Compare(const short* p1, const short* p2) // FUNCTION: SHH 0x10701140
	{
		const char* s1 = (*s_pTable)[*p1];
		const char* s2 = (*s_pTable)[*p2];
		return StrICmp(s1, s2);
	}
};
TStrTable* TStaticStringSort::s_pTable = NULL;


void TCSVStringTable::Compact(void* pWrite) // FUNCTION: SHH 0x10700c80
{
	int nStrings = m_table.StringCount();

	// Written layout: one offset per string, then the string indices in sorted order, then the strings.






	unsigned short* pOffsets = static_cast<unsigned short*>(pWrite);
	unsigned short* pSortedIndices = static_cast<unsigned short*>(pWrite) + nStrings;
	char* pDst = reinterpret_cast<char*>(pOffsets + nStrings * 2);
	TArray<short> dSort;
	dSort.SetLength(nStrings, 0);
	int i;
	for (i = 0; i < nStrings; i++)
		dSort[i] = i;

	TStaticStringSort::s_pTable = &m_table;

	dSort.Sort(TStaticStringSort::Compare);
	for (i = 0; i < nStrings; i++)
	{
		pOffsets[i] = pDst - reinterpret_cast<char*>(pOffsets);
		pSortedIndices[i] = dSort[i];
		StrCpy(pDst, m_table[i]);
		pDst += StrLen(m_table[i]) + 1;
	}
}

// FUNCTION: SHH 0x10701230 ?Sort@?$TArray@F@@QAEXP6AHPBF0@Z@Z
// FUNCTION: SHH 0x10701260 ?Sort@?$TArray@F@@QAEXHHP6AHPBF0@Z@Z

template void TArray<short>::Sort(int (__cdecl*)(short const*, short const*));
template void TArray<short>::Sort(int, int, int (__cdecl*)(short const*, short const*));
