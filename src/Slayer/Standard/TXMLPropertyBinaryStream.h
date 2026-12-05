#ifndef TXMLPROPERTYBINARYSTREAM_H
#define TXMLPROPERTYBINARYSTREAM_H

struct TArchive;
struct TXMLPropNodeLink;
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
	template <class T> void Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive);
	template <class T> void Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot);
	template <class T> bool XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max);
	bool XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName);
	template <class T> bool XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList);
	template <class T> void XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data);
	template <class T> void XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list);
	template <class T> void XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, int max);
	template <class T, class Factory>
	void XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& factory, TArray<T*>& items, int limit);
};

struct TXMLPropertyBinaryStreamWriter : public TXMLPropertyBinaryStream
{
	TXMLPropertyBinaryStreamWriter(TArchive* archive);
	template <class T> void Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive);
	template <class T> void Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot);
	template <class T> bool XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max);
	bool XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName);
	template <class T> bool XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList);
	template <class T> void XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data);
	template <class T> void XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list);
	template <class T> void XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, int max);
	template <class T, class Factory>
	void XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& factory, TArray<T*>& items, int limit);
};

inline TXMLPropertyBinaryStream::TXMLPropertyBinaryStream(TArchive* archive) : m_archive(archive) {}
inline TXMLPropertyBinaryStreamReader::TXMLPropertyBinaryStreamReader(TArchive* archive) : TXMLPropertyBinaryStream(archive) {}
inline TXMLPropertyBinaryStreamWriter::TXMLPropertyBinaryStreamWriter(TArchive* archive) : TXMLPropertyBinaryStream(archive) {}

#endif
