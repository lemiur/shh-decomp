#ifndef TXMLPROPERTYBINARYSTREAM_HPP
#define TXMLPROPERTYBINARYSTREAM_HPP

#include "TXMLPropertyBinaryStream.h"
#include "StdArchive.h"

template <class T>
inline bool TXMLPropertyBinaryStreamReader::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	*m_archive << data;
	return true;
}

template <class T>
inline bool TXMLPropertyBinaryStreamWriter::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	*m_archive << data;
	return true;
}

template <class T>
inline void TXMLPropertyBinaryStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	int num;
	*m_archive << num;
	num = num < max ? num : max;
	int oldLength = list.Length();
	list.SetLength(oldLength + num, T());
	for (int i = 0; i < num; ++i)
		list[oldLength + i].XML_Serialize(f);
}

template <class T>
inline void TXMLPropertyBinaryStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		T& item = list[i];
		item.XML_Serialize(f);
	}
}

#endif
