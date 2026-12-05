#ifndef XMLUTILS_H
#define XMLUTILS_H

#import <msxml4.dll>

struct TString;

namespace XMLUtils
{
MSXML2::IXMLDOMDocument2Ptr CreateDOM();
TString GetAttribute(MSXML2::IXMLDOMNodePtr pNode, TString attributeName);
TString GetNodeValue(MSXML2::IXMLDOMNodePtr pNode);
TString GetRestriction(MSXML2::IXMLDOMNodePtr pNode, TString restrictionName, TString attributeName);
bool GetChildNodeByName(MSXML2::IXMLDOMNodePtr pParent, TString name, MSXML2::IXMLDOMNodePtr& pChild);
MSXML2::IXMLDOMNodePtr CreateElement(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pParent, TString namespaceURI, TString name);
MSXML2::IXMLDOMNodePtr FindOrCreateElement(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pParent, TString namespaceURI, TString name);
bool AddAttributeToNode(MSXML2::IXMLDOMDocument2Ptr pDoc, MSXML2::IXMLDOMNodePtr pNode, TString name, TString value);
int RemoveEmptyNodesRecursive(MSXML2::IXMLDOMNodePtr pNode);
bool UseXPath(MSXML2::IXMLDOMDocument2Ptr pDoc);
bool UseNewParser(MSXML2::IXMLDOMDocument2Ptr pDoc);
bool PreserveWhitespace(MSXML2::IXMLDOMDocument2Ptr pDoc);
MSXML2::IXMLDOMNodePtr GetDOMChildNode(MSXML2::IXMLDOMNodePtr pParent, TString nodeName, TString attributeValue, TString attributeName);
void MovePathUpOneNode(TString& path);
bool CanGoUpOneNode(const TString& path);
}

#endif
