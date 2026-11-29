#ifndef STDTEXTREADER_H
#define STDTEXTREADER_H

#include "StdDynArray.h"
#include "StdString.h"

struct TArchive;
struct TFileName;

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

#endif
