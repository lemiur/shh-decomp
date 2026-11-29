#ifndef TSAXXMLHANDLERINTERFACE_H
#define TSAXXMLHANDLERINTERFACE_H

struct TSaxNode;
struct TString;

struct TSaxXMLHandlerInterface
{
	enum ErrorCodes
	{
		SAX_ERROR_MEMORY_ALLOCATION,
		SAX_ERROR_READER_FATAL,
		SAX_ERROR_INVALID_TOKEN,
		SAX_ERROR_INVALID_NAME,
		SAX_ERROR_INVALID_ENDTAG,
		SAX_ERROR_OTHER
	};

	TSaxXMLHandlerInterface() {}
	virtual ~TSaxXMLHandlerInterface() {} // FUNCTION: SHH 0x10cb2860
	virtual bool Event_StartDocument() = 0;
	virtual bool Event_EndDocument() = 0;
	virtual bool Event_StartElement(const TSaxNode&) = 0;
	virtual bool Event_EndElement(const TString&) = 0;
	virtual bool Event_StringLiteral(const TString&) = 0;
	virtual void Event_Error(ErrorCodes errorCode, const TString& errorString) {} // FUNCTION: SHH 0x10cb2880
};

struct TTextReader;

struct TSaxParserInterface
{
	virtual ~TSaxParserInterface() {}
	virtual bool Parse(TSaxXMLHandlerInterface* pEventHandler, const char* pDataBuffer, int nDataBufferSize) = 0;
	virtual bool Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader) = 0;
};

enum SAX_PARSER_TYPES
{
	SAX_PARSIFAL
};

namespace xml
{
	TSaxParserInterface* CreateSaxParser();
	void DestroySaxParser(TSaxParserInterface* pParser);
}

#endif
