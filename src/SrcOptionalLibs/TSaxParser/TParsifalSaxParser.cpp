#include "TParsifalSaxParser.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/TSaxNode.h"
#include "../../Slayer/Standard/TXMLAttribute.h"
#include <windows.h>
#define XMLCH_DEFINED
typedef char XMLCH;
#include "../../3rdparty/parsifallib/src/parsifal.h"






















TParsifalSaxParser::TParsifalSaxParser() : m_pParsifalParser(0), m_bParserRequiresReset(true) // FUNCTION: SHH 0x10f6bcc0
{
}




TParsifalSaxParser::~TParsifalSaxParser() // FUNCTION: SHH 0x10f6bcf0
{
	FreeParser();
}




bool TParsifalSaxParser::Init() // STUB: SHH 0x10f6bd50 // The vendored Parsifal errorHandler is at +0xFC, while the PC parser writes it at +0xEC.
{
	if (!m_pParsifalParser)
	{

		if (!XMLParser_Create(&m_pParsifalParser))
		{
			ASSERTMSG(FALSE, "TParsifalSaxParser: Parsifal parser creation failed");
			return false;
		}
		else
		{

			m_pParsifalParser->startDocumentHandler = Parsifal_StartDocument;
			m_pParsifalParser->endDocumentHandler = Parsifal_EndDocument;
			m_pParsifalParser->startElementHandler = Parsifal_StartElementHandler;
			m_pParsifalParser->endElementHandler = Parsifal_EndElementHandler;
			m_pParsifalParser->charactersHandler = Parsifal_CharactersHandler;
			m_pParsifalParser->errorHandler = Parsifal_ErrorHandler;
			m_pParsifalParser->UserData = this;
			m_bParserRequiresReset = false;
		}
	}
	return true;
}






bool TParsifalSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, const char* pDataBuffer, int nDataBufferSize) // FUNCTION: SHH 0x10f6be90
{

	if (m_bParserRequiresReset)
	{
		if (!FreeParser())
			return false;

		if (!Init())
			return false;
	}

	ASSERTMSG(pDataBuffer != NULL, "Data to be parsed is NULL");
	ASSERTMSG(pEventHandler != NULL, "Event handler for parser is NULL");


	if (m_pParsifalParser && nDataBufferSize > 0)
	{
		Set_EventHandler(pEventHandler);
		TCharBuffer inputWrapper(pDataBuffer, nDataBufferSize);
		void* pInputData = &inputWrapper;

		if (XMLParser_Parse(m_pParsifalParser, Parsifal_CharBufferHandler, pInputData, 0))
			return true;
		else
			return false;
	}
	// statement
	return false;
}



bool TParsifalSaxParser::FreeParser() // FUNCTION: SHH 0x10f6c030
{

	if (m_pParsifalParser)
	{
		XMLParser_Free(m_pParsifalParser);
		m_pParsifalParser = 0;
		m_bParserRequiresReset = true;
	}

	return true;
}






bool TParsifalSaxParser::SetParserParameters() // FUNCTION: SHH 0x10f6c070
{
	if (m_pParsifalParser)
		return true;
	return false;
}





int TParsifalSaxParser::Parsifal_StartDocument(void* pUserData) // FUNCTION: SHH 0x10f6c090
{
	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);
	return pParser->Send_StartDocumentEvent() ? XML_OK : XML_ABORT;
}





int TParsifalSaxParser::Parsifal_EndDocument(void* pUserData) // FUNCTION: SHH 0x10f6c0b0
{
	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);
	return pParser->Send_EndDocumentEvent() ? XML_OK : XML_ABORT;
}





int TParsifalSaxParser::Parsifal_StartElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName, tagXMLVECTOR* atts) // STUB: SHH 0x10f6c0d0 // The attribute and SAX continuation temporaries occupy different PC exception-frame slots.
{



	TParsifalSaxParser* parser = static_cast<TParsifalSaxParser*>(pUserData);
	TXMLLeafData nodeData(pQName);
	if (*pUri)
	{
		nodeData.m_namespaceURI = pUri;
		nodeData.m_localName = pLocalName;
	}


	TSaxNameAttribMap nodeMap;
	if (atts->length > 0)
	{
		static TArray<TXMLAttribute> attrList;
		attrList.Clear();
		attrList.Reserve(atts->length);


		for (int i = 0; i < atts->length; i++)
		{

			XMLRUNTIMEATT* pAttr = static_cast<XMLRUNTIMEATT*>(XMLVector_Get(atts, i));

			TXMLAttribute attr(pAttr->qname, pAttr->value);
			if (*pAttr->uri)
			{
				attr.m_namespaceURI = pAttr->uri;
				attr.m_localName = pAttr->localName;
			}

			int attributeIndex = attrList.Add(attr);
		}

		nodeMap.m_dataMap = &attrList;
	}


	TSaxNode currentNode(&nodeData, &nodeMap);


	bool accepted = parser->Send_StartElementEvent(currentNode);

	return accepted ? XML_OK : XML_ABORT;
}





int TParsifalSaxParser::Parsifal_EndElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName) // FUNCTION: SHH 0x10f6c250
{



	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);
	TString strQName(const_cast<char*>(pQName));
	return pParser->Send_EndElementEvent(strQName) ? XML_OK : XML_ABORT;
}




int TParsifalSaxParser::Parsifal_CharactersHandler(void* pUserData, const char* pChars, int cbSize) // FUNCTION: SHH 0x10f6c2d0
{



	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);
	if (cbSize > 0)
	{
		TString strChars(cbSize, pChars);
		return pParser->Send_StringEvent(strChars) ? XML_OK : XML_ABORT;
	}
	return XML_OK;
}




void TParsifalSaxParser::Parsifal_ErrorHandler(tagXMLPARSER* parser) // FUNCTION: SHH 0x10f6c350
{



	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(parser->UserData);
	TString strErrorString(parser->ErrorString);
	pParser->Send_ErrorEvent(TSaxXMLHandlerInterface::SAX_ERROR_OTHER, strErrorString);
	pParser->m_bParserRequiresReset = true;
}





int TParsifalSaxParser::Parsifal_CharBufferHandler(unsigned char* buf, int cBytes, int* cBytesActual, void* pInputData) // FUNCTION: SHH 0x10f6c3d0
{
	TCharBuffer* pBuffer = static_cast<TCharBuffer*>(pInputData);
	*cBytesActual = pBuffer->WriteToBuffer(buf, cBytes);
	return *cBytesActual < cBytes;
}









TParsifalSaxParser::TCharBuffer::TCharBuffer(const char* pBuffer, int bufSize) : m_pBuffer(pBuffer), m_bufferSize(bufSize), m_currentBufIndex(0) // FUNCTION: SHH 0x10f6c410
{
}







int TParsifalSaxParser::TCharBuffer::WriteToBuffer(unsigned char* buf, int cBytes) // FUNCTION: SHH 0x10f6c440
{
	int endIndex = cBytes + m_currentBufIndex;
	const char* pSource = m_pBuffer + m_currentBufIndex;
	if (endIndex < m_bufferSize)
	{
		MemCpy(buf, pSource, cBytes);
		m_currentBufIndex = endIndex;
		return cBytes;
	}
	else
	{
		int remaining = m_bufferSize - m_currentBufIndex;
		MemCpy(buf, pSource, remaining);

		endIndex = m_bufferSize;
		m_currentBufIndex = endIndex;
		return remaining;
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10f6c6e0 ??_ETParsifalSaxParser@@EAEPAXI@Z
// FUNCTION: SHH 0x10f6c720 ??0?$TArray@UTXMLAttribute@@@@QAE@XZ
// FUNCTION: SHH 0x10f6c7a0 ?Clear@?$TArray@UTXMLAttribute@@@@QAEXXZ
