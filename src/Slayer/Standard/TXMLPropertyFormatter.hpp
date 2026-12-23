#ifndef TXMLPROPERTYFORMATTER_HPP
#define TXMLPROPERTYFORMATTER_HPP
#include <exception>
#include "TXMLPropertyFormatter.h"
#include "TXMLPropertyLinks.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMemory.h"
#include <windows.h>
#undef GetObject
template <class T>
void XML_SerializationDelegate(T& data, TXMLPropertyFormatter& f);

// Each formatter call hands itself to the stream of the current format. The X360 line tables give each dispatch,
// its default ASSERT included, a single line, so the original wrote it as a macro; the macro names are invented.
// Retail visits the streams in two orders: member order where nothing is returned, the text streams first where
// the stream's answer is returned.
#define XML_FORMATTER_DISPATCH(call) \
	switch (m_format) \
	{ \
	case FORMAT_TextRead: m_textReader.call; break; \
	case FORMAT_BinaryRead: m_binaryReader.call; break; \
	case FORMAT_TextWrite: m_textWriter.call; break; \
	case FORMAT_BinaryWrite: m_binaryWriter.call; break; \
	default: ASSERT(FALSE); \
	}
#define XML_FORMATTER_DISPATCH_RETURN(call) \
	switch (m_format) \
	{ \
	case FORMAT_TextRead: return m_textReader.call; \
	case FORMAT_TextWrite: return m_textWriter.call; \
	case FORMAT_BinaryRead: return m_binaryReader.call; \
	case FORMAT_BinaryWrite: return m_binaryWriter.call; \
	default: ASSERT(FALSE); \
	}

// The void calls open with an unused local that the X360 debug PDB records as `int Test` (an original dead
// store, R36).








































template <class T>
inline bool TXMLPropertyFormatter::XML_Attr(const char* name, T& value)
{
	ValidateName(name);
	XML_FORMATTER_DISPATCH_RETURN(XML_Attr(*this, name, value))
	return false;
}


template <class T>
inline bool TXMLPropertyFormatter::XML_EnumAttr(const char* attrName, T& data, const char* const* enumList)
{
	ValidateName(attrName);
	XML_FORMATTER_DISPATCH_RETURN(XML_EnumAttr(*this, attrName, data, enumList))
	return false;
}











template <class T>
inline void TXMLPropertyFormatter::XML_ChildValue(const char* elementName, T& data)
{











	int Test = 0;

	ASSERT(elementName);

	XML_FORMATTER_DISPATCH(XML_ChildValue(*this, elementName, data))
}


template <class T>
inline void TXMLPropertyFormatter::XML_ChildValueList(const char* elementName, TArray<T>& list)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(XML_ChildValueList(*this, elementName, list))
}


template <class T>
inline void TXMLPropertyFormatter::XML_Element(const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(XML_Element(*this, name, data, selectAttrValue, selectAttrName))
}


template <class T>
inline void TXMLPropertyFormatter::XML_ElementList(const char* name, TArray<T>& list, int max)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(XML_ElementList(*this, name, list, max))
}


template <class T>
inline void TXMLPropertyFormatter::XML_ElementList(const char* name, TArray<T>& list, const T& value, const int max)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(XML_ElementList(*this, name, list, value, max))
}


template <class T>
inline void TXMLPropertyFormatter::XML_ElementList(const char* name, T* array, int& arrayLength, const int max)
{
	int Test = 0;
	if (!max) return;
	XML_FORMATTER_DISPATCH(XML_ElementList(*this, name, array, arrayLength, max))
}

















template <class T, class Factory>
inline void TXMLPropertyFormatter::XML_ElementInstanceList(const Factory& factory, TArray<T*>& items, int limit)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(XML_ElementInstanceList(*this, factory, items, limit))
}



#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"






inline bool TXMLPropertyFormatter::XML_ChildValueExists(const char* elementName) // FUNCTION: SHH 0x10347ef0
{
	int Test = 0;
	XML_FORMATTER_DISPATCH_RETURN(XML_ChildValueExists(*this, elementName))
	return false;
}


template <class T>
inline void TXMLPropertyFormatter::Serialize(const char* rootName, T& data, TArchive& archive)
{
	int Test = 0;
	XML_FORMATTER_DISPATCH(Serialize(*this, rootName, data, archive))
}


template <class T>
inline void TXMLPropertyFormatter::Deserialize(const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	Mem_PushCategory("XML_Serialize", MEMORYGROUP_PROGRAMMING);

	int Test = 0;
	XML_FORMATTER_DISPATCH(Deserialize(*this, rootName, data, pRoot))

	Mem_PopCategory("XML_Serialize");
}

#endif
