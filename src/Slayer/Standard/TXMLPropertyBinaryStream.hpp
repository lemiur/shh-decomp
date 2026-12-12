#ifndef TXMLPROPERTYBINARYSTREAM_HPP
#define TXMLPROPERTYBINARYSTREAM_HPP

#include "TXMLPropertyBinaryStream.h"
#include "StdArchive.h"
#include "StdMathTrig.h"
#include "StdAssert.h"
#include "StdString.h"









template <class T> inline void TXMLPropertyBinaryStreamReader::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	ASSERT(FALSE);
}
template <class T> inline void TXMLPropertyBinaryStreamReader::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{
	XML_SerializationDelegate(data, f);
}
template <class T> inline bool TXMLPropertyBinaryStreamReader::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	*m_archive << data;
	return true;
}
template <class T> inline bool TXMLPropertyBinaryStreamReader::XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList)
{
	*m_archive << data;
	return true;
}





template <class T> inline void TXMLPropertyBinaryStreamReader::XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data)
{
	*m_archive << data;
}
template <class T> inline void TXMLPropertyBinaryStreamReader::XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list)
{
	int num = 0;
	*m_archive << num;
	int len = list.Length();
	list.SetLength(len + num, T());
	for (int i = len; i < num; ++i)
	{
		*m_archive << list[i];
	}
}
template <class T> inline void TXMLPropertyBinaryStreamReader::XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	XML_SerializationDelegate(data, f);
}
template <class T> inline void TXMLPropertyBinaryStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const int max)
{
	int num = 0;
	*m_archive << num;
	num = MMin(num, max);
	int start = list.Length();
	list.SetLength(start + num); // the default argument: for a 16-byte-aligned T, callers that decline this reserve its temporary twice
	for (int i = start; i < num; ++i)
	{
		XML_SerializationDelegate(list[i], f);
	}
}
template <class T> inline void TXMLPropertyBinaryStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max)
{
	int num = 0;
	*m_archive << num;
	num = MMin(num, max);
	int len = list.Length();
	list.SetLength(len + num, value);
	for (int i = len; i < num; ++i)
	{
		XML_SerializationDelegate(list[i], f);
	}
}
template <class T> inline void TXMLPropertyBinaryStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, const int max)
{
	*m_archive << arrayLength;
	arrayLength = MMin(arrayLength, max);
	for (int i = 0; i < arrayLength; ++i)
	{
		XML_SerializationDelegate(array[i], f);
	}
}
template <class T, class Factory> inline void TXMLPropertyBinaryStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	int num = 0;
	*m_archive << num;
	num = MMin(num, max);
	for (int i = 0; i < num; ++i)
	{
		TString instName;
		*m_archive << instName;
		if (T* pInst = controller(f, *instName))
		{
			list.Add(pInst);
		}
	}
}


























template <class T> inline void TXMLPropertyBinaryStreamWriter::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{
	XML_SerializationDelegate(data, f);
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	ASSERT(FALSE);
}
template <class T> inline bool TXMLPropertyBinaryStreamWriter::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	*m_archive << data;
	return true;
}
template <class T> inline bool TXMLPropertyBinaryStreamWriter::XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList)
{
	*m_archive << data;
	return true;
}





template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data)
{
	*m_archive << data;
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		*m_archive << list[i];
	}
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	XML_SerializationDelegate(data, f);
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		XML_SerializationDelegate(list[i], f);
	}
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		XML_SerializationDelegate(list[i], f);
	}
}
template <class T> inline void TXMLPropertyBinaryStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, const int max)
{
	int num = arrayLength;
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		XML_SerializationDelegate(array[i], f);
	}
}
template <class T, class Factory> inline void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	int num = list.Length();
	*m_archive << num;
	for (int i = 0; i < num; ++i)
	{
		TString instName(list[i]->XML_GetInstName());
		*m_archive << instName;
		list[i]->XML_Serialize(f);
	}
}
inline bool TXMLPropertyBinaryStreamReader::XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName) { return true; }
inline bool TXMLPropertyBinaryStreamWriter::XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName) // FUNCTION: SHH 0x10347fd0
{ Warning((TWarningCategory)10, TString("XML_ChildValuseExists() is NOT available during Binary Reading, you have to use some other scheme like a Bool or this file will not be able to be used in Binary mode.")); return true; }
#endif
