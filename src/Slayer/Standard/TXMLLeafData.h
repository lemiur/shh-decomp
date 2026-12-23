#ifndef TXMLLEAFDATA_H
#define TXMLLEAFDATA_H
#include <exception>
namespace xml { struct TSaxParserImpl; }

struct TXMLLeafData
{
	friend struct TParsifalSaxParser;
	friend struct xml::TSaxParserImpl;
private:
	friend struct TXMLAttribute;
	TXMLLeafData(const char* qName);
	TXMLLeafData(const char* uri, const char* localName, const char* qName);

	const char* m_namespaceURI;
	const char* m_localName;
	const char* m_qualifiedName;

public:
	bool HasURI() const;
	const char* GetNameSpaceURI() const;
	const char* GetLocalName() const;
	const char* GetQualifiedName() const { return m_qualifiedName; }
};

#endif
