#ifndef TXMLPROPERTYFORMATTER_HPP
#define TXMLPROPERTYFORMATTER_HPP

#include "TXMLPropertyFormatter.h"
#include "TXMLPropertyLinks.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include <windows.h>

inline TXMLPropNodeLink* TXMLPropertyTextStream::GetCurrentNode()
{
	ASSERT(m_pCurrent);
	return const_cast<TXMLPropNodeLink*>(m_pCurrent);
}













template <class T>
inline bool TXMLPropertyFormatter::XML_Attr(const char* name, T& value)
{
	ValidateName(name);
	switch (m_format)
	{
	case FORMAT_TextRead:
		return m_textReader.XML_Attr(*this, name, value);
	case FORMAT_TextWrite:
		m_textWriter.GetCurrentNode()->SerializeAttribute(name, value);
		return true;
	case FORMAT_BinaryRead:
		*m_binaryReader.m_archive << value;
		return true;
	case FORMAT_BinaryWrite:
		*m_binaryWriter.m_archive << value;
		return true;
	default:





































		ASSERT(FALSE);
	}
	return false;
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

#endif
