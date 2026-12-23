#include "TSaxParser.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdTextReader.h"
#include <exception>

























TSaxParser* TSaxParser::s_pDefaultParser;
int TSaxParser::s_numParserAllocs = 0;





TSaxParser::TSaxParser() : m_pEventHandler(0) // FUNCTION: SHH 0x10cc8c60
{
}




TSaxParser::~TSaxParser() // FUNCTION: SHH 0x10cc8c90
{
}




void TSaxParser::Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler) // FUNCTION: SHH 0x10cc8cb0
{


	m_pEventHandler = pEventHandler;
	bool bSuccess = SetParserParameters();
	ASSERTMSG(bSuccess, "TSaxParser: SetParserParameters failed on Set_EventHandler call");
}




bool TSaxParser::Send_StartDocumentEvent() // FUNCTION: SHH 0x10cc8d70
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartDocument();
	return false;
}




bool TSaxParser::Send_EndDocumentEvent() // FUNCTION: SHH 0x10cc8da0
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndDocument();
	return false;
}




bool TSaxParser::Send_StartElementEvent(const TSaxNode& node) // FUNCTION: SHH 0x10cc8dd0
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartElement(node);
	return false;
}




bool TSaxParser::Send_EndElementEvent(const TString& nodeName) // FUNCTION: SHH 0x10cc8e10
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndElement(nodeName);
	return false;
}




bool TSaxParser::Send_StringEvent(const TString& stringLiteral) // FUNCTION: SHH 0x10cc8e50
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StringLiteral(stringLiteral);
	return false;
}




bool TSaxParser::Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cc8e90
{
	if (m_pEventHandler)
	{
		m_pEventHandler->Event_Error(errorCode, errorString);
		return true;
	}
	return false;
}





bool TSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader) // FUNCTION: SHH 0x10cc8ed0
{
	return Parse(pEventHandler, pDataReader->pBuffer, pDataReader->nBuffer);
}




TSaxParserInterface* TSaxParser::CreateParser(SAX_PARSER_TYPES type) // FUNCTION: SHH 0x10cc8f00
{
	ASSERTMSG(type == SAX_PARSIFAL, "TSaxParser: Unknown parser type requested");



























	return xml::CreateSaxParser();
}



void TSaxParser::DestroyParser(TSaxParserInterface* pParser) // FUNCTION: SHH 0x10cc8fa0
{

	xml::DestroySaxParser(pParser);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cc9090 ??_GTSaxParser@@MAEPAXI@Z
