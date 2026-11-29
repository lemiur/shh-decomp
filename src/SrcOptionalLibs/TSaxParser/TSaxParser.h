#ifndef TSAXPARSER_H
#define TSAXPARSER_H

#include "../../Slayer/Standard/TSaxXMLHandlerInterface.h"

struct TSaxParser : public TSaxParserInterface
{
private:
	static TSaxParser* s_pDefaultParser;
	static int s_numParserAllocs;

protected:
	TSaxParser();
	virtual ~TSaxParser();

	TSaxXMLHandlerInterface* m_pEventHandler;

	bool Send_StartDocumentEvent();
	bool Send_EndDocumentEvent();
	bool Send_StartElementEvent(const TSaxNode& node);
	bool Send_EndElementEvent(const TString& nodeName);
	bool Send_StringEvent(const TString& stringLiteral);
	bool Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString);

	virtual bool Init() = 0;
	virtual bool SetParserParameters() = 0;
	virtual void Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler);

public:
	virtual bool Parse(TSaxXMLHandlerInterface* pEventHandler, const char* pDataBuffer, int nDataBufferSize) = 0;
	virtual bool Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader);
	static TSaxParserInterface* CreateParser(SAX_PARSER_TYPES type);
	static void DestroyParser(TSaxParserInterface* pParser);
};

#endif
