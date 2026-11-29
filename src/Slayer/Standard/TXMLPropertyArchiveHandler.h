#ifndef TXMLPROPERTYARCHIVEHANDLER_H
#define TXMLPROPERTYARCHIVEHANDLER_H

#include "TSaxXMLHandlerInterface.h"
#include "StdDynArray.h"
#include "StdString.h"

struct TXMLPropNodeLink;

struct TXMLPropertyArchiveHandler : public TSaxXMLHandlerInterface
{
	TXMLPropertyArchiveHandler();
	virtual ~TXMLPropertyArchiveHandler();

	const TXMLPropNodeLink* GetRoot() const { return m_pRoot; }

private:
	void Cleanup();
	virtual bool Event_StartDocument();
	virtual bool Event_EndDocument();
	virtual bool Event_StartElement(const TSaxNode& node);
	virtual bool Event_EndElement(const TString& name);
	virtual bool Event_StringLiteral(const TString& stringLiteral);
	virtual void Event_Error(ErrorCodes errorCode, const TString& errorString);

	bool m_fatalError;
	TXMLPropNodeLink* m_pRoot;
	TArray<TXMLPropNodeLink*> m_nodeStack;
	TString m_debugLastFile;
};

#endif
