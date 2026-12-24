#include "TSaxParser.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdTextReader.h"
#include <exception>

























TSaxParser* TSaxParser::s_pDefaultParser;
int TSaxParser::s_numParserAllocs = 0;




// Starts without an event handler.
TSaxParser::TSaxParser() : m_pEventHandler(0) // FUNCTION: SHH 0x10cc8c60
{
}



// Nothing to release. The event handler belongs to the caller.
TSaxParser::~TSaxParser() // FUNCTION: SHH 0x10cc8c90
{
}



// Sets the object that receives the contents of the document while it is parsed.
void TSaxParser::Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler) // FUNCTION: SHH 0x10cc8cb0
{


	m_pEventHandler = pEventHandler;
	bool bSuccess = SetParserParameters();
	ASSERTMSG(bSuccess, "TSaxParser: SetParserParameters failed on Set_EventHandler call");
}


// Tells the event handler that the document starts. Returns false to stop the parsing, also when there is no
// handler.
bool TSaxParser::Send_StartDocumentEvent() // FUNCTION: SHH 0x10cc8d70
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartDocument();
	return false;
}



// Tells the event handler that the document has ended. Returns false if there is no handler.
bool TSaxParser::Send_EndDocumentEvent() // FUNCTION: SHH 0x10cc8da0
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndDocument();
	return false;
}



// Gives the event handler a new element with its attributes. Returns false to stop the parsing.
bool TSaxParser::Send_StartElementEvent(const TSaxNode& node) // FUNCTION: SHH 0x10cc8dd0
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartElement(node);
	return false;
}



// Tells the event handler that an element has ended. Returns false to stop the parsing.
bool TSaxParser::Send_EndElementEvent(const TString& nodeName) // FUNCTION: SHH 0x10cc8e10
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndElement(nodeName);
	return false;
}



// Gives the event handler a piece of text. Returns false to stop the parsing.
bool TSaxParser::Send_StringEvent(const TString& stringLiteral) // FUNCTION: SHH 0x10cc8e50
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StringLiteral(stringLiteral);
	return false;
}



// Gives the event handler an error message. Returns false only if there is no handler.
bool TSaxParser::Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cc8e90
{
	if (m_pEventHandler)
	{
		m_pEventHandler->Event_Error(errorCode, errorString);
		return true;
	}
	return false;
}




// Parses the text that a text reader has loaded.
bool TSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader) // FUNCTION: SHH 0x10cc8ed0
{
	return Parse(pEventHandler, pDataReader->pBuffer, pDataReader->nBuffer);
}


// Creates an XML parser, to be deleted with DestroyParser(). The type is ignored: the result is always the
// engine's built-in parser, not Parsifal.
TSaxParserInterface* TSaxParser::CreateParser(SAX_PARSER_TYPES type) // FUNCTION: SHH 0x10cc8f00
{
	ASSERTMSG(type == SAX_PARSIFAL, "TSaxParser: Unknown parser type requested");



























	return xml::CreateSaxParser();
}


// Deletes a parser made by CreateParser().
void TSaxParser::DestroyParser(TSaxParserInterface* pParser) // FUNCTION: SHH 0x10cc8fa0
{

	xml::DestroySaxParser(pParser);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cc9090 ??_GTSaxParser@@MAEPAXI@Z
