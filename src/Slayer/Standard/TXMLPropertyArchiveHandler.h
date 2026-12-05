#ifndef TXMLPROPERTYARCHIVEHANDLER_H
#define TXMLPROPERTYARCHIVEHANDLER_H

#include "TSaxXMLHandlerInterface.h"
#include "StdDynArray.h"
#include "StdString.h"

struct TArchive;
struct TFileName;
struct TSaxParserInterface;
struct TTextReader;
struct TXMLPropNodeLink;

struct TXMLPropertyArchiveHandler : public TSaxXMLHandlerInterface
{
	friend struct TXMLDataLoader;
	TXMLPropertyArchiveHandler();
	virtual ~TXMLPropertyArchiveHandler();

	const TXMLPropNodeLink* GetRoot() const { return m_pRoot; }

	template <class T> bool XML_SerializeBinary(T& data, TArchive& archive); template <class T> bool XML_SerializeBinary(T& data, const TFileName& fileName);
	template <class T> bool XML_DeserializeBinary(T& data, TArchive& archive); template <class T> bool XML_DeserializeBinary(T& data, const TFileName& fileName);
	template <class T> bool XML_DeserializeText(const char* rootName, T& data, TArchive& archive, int archiveLength, TSaxParserInterface* pParser);
	template <class T> bool XML_DeserializeText(const char* rootName, T& data, TTextReader& textReader, TSaxParserInterface* pParser);
	template <class T> inline bool XML_SerializeText(const char* rootName, T& data, const TFileName& fileName, TSaxParserInterface* pParser);
private:
	template <class T> inline bool SerializeMain(const char* rootName, T& data, const TString& preTag, const TFileName& fileName, TSaxParserInterface* pParser);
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
