#ifndef TSAXNODE_H
#define TSAXNODE_H

#include "TXMLLeafData.h"

struct TSaxNameAttribMap;
namespace xml { struct TSaxParserImpl; }

struct TXMLAttribute;

struct TSaxNode
{
	friend struct TParsifalSaxParser;
	friend struct xml::TSaxParserImpl;
private:
	TSaxNode() : m_pData(0), m_pAttributes(0) {}
	TSaxNode(const TXMLLeafData* pData, const TSaxNameAttribMap* pAttribute);

protected:
	const TXMLLeafData* m_pData;
	const TSaxNameAttribMap* m_pAttributes;

public:
	bool HasURI() const;
	const char* GetNameSpaceURI() const;
	const char* GetLocalName() const;
	const char* GetQualifiedName() const { return m_pData->GetQualifiedName(); }
	const TSaxNameAttribMap& GetAttributeMap() const { return *m_pAttributes; }
	const TXMLAttribute* GetAttribute(const char* qName) const;
};

#endif
