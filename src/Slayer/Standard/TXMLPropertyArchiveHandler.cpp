#include "TXMLPropertyArchiveHandler.h"
#include "TXMLPropertyLinks.h"
#include "TXMLAttribute.h"
#include "TSaxNode.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include <windows.h>














TXMLPropertyArchiveHandler::TXMLPropertyArchiveHandler() : m_fatalError(false), m_pRoot(0) // FUNCTION: SHH 0x10cb1e30
{
}



TXMLPropertyArchiveHandler::~TXMLPropertyArchiveHandler() // FUNCTION: SHH 0x10cb1eb0
{
	Cleanup();
}



void TXMLPropertyArchiveHandler::Cleanup() // FUNCTION: SHH 0x10cb1f30
{
	delete m_pRoot;
	m_pRoot = 0;
}



bool TXMLPropertyArchiveHandler::Event_StartDocument() // FUNCTION: SHH 0x10cb1f80
{
	m_nodeStack.Clear();
	ASSERTMSG(!m_pRoot, TString("Serializing new XML doc and previous tree in memory was never deallocated!"));
	m_pRoot = new TXMLPropNodeLink("Root");
	m_nodeStack.Add(m_pRoot);
	m_fatalError = false;
	return true;
}



bool TXMLPropertyArchiveHandler::Event_EndDocument() // FUNCTION: SHH 0x10cb2110
{
	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StartElement(const TSaxNode& node) // STUB: SHH 0x10cb2130 // The attribute construction and exception temporary layout differ.
{
	TXMLPropNodeLink* pNode = new TXMLPropNodeLink(node.GetQualifiedName());
	m_nodeStack.Back()->AddChild(pNode);
	m_nodeStack.Add(pNode);

	for (int i = 0, n = node.GetAttributeMap().Length(); i < n; ++i)
	{
		const TXMLAttribute* pAttr = node.GetAttributeMap().GetAttribute(i);
		pNode->AddAttr(new TXMLPropAttrLink(pAttr->GetQualifiedName(), pAttr->GetValue()));
	}
	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_EndElement(const TString& name) // STUB: SHH 0x10cb2400 // The Pop call is correct, but the compiler reserves four extra stack bytes.
{
	m_nodeStack.Pop();

	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StringLiteral(const TString& stringLiteral) // FUNCTION: SHH 0x10cb2430
{
	m_nodeStack.Back()->SetValue(new TXMLPropValueLink(stringLiteral));

	return !m_fatalError;
}



void TXMLPropertyArchiveHandler::Event_Error(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString) // FUNCTION: SHH 0x10cb24f0
{
	TString trace("XML Serialization failed: '%s'\n\nLast File: '%s'\nNode stack trace: \n", *errorString, *m_debugLastFile);
	for (int i = m_nodeStack.Length() - 1; i >= 0; --i)
		trace.Append(TString("\t%s\n", *m_nodeStack[i]->GetName()));

	ASSERTMSG(FALSE, trace);
	m_fatalError = true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb2890 ??_ETSaxXMLHandlerInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb28d0 ??_ETXMLPropertyArchiveHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb2c60 ??_G?$TArray@PAUTXMLPropNodeLink@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10cb2910 ??0?$TArray@PAUTXMLPropNodeLink@@@@QAE@XZ
// STUB: SHH 0x10cb2990 ??1?$TArray@PAUTXMLPropNodeLink@@@@UAE@XZ // The inlined destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x10cb2a80 ?Clear@?$TArray@PAUTXMLPropNodeLink@@@@QAEXXZ
// FUNCTION: SHH 0x10cb2b00 ?OnHeapSwitch@?$TArray@PAUTXMLPropNodeLink@@@@UAEXXZ
// STUB: SHH 0x10cb2b40 ?OnHeapReset@?$TArray@PAUTXMLPropNodeLink@@@@UAEXXZ // The inlined destruction temporaries occupy different stack slots.
// STUB: SHH 0x10cb2c00 ?Pop@?$TArray@PAUTXMLPropNodeLink@@@@QAEPAUTXMLPropNodeLink@@XZ // Retail saves one End() result, while the shared implementation evaluates End() twice.
// FUNCTION: SHH 0x10cb2ca0 ?At@?$TArray@PAUTXMLPropNodeLink@@@@QAEAAPAUTXMLPropNodeLink@@H@Z
// STUB: SHH 0x10cb2d90 ?Add@?$TArray@PAUTXMLPropNodeLink@@@@QAEHABQAUTXMLPropNodeLink@@@Z // The placement copy and its temporary lifetime still differ.
// FUNCTION: SHH 0x10cb2ef0 ?Erase@?$TArray@PAUTXMLPropNodeLink@@@@QAEXPAPAUTXMLPropNodeLink@@0@Z
// FUNCTION: SHH 0x10cb2fd0 ?Expand@?$TArray@PAUTXMLPropNodeLink@@@@AAEXH@Z
// FUNCTION: SHH 0x10cb3070 ?MoveToNewBuffer@?$TArray@PAUTXMLPropNodeLink@@@@AAEXXZ
// STUB: SHH 0x10cb3120 ?SetAllocLength@?$TArray@PAUTXMLPropNodeLink@@@@QAEXH@Z // The allocation and buffer-move inline expansions differ.
// STUB: SHH 0x10cb32d0 ?Allocate@?$TArray@PAUTXMLPropNodeLink@@@@CAPAPAUTXMLPropNodeLink@@H@Z // The raw byte-array allocation has a different result temporary.
