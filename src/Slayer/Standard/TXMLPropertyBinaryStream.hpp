#ifndef TXMLPROPERTYBINARYSTREAM_HPP
#define TXMLPROPERTYBINARYSTREAM_HPP

#include "TXMLPropertyBinaryStream.h"
#include "StdArchive.h"
#include "StdMathTrig.h"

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
	int num = 0;
	*m_archive << num;
	num = MMin(num, max);
	int start = list.Length();
	list.SetLength(start + num, T());
	for (int i = start; i < num; ++i)
		XML_SerializationDelegate(list[i], f);
}

template <class T>
inline void TXMLPropertyBinaryStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
		XML_SerializationDelegate(list[i], f);
}

#endif
