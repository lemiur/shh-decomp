// TSaxNode.cpp -- bind a parser node to its name and attributes.
#include "TSaxNode.h"
#include "StdAssert.h"
#include <exception>













TSaxNode::TSaxNode(const TXMLLeafData* pData, const TSaxNameAttribMap* pAttribute) // FUNCTION: SHH 0x100fa620
	: m_pData(pData), m_pAttributes(pAttribute)
{
	ASSERTMSG(m_pData != NULL, "TSaxNode: TXMLLeafData is NULL");
	ASSERTMSG(m_pAttributes != NULL, "TSaxNode: TXMLLeafData is NULL");
}
