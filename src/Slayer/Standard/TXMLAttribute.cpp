// TXMLAttribute.cpp -- SAX attribute values and lookup.
#include "TXMLAttribute.h"
#include "StdMem_Helper.h"












// Creates an attribute that only has a qualified name and a value.
TXMLAttribute::TXMLAttribute(const char* qName, const char* value) // FUNCTION: SHH 0x100fa780
	: TXMLLeafData(qName), m_value(value)
{
}



// Creates an attribute with its namespace, local name, qualified name and value.
TXMLAttribute::TXMLAttribute(const char* uri, const char* localName, const char* qName, const char* value) // FUNCTION: SHH 0x100fa7b0
	: TXMLLeafData(uri, localName, qName), m_value(value)
{
}















// Finds an attribute by its qualified name; case matters. Returns null when the element has no such attribute.
const TXMLAttribute* TSaxNameAttribMap::GetAttribute(const char* qName) const // FUNCTION: SHH 0x100fa7e0
{
	if (!m_dataMap)
		return 0;
	for (int i = 0; i < m_dataMap->Length(); ++i)
	{
		if (StrCmp((*m_dataMap)[i].GetQualifiedName(), qName) == 0)
			return &(*m_dataMap)[i];
	}
	return 0;
}

// Returns the attribute at the given index, or null when the index is out of range.
const TXMLAttribute* TSaxNameAttribMap::GetAttribute(int attributeIdx) const // FUNCTION: SHH 0x100fa870
{
	if (!m_dataMap)
		return 0;
	if (attributeIdx >= 0 && attributeIdx < Length())
		return &(*m_dataMap)[attributeIdx];
	return 0;
}

 // FUNCTION: SHH 0x100fa930 ?At@?$TArray@UTXMLAttribute@@@@QAEAAUTXMLAttribute@@H@Z
