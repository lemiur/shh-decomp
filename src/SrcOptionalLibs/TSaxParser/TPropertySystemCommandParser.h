#ifndef TPROPERTYSYSTEMCOMMANDPARSER_H
#define TPROPERTYSYSTEMCOMMANDPARSER_H

#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/Standard/TSaxXMLHandlerInterface.h"

struct TPropertyPair
{
	TString name;
	TString value;
};

struct TPropertySystemCommandParser
{
	struct TPropertySystemXMLParser : public TSaxXMLHandlerInterface
	{
	private:
		bool m_bIgnoreNextElement;
		TString m_currentElementString;
		TPropertyPair m_currentPair;

	public:
		TArray<TPropertyPair>& m_dProps;

		TPropertySystemXMLParser(TArray<TPropertyPair>& dProps);
		virtual ~TPropertySystemXMLParser();
		virtual bool Event_StartDocument();
		virtual bool Event_EndDocument();
		virtual bool Event_StartElement(const TSaxNode& node);
		virtual bool Event_EndElement(const TString& qName);
		virtual bool Event_StringLiteral(const TString& stringLiteral);
		virtual void Event_Error(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString);
	};

	static bool ParseCommandLine(unsigned int argc, const char** argv, TArray<TPropertyPair>& dProps);
	static bool ParsePropertyXML(TTextReader* pPropertyText, TArray<TPropertyPair>& dProps);
};

#endif
