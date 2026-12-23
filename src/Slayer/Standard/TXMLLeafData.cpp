// TXMLLeafData.cpp -- initialize XML names.
#include "TXMLLeafData.h"
#include <exception>













TXMLLeafData::TXMLLeafData(const char* qName) // FUNCTION: SHH 0x10cb1dd0
	: m_qualifiedName(qName)
{
}




TXMLLeafData::TXMLLeafData(const char* uri, const char* localName, const char* qName) // FUNCTION: SHH 0x10cb1df0
	: m_namespaceURI(uri), m_localName(localName), m_qualifiedName(qName)
{
}
