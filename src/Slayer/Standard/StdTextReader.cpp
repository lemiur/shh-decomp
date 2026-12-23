// flags: /O2 /Ob2
#include "StdTextReader.h"
#include "StdFile.h"
#include "StdFileName.h"
#include <string.h>
// Returns the first position that holds one of the given characters, or the end of the text.
const char* FindNextOf(const char* pszData, const char* pszSearchFor) // FUNCTION: SHH 0x100bc150
{
	const unsigned int nSearch = strlen(pszSearchFor) + 1;
	for (;; ++pszData)
	{
		for (unsigned int i = 0; i < nSearch; ++i)
		{
			if (*pszData == pszSearchFor[i])
				return pszData;
		}
	}
}









// GLOBAL: SHH 0x118e2200
TTextReader TTextReader::s_NullReader;
#include "StdDynArray.hpp"
TTextReaderParams::TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors) // FUNCTION: SHH 0x100bc1b0
{
	bIsXML = false;
	bReturnSeparators = true;
	bReturnDelimiters = true;
	bConvertToLowerCase = false;
	bReturnBlankEntries = false;
	bIgnoreEmptyLines = false;
	bLeaveNewLinesInBuffer = false;

	strSeparators.SetSimple(pszSeparators);
	strDelimiters.SetSimple(pszDelimiters);
	strWhitespace.SetSimple(pszWhitespace);
	strCommentors.SetSimple(pszCommentors);

	strFullSet = strSeparators + strDelimiters + strWhitespace + strCommentors + TString("\n\r");
}
// Nothing to release beyond the members.
TTextReaderParams::~TTextReaderParams() // FUNCTION: SHH 0x100bc3a0
{
}




// Starts as a line without any strings.
TTextReader::TTextLine::TTextLine() // FUNCTION: SHH 0x100bc440
{
	indexFirstString = 0;
	indexStringCount = 0;
}

// Reads a whole file and splits it into lines and strings. If the file is missing or empty, the reader stays
// empty and m_dErrors says why.
TTextReader::TTextReader(const TFileName& strFilename, const TTextReaderParams& aParams) // FUNCTION: SHH 0x100bdc60
{
	Zero();
	m_pParams = &aParams;
	const TStdFileHandle* pFile = StdFile::Open(ReadAccess, strFilename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(pFile) == 0)
	{
		unsigned int length = StdFile::Length(pFile);
		char* pData = new char[length + 1];
		StdFile::Serialize(pFile, length, pData);
		if (length > 0 && StdFile::GetError(pFile) == 0)
		{
			pData[length] = '\0';
			Init(pData, length);
		}
		else
			AddError(TString((char*)"File '%s' is empty or cannot be read.", strFilename.ErrorPath()));
		delete[] pData;
		StdFile::Close(pFile);
	}
	else
		AddError(TString((char*)"File '%s' could not be opened.", strFilename.ErrorPath()));
	m_pParams = 0;
}





















// Reads length bytes from an archive and splits them into lines and strings.
TTextReader::TTextReader(TArchive& archive, unsigned int length, const TTextReaderParams& aParams) // FUNCTION: SHH 0x100bde50
{
	Zero();
	m_pParams = &aParams;
	char* pData = new char[length + 1];
	archive.Serialize(pData, length);
	pData[length] = '\0';
	Init(pData, length);
	delete[] pData;
	m_pParams = 0;
}
















// Splits a text that is already in memory. The text must end with a 0; nBytes only sets the size of the work
// buffer.
TTextReader::TTextReader(const char* pszBuffer, unsigned int nBytes, const TTextReaderParams& aParams) // FUNCTION: SHH 0x100bdf60
{
	Zero();
	m_pParams = &aParams;
	Init(pszBuffer, nBytes);
	m_pParams = 0;
}





// Frees the lines and strings.
TTextReader::~TTextReader() // FUNCTION: SHH 0x100bd260
{
	UnInit();
}
// Frees the lines and strings and leaves the reader empty.
void TTextReader::UnInit() // FUNCTION: SHH 0x100bd0f0
{
	if (dLine)
		delete[] dLine;
	if (dIndexArray)
		delete[] dIndexArray;
	if (pBuffer)
		delete[] pBuffer;
	Zero();
}



// Puts all members into the empty state without freeing the buffers they point to.
void TTextReader::Zero() // FUNCTION: SHH 0x100bcf80
{
	nLines = 0;
	dLine = 0;
	nStrings = 0;
	dIndexArray = 0;
	nBuffer = 0;
	pBuffer = 0;
	m_bInitialized = false;
	m_dErrors.Clear();
	m_pTempBuffer = 0;
	m_pTempAddPoint = 0;
	m_pParams = 0;
	m_pIndexArray = 0;
	m_pTextLineArray = 0;
}

// Splits the text and copies the lines and strings into arrays of the right size. False if there were errors.
bool TTextReader::Init(const char* pszBuffer, unsigned int nBytes) // FUNCTION: SHH 0x100bd8b0
{
	delete pBuffer; // The original releases the previous buffer with scalar delete.
	pBuffer = 0;

	m_pTempBuffer = new char[nBytes * 2];
	m_pTempAddPoint = m_pTempBuffer;
	m_pIndexArray = new TArray<unsigned int>;
	m_pTextLineArray = new TArray<TTextLine>;

	TTextLine dummy;
	m_pTextLineArray->Add(dummy);
	m_bLastCharacterAPureSeparator = true;
	const char* pszCurrentPos = pszBuffer;

	if (m_pParams && m_pParams->bIsXML)
		AddString(pszBuffer, StrLen(pszBuffer));
	else
		while (MainSearch(pszCurrentPos))
		{
		}

	nBuffer = m_pTempAddPoint - m_pTempBuffer;
	pBuffer = new char[nBuffer];
	dIndexArray = new unsigned int[m_pIndexArray->Length()];
	dLine = new TTextLine[m_pTextLineArray->Length()];

	nStrings = m_pIndexArray->Length();
	unsigned int index = 0;
	for (unsigned int i = 0; i < nStrings; ++i)
	{
		unsigned int offset = (*m_pIndexArray)[i];
		strcpy(pBuffer + index, m_pTempBuffer + offset);
		dIndexArray[i] = index;
		index += strlen(m_pTempBuffer + offset) + 1;
		if (m_pParams->bLeaveNewLinesInBuffer)
			pBuffer[index - 1] = ' ';
	}

	nLines = m_pTextLineArray->Length();
	unsigned int nLinesCopied = 0;
	for (unsigned int i = 0; i < nLines; ++i)
	{
		const TTextLine& line = (*m_pTextLineArray)[i];
		if (!m_pParams->bIgnoreEmptyLines || (*m_pTextLineArray)[i].indexStringCount)
		{
			MemCpy(&dLine[nLinesCopied], &line, sizeof(TTextLine));
			++nLinesCopied;
		}
	}
	nLines = nLinesCopied;

	delete m_pTextLineArray;
	m_pTextLineArray = 0;
	delete m_pIndexArray;
	m_pIndexArray = 0;
	delete[] m_pTempBuffer;
	m_pTempBuffer = 0;
	m_bInitialized = true;
	return m_dErrors.Length() == 0;
}



































// Takes the next piece from the text: a line end, a separator, a comment (which is skipped), a quoted string or
// a word. Moves the position behind it and returns false at the end of the text.
bool TTextReader::MainSearch(const char*& pszCurrentPos) // FUNCTION: SHH 0x100bd640
{
	bool bContinue = true;
	char cCurrent = *pszCurrentPos;
	if (!cCurrent)
		bContinue = false;
	else if (cCurrent == '\n' || cCurrent == '\r')
	{
		NewLine();
		++pszCurrentPos;
		if ((cCurrent == '\n' && *pszCurrentPos == '\r') || (cCurrent == '\r' && *pszCurrentPos == '\n'))
			++pszCurrentPos;
		m_bLastCharacterAPureSeparator = true;
	}
	else if (m_pParams->IsSeparator(cCurrent))
	{
		if (m_pParams->IsWhitespace(cCurrent))
			++pszCurrentPos;
		else if (m_pParams->IsCommentor(cCurrent))
		{
			pszCurrentPos = FindNextOf(pszCurrentPos, "\n\r");
			m_bLastCharacterAPureSeparator = false;
		}
		else if (m_pParams->IsDelimiter(cCurrent))
		{
			if (m_pParams->bReturnSeparators && m_pParams->bReturnDelimiters)
				AddString(&cCurrent, 1);
			++pszCurrentPos;
			DelimiterSearch(cCurrent, pszCurrentPos);
			m_bLastCharacterAPureSeparator = false;
		}
		else
		{
			m_pParams->IsDelimiter(cCurrent); // R36: Retail repeats the lookup and discards the result.
			if (m_bLastCharacterAPureSeparator && m_pParams->bReturnBlankEntries)
				AddString("", 0);
			if (m_pParams->bReturnSeparators)
				AddString(&cCurrent, 1);
			++pszCurrentPos;
			m_bLastCharacterAPureSeparator = true;
		}
	}
	else
	{
		const char* pszEnd = FindNextOf(pszCurrentPos, m_pParams->GetSeparators());
		if (m_pParams->bLeaveNewLinesInBuffer && (*pszEnd == '\n' || *pszEnd == '\r'))
		{
			++pszEnd;
			if (*pszEnd == '\n' || *pszEnd == '\r')
				++pszEnd;
		}
		AddString(pszCurrentPos, pszEnd - pszCurrentPos);
		pszCurrentPos = pszEnd;
		m_bLastCharacterAPureSeparator = false;
	}
	return bContinue;
}


















































// Adds the text up to the closing delimiter as one string, even if it contains separators. If the line ends
// first, it reports an error and keeps what it has.
void TTextReader::DelimiterSearch(char cDelimiter, const char*& pszCurrentPos) // FUNCTION: SHH 0x100bd500
{
	char pszSearchFor[] = " \n\r";
	pszSearchFor[0] = cDelimiter;
	const char* pszEnd = FindNextOf(pszCurrentPos, pszSearchFor);
	if (*pszEnd != '\n' && *pszEnd != '\r' && *pszEnd)
	{
		AddString(pszCurrentPos, pszEnd - pszCurrentPos);
		pszCurrentPos = pszEnd;
		if (m_pParams->bReturnSeparators && m_pParams->bReturnDelimiters)
			AddString(pszCurrentPos, 1);
		++pszCurrentPos;
	}
	else
	{
		AddError(TString((char*)"Line %d : Delimiter '%c' does not have closing delimiter.", m_pTextLineArray->Length() - 1, cDelimiter));
		AddString(pszCurrentPos, pszEnd - pszCurrentPos);
		pszCurrentPos = pszEnd;
	}
}














// Starts a new line; the strings that follow belong to it.
void TTextReader::NewLine() // FUNCTION: SHH 0x100bd440
{
	TTextLine dummy;
	m_pTextLineArray->Push(dummy);
}

// Adds a string to the current line, in lower case if the settings ask for that.
void TTextReader::AddString(const char* pszNewString, unsigned int nBytes) // FUNCTION: SHH 0x100bd2d0
{
	if (m_pParams->bConvertToLowerCase)
	{
		for (unsigned int i = 0; i < nBytes; ++i)
		{
			char c = pszNewString[i];
			if (c >= 'A' && c <= 'Z')
				c += 'a' - 'A';
			m_pTempAddPoint[i] = c;
		}
	}
	else
		MemCpy(m_pTempAddPoint, pszNewString, nBytes);
	MemCpy(m_pTempAddPoint + nBytes, "\0", 1);






	ASSERT(m_pTempBuffer <= m_pTempAddPoint);
	const unsigned int index = m_pTempAddPoint - m_pTempBuffer;
	m_pIndexArray->Add(index);
	TTextLine& line = m_pTextLineArray->Back();
	if (line.indexStringCount == 0)
		line.indexFirstString = m_pIndexArray->Length() - 1;
	++line.indexStringCount;
	m_pTempAddPoint += nBytes + 1;
}





// Stores an error message with the prefix "TTextReader : ".
void TTextReader::AddError(const TString& strError) // FUNCTION: SHH 0x100bd470
{
	TString str("TTextReader : ");
	str += strError;
	m_dErrors.Push(str);
}
// Returns a string by its position in the whole text. The index must be valid.
const char* TTextReader::GetString(unsigned int nIndex) const // FUNCTION: SHH 0x100bc460
{
	ASSERTMSG(nIndex < nStrings, TString((char*)"TTextReader::GetString being passed an index %d, and this is out of bounds (%d strings)", nIndex, nStrings));
	return pBuffer + dIndexArray[nIndex];
}
// Returns one string of a line, or null if there is no such line or no such string in it.
const char* TTextReader::GetLineString(unsigned int nLine, unsigned int nString) const // FUNCTION: SHH 0x100bc570
{
	const char* pString = 0;
	if (nLine < nLines)
	{
		const TTextLine& line = dLine[nLine];
		if (nString < line.indexStringCount)
			pString = GetString(line.indexFirstString + nString);
	}
	return pString;
}




// Returns the number of strings in a line, or 0 if there is no such line.
int TTextReader::GetLineStringCount(unsigned int nLine) // FUNCTION: SHH 0x100bc5b0
{
	if (nLine >= nLines)
		return 0;
	return dLine[nLine].indexStringCount;
}

// Writes all strings, in quotes, and then the errors to a file. There are no line breaks between them.
void TTextReader::Dump(const TFileName& pfnFileOut) const // FUNCTION: SHH 0x100bc9f0
{
	if (StdFile::Exists(pfnFileOut.GetFilePath(KEEP_EXT), false))
		StdFile::Copy("Dump_Bak.txt", pfnFileOut.GetFilePath(KEEP_EXT), true);

	const TStdFileHandle* pFile = StdFile::Open(CreateAccess, pfnFileOut.GetFilePath(KEEP_EXT), false);
	if (m_bInitialized)
	{
		for (unsigned int i = 0; i < nLines; ++i)
		{
			TString strLine;
			for (unsigned int j = 0; j < dLine[i].indexStringCount; ++j)
				strLine += TString((char*)"\"%s\" ", GetString(dLine[i].indexFirstString + j));
			StdFile::Serialize(pFile, strLine.Length(), const_cast<char*>(strLine.GetBufPtr()));
		}
	}
	else
	{
		TString strError("*** TTextReader not initialized ***\n");
		StdFile::Serialize(pFile, strError.Length(), const_cast<char*>(strError.GetBufPtr()));
	}

	TString strErrors("\n\nErrors:\n");
	StdFile::Serialize(pFile, strErrors.Length(), const_cast<char*>(strErrors.GetBufPtr()));
	for (int i = 0; i < m_dErrors.Length(); ++i)
		StdFile::Serialize(pFile, m_dErrors[i].Length(), const_cast<char*>(m_dErrors[i].GetBufPtr()));
	StdFile::Close(pFile);
}



























// FUNCTION: SHH 0x100bc5d0 ??0?$TArray@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x100bc600 ??0?$TArray@UTTextLine@TTextReader@@@@QAE@XZ
// FUNCTION: SHH 0x100bc630 ?OnHeapSwitch@?$TArray@UTTextLine@TTextReader@@@@UAEXXZ
// FUNCTION: SHH 0x100bc650 ?Length@?$TArray@UTTextLine@TTextReader@@@@QBEHXZ
// FUNCTION: SHH 0x100bc660 ?At@?$TArray@UTString@@@@QBEABUTString@@H@Z
// FUNCTION: SHH 0x100bc720 ?Begin@?$TArray@UTTextLine@TTextReader@@@@QAEPAUTTextLine@TTextReader@@XZ
// FUNCTION: SHH 0x100bc730 ?End@?$TArray@UTTextLine@TTextReader@@@@QAEPAUTTextLine@TTextReader@@XZ
// FUNCTION: SHH 0x100bc740 ?At@?$TArray@UTTextLine@TTextReader@@@@QAEAAUTTextLine@TTextReader@@H@Z
// FUNCTION: SHH 0x100bc800 ?IsPtrType@?$type_utils@UTTextLine@TTextReader@@@@SA_NXZ
// FUNCTION: SHH 0x100bc810 ?IsInGlobalHeap@?$type_utils@UTTextLine@TTextReader@@@@SA_NABUTTextLine@TTextReader@@@Z
// FUNCTION: SHH 0x100bc820 ??$DestroyOpt@PAUTTextLine@TTextReader@@@detail@opt@@YAXPAUTTextLine@TTextReader@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100bc830 ?Allocate@?$TArray@UTTextLine@TTextReader@@@@CAPAUTTextLine@TTextReader@@H@Z
// FUNCTION: SHH 0x100bc860 ??$placement_new@UTTextLine@TTextReader@@U12@@@YAPAUTTextLine@TTextReader@@PAXABU01@@Z
// FUNCTION: SHH 0x100bc880 ??_GTTextReaderParams@@UAEPAXI@Z
// FUNCTION: SHH 0x100bc8b0 ??A?$TArray@UTString@@@@QBEABUTString@@H@Z
// FUNCTION: SHH 0x100bc8c0 ?Back@?$TArray@UTTextLine@TTextReader@@@@QAEAAUTTextLine@TTextReader@@XZ
// FUNCTION: SHH 0x100bc8d0 ??A?$TArray@UTTextLine@TTextReader@@@@QAEAAUTTextLine@TTextReader@@H@Z
// FUNCTION: SHH 0x100bc8e0 ??$Destroy@PAUTTextLine@TTextReader@@@opt@@YAXPAUTTextLine@TTextReader@@0@Z
// FUNCTION: SHH 0x100bc8f0 ?Erase@?$TArray@UTTextLine@TTextReader@@@@QAEXPAUTTextLine@TTextReader@@0@Z
// FUNCTION: SHH 0x100bc970 ??$UninitializedCopyOpt@PAUTTextLine@TTextReader@@PAU12@@detail@opt@@YAXPAUTTextLine@TTextReader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100bc9b0 ??$MoveOpt@PAUTTextLine@TTextReader@@PAU12@@detail@opt@@YAXPAUTTextLine@TTextReader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100bcc80 ??1?$TArray@UTTextLine@TTextReader@@@@UAE@XZ
// FUNCTION: SHH 0x100bcd20 ?OnHeapReset@?$TArray@UTTextLine@TTextReader@@@@UAEXXZ
// FUNCTION: SHH 0x100bcd70 ??_E?$TArray@UTTextLine@TTextReader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100bcda0 ??$UninitializedCopy@PAUTTextLine@TTextReader@@PAU12@@opt@@YAXPAUTTextLine@TTextReader@@00@Z
// FUNCTION: SHH 0x100bcde0 ??$Move@PAUTTextLine@TTextReader@@PAU12@@opt@@YAXPAUTTextLine@TTextReader@@00@Z
// FUNCTION: SHH 0x100bce20 ?MoveToNewBuffer@?$TArray@UTTextLine@TTextReader@@@@AAEXXZ
// FUNCTION: SHH 0x100bce90 ?SetAllocLength@?$TArray@UTTextLine@TTextReader@@@@QAEXH@Z
// FUNCTION: SHH 0x100bcfd0 ?Expand@?$TArray@UTTextLine@TTextReader@@@@AAEXH@Z
// FUNCTION: SHH 0x100bd170 ?Add@?$TArray@UTTextLine@TTextReader@@@@QAEHABUTTextLine@TTextReader@@@Z
// FUNCTION: SHH 0x100bd3f0 ?Push@?$TArray@UTString@@@@QAEXABUTString@@@Z
// FUNCTION: SHH 0x100bd400 ?Push@?$TArray@UTTextLine@TTextReader@@@@QAEXABUTTextLine@TTextReader@@@Z
// FUNCTION: SHH 0x100bd410 ??_GTTextReader@@UAEPAXI@Z
