#ifndef TXMLPROPERTYBINARYSTREAM_HPP
#define TXMLPROPERTYBINARYSTREAM_HPP

#include "TXMLPropertyBinaryStream.h"
#include "StdArchive.h"
#include "StdMathTrig.h"
#include "StdAssert.h"
#include "StdString.h"

template <class T>
inline void TXMLPropertyBinaryStreamReader::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{
	XML_SerializationDelegate(data, f);
}

template <class T>
inline void TXMLPropertyBinaryStreamReader::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	// line 20 (0x14)
	ASSERT(FALSE);
}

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





































template <class T, class Factory>
inline void TXMLPropertyBinaryStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	int num = 0;
	*m_archive << num;
	num = MMin(num, max);
	for (int i = 0; i < num; ++i)
	{
		TString instName;
		*m_archive << instName;
		T* pInst = controller(f, *instName);
		if (pInst)
			list.Add(pInst);
	}
}





















template <class T>
inline void TXMLPropertyBinaryStreamWriter::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{
	XML_SerializationDelegate(data, f);
}


template <class T>
inline void TXMLPropertyBinaryStreamWriter::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	ASSERT(FALSE);
}




























































template <class T, class Factory>
inline void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		TString instName(list[i]->XML_GetInstName());
		*m_archive << instName;
		XML_SerializationDelegate(*list[i], f);
	}
}

#endif
