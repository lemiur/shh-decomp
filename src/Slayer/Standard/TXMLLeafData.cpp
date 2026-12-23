// TXMLLeafData.cpp -- initialize XML names.
#include "TXMLLeafData.h"
#include <exception>












// Creates a name without a namespace.
TXMLLeafData::TXMLLeafData(const char* qName) // FUNCTION: SHH 0x10cb1dd0
	: m_qualifiedName(qName)
{
}



// Creates a name from its namespace URI, its local part and the full name with prefix.
TXMLLeafData::TXMLLeafData(const char* uri, const char* localName, const char* qName) // FUNCTION: SHH 0x10cb1df0
	: m_namespaceURI(uri), m_localName(localName), m_qualifiedName(qName)
{
}
