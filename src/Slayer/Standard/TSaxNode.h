#ifndef TSAXNODE_H
#define TSAXNODE_H

#include "TXMLLeafData.h"

struct TSaxNameAttribMap;
struct TXMLAttribute;

struct TSaxNode
{
	friend struct TParsifalSaxParser;
private:
	TSaxNode();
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
