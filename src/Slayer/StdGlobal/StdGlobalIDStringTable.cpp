#include "StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdTimer.h"
#include "StdGlobalResource.h"
#include "StdGlobalIDStringTable.h"
#include "StdGlobalLocalizedText.h"
#include "EGInterface.h"
#include "../Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdSimple.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdAlg.h"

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
}

namespace localization
{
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
// Moves the pointer past spaces and tabs.
void SkipWhiteSpace(const unsigned short*& i, const unsigned short* end) // FUNCTION: SHH 0x10ef2030
{
	// Retail tests the tab case even when the pointer reaches end.
	while ((i != end && *i == ' ') || *i == '\t')
		++i;
}

// Reads the "[tag]" that starts a text table line. A tag ending in "_PC" replaces the entry of the plain tag.
TIDString ParseTextTableEntry(const unsigned short* const lineBegin, const unsigned short* const lineEnd, const unsigned short*& textBegin, bool& bReplace) // FUNCTION: SHH 0x10ef2070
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
// Starts with no texts.
TTextTable::TTextTable() // FUNCTION: SHH 0x10ef2360
{
}
// Nothing to release beyond the members.
TTextTable::~TTextTable() // FUNCTION: SHH 0x10ef23b0
{
}
// Swaps the two bytes of a 16-bit value.
void SwapEndian(unsigned short& var) // FUNCTION: SHH 0x10ef2400
{
	unsigned char* bytes = reinterpret_cast<unsigned char*>(&var);
	unsigned char temp = bytes[1];
	bytes[1] = bytes[0];
	bytes[0] = temp;
}








// Reads a text file of "[tag] text" lines and adds its texts to the table, then sorts the table by tag. Lines
// that start with '#' are comments. When a tag occurs twice the first text is kept, unless the later tag ends
// in "_PC". A line without a valid tag is reported and skipped.
void TTextTable::Append(TArchive& a, int length, const TFileName& fn) // FUNCTION: SHH 0x10ef2430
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
TTextTable* TTextTable::Create(TArchive& a, int length, const TFileName& fn) // FUNCTION: SHH 0x10ef2dd0
{
	TTextTable* t = new TTextTable;
	if (length)
		t->Append(a, length, fn);
	return t;
}
// Deletes a table made by Create().
void TTextTable::Destroy(TTextTable* t) // FUNCTION: SHH 0x10ef2e60
{
	delete t;
}
// Finds the text for a tag with a binary search. Returns an empty text if the tag is not in the table.
TText TTextTable::operator[](const TIDString& id) const // FUNCTION: SHH 0x10ef2eb0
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
// Resource loader: builds a text table from an open file.
void* ResourceSerializeTextTable(TArchive& a, int archiveLength, const TFileName& fn, void*) // FUNCTION: SHH 0x10ef3150
{
	TTextTable* t = TTextTable::Create(a, archiveLength, fn);
	return t;
}
// Resource unloader: deletes a text table.
void ResourceFreeTextTable(void* p) // FUNCTION: SHH 0x10ef3180
{
	TTextTable::Destroy(static_cast<TTextTable*>(p));
}
}

namespace
{
inline void TStringTable_Implementation::TNameTable::AccumulateKeys(TArray<TIDString>& result) // FUNCTION: SHH 0x10ef5330
{
	result.Reserve(result.Length() + m_Index.Length());
	for (int i = 0, end = m_Index.Length(); i != end; ++i)
		result.Add(m_Index[i].key);
}
// Stores an empty string at offset 0, the answer for unknown keys, and then reads the names from the file.
inline TStringTable_Implementation::TNameTable::TNameTable(TTextReader& r) // FUNCTION: SHH 0x10ef46e0
{
	m_Data.Add('\0');
	Append(r);
}
// Adds the "[tag] name" entries of a file and sorts the index. A "_PC" ending is removed from the tag.
inline void TStringTable_Implementation::TNameTable::Append(TTextReader& r) // FUNCTION: SHH 0x10ef47a0
{
	int appendPosition = m_Data.Length();
	ReserveMemory(r);

	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		char contents[4096];
		int len;
		char tag[256];
		if (!L_ReadString(r, contents, tag, len, i))
			continue;
		char* pUnderscore = StrRChr(tag, '_');
		if (pUnderscore)
		{
			if (StrCmp(pUnderscore, "_PC") == 0)
			{
				*pUnderscore = '\0';
			}
		}
		TEntry entry(TIDString(tag), appendPosition);
		m_Index.Add(entry);
		StrCpy(&m_Data[appendPosition], contents);
		appendPosition += StrLen(contents);
		m_Data[appendPosition] = '\0';
		++appendPosition;
	}
	std::sort(m_Index.Begin(), m_Index.End());
}
// Returns the name for a key, or an empty string if the table does not have it.
inline const char* TStringTable_Implementation::TNameTable::operator[](const TIDString& key) const // FUNCTION: SHH 0x10ef5120
{
	const TEntry* i = Std::LowerBound(m_Index.Begin(), m_Index.End(), TEntry(key));
	if (m_Index.End() == i)
		return &m_Data[0];
	if (i->key != key)
		return &m_Data[0];
	return &m_Data[i->idx];
}
// Deletes a language table, unless its memory is in the global heap, in which case it stays loaded.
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
// Counts the entries and characters in the file and makes room for them in the table.
inline void TStringTable_Implementation::TNameTable::ReserveMemory(TTextReader& r) // FUNCTION: SHH 0x10ef4a80
{
	int nString = 0;
	int nByteValue = 0;
	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		int len;
		if (L_ReadString(r, 0, 0, len, i))
		{
			++nString;
			nByteValue += len + 1;
		}
	}

	m_Data.SetLength(m_Data.Length() + nByteValue, '\0');
	m_Index.Reserve(m_Index.Length() + nString);

}



































// Reads one "[tag] text" entry, including the indented lines that continue it, and moves scanLine past it.
// Returns false for a line that does not start with a tag. Without an output buffer it only measures the text.
inline bool TStringTable_Implementation::TNameTable::L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine) // FUNCTION: SHH 0x10ef4bb0
{
	const char* pc0 = r.GetLineString(scanLine, 0);
	if (!pc0 || *pc0 == '#' || *pc0 != '[')
	{
		++scanLine;
		return false;
	}

	++pc0;
	char szID[1024];
	char* pcTmp = szID;
	while (*pc0 && *pc0 != ']')
	{
		*pcTmp = *pc0;
		++pcTmp;
		++pc0;
	}
	*pcTmp = '\0';
	enum { MAX_TAG_LEN = 256 };
	enum { MAX_DATA_LEN = 4096 };
	int len = pcTmp - szID;


































	ASSERTMSG(len < MAX_TAG_LEN, TErrorString("String table tags can't be longer than %d bytes, but found string '%s'", len, szID));
	if (outputTag)
		StrCpy(outputTag, szID);

	++pc0;
	while (*pc0 == ' ' || *pc0 == '\t')
		++pc0;
	if (pOutput)
	{
		StrCpy(pOutput, pc0);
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







			ASSERTMSG(StrLen(pData) + StrLen(pOutput) < MAX_DATA_LEN, TErrorString("String table data can't exceed %d bytes, but limit is exceeded by '%s'", MAX_DATA_LEN, pOutput));
			StrCat(pOutput, pData);
			++scanLine;
		}
		dataLen = StrLen(pOutput);
	}
	else
	{
		dataLen = StrLen(pc0);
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


















// Loads a text file from GameInfo\Strings into the given table, adding to what the table already holds. Prefers
// the file for the current language and falls back to the one without a language suffix. Returns the table's
// number, or -1 if neither file can be opened.
int TStringTable_Implementation::LoadLanguageTable(const char* pszFile, int tableID) // FUNCTION: SHH 0x10ef3240
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");

	TString strLangFile(pszFile);
	strLangFile.Append(IStandard->base.pIF->pLanguageString);
	// R36: strLangFile is built and never read; the X360 build does the same.
	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);


	TString english("GameInfo\\Strings\\%s", pszFile);
	TString localized(english);
	localized.Append(IStandard->base.pIF->pLanguageString);
	english.Append(".str");
	localized.Append(".str");

	int returnValue = tableID;
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, *localized, false);
	if (StdFile::GetError(fileHandle))
	{
		fileHandle = StdFile::Open(ReadAccess, *english, false);
		if (StdFile::GetError(fileHandle))
		{
			returnValue = -1;
		}
	}

	if (returnValue != -1)
	{
		if (m_LanguageTables.Length() > tableID)
		{
			TArchiveReadFile a(fileHandle, false);
			if (localization::TTextTable*& t = m_LanguageTables[tableID])
				t->Append(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle));
			else
				t = localization::TTextTable::Create(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle));
		}
		else
		{
			while (m_LanguageTables.Length() != tableID)
				m_LanguageTables.Add(0);

			TArchiveReadFile a(fileHandle, false);
			m_LanguageTables.Add(localization::TTextTable::Create(a, StdFile::Length(fileHandle), StdFile::GetFilePath(fileHandle)));
		}

		StdFile::Close(fileHandle);
	}

	Mem_PopCategory("String tables");

	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);

	return returnValue;
}
// Returns the text for a key in the current language, or an empty text. The table must be loaded.
localization::TText TStringTable_Implementation::GetLocalText(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3650
{
	ASSERT(m_LanguageTables[tableID]);
	return (*m_LanguageTables[tableID])[key];
}


// Deletes the name tables. The language tables are not deleted and stay in memory.
TStringTable_Implementation::~TStringTable_Implementation() // FUNCTION: SHH 0x10ef36e0
{
	for (int i = 0, end = m_NameTables.Length(); i < end; ++i)
		delete m_NameTables[i];
}
// Loads a name file into the given table, adding to what is already there. Returns the table's number.
int TStringTable_Implementation::LoadNameTable(const char* pszFile, int tableID) // FUNCTION: SHH 0x10ef37e0
{
	TTimerManager::PushTimer(const_cast<char*>(__FILE__), __LINE__, "LoadStringTables");

	TResource<TTextReader> pReader;
	TTextReaderParams params(0, 0, 0, 0);
	int ret = -1;
	TString strFile(pszFile);
	Mem_PushCategory("String tables", MEMORYGROUP_PROGRAMMING);
	enum { TextReaderResource = 15, KeepLoaded = 0x1000 };
	IStandard->base.pIF->pRes->PreCache(pReader, strFile, TextReaderResource, KeepLoaded);
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &params);

	if (m_NameTables.Length() > tableID)
	{
		if (m_NameTables[tableID])
			m_NameTables[tableID]->Append(*pReader);
		else
			m_NameTables[tableID] = new TNameTable(*pReader);
	}
	else
	{
		while (m_NameTables.Length() != tableID)
			m_NameTables.Add(0);

		m_NameTables.Add(new TNameTable(*pReader));
	}
	m_NameTables[tableID]->m_tableFile = pszFile;
	IStandard->base.pIF->Res()->Unlock(pReader.m_pResBase, false, false);
	ret = tableID;
	Mem_PopCategory("String tables");











	TTimerManager::PopTimer(const_cast<char*>(__FILE__), __LINE__);
	return ret;
}

// Returns the name for a key, or an empty string if it is unknown. The table must be loaded.
const char* TStringTable_Implementation::GetName(const TIDString& key, int tableID) const // FUNCTION: SHH 0x10ef3b50
{
	ASSERT(m_NameTables[tableID]);
	return (*m_NameTables[tableID])[key];
}
// Fills the list with the keys of all names in a table, replacing what the list held.
void TStringTable_Implementation::GetNameIDList(TArray<TIDString>& dst, int tableID) const // FUNCTION: SHH 0x10ef3bd0
{
	ASSERT(m_NameTables[tableID]);
	dst.Clear();
	m_NameTables[tableID]->AccumulateKeys(dst);
}

// Appends the file name each loaded name table was last loaded from. Empty table slots are skipped.
void TStringTable_Implementation::GetNameTableNames(TArray<const char*>& dst) const // FUNCTION: SHH 0x10ef3c50
{
	for (int i = 0; i < m_NameTables.Length(); ++i)
	{
		if (m_NameTables[i])
			dst.Add(m_NameTables[i]->m_tableFile);
	}
}

}


// Nothing to release in the interface itself.
TStringTable::~TStringTable() // FUNCTION: SHH 0x10ef3cc0
{
}


// Creates the game's string tables and loads the "strings" language file as table 0.
void TStringTable::Init() // FUNCTION: SHH 0x10ef3ce0
{
	IStandard->base.pIF->pStringTable = new TStringTable_Implementation;

	const int tableID = 0;
	IStandard->base.pIF->pStringTable->LoadLanguageTable("strings", tableID);
}




// Deletes the string tables and loads them again from disk. Only "strings" and the last file of each name table
// come back, and the name tables are numbered from 1 in the order they had.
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














































// FUNCTION: SHH 0x10ef46c0 ??1TRecord@TTextTable@localization@@QAE@XZ
// FUNCTION: SHH 0x10ef5100 ??1TEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@QAE@XZ
// FUNCTION: SHH 0x10ef53d0 ??D?$TResource@UTTextReader@@@@QAEAAUTTextReader@@XZ // The shared TResource dereference template still needs its canonical definition and PC assertion site.
// FUNCTION: SHH 0x10ef5480 ??0?$TArray@E@@QAE@H@Z
// FUNCTION: SHH 0x10ef5560 ??0?$TArray@UTRecord@TTextTable@localization@@@@QAE@XZ
// FUNCTION: SHH 0x10ef55e0 ??1?$TArray@UTRecord@TTextTable@localization@@@@UAE@XZ
// FUNCTION: SHH 0x10ef56e0 ?OnHeapSwitch@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ
// FUNCTION: SHH 0x10ef5720 ?OnHeapReset@?$TArray@UTRecord@TTextTable@localization@@@@UAEXXZ
// FUNCTION: SHH 0x10ef57f0 ?Add@?$TArray@UTRecord@TTextTable@localization@@@@QAEHABUTRecord@TTextTable@localization@@@Z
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
// FUNCTION: SHH 0x10ef6820 ??1?$TArray@D@@UAE@XZ
// FUNCTION: SHH 0x10ef6910 ?OnHeapSwitch@?$TArray@D@@UAEXXZ
// FUNCTION: SHH 0x10ef6950 ?OnHeapReset@?$TArray@D@@UAEXXZ
// FUNCTION: SHH 0x10ef6a00 ?SetLength@?$TArray@D@@QAEXHABD@Z
// FUNCTION: SHH 0x10ef6af0 ?Add@?$TArray@D@@QAEHABD@Z
// FUNCTION: SHH 0x10ef6c20 ??_E?$TArray@UTRecord@TTextTable@localization@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6c60 ??_E?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6ca0 ??_G?$TArray@PAUTTextTable@localization@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6ce0 ??_G?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6d20 ??_G?$TArray@D@@UAEPAXI@Z
// FUNCTION: SHH 0x10ef6d60 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QAEAAUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef6e50 ?At@?$TArray@UTRecord@TTextTable@localization@@@@QBEABUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef6f40 ?Erase@?$TArray@UTRecord@TTextTable@localization@@@@QAEXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef7040 ?Expand@?$TArray@UTRecord@TTextTable@localization@@@@AAEXH@Z
// FUNCTION: SHH 0x10ef70e0 ?Allocate@?$TArray@UTRecord@TTextTable@localization@@@@CAPAUTRecord@TTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef7130 ?MoveToNewBuffer@?$TArray@UTRecord@TTextTable@localization@@@@AAEXXZ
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
// FUNCTION: SHH 0x10ef8040 ?Erase@?$TArray@D@@QAEXPAD0@Z
// FUNCTION: SHH 0x10ef8110 ?Expand@?$TArray@D@@AAEXH@Z
// FUNCTION: SHH 0x10ef81b0 ?MoveToNewBuffer@?$TArray@D@@AAEXXZ
// FUNCTION: SHH 0x10ef8260 ??$_Sort@PAUTRecord@TTextTable@localization@@H@std@@YAXPAUTRecord@TTextTable@localization@@0H@Z
// FUNCTION: SHH 0x10ef83d0 ?SetAllocLength@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef8580 ?Allocate@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef85d0 ?SetAllocLength@?$TArray@PAUTTextTable@localization@@@@QAEXH@Z
// FUNCTION: SHH 0x10ef8780 ?Allocate@?$TArray@PAUTTextTable@localization@@@@CAPAPAUTTextTable@localization@@H@Z
// FUNCTION: SHH 0x10ef87d0 ?Erase@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef88c0 ?Allocate@?$TArray@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@@CAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@Z
// FUNCTION: SHH 0x10ef8910 ??$Move@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@opt@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10ef89d0 ?SetAllocLength@?$TArray@D@@QAEXH@Z
// FUNCTION: SHH 0x10ef8b70 ?Allocate@?$TArray@D@@CAPADH@Z
// FUNCTION: SHH 0x10ef8bc0 ??$_Sort@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@H@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0H@Z
// FUNCTION: SHH 0x10ef8d10 ??$_Lower_bound@PBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@H@std@@YAPBUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PBU1234@0ABU1234@PAH@Z
// FUNCTION: SHH 0x10ef8e80 ??$_Unguarded_partition@PAUTRecord@TTextTable@localization@@@std@@YA?AU?$pair@PAUTRecord@TTextTable@localization@@PAU123@@0@PAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef9760 ??4TRecord@TTextTable@localization@@QAEAAU012@ABU012@@Z
// FUNCTION: SHH 0x10ef97b0 ??$make_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef9910 ?Erase@?$TArray@PAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@@@QAEXPAPAUTNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef99f0 ?Erase@?$TArray@PAUTTextTable@localization@@@@QAEXPAPAUTTextTable@localization@@0@Z
// FUNCTION: SHH 0x10ef9ad0 ??$_Unguarded_partition@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YA?AU?$pair@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10ef9f10 ??$make_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efa050 ??$_Median@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH 0x10efa170 ??$_Sort_heap@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10efa1f0 ??$_Insertion_sort1@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH 0x10efa3a0 ??Mlocalization@@YA_NABUTRecord@TTextTable@0@0@Z
// FUNCTION: SHH 0x10efa400 ??$_Median@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efa510 ??$_Sort_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efa580 ??$_Insertion_sort1@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efa850 ??$_Med3@PAUTRecord@TTextTable@localization@@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH 0x10efa9b0 ??$swap@UTRecord@TTextTable@localization@@@std@@YAXAAUTRecord@TTextTable@localization@@0@Z
// FUNCTION: SHH 0x10efaa80 ??$_Adjust_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z
// FUNCTION: SHH 0x10efac40 ??$unchecked_copy_backward@PAUTRecord@TTextTable@localization@@PAU123@@stdext@@YAPAUTRecord@TTextTable@localization@@PAU123@00@Z
// FUNCTION: SHH 0x10efaca0 ??$_Med3@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efad40 ??$swap@UTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@@std@@YAXAAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@0@Z
// FUNCTION: SHH 0x10efadf0 ??$_Adjust_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// FUNCTION: SHH 0x10efb020 ??$_Push_heap@PAUTRecord@TTextTable@localization@@HU123@@std@@YAXPAUTRecord@TTextTable@localization@@HHU123@@Z
// FUNCTION: SHH 0x10efb150 ??$_Pop_heap_0@PAUTRecord@TTextTable@localization@@U123@@std@@YAXPAUTRecord@TTextTable@localization@@00@Z
// FUNCTION: SHH 0x10efb2c0 ??$_Copy_backward_opt@PAUTRecord@TTextTable@localization@@PAU123@@std@@YAPAUTRecord@TTextTable@localization@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH 0x10efb370 ??$_Push_heap@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HU1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@HHU1234@@Z
// FUNCTION: SHH 0x10efb510 ??$_Pop_heap_0@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@U1234@@std@@YAXPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@00@Z
// FUNCTION: SHH 0x10efb650 ??$_Copy_backward_opt@PAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@@std@@YAPAUTEntry@TNameTable@TStringTable_Implementation@?A0x04dfec78@@PAU1234@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
