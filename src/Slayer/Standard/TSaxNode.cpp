// TSaxNode.cpp -- bind a parser node to its name and attributes.
#include "TSaxNode.h"
#include "StdAssert.h"
#include <exception>











// Wraps the name and the attributes of an element for the parser's event handler. It only keeps the pointers,
// neither of which may be null.
TSaxNode::TSaxNode(const TXMLLeafData* pData, const TSaxNameAttribMap* pAttribute) // FUNCTION: SHH 0x100fa620
	: m_pData(pData), m_pAttributes(pAttribute)
{
	ASSERTMSG(m_pData != NULL, "TSaxNode: TXMLLeafData is NULL");
	ASSERTMSG(m_pAttributes != NULL, "TSaxNode: TXMLLeafData is NULL");
}
