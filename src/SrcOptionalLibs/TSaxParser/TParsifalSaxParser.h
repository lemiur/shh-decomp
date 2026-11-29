#ifndef TPARSIFALSAXPARSER_H
#define TPARSIFALSAXPARSER_H

#include "TSaxParser.h"

struct tagXMLVECTOR;
struct tagXMLPARSER;

struct TParsifalSaxParser : public TSaxParser
{
private:
	static int Parsifal_StartDocument(void* pUserData);
	static int Parsifal_EndDocument(void* pUserData);
	static int Parsifal_StartElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName, tagXMLVECTOR* atts);
	static int Parsifal_EndElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName);
	static int Parsifal_CharactersHandler(void* pUserData, const char* pChars, int cbSize);
	static void Parsifal_ErrorHandler(tagXMLPARSER* parser);

	tagXMLPARSER* m_pParsifalParser;
	bool m_bParserRequiresReset;

	struct TCharBuffer
	{
	private:
		const char* m_pBuffer;
		int m_bufferSize;
		int m_currentBufIndex;

	public:
		TCharBuffer(const char* pBuffer, int bufSize);
		int WriteToBuffer(unsigned char* buf, int cBytes);
	};

	static int Parsifal_CharBufferHandler(unsigned char* buf, int cBytes, int* cBytesActual, void* pInputData);
	TParsifalSaxParser();
	virtual ~TParsifalSaxParser();
	virtual bool Init();
	bool FreeParser();
	virtual bool SetParserParameters();
	virtual bool Parse(TSaxXMLHandlerInterface* pEventHandler, const char* pDataBuffer, int nDataBufferSize);
};

#endif
