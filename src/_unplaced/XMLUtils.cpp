#define _WIN32_WINNT 0x0400
#include "StdString.h"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "XMLUtils.h"
#include <exception>
MSXML2::IXMLDOMDocument2Ptr XMLUtils::CreateDOM() // FUNCTION: SHH 0x10899a50
{
	CoInitialize(NULL);
	MSXML2::IXMLDOMDocument2Ptr pDoc;
	if (FAILED(pDoc.CreateInstance(__uuidof(MSXML2::DOMDocument40))))
	{
		TErrorString msg("CreateDOM: Couldn't create XML DOM object, make sure MSXML is installed on your system!");
		Abort(msg);
	}
	else
		pDoc->async = VARIANT_FALSE;
	return pDoc;
}
// Returns the value of an attribute of the node, or an empty string if it is missing.
TString XMLUtils::GetAttribute(MSXML2::IXMLDOMNodePtr pNode, TString attributeName) // FUNCTION: SHH 0x10899b90
{
	MSXML2::IXMLDOMNamedNodeMapPtr pAttributeMap;
	pNode->get_attributes(&pAttributeMap);
	_bstr_t bstrName(attributeName.GetBufPtr());
	MSXML2::IXMLDOMNodePtr pItem = pAttributeMap->getNamedItem(bstrName);
	return GetNodeValue(pItem);
}
// Returns the text of a node, or an empty string if the node is null.
TString XMLUtils::GetNodeValue(MSXML2::IXMLDOMNodePtr pNode) // FUNCTION: SHH 0x10899d50
{
	if (pNode == NULL)
		return TString("");
	BSTR text;
	pNode->get_text(&text);
	_bstr_t bstrText(text);
	return (char*)bstrText;
}
// Returns an attribute of a named facet in the node's schema "restriction" child, or an empty string.
TString XMLUtils::GetRestriction(MSXML2::IXMLDOMNodePtr pNode, TString restrictionName, TString attributeName) // FUNCTION: SHH 0x10899e70
{
	TString value;
	MSXML2::IXMLDOMNodePtr pRestriction;
	TString query;
	query.Set("./*[local-name()='restriction']/*[local-name()='%s']", restrictionName);
	_bstr_t bsQuery(query.GetBufPtr());
	pRestriction = pNode->selectSingleNode(bsQuery);
	if (pRestriction != NULL)
		value = GetAttribute(pRestriction, attributeName);
	return value;
}
// Finds the first direct child with this name, ignoring case. Returns false if there is none.
bool XMLUtils::GetChildNodeByName(MSXML2::IXMLDOMNodePtr pParent, TString name, MSXML2::IXMLDOMNodePtr& pChild) // FUNCTION: SHH 0x1089a0b0
{
	MSXML2::IXMLDOMNodePtr pNode;
	name.ToLower();
	pParent->get_firstChild(&pNode);
	do
	{
		if (pNode)
		{
			BSTR bstrName;
			pNode->get_nodeName(&bstrName);
			_bstr_t bstrNodeName(bstrName);
			TString nodeName = (char*)bstrNodeName;
			nodeName.ToLower();
			if (nodeName == name)
			{
				pChild = pNode;
				return true;
			}
			MSXML2::IXMLDOMNodePtr pNextNode;
			pNode->get_nextSibling(&pNextNode);
			pNode = pNextNode;
		}
	} while (NULL != pNode);
	return false;
}
MSXML2::IXMLDOMNodePtr XMLUtils::CreateElement(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pParent, TString namespaceURI, TString name) // FUNCTION: SHH 0x1089a360
{
	MSXML2::IXMLDOMNodePtr pNewNode;
	_bstr_t bstrName(name.GetBufPtr());
	_bstr_t bstrNamespace(namespaceURI.GetBufPtr());
	pNewNode = pDoc->createNode(MSXML2::NODE_ELEMENT, bstrName, bstrNamespace);
	if (pParent != NULL)
		pParent->appendChild(pNewNode);
	return pNewNode;
}
// Returns the child with this name, or adds one. An existing child is found without checking its namespace.
MSXML2::IXMLDOMNodePtr XMLUtils::FindOrCreateElement(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pParent, TString namespaceURI, TString name) // FUNCTION: SHH 0x1089a5f0
{
	MSXML2::IXMLDOMNodePtr pChild;
	if (!GetChildNodeByName(pParent, name, pChild))
		pChild = CreateElement(pDoc, pParent, namespaceURI, name);
	return pChild;
}
// Sets an attribute on the node and replaces one with the same name. Always returns true.
bool XMLUtils::AddAttributeToNode(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pNode, TString name, TString value) // FUNCTION: SHH 0x1089a7f0
{
	bool bSuccess = false;
	_bstr_t bstrName(name.GetBufPtr());
	_variant_t varValue(value.GetBufPtr());
	MSXML2::IXMLDOMAttributePtr pNewAttr = pDoc->createAttribute(bstrName);
	pNewAttr->put_nodeTypedValue(varValue);
	MSXML2::IXMLDOMNamedNodeMapPtr pAttributeMap;
	pNode->get_attributes(&pAttributeMap);
	pAttributeMap->setNamedItem(pNewAttr);
	bSuccess = true;
	return bSuccess;
}
// Removes nodes with neither children nor text, pNode included, even with attributes. Returns the count.
int XMLUtils::RemoveEmptyNodesRecursive(MSXML2::IXMLDOMNodePtr pNode) // FUNCTION: SHH 0x1089aa70
{
	int nRemoved = 0;
	MSXML2::IXMLDOMNodePtr pChild;
	pNode->get_firstChild(&pChild);
	do
	{
		MSXML2::IXMLDOMNodePtr pNext;
		if (NULL != pChild)
		{
			pChild->get_nextSibling(&pNext);
			nRemoved += RemoveEmptyNodesRecursive(pChild);
			pChild = pNext;
		}
	} while (NULL != pChild);
	if (!pNode->hasChildNodes())
	{
		_bstr_t bstrText = pNode->Gettext();
		TString textValue = (char*)bstrText;
		if (textValue.Length() == 0)
		{
			MSXML2::IXMLDOMNodePtr pParent;
			pNode->get_parentNode(&pParent);
			if (pParent)
			{
				pParent->removeChild(pNode);
				nRemoved++;
			}
		}
	}
	return nRemoved;
}
bool XMLUtils::UseXPath(MSXML2::IXMLDOMDocument2Ptr pDoc) // FUNCTION: SHH 0x1089ad80
{
	_bstr_t name("SelectionLanguage");
	_variant_t value("XPath");
	return SUCCEEDED(pDoc->setProperty(name, value));
}
// Turns on the newer MSXML parser for this document. A failure throws a COM error instead of returning false.
bool XMLUtils::UseNewParser(MSXML2::IXMLDOMDocument2Ptr pDoc) // FUNCTION: SHH 0x1089af20
{
	return SUCCEEDED(pDoc->setProperty("NewParser", VARIANT_TRUE));
}
// Makes the document keep white space when it is loaded. Returns false if that fails.
bool XMLUtils::PreserveWhitespace(MSXML2::IXMLDOMDocument2Ptr pDoc) // FUNCTION: SHH 0x1089b0b0
{
	return SUCCEEDED(pDoc->put_preserveWhiteSpace(VARIANT_TRUE));
}
MSXML2::IXMLDOMNodePtr XMLUtils::GetDOMChildNode(MSXML2::IXMLDOMNodePtr pParent, TString nodeName, TString attributeValue, TString attributeName) // FUNCTION: SHH 0x1089b140
{
	MSXML2::IXMLDOMNodePtr pNode;
	attributeValue.ToLower();
	pParent->get_firstChild(&pNode);
	do
	{
		if (pNode)
		{
			BSTR bstrNodeName;
			pNode->get_nodeName(&bstrNodeName);
			_bstr_t nameText(bstrNodeName);
			TString name = (char*)nameText;
			if (name == nodeName)
			{
				TString value = GetAttribute(pNode, attributeName);
				value.ToLower();
				if (value == attributeValue)
					return pNode;
			}
		}
		MSXML2::IXMLDOMNodePtr pNext;
		if (NULL != pNode)
			pNode->get_nextSibling(&pNext);
		pNode = pNext;
	} while (NULL != pNode);
	return NULL;
}
void XMLUtils::MovePathUpOneNode(TString& path) // FUNCTION: SHH 0x1089b540
{
	// The retail routine leaves the trailing-separator flag false (R36).
	bool bAppendSeparator = false;
	if (path.GetLastChar() == '\\')
		path.Remove(path.Length() - 1, 1);
	path.Path_GetFolderPath();
	if (bAppendSeparator)
		path += '\\';
}
// Returns true if the path contains a backslash, so that it has a parent.
bool XMLUtils::CanGoUpOneNode(const TString& path) // FUNCTION: SHH 0x1089b5b0
{
	return path.Contains('\\');
}

// FUNCTION: SHH 0x1089bd00 ?getNamedItem@IXMLDOMNamedNodeMap@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z
// FUNCTION: SHH 0x1089be20 ??0_bstr_t@@QAE@PB_W@Z
// FUNCTION: SHH 0x1089bf20 ??B_bstr_t@@QBEPADXZ
// FUNCTION: SHH 0x1089bf90 ?selectSingleNode@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z
// FUNCTION: SHH 0x1089c0b0 ?appendChild@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAU12@@Z
// FUNCTION: SHH 0x1089c160 ?createNode@IXMLDOMDocument@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@ABV_variant_t@@V_bstr_t@@1@Z
// FUNCTION: SHH 0x1089c300 ?setNamedItem@IXMLDOMNamedNodeMap@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAUIXMLDOMNode@2@@Z
// FUNCTION: SHH 0x1089c3b0 ?createAttribute@IXMLDOMDocument@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMAttribute@MSXML2@@$1?_GUID_2933bf85_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z
// FUNCTION: SHH 0x1089c4d0 ?removeChild@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAU12@@Z
// FUNCTION: SHH 0x1089c580 ?hasChildNodes@IXMLDOMNode@MSXML2@@QAEFXZ
// FUNCTION: SHH 0x1089c5e0 ?Gettext@IXMLDOMNode@MSXML2@@QAE?AV_bstr_t@@XZ
// FUNCTION: SHH 0x1089c660 ??0_bstr_t@@QAE@PA_W_N@Z
// FUNCTION: SHH 0x1089c720 ??0Data_t@_bstr_t@@QAE@PA_W_N@Z
// FUNCTION: SHH 0x1089c7b0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNamedNodeMap@MSXML2@@$1?_GUID_2933bf83_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x1089c7e0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMAttribute@MSXML2@@$1?_GUID_2933bf85_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x1089c810 ?CreateInstance@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAEJABU_GUID@@PAUIUnknown@@K@Z
// FUNCTION: SHH 0x1089c910 ??$?4UIXMLDOMNode@MSXML2@@@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAEAAV0@PAUIXMLDOMNode@MSXML2@@@Z
// FUNCTION: SHH 0x1089c980 ?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@AAEXXZ
// FUNCTION: SHH 0x1089c9b0 ??$?9V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@YA_NHAAV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z
