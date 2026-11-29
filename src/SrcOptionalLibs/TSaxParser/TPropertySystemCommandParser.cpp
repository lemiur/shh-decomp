#include "TPropertySystemCommandParser.h"
#include "TSaxParser.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../Slayer/Standard/StdTextReader.h"
#include "../../Slayer/Standard/TSaxNode.h"
#include <windows.h>











TPropertySystemCommandParser::TPropertySystemXMLParser::TPropertySystemXMLParser(TArray<TPropertyPair>& dProps) : m_dProps(dProps) // FUNCTION: SHH 0x10cc0660
{
}




TPropertySystemCommandParser::TPropertySystemXMLParser::~TPropertySystemXMLParser() // FUNCTION: SHH 0x10cc06f0
{
}




bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StartDocument() // FUNCTION: SHH 0x10cc0770
{
	m_bIgnoreNextElement = true;
	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_EndDocument() // FUNCTION: SHH 0x10cc0790
{
	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StartElement(const TSaxNode& node) // FUNCTION: SHH 0x10cc07a0
{
	if (m_bIgnoreNextElement)
		m_bIgnoreNextElement = false;
	else
	{
		m_currentPair.name = node.GetQualifiedName();
		m_currentPair.value.Empty();
		m_currentElementString.Empty();
	}

	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_EndElement(const TString& qName) // FUNCTION: SHH 0x10cc0800
{
	if (m_currentPair.name == qName)
	{
		m_currentPair.value = m_currentElementString;
		m_dProps.Add(m_currentPair);
	}

	return true;
}



bool TPropertySystemCommandParser::TPropertySystemXMLParser::Event_StringLiteral(const TString& stringLiteral) // FUNCTION: SHH 0x10cc0880
{
	m_currentElementString.Append(stringLiteral);
	return true;
}

void TPropertySystemCommandParser::TPropertySystemXMLParser::Event_Error(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cc08a0
{
	ASSERTMSG(FALSE, errorString);
}




bool TPropertySystemCommandParser::ParseCommandLine(unsigned int argc, const char** argv, TArray<TPropertyPair>& dProps) // STUB: SHH 0x10cc0950 // The retail separator lookup and substring extraction inline different TString temporaries.
{
	for (unsigned int i = 0; i < argc; i++)
	{
		TString thisStr(argv[i]);
		int separator = thisStr.InStr("=");
		if (separator != -1)
		{
			TPropertyPair propPair;
			propPair.name = thisStr.Left(separator);
			propPair.value = thisStr.GetSubStr(separator + 1);
			dProps.Add(propPair);
		}
	}
	return dProps.Length() > 0;
}




bool TPropertySystemCommandParser::ParsePropertyXML(TTextReader* pPropertyText, TArray<TPropertyPair>& dProps) // FUNCTION: SHH 0x10cc0aa0
{
	if (!pPropertyText || !pPropertyText->nBuffer)
		return false;

	TSaxParserInterface* pParser = TSaxParser::CreateParser(SAX_PARSIFAL);
	if (!pParser)
		return false;

	TPropertySystemXMLParser propertyParser(dProps);
	if (!pParser->Parse(&propertyParser, pPropertyText))
		return false;

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cc0c90 ??_ETPropertySystemXMLParser@TPropertySystemCommandParser@@UAEPAXI@Z
// FUNCTION: SHH 0x10cc0cd0 ??1TPropertyPair@@QAE@XZ
// STUB: SHH 0x10cc0d30 ?Add@?$TArray@UTPropertyPair@@@@QAEHABUTPropertyPair@@@Z // The shared TArray::Add stages property construction and copy differently.
// FUNCTION: SHH 0x10cc0f70 ?Expand@?$TArray@UTPropertyPair@@@@AAEXH@Z
// FUNCTION: SHH 0x10cc1010 ?MoveToNewBuffer@?$TArray@UTPropertyPair@@@@AAEXXZ
// STUB: SHH 0x10cc1090 ?SetAllocLength@?$TArray@UTPropertyPair@@@@QAEXH@Z // The shared TArray allocation and buffer-copy sequence differs from retail.
// STUB: SHH 0x10cc1200 ?Allocate@?$TArray@UTPropertyPair@@@@CAPAUTPropertyPair@@H@Z // The shared TArray allocator emits a different allocation expression.
// FUNCTION: SHH 0x10cc1250 ??$UninitializedCopy@PAUTPropertyPair@@PAU1@@opt@@YAXPAUTPropertyPair@@00@Z
// FUNCTION: SHH 0x10cc1330 ?Erase@?$TArray@UTPropertyPair@@@@QAEXPAUTPropertyPair@@0@Z
// FUNCTION: SHH 0x10cc1430 ??$Destroy@PAUTPropertyPair@@@opt@@YAXPAUTPropertyPair@@0@Z
// FUNCTION: SHH 0x10cc14e0 ??$MoveOpt@PAUTPropertyPair@@PAU1@@detail@opt@@YAXPAUTPropertyPair@@00U?$IsPODTag@$0A@@01@@Z
