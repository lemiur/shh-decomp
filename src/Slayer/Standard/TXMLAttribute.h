#ifndef TXMLATTRIBUTE_H
#define TXMLATTRIBUTE_H

#include "TXMLLeafData.h"
#include "StdDynArray.hpp"

namespace xml { struct TSaxParserImpl; }

struct TXMLAttribute : public TXMLLeafData
{
	friend struct TParsifalSaxParser;
	friend struct xml::TSaxParserImpl;
protected:
	TXMLAttribute(const char* qName, const char* value);
	TXMLAttribute(const char* uri, const char* localName, const char* qName, const char* value);

private:
	const char* m_value;

public:
	const char* GetValue() const { return m_value; }
};

struct TSaxNameAttribMap
{
	friend struct TParsifalSaxParser;
	friend struct xml::TSaxParserImpl;
private:
	TArray<TXMLAttribute>* m_dataMap;
	TSaxNameAttribMap() : m_dataMap(0) {}

public:
	const TXMLAttribute* GetAttribute(const char* qName) const;
	const TXMLAttribute* GetAttribute(int attributeIdx) const;
	int Length() const { return m_dataMap ? m_dataMap->Length() : 0; }
};

#endif
