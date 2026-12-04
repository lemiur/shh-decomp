#ifndef TXMLPROPERTYFORMATTER_HPP
#define TXMLPROPERTYFORMATTER_HPP

#include "TXMLPropertyFormatter.h"
#include "TXMLPropertyLinks.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMemory.h"
#include <windows.h>

















template <class T>
inline bool TXMLPropertyFormatter::XML_Attr(const char* name, T& value)
{
	ValidateName(name);
	switch (m_format)
	{
	case FORMAT_TextRead:
		return m_textReader.XML_Attr(*this, name, value);
	case FORMAT_TextWrite:
		return m_textWriter.XML_Attr(*this, name, value);
	case FORMAT_BinaryRead:
		return m_binaryReader.XML_Attr(*this, name, value);
	case FORMAT_BinaryWrite:
		return m_binaryWriter.XML_Attr(*this, name, value);



	default:






































		ASSERT(FALSE);
	}
	return false;
}























template <class T>
void XML_SerializationDelegate(T& data, TXMLPropertyFormatter& f);

template <class T>
inline void TXMLPropertyFormatter::XML_Element(const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	switch (m_format)
	{
	case FORMAT_TextRead:
		{
			const TXMLPropNodeLink* pParent = m_textReader.m_pCurrent;
			const TXMLPropNodeLink* pChild = m_textReader.FindChild(name, selectAttrValue, selectAttrName);
			if (pChild)
			{
				m_textReader.m_pCurrent = pChild;
				XML_SerializationDelegate(data, *this);
				m_textReader.m_pCurrent = pParent;
			}
		}
		break;
	case FORMAT_BinaryRead:
		XML_SerializationDelegate(data, *this);
		break;
	case FORMAT_TextWrite:
		m_textWriter.XML_Element(*this, name, data, selectAttrValue, selectAttrName);
		break;
	case FORMAT_BinaryWrite:
		XML_SerializationDelegate(data, *this);
		break;
	default:
		ASSERT(FALSE);
		break;
	}
}


























template <class T, class Factory>
void TXMLPropertyFormatter::XML_ElementInstanceList(const Factory& factory, TArray<T*>& items, int limit)
{
	switch (m_format)
	{
	case FORMAT_TextRead:
		m_textReader.XML_ElementInstanceList(*this, factory, items, limit);
		break;
	case FORMAT_BinaryRead:
		m_binaryReader.XML_ElementInstanceList(*this, factory, items, limit);
		break;
	case FORMAT_TextWrite:
		m_textWriter.XML_ElementInstanceList(*this, factory, items, limit);
		break;
	case FORMAT_BinaryWrite:
		m_binaryWriter.XML_ElementInstanceList(*this, factory, items, limit);
		break;
	default:
		ASSERT(FALSE);
		break;
	}
}

#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"








template <class T>
void TXMLPropertyFormatter::Serialize(const char* rootName, T& data, TArchive& archive)
{
	switch (m_format)
	{
	case FORMAT_TextRead: m_textReader.Serialize(*this, rootName, data, archive); break;
	case FORMAT_BinaryRead: m_binaryReader.Serialize(*this, rootName, data, archive); break;
	case FORMAT_TextWrite: m_textWriter.Serialize(*this, rootName, data, archive); break;
	case FORMAT_BinaryWrite: m_binaryWriter.Serialize(*this, rootName, data, archive); break;
	default:
		ASSERT(FALSE);
		break;
	}
}
template <class T> void TXMLPropertyFormatter::Deserialize(const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	Mem_PushCategory("XML_Serialize", MEMORYGROUP_PROGRAMMING);
	switch (m_format) {
	case FORMAT_TextRead: m_textReader.Deserialize(*this, rootName, data, pRoot); break;
	case FORMAT_BinaryRead: m_binaryReader.Deserialize(*this, rootName, data, pRoot); break;
	case FORMAT_TextWrite: m_textWriter.Deserialize(*this, rootName, data, pRoot); break; case FORMAT_BinaryWrite: m_binaryWriter.Deserialize(*this, rootName, data, pRoot); break; default: ASSERT(FALSE); break;
	}
	Mem_PopCategory("XML_Serialize");
}



template <class T>
inline void TXMLPropertyFormatter::XML_ElementList(const char* name, TArray<T>& list, int max)
{
	switch (m_format)
	{
	case FORMAT_TextRead:
		m_textReader.XML_ElementList(*this, name, list, max);
		break;
	case FORMAT_BinaryRead:
		m_binaryReader.XML_ElementList(*this, name, list, max);
		break;
	case FORMAT_TextWrite:
		m_textWriter.XML_ElementList(*this, name, list, max);
		break;
	case FORMAT_BinaryWrite:
		m_binaryWriter.XML_ElementList(*this, name, list, max);
		break;
	default:
		ASSERT(FALSE);
		break;
	}
}

template <class T>
inline bool TXMLPropertyFormatter::XML_EnumAttr(const char* attrName, T& data, const char* const* enumList)
{
	ValidateName(attrName);
	switch (m_format)
	{
	case FORMAT_TextRead:
		return m_textReader.XML_EnumAttr(*this, attrName, data, enumList);
	case FORMAT_TextWrite:
		return m_textWriter.XML_EnumAttr(*this, attrName, data, enumList);
	case FORMAT_BinaryRead:
		return m_binaryReader.XML_Attr(*this, attrName, data);
	case FORMAT_BinaryWrite:
		return m_binaryWriter.XML_Attr(*this, attrName, data);
	default:
		ASSERT(FALSE);
		return false;
	}
}

template <class T>
void TXMLPropertyFormatter::XML_ElementList(const char* name, T* array, int& arrayLength, int max)
{
	if (!arrayLength)
		return;

	switch (m_format)
	{
	case FORMAT_TextRead:
		m_textReader.XML_ElementList(*this, name, array, arrayLength, max);
		break;
	case FORMAT_BinaryRead:
		*m_binaryReader.m_archive << arrayLength;
		if (arrayLength > max)
			arrayLength = max;
		for (int i = 0; i < arrayLength; ++i)
			array[i].XML_Serialize(*this);
		break;
	case FORMAT_TextWrite:
		m_textWriter.XML_ElementList(*this, name, array, arrayLength, max);
		break;
	case FORMAT_BinaryWrite:
		{
			int count = arrayLength;
			*m_binaryWriter.m_archive << count;
			for (int i = 0; i < count; ++i)
				array[i].XML_Serialize(*this);
		}
		break;
	default:
		ASSERT(FALSE);
	}
}

#endif
