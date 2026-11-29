#ifndef TXMLPROPERTYBINARYSTREAM_H
#define TXMLPROPERTYBINARYSTREAM_H

struct TArchive;
struct TXMLPropertyFormatter;
template <class T> struct TArray;

struct TXMLPropertyBinaryStream
{
	TXMLPropertyBinaryStream(TArchive* archive);
	TArchive* m_archive;
};

struct TXMLPropertyBinaryStreamReader : public TXMLPropertyBinaryStream
{
	TXMLPropertyBinaryStreamReader(TArchive* archive);
	bool XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName);
	template <class T, class Factory>
	void XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& factory, TArray<T*>& items, int limit);
};

struct TXMLPropertyBinaryStreamWriter : public TXMLPropertyBinaryStream
{
	TXMLPropertyBinaryStreamWriter(TArchive* archive);
	bool XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName);
	template <class T, class Factory>
	void XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& factory, TArray<T*>& items, int limit);
};

#endif
