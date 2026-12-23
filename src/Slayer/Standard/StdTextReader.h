#ifndef STDTEXTREADER_H
#define STDTEXTREADER_H
#include <exception>
#include "StdDynArray.h"
#include "StdString.h"

struct TArchive;
struct TFileName;
// Settings for TTextReader: which characters separate, quote or comment, and which of them it returns.
struct TTextReaderParams
{

	bool bIsXML;
	TString strSeparators;
	TString strWhitespace;
	TString strDelimiters;
	TString strCommentors;
	bool bReturnSeparators;
	bool bReturnDelimiters;
	bool bConvertToLowerCase;
	bool bReturnBlankEntries;
	bool bIgnoreEmptyLines;
	bool bLeaveNewLinesInBuffer;
	TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors);

	virtual ~TTextReaderParams();
	const char* GetSeparators() const;
	bool IsSeparator(char cChar) const;
	bool IsWhitespace(char cChar) const;
	bool IsDelimiter(char cChar) const;
	bool IsCommentor(char cChar) const;
	TString strFullSet;

};
// Splits a text into lines and each line into strings, as set up in TTextReaderParams.
struct TTextReader
{

	struct TTextLine
	{
		unsigned int indexFirstString;
		unsigned int indexStringCount;
		TTextLine();
	};
	unsigned int nLines;
	TTextReader::TTextLine* dLine;
	unsigned int nStrings;
	unsigned int* dIndexArray;
	unsigned int nBuffer;
	char* pBuffer;
	bool m_bInitialized;
	TArray<TString> m_dErrors;
	TTextReader();
	TTextReader(const TFileName& strFilename, const TTextReaderParams& aParams);
	TTextReader(TArchive& archive, unsigned int length, const TTextReaderParams& aParams);
	TTextReader(const char* pszBuffer, unsigned int nBytes, const TTextReaderParams& aParams);

	virtual ~TTextReader();
	const char* GetString(unsigned int nIndex) const;
	const char* GetLineString(unsigned int nLine, unsigned int nString) const;
	void Dump(const TFileName& pfnFileOut) const;
	int GetLineStringCount(unsigned int nLine);
	static TTextReader s_NullReader;
protected:
	void Zero();
	bool Init(const char* pszBuffer, unsigned int nBytes);
	void UnInit();
	bool MainSearch(const char*& pszCurrentPos);
	void DelimiterSearch(char cDelimiter, const char*& pszCurrentPos);
	void NewLine();
	void AddString(const char* pszNewString, unsigned int nBytes);
	void AddError(const TString& strError);
	char* m_pTempBuffer;
	char* m_pTempAddPoint;
	const TTextReaderParams* m_pParams;
	TArray<unsigned int>* m_pIndexArray;
	TArray<TTextReader::TTextLine>* m_pTextLineArray;
	bool m_bLastCharacterAPureSeparator;


};
// Returns every character that ends a word: separators, delimiters, whitespace, comment signs, line ends.
inline const char* TTextReaderParams::GetSeparators() const // FUNCTION: SHH 0x100bc080
{
	return strFullSet.GetBufPtr();
}
// Returns true for every character from GetSeparators() and for the end of the text.
inline bool TTextReaderParams::IsSeparator(char cChar) const // FUNCTION: SHH 0x100bc090
{
	if (!cChar)
		return true;
	return StrChr(strFullSet.GetBufPtr(), cChar) != 0;
}
// Returns true for characters that separate words but are never returned themselves.
inline bool TTextReaderParams::IsWhitespace(char cChar) const // FUNCTION: SHH 0x100bc0c0
{
	if (!cChar)
		return false;
	return StrChr(strWhitespace.GetBufPtr(), cChar) != 0;
}
// Returns true for quote characters: the text between two of them is one string.
inline bool TTextReaderParams::IsDelimiter(char cChar) const // FUNCTION: SHH 0x100bc0f0
{
	if (!cChar)
		return false;
	return StrChr(strDelimiters.GetBufPtr(), cChar) != 0;
}
// Returns true for characters that start a comment, which runs to the end of the line.
inline bool TTextReaderParams::IsCommentor(char cChar) const // FUNCTION: SHH 0x100bc120
{
	if (!cChar)
		return false;
	return StrChr(strCommentors.GetBufPtr(), cChar) != 0;
}
// Starts empty, without lines or strings.
inline TTextReader::TTextReader() // FUNCTION: SHH 0x100bd040
{
	Zero();
}

// The XML loaders read text with these settings: TXMLDataLoader::ResourceSerialize and
// TXMLPropertyArchiveHandler::XML_DeserializeText both build one.
struct TXMLTextReaderParams : public TTextReaderParams
{
	TXMLTextReaderParams()
		: TTextReaderParams("", "", "", "#")
	{
		bIsXML = true;
		bLeaveNewLinesInBuffer = true;
	}
};

#endif
