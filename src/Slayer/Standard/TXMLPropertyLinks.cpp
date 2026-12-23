// TXMLPropertyLinks.cpp -- linked XML properties and node serialization.
#include "TXMLPropertyLinks.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"
#include <exception>
// GLOBAL: SHH 0x11de52d1
bool TXMLPropNodeLink::sm_bAttrsOnSeparateLines;










// Deletes the value, the attributes and all nodes below this one.
TXMLPropNodeLink::~TXMLPropNodeLink() // FUNCTION: SHH 0x10cb3320
{
	TXMLPropNodeLink* pChild = m_pChild;
	while (pChild)
	{
		TXMLPropNodeLink* pNext = pChild->m_pSibling;
		delete pChild;
		pChild = pNext;
	}
	delete m_pValue;
	for (int i = 0; i < m_attrList.Length(); ++i)
		delete m_attrList[i];
	m_attrList.Clear();
}
// Writes the characters of a string without a length or a terminating zero.
static void L_WriteString(TArchive& archive, const char* str) // FUNCTION: SHH 0x10cb3890 static L_WriteString
{
	for (const char* p = str; *p; ++p)
	{
		archive << const_cast<char&>(*p);
	}
}
// Writes the node and all nodes below it as indented XML text. Does nothing when the archive is reading.
void TXMLPropNodeLink::Serialize(TArchive& archive, int indent) // FUNCTION: SHH 0x10cb34a0
{
	if (!archive.IsReading())
	{
		TString buf;
		TString indentString;
		TString attrIndentString;

		for (int tab = 0; tab < indent; ++tab)
		{
			indentString.Append('\t');
		}
		L_WriteString(archive, *indentString);
		buf.Set("<%s", *m_name);
		L_WriteString(archive, *buf);
		int numAttrs = m_attrList.Length();
		bool bMultilineAttrs = sm_bAttrsOnSeparateLines && numAttrs > 0;

		if (bMultilineAttrs)
		{
			L_WriteString(archive, "\n");
			for (int tab = 0; tab <= indent; ++tab)
			{
				attrIndentString.Append('\t');
			}
			for (int i = 0; i < numAttrs; ++i)
			{
				buf.Set("%s%s=\"%s\"\n", *attrIndentString,
					*m_attrList[i]->GetName(), *m_attrList[i]->GetValue());
				L_WriteString(archive, *buf);
			}
		}
		else
		{
			for (int i = 0; i < numAttrs; ++i)
			{
				buf.Set(" %s=\"%s\"", *m_attrList[i]->GetName(), *m_attrList[i]->GetValue());
				L_WriteString(archive, *buf);
			}
		}

		if (m_pChild)
		{
			if (bMultilineAttrs)
			{
				buf.Set("%s>\n", *attrIndentString);
				L_WriteString(archive, *buf);
			}
			else
			{
				L_WriteString(archive, ">\n");
			}
			for (TXMLPropNodeLink* pScan = m_pChild; pScan; pScan = pScan->m_pSibling)
			{
				pScan->Serialize(archive, indent + 1);
			}
			L_WriteString(archive, *indentString);
			buf.Set("</%s>\n", *m_name);
			L_WriteString(archive, *buf);
		}
		else
		{
			if (bMultilineAttrs)
			{
				L_WriteString(archive, *indentString);
			}
			if (m_pValue)
			{
				L_WriteString(archive, ">");
				L_WriteString(archive, *m_pValue->GetValue());
				buf.Set("</%s>\n", *m_name);
				L_WriteString(archive, *buf);
			}
			else
			{
				L_WriteString(archive, "/>\n");
			}
		}
	}
}

// Returns true if the node has the given name and, when both are given, an attribute with the given value. The
// case of the name doesn't matter, that of the value does.
bool TXMLPropNodeLink::MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const // FUNCTION: SHH 0x10cb38d0
{
	if (StrICmp(name, *m_name) != 0)
		return false;

	if (selectAttrValue && selectAttrName)
	{
		TXMLPropAttrLink* pAttr = FindAttr(selectAttrName);
		if (pAttr)
			return StrCmp(*pAttr->GetValue(), selectAttrValue) == 0;
		return false;
	}
	return true;
}




// Finds an attribute by name, ignoring case. Returns null when the node doesn't have it.
TXMLPropAttrLink* TXMLPropNodeLink::FindAttr(const char* name) const // FUNCTION: SHH 0x10cb3950
{
	for (TXMLPropAttrLink* const* it = m_attrList.Begin(); it != m_attrList.End(); ++it)
	{
		if (StrICmp(*(*it)->GetName(), name) == 0)
			return *it;
	}
	return 0;
}




// Returns the next sibling with the given name, ignoring case, or null when there is none.
const TXMLPropNodeLink* TXMLPropNodeLink::GetSibling(const char* name) const // FUNCTION: SHH 0x10cb39d0
{
	for (const TXMLPropNodeLink* pSibling = m_pSibling; pSibling; pSibling = pSibling->m_pSibling)
	{
		if (StrICmp(*pSibling->m_name, name) == 0)
			return pSibling;
	}
	return 0;
}

// FUNCTION: SHH 0x10cb3be0 ?Clear@?$TArray@PAUTXMLPropAttrLink@@@@QAEXXZ
// FUNCTION: SHH 0x10cb3c60 ?At@?$TArray@PAUTXMLPropAttrLink@@@@QAEAAPAUTXMLPropAttrLink@@H@Z
