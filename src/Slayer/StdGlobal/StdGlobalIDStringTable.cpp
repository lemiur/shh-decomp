#include "../Standard/StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdTimer.h"
#include "StdGlobalResource.h"
#include "StdGlobalIDStringTable.h"
#include "StdGlobalLocalizedText.h"
#include "EGInterface.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdSimple.h"
#include "../Standard/StdTextReader.h"
#include <algorithm>
namespace localization
{
struct TTextTable
{
	static TTextTable* Create(TArchive& a, int length, const TFileName& fn);
	static void Destroy(TTextTable* t);
	void Append(TArchive& a, int length, const TFileName& fn);
	TText operator[](const TIDString& id) const;
private:
	TTextTable();
	TTextTable(const TTextTable&);
	~TTextTable();
	TTextTable& operator=(const TTextTable&);
	struct TRecord
	{
		TIDString id;
		int text;
		int lineNum;
		TRecord(const TIDString& theID, int theText, int num) : id(theID), text(theText), lineNum(num) {}
		friend bool operator<(const TRecord& x, const TRecord& y)
		{
			if (x.id == y.id)
				return x.lineNum < y.lineNum;
			return x.id < y.id;
		}
	};
	TArray<TRecord> m_Text;
	TArray<unsigned short> m_Data;
};
namespace
{
void ParseLine(const unsigned short* const lineBegin, const unsigned short* const end, const unsigned short*& lineEnd, const unsigned short*& nextLineBegin) // FUNCTION: SHH 0x10ef1fa0
{
	lineEnd = lineBegin;
	nextLineBegin = end;
	for (;;)
	{
		if (lineEnd == end)
			return;
		if (*lineEnd == '\r' || *lineEnd == '\n')
			break;
		++lineEnd;
	}

	nextLineBegin = lineEnd;
	for (;;)
	{
		if (nextLineBegin == end)
			return;
		if (*nextLineBegin == '\n')
			break;
		++nextLineBegin;
	}
	++nextLineBegin;
}

void SkipWhiteSpace(const unsigned short*& i, const unsigned short* end) // FUNCTION: SHH 0x10ef2030
{
	// Retail tests the tab case even when the pointer reaches end.
	while ((i != end && *i == ' ') || *i == '\t')
		++i;
}
}

TTextTable::TTextTable() // FUNCTION: SHH 0x10ef2360
{
}

TTextTable::~TTextTable() // FUNCTION: SHH 0x10ef23b0
{
}

void SwapEndian(unsigned short& var) // FUNCTION: SHH 0x10ef2400
{
	unsigned char* bytes = reinterpret_cast<unsigned char*>(&var);
	unsigned char temp = bytes[1];
	bytes[1] = bytes[0];
	bytes[0] = temp;
}

TTextTable* TTextTable::Create(TArchive& a, int length, const TFileName& fn) // FUNCTION: SHH 0x10ef2dd0
{
	TTextTable* t = new TTextTable;
	if (length)
		t->Append(a, length, fn);
	return t;
}
void TTextTable::Destroy(TTextTable* t) // FUNCTION: SHH 0x10ef2e60
{
	delete t;
}

void* ResourceSerializeTextTable(TArchive& a, int archiveLength, const TFileName& fn, void*) // FUNCTION: SHH 0x10ef3150
{
	TTextTable* t = TTextTable::Create(a, archiveLength, fn);
	return t;
}

void ResourceFreeTextTable(void* p) // FUNCTION: SHH 0x10ef3180
{
	TTextTable::Destroy(static_cast<TTextTable*>(p));
}
}

namespace
{
struct TStringTable_Implementation : public TStringTable
{
	~TStringTable_Implementation();

private:
	virtual int LoadLanguageTable(const char* pszFile, int tableID);
	virtual void UnloadLanguageTable(int tableID);
	virtual localization::TText GetLocalText(const TIDString& key, int tableID) const;
	virtual int LoadNameTable(const char* pszFile, int tableID);
	virtual const char* GetName(const TIDString& key, int tableID) const;
	virtual void GetNameIDList(TArray<TIDString>& dst, int tableID) const;
	virtual void GetNameTableNames(TArray<const char*>& dst) const;

	struct TNameTable
	{
		TNameTable(TTextReader& r);
	private:
		TNameTable(const TNameTable&);

	public:
		void Append(TTextReader& r);
		const char* operator[](const TIDString& key) const;
		void AccumulateKeys(TArray<TIDString>& result);
		const char* m_tableFile;

	private:
		TNameTable& operator=(const TNameTable&);

		struct TEntry
		{
			TIDString key;
			int idx;

			TEntry(const TIDString& k) : key(k), idx(0) {}
			TEntry(const TIDString& k, int i) : key(k), idx(i) {}
			friend bool operator<(const TEntry& l, const TEntry& r) { return l.key < r.key; }
		};

		static const char* m_NotFound();
		TArray<TEntry> m_Index;
		TArray<char> m_Data;
		void ReserveMemory(TTextReader& r);
		static bool L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine);
	};

	TArray<TNameTable*> m_NameTables;
	TArray<localization::TTextTable*> m_LanguageTables;
};

inline TStringTable_Implementation::TNameTable::TNameTable(TTextReader& r) // STUB: SHH 0x10ef46e0 // The name-table allocation frame and initial terminator insertion differ.
{
	m_Data.Add('\0');
	Append(r);
}

inline void TStringTable_Implementation::TNameTable::AccumulateKeys(TArray<TIDString>& result) // FUNCTION: SHH 0x10ef5330
{
	result.Reserve(result.Length() + m_Index.Length());
	for (int i = 0, end = m_Index.Length(); i != end; ++i)
		result.Add(m_Index[i].key);
}

void TStringTable_Implementation::UnloadLanguageTable(int tableID) // FUNCTION: SHH 0x10ef31a0
{
	if (tableID >= 0 && m_LanguageTables.Length() > tableID && m_LanguageTables[tableID])
	{
		if (!Mem_DataIsInGlobalHeap(m_LanguageTables[tableID]))
		{
			localization::TTextTable::Destroy(m_LanguageTables[tableID]);
			m_LanguageTables[tableID] = 0;
		}
	}
}
}

namespace localization
{
namespace
{
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin, bool& bReplace);
}

void TTextTable::Append(TArchive& a, int length, const TFileName& fn) // STUB: SHH 0x10ef2430 // Instructions equal lock-free; the frame is 16 bytes larger (declined-inline reservation)
{
	ASSERT(a.IsReading());

	// The table is UTF-16 text; a file without the byte-order mark is 8-bit text and is widened.
	TArray<unsigned short> buffer;
	unsigned short tag;
	a << tag;

	if (tag == 0xfeff)
	{
		if ((length -= 2) == 0)
			return;
		buffer.SetLength(length / 2, 0);
		a.Serialize(&buffer[0], buffer.Length() * 2);
	}
	else
	{
		buffer.SetLength(length, 0);
		TArray<unsigned char> tmp(length);
		tmp[0] = static_cast<unsigned char>(tag & 0xff);
		tmp[1] = static_cast<unsigned char>((tag >> 8) & 0xff);
		a.Serialize(&tmp[2], length - 2);
		for (int i = 0, end = tmp.Length(); i != end; ++i)
		{
			buffer[i] = tmp[i];
		}
	}

	// First pass: count the records and the text they need.
	int tableEntriesCount = 0;
	int numBytes = 0;
	{
		const unsigned short* const end = buffer.End();
		const unsigned short* lineBegin = buffer.Begin();
		const unsigned short* lineEnd;
		const unsigned short* nextLineBegin;
		for (; lineBegin != end; lineBegin = nextLineBegin)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			SkipWhiteSpace(lineBegin, end);

			// Skip blank lines and comments.
			if (lineBegin == lineEnd)
				continue;
			if (*lineBegin == '#')
				continue;

			++tableEntriesCount;
			bool bReplace = false;
			const unsigned short* textBegin;
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, bReplace);
			if (id.IsEmpty())
				continue;
			if (*textBegin == '#')
				++textBegin;
			++numBytes; // length
			numBytes += lineEnd - textBegin;
			++numBytes; // terminator
		}
	}

	m_Text.Reserve(tableEntriesCount);
	m_Data.Reserve(numBytes);

	// Second pass: store the records.
	int lineCounter = 0;
	{
		const unsigned short* const end = buffer.End();
		const unsigned short* lineBegin = buffer.Begin();
		const unsigned short* lineEnd;
		const unsigned short* nextLineBegin;
		for (; lineBegin != end; lineBegin = nextLineBegin, ++lineCounter)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			SkipWhiteSpace(lineBegin, end);

			// Skip blank lines and comments.
			if (lineBegin == lineEnd)
				continue;
			if (*lineBegin == '#')
				continue;

			bool bReplace = false;
			const unsigned short* textBegin;
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, bReplace);
			if (id.IsEmpty())
			{
				printf("bad tag at line %d\n", lineCounter + 1);
				ASSERTMSG(0, TErrorString("Bad text table entry line %d, %s, %s", lineCounter + 1, TErrorString(lineEnd - lineBegin, reinterpret_cast<const char*>(lineBegin)).GetBuffer(), fn.GetAllComponents()));
				continue;
			}

			if (*textBegin == '#')
				++textBegin;

			// For a repeated tag, a replacing entry overwrites the earlier record; otherwise the new record copies it.
			TRecord record(id, m_Data.Length(), lineCounter);
			for (int i = 0; i < m_Text.Length(); ++i)
			{
				if (m_Text[i].id == record.id)
				{
					if (bReplace)
						m_Text[i] = record;
					else
						record = m_Text[i];
					break;
				}
			}
			m_Text.Add(record);
			m_Data.Add(static_cast<unsigned short>(lineEnd - textBegin));
			m_Data.Add(textBegin, lineEnd);
			m_Data.Add(0);
		}
	}

	m_Text.SetAllocLength(m_Text.Length());
	m_Data.SetAllocLength(m_Data.Length());
	std::sort(m_Text.Begin(), m_Text.End());
}

}
namespace localization
{
TText TTextTable::operator[](const TIDString& id) const // STUB: SHH 0x10ef2eb0 // Lock-free SAME; awaiting a match run
{
	unsigned int length = m_Text.Length();
	unsigned int i = 0;
	for (unsigned int i = 0; i < length; ++i)
	{
		const TRecord* record = &m_Text[i];
		if (record->id == id)
			return TText(const_cast<unsigned short*>(&m_Data[record->text]));

		int half = (length - i) / 2 + i;
		record = &m_Text[half];
		if (record->id == id)
			return TText(const_cast<unsigned short*>(&m_Data[record->text]));

		if (record->id < id)
			i = half;
		else
			length = half;
	}
	return TText();
}
namespace
{
// Reads the "[tag]" that starts a text table line. A tag ending in "_PC" replaces the entry of the plain tag.
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin, bool& bReplace) // STUB: SHH 0x10ef2070 // Lock-free SAME apart from the anonymous-namespace name; awaiting a match run
{
	TIDString result;
	if (*lineBegin != '[')
		return TIDString();
	const unsigned short* const idBegin = lineBegin + 1;
	if (idBegin == lineEnd || *idBegin == ']')
		return TIDString();

	const unsigned short* i = idBegin;
	while (*i != ']')
	{
		if (*i > 0xff || i == lineEnd)
			return TIDString();
		++i;
	}
	if (i - idBegin >= 256)
		return TIDString();

	char tag[256];
	char* conv = tag;
	for (const unsigned short* j = idBegin; j != i; ++j, ++conv)
		*conv = static_cast<char>(*j);
	*conv = 0;

	bReplace = false;
	char* pUnderscore = StrRChr(tag, '_');
	if (pUnderscore && StrCmp(pUnderscore, "_PC") == 0)
	{
		*pUnderscore = 0;
		bReplace = true;
	}

	++i;
	SkipWhiteSpace(i, lineEnd);
	textBegin = i;
	result = TIDString(tag);
	return result;
}
}
}
namespace
{







inline void TStringTable_Implementation::TNameTable::Append(TTextReader& r) // STUB: SHH 0x10ef47a0 // The text append and sort path stages its tag and record temporaries differently.
{
	int offset = m_Data.Length();
	ReserveMemory(r);

	unsigned int i = 0;
	while (i != r.nLines)
	{
		char contents[4096];
		int len;
		char tag[256];
		if (L_ReadString(r, contents, tag, len, i))
		{
			char* suffix = StrRChr(tag, '_');
			if (suffix && StrCmp(suffix, "_PC") == 0)
				*suffix = '\0';
			TEntry entry(TIDString(tag), offset);
			m_Index.Add(entry);
			StrCpy(&m_Data[offset], contents);
			offset += StrLen(contents);
			m_Data[offset++] = '\0';
		}
	}
	std::sort(m_Index.Begin(), m_Index.End());
}










inline const char* TStringTable_Implementation::TNameTable::operator[](const TIDString& key) const // STUB: SHH 0x10ef5120 // The lower-bound lookup and temporary entry cleanup expand differently.
{
	const TEntry* pEntry = std::lower_bound(m_Index.Begin(), m_Index.End(), TEntry(key));
	if (pEntry == m_Index.End())
		return &m_Data[0];
	if (pEntry->key.ToUlong() != key.ToUlong())
		return &m_Data[0];
	return &m_Data[pEntry->idx];
}





















inline void TStringTable_Implementation::TNameTable::ReserveMemory(TTextReader& r) // STUB: SHH 0x10ef4a80 // The reservation loop has a different frame and local layout.
{
	int entryCount = 0;
	int dataSize = 0;
	unsigned int i = 0;
	unsigned int lines = r.nLines;
	while (i != lines)
	{
		int len;
		if (L_ReadString(r, 0, 0, len, i))
		{
			++entryCount;
			dataSize += len + 1;
		}
	}
	m_Data.SetLength(m_Data.Length() + dataSize, '\0');
	m_Index.Reserve(m_Index.Length() + entryCount);
}








inline bool TStringTable_Implementation::TNameTable::L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine) // STUB: SHH 0x10ef4bb0 // The multiline parser has different local storage and continuation control flow.
{
	const char* pLine = r.GetLineString(scanLine, 0);
	if (!pLine || *pLine == '#' || *pLine != '[')
	{
		++scanLine;
		return false;
	}

	++pLine;
	char szID[1024];
	char* pID = szID;
	while (*pLine && *pLine != ']')
	{
		*pID = *pLine;
		++pID;
		++pLine;
	}
	*pID = '\0';
	enum { MAX_TAG_LEN = 256 };
	enum { MAX_DATA_LEN = 4096 };
	int len = pID - szID;


































	ASSERTMSG(len < MAX_TAG_LEN, TErrorString("String table tags can't be longer than %d bytes, but found string '%s'", MAX_TAG_LEN, szID));
	if (outputTag)
		StrCpy(outputTag, szID);

	++pLine;
	while (*pLine == ' ' || *pLine == '\t')
		++pLine;
	if (pOutput)
	{
		StrCpy(pOutput, pLine);
		++scanLine;
		for (;;)
		{
			const char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;
			if (*pData != ' ' && *pData != '\t')
				break;
			while (*pData == ' ' || *pData == '\t')
				++pData;







			ASSERTMSG(StrLen(pData) + StrLen(pOutput) < MAX_DATA_LEN, TErrorString("String table data can't exceed %d bytes, but limit is exceeded by '%s'", MAX_DATA_LEN, szID));
			StrCat(pOutput, pData);
			++scanLine;
		}
		dataLen = StrLen(pOutput);
	}
	else
	{
		dataLen = StrLen(pLine);
		++scanLine;
		for (;;)
		{
			const char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;
			if (*pData != ' ' && *pData != '\t')
				break;
			while (*pData == ' ' || *pData == '\t')
				++pData;
			dataLen += StrLen(pData);
			++scanLine;
		}
	}
	return true;
}





















int TStringTable_Implementation::LoadLanguageTable(const char* pszFile, int tableID) // STUB: SHH 0x10ef3240 // The language/file fallback loader still differs in temporary lifetimes and control flow.
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");
	TString tableName(pszFile);
	tableName.Append(TString(IStandard->base.pIF->pLanguageString));

	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);
	TString basePath("GameInfo\\Strings\\%s", pszFile);
	TString languagePath(basePath);
	languagePath.Append(TString(IStandard->base.pIF->pLanguageString));
	languagePath.Append(TString(".str"));
	basePath.Append(TString(".str"));

	int result = tableID;
	const TStdFileHandle* file = StdFile::Open(ReadAccess, *languagePath, false);
	if (StdFile::GetError(file))
	{
		file = StdFile::Open(ReadAccess, *basePath, false);
		if (StdFile::GetError(file))
			result = -1;
	}

	if (result != -1)
	{
		if (m_LanguageTables.Length() > tableID)
		{
			TArchiveReadFile archive(file, false);
			if (m_LanguageTables[tableID])
				m_LanguageTables[tableID]->Append(archive, StdFile::Length(file), TFileName(StdFile::GetFilePath(file), LOWERCASE));
			else
				m_LanguageTables[tableID] = localization::TTextTable::Create(archive, StdFile::Length(file), TFileName(StdFile::GetFilePath(file), LOWERCASE));
		}
		else
		{
			while (m_LanguageTables.Length() != tableID)
				m_LanguageTables.Add(0);

			TArchiveReadFile archive(file, false);
			m_LanguageTables.Add(localization::TTextTable::Create(archive, StdFile::Length(file), TFileName(StdFile::GetFilePath(file), LOWERCASE)));
		}
		StdFile::Close(file);
	}
	Mem_PopCategory("String tables");
	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);
	return result;
}




TStringTable_Implementation::~TStringTable_Implementation() // STUB: SHH 0x10ef36e0 // Inline delete expansion for the name table changes the unwind frame.
{
	for (int i = 0; i < m_NameTables.Length(); ++i)
		delete m_NameTables[i];
}

localization::TText TStringTable_Implementation::GetLocalText(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3650
{
	ASSERT(m_LanguageTables[tableID]);
	return (*m_LanguageTables[tableID])[key];
}









int TStringTable_Implementation::LoadNameTable(const char* pszFile, int tableID) // STUB: SHH 0x10ef37e0 // The name-table resource load and temporary lifetimes differ.
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");

	TTextReaderParams params(0, 0, 0, 0);
	params.bIgnoreEmptyLines = false;
	TString tableName(pszFile);
	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);
	TFileName fileName(tableName, LOWERCASE);
	enum { TextReaderResource = 15, KeepLoaded = 0x1000 };
	TResource<TTextReader> resource(IStandard->base.pIF->Res()->PreCache(TIDString(fileName.GetFile(REMOVE_EXT)), TextReaderResource, KeepLoaded));
	IStandard->base.pIF->Res()->Lock(resource.GetResourceBase(), &params);

	if (m_NameTables.Length() > tableID)
	{
		if (m_NameTables[tableID])
			m_NameTables[tableID]->Append(*resource);
		else
			m_NameTables[tableID] = new TNameTable(*resource);
	}
	else
	{
		while (m_NameTables.Length() != tableID)
			m_NameTables.Add(0);

		m_NameTables.Add(new TNameTable(*resource));
	}
	m_NameTables[tableID]->m_tableFile = pszFile;
	IStandard->base.pIF->Res()->Unlock(resource.GetResourceBase(), false, false);
	int result = tableID;
	Mem_PopCategory("String tables");
	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);
	return result;
}













const char* TStringTable_Implementation::GetName(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3b50
{
	ASSERT(m_NameTables[tableID]);
	return (*m_NameTables[tableID])[key];
}

void TStringTable_Implementation::GetNameIDList(TArray<TIDString>& dst, int tableID) const // FUNCTION: SHH 0x10ef3bd0
{
	ASSERT(m_NameTables[tableID]);
	dst.Clear();
	m_NameTables[tableID]->AccumulateKeys(dst);
}


void TStringTable_Implementation::GetNameTableNames(TArray<const char*>& dst) const // FUNCTION: SHH 0x10ef3c50
{
	for (int i = 0; i < m_NameTables.Length(); ++i)
	{
		if (m_NameTables[i])
			dst.Add(m_NameTables[i]->m_tableFile);
	}
}

}



TStringTable::~TStringTable() // FUNCTION: SHH 0x10ef3cc0
{
}



void TStringTable::Init() // STUB: SHH 0x10ef3ce0 // The allocation cleanup and local storage around the first language-table load differ.
{
	TStringTable* pTable = new TStringTable_Implementation;
	IStandard->base.pIF->pStringTable = pTable;
	const int tableID = 0;
	IStandard->base.pIF->pStringTable->LoadLanguageTable("strings", tableID);
}






void TStringTable::Reload() // FUNCTION: SHH 0x10ef3dc0
{
	TArray<const char*> dst;
	IStandard->base.pIF->pStringTable->GetNameTableNames(dst);
	if (IStandard->base.pIF->pStringTable)
		delete IStandard->base.pIF->pStringTable;
	Init();
	for (int i = 0; i < dst.Length(); ++i)
		IStandard->base.pIF->pStringTable->LoadNameTable(dst[i], i + 1);
}























template void TArray<localization::TTextTable*>::OnHeapSwitch();
template void TArray<localization::TTextTable*>::OnHeapReset();
template int TArray<localization::TTextTable*>::Add(localization::TTextTable* const&);
template localization::TTextTable*& TArray<localization::TTextTable*>::At(int);
template localization::TTextTable* const& TArray<localization::TTextTable*>::At(int) const;
template void TArray<localization::TTextTable*>::Expand(int);
template void TArray<localization::TTextTable*>::MoveToNewBuffer();
template void TArray<localization::TTextTable*>::SetAllocLength(int);
template localization::TTextTable** TArray<localization::TTextTable*>::Allocate(int);
template void TArray<localization::TTextTable*>::Erase(localization::TTextTable**, localization::TTextTable**);
template void TArray<char>::OnHeapSwitch();
template void TArray<char>::OnHeapReset();
template void TArray<char>::SetLength(int, char const&);
template int TArray<char>::Add(char const&);
template char& TArray<char>::At(int);
template char const& TArray<char>::At(int) const;
template void TArray<char>::Erase(char*, char*);
template void TArray<char>::Expand(int);
template void TArray<char>::MoveToNewBuffer();
template void TArray<char>::SetAllocLength(int);
template char* TArray<char>::Allocate(int);


// STUB: SHH 0x10ef46c0 ??1TRecord@TTextTable@localization@@QAE@XZ // The inline copy still needs its original emitting caller.
// FUNCTION: SHH 0x10ef5100 ??1TEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@QAE@XZ
// STUB: SHH 0x10ef53d0 ??D?$TResource@UTTextReader@@@@QAEAAUTTextReader@@XZ // The shared TResource dereference template still needs its canonical definition and PC assertion site.
// FUNCTION: SHH 0x10ef5480 ??0?$TArray@E@@QAE@H@Z
// FUNCTION: SHH 0x10ef5560 ??0?$TArray@UTRecord@TTextTable@localization@@@@QAE@XZ
// FUNCTION: SHH 0x10ef55e0 ??1?$TArray@UTRecord@TTextTable@localization@@@@UAE@XZ
// FUNCTION: SHH 0x10ef56e0 ?OnHeapSwitch@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5720 ?OnHeapReset@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ
// STUB: SHH 0x10ef57f0 ?Add@?$TArray@UTRecord@TTextTable@localization@@@@QAEHABUTRecord@TTextTable@localization@@@Z // The shared container specialization lacks a reconstructed emitting caller.
// FUNCTION: SHH 0x10ef59d0 ?SetAllocLength@?$TArray@UTRecord@TTextTable@localization@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef5bb0 ??0?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAE@XZ
// FUNCTION: SHH 0x10ef5c30 ??1?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAE@XZ
// FUNCTION: SHH 0x10ef5d20 ?OnHeapSwitch@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5d60 ?OnHeapReset@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5e20 ?Add@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEHABQAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@Z
// FUNCTION: SHH 0x10ef5f80 ??0?$TArray@PAUTTextTable@localization@@@@QAE@XZ
// FUNCTION: SHH 0x10ef6000 ??1?$TArray@PAUTTextTable@localization@@@@UAE@XZ
// FUNCTION: SHH 0x10ef60f0 ?OnHeapSwitch@?$TArray@PAUTTextTable@localization@@@@UAEXXZ
// FUNCTION: SHH 0x10ef6130 ?OnHeapReset@?$TArray@PAUTTextTable@localization@@@@UAEXXZ
// FUNCTION: SHH 0x10ef61f0 ?Add@?$TArray@PAUTTextTable@localization@@@@QAEHABQAUTTextTable@localization@@@Z
// FUNCTION: SHH 0x10ef6350 ??0?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAE@XZ
// FUNCTION: SHH 0x10ef63d0 ??1?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAE@XZ
// FUNCTION: SHH 0x10ef64d0 ?OnHeapSwitch@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef6510 ?OnHeapReset@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEXXZ
// FUNCTION: SHH 0x10ef65e0 ?Add@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEHABUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@Z
// FUNCTION: SHH 0x10ef67a0 ??0?$TArray@D@@QAE@XZ
// STUB: SHH 0x10ef6820 ??1?$TArray@D@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x10ef6910 ?OnHeapSwitch@?$TArray@D@@UAEXXZ
// STUB: SHH 0x10ef6950 ?OnHeapReset@?$TArray@D@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x10ef6a00 ?SetLength@?$TArray@D@@QAEXHABD@Z
// FUNCTION: SHH 0x10ef6af0 ?Add@?$TArray@D@@QAEHABD@Z
// FUNCTION: SHH 0x10ef6c20 ??_E?$TArray@UTRecord@TTextTable@localization@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6c60 ??_E?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6ca0 ??_G?$TArray@PAUTTextTable@localization@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6ce0 ??_G?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// STUB: SHH 0x10ef6d20 ??_G?$TArray@D@@UAEPAXI@Z // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x10ef6d60 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QAEAAUTRecord@TTextTable@localization@@H@Z // The shared container specialization lacks a reconstructed emitting caller.
// FUNCTION: SHH 0x10ef6e50 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QBEABUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef6f40 ?Erase@?$TArray@UTRecord@TTextTable@localization@@@@QAEXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef7040 ?Expand@?$TArray@UTRecord@TTextTable@localization@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef70e0 ?Allocate@?$TArray@UTRecord@TTextTable@localization@@@@CAPAUTRecord@TTextTable@localization@@H@Z
// STUB: SHH 0x10ef7130 ?MoveToNewBuffer@?$TArray@UTRecord@TTextTable@localization@@@@AAEXXZ // The shared container specialization lacks a reconstructed emitting caller.
// FUNCTION: SHH 0x10ef7220 ??$Destroy@PAUTRecord@TTextTable@localization@@@opt@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef7280 ??$Move@PAUTRecord@TTextTable@localization@@PAU123@@opt@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH 0x10ef7340 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEAAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7430 ?At@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QBEABQAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7520 ?Expand@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef75c0 ?MoveToNewBuffer@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXXZ
// FUNCTION: SHH 0x10ef7670 ?At@?$TArray@PAUTTextTable@localization@@@@QAEAAPAUTTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef7760 ?At@?$TArray@PAUTTextTable@localization@@@@QBEABQAUTTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef7850 ?Expand@?$TArray@PAUTTextTable@localization@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef78f0 ?MoveToNewBuffer@?$TArray@PAUTTextTable@localization@@@@AAEXXZ
// FUNCTION: SHH 0x10ef79a0 ?At@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEAAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef7a90 ?SetAllocLength@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef7c70 ?Expand@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef7d10 ?MoveToNewBuffer@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@AAEXXZ
// FUNCTION: SHH 0x10ef7e00 ??$Destroy@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef7e60 ?At@?$TArray@D@@QAEAADH@Z
// FUNCTION: SHH 0x10ef7f50 ?At@?$TArray@D@@QBEABDH@Z
// STUB: SHH 0x10ef8040 ?Erase@?$TArray@D@@QAEXPAD0@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x10ef8110 ?Expand@?$TArray@D@@AAEXH@Z
// STUB: SHH 0x10ef81b0 ?MoveToNewBuffer@?$TArray@D@@AAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x10ef8260 ??$_Sort@PAUTRecord@TTextTable@localization@@H@std@@YAXPAUTRecord@TTextTable@localization@@0H@Z // The original sort or lookup caller must emit this standard-library instantiation.
// FUNCTION: SHH 0x10ef83d0 ?SetAllocLength@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef8580 ?Allocate@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef85d0 ?SetAllocLength@?$TArray@PAUTTextTable@localization@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef8780 ?Allocate@?$TArray@PAUTTextTable@localization@@@@CAPAPAUTTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef87d0 ?Erase@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef88c0 ?Allocate@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef8910 ??$Move@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// STUB: SHH 0x10ef89d0 ?SetAllocLength@?$TArray@D@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x10ef8b70 ?Allocate@?$TArray@D@@CAPADH@Z
// STUB: SHH 0x10ef8bc0 ??$_Sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0H@Z // The standard-library sort or lookup instantiation expands differently.
// FUNCTION: SHH 0x10ef8d10 ??$_Lower_bound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@H@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PBU1234@0ABU1234@PAH@Z
// STUB: SHH 0x10ef8e80 ??$_Unguarded_partition@PAUTRecord@TTextTable@localization@@@std@@YA?AU?$pair@PAUTRecord@TTextTable@localization@@PAU123@@0@PAUTRecord@TTextTable@localization@@0@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10ef9760 ??4TRecord@TTextTable@localization@@QAEAAU012@ABU012@@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x10ef97b0 ??$make_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z // The original sort or lookup caller must emit this standard-library instantiation.
// FUNCTION: SHH 0x10ef9910 ?Erase@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef99f0 ?Erase@?$TArray@PAUTTextTable@localization@@@@QAEXPAPAUTTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef9ad0 ??$_Unguarded_partition@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YA?AU?$pair@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// STUB: SHH 0x10ef9f10 ??$make_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z // The standard-library sort or lookup instantiation expands differently.
// STUB: SHH 0x10efa050 ??$_Median@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efa170 ??$_Sort_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efa1f0 ??$_Insertion_sort1@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efa3a0 ??Mlocalization@@YA_NABUTRecord@TTextTable@0@0@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x10efa400 ??$_Median@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z // The standard-library sort or lookup instantiation expands differently.
// STUB: SHH 0x10efa510 ??$_Sort_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z // The standard-library sort or lookup instantiation expands differently.
// FUNCTION: SHH 0x10efa580 ??$_Insertion_sort1@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// STUB: SHH 0x10efa850 ??$_Med3@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efa9b0 ??$swap@UTRecord@TTextTable@localization@@@std@@YAXAAUTRecord@TTextTable@localization@@0@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efaa80 ??$_Adjust_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efac40 ??$unchecked_copy_backward@PAUTRecord@TTextTable@localization@@PAU123@@stdext@@YAPAUTRecord@TTextTable@localization@@PAU123@00@Z // The original sort or lookup caller must emit this standard-library instantiation.
// FUNCTION: SHH 0x10efaca0 ??$_Med3@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efad40 ??$swap@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXAAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efadf0 ??$_Adjust_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// STUB: SHH 0x10efb020 ??$_Push_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efb150 ??$_Pop_heap_0@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z // The original sort or lookup caller must emit this standard-library instantiation.
// STUB: SHH 0x10efb2c0 ??$_Copy_backward_opt@PAUTRecord@TTextTable@localization@@PAU123@@std@@YAPAUTRecord@TTextTable@localization@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z // The original sort or lookup caller must emit this standard-library instantiation.
// FUNCTION: SHH 0x10efb370 ??$_Push_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// STUB: SHH 0x10efb510 ??$_Pop_heap_0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z // The standard-library sort or lookup instantiation expands differently.
// FUNCTION: SHH 0x10efb650 ??$_Copy_backward_opt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z

template TArray<unsigned char>::TArray(int);
template void TArray<localization::TTextTable::TRecord>::Expand(int);
