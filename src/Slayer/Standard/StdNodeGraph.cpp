#include "StdNodeGraph.h"
#include "StdDynArray.hpp"
#include <exception>
// Finds a node type by its caption, here or in any branch below. Returns null if there is none.
TNodeGraphTypeTreeItem* TNodeGraphTypeTreeItemArray::FindNodeGraphTypeTreeItem(const TString& strNodeGraph) // FUNCTION: SHH 0x10cba100
{
	TNodeGraphTypeTreeItem* pItem = 0;

	for (int i = 0, n = Length(); i < n && !pItem; ++i)
	{
		TNodeGraphTypeTreeItem& item = At(i);
		pItem = strNodeGraph == item.m_pszCaption ? &item : item.m_aNodeGraphChildrenArray.FindNodeGraphTypeTreeItem(strNodeGraph);
	}
	return pItem;

}
// Adds a node type below the innermost pushed type, or at the top level if none is pushed.
TNodeGraphTypeTreeItem* TNodeGraphManager::AddNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // FUNCTION: SHH 0x10cba190
{
	TNodeGraphTypeTreeItemArray& items = m_aNodeGraphTreeStack.IsEmpty() ? m_aNodeGraphTreeArray : m_aNodeGraphTreeStack.Back()->m_aNodeGraphChildrenArray;
	TNodeGraphTypeTreeItem* pItem = &items.AddAndGet(TNodeGraphTypeTreeItem());
	pItem->m_fnGraphNodeConstruct = fnGraphNodeConstruct;
	pItem->m_pszCaption = pszCaption;
	return pItem;

}
// Creates a node graph of the type with this caption, or returns null if the type is unknown.
TNodeGraph_Base* TNodeGraphManager::CreateNodeGraph(const TString& strNodeGraph) // FUNCTION: SHH 0x10cba2b0
{
	TNodeGraphTypeTreeItem* pItem = FindNodeGraphTypeTreeItem(strNodeGraph);
	return pItem ? pItem->m_fnGraphNodeConstruct() : 0;
}
// Adds a node type and makes it the parent of all types added until PopNodeGraph().
void TNodeGraphManager::PushNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // FUNCTION: SHH 0x10cba2f0
{
	TNodeGraphTypeTreeItem* pItem = AddNodeGraph(fnGraphNodeConstruct, pszCaption);
	m_aNodeGraphTreeStack.Add(pItem);
}
void TNodeGraphManager::PushNodeGraphGroup(const char* pszGroup) // FUNCTION: SHH 0x10cba330
{
	PushNodeGraph(0, pszGroup);
}
// Ends the current parent type, so that later types are added one level higher.
void TNodeGraphManager::PopNodeGraph() // FUNCTION: SHH 0x10cba350
{
	m_aNodeGraphTreeStack.Pop();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cba410 ??1TNodeGraphTypeTreeItem@@QAE@XZ
// FUNCTION: SHH 0x10cba440 ??_ETNodeGraphTypeTreeItemArray@@UAEPAXI@Z
// FUNCTION: SHH 0x10cba860 ??_E?$TArray@UTNodeGraphTypeTreeItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cba480 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@XZ
// FUNCTION: SHH 0x10cba500 ??1?$TArray@UTNodeGraphTypeTreeItem@@@@UAE@XZ
// FUNCTION: SHH 0x10cba600 ?OnHeapSwitch@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ
// FUNCTION: SHH 0x10cba640 ?OnHeapReset@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ
// FUNCTION: SHH 0x10cba710 ?At@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAUTNodeGraphTypeTreeItem@@H@Z
// FUNCTION: SHH 0x10cba800 ?Pop@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEPAUTNodeGraphTypeTreeItem@@XZ
// FUNCTION: SHH 0x10cba8a0 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEHABUTNodeGraphTypeTreeItem@@@Z
// FUNCTION: SHH 0x10cbab60 ??$Destroy@PAUTNodeGraphTypeTreeItem@@@opt@@YAXPAUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH 0x10cbabd0 ?At@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEAAPAUTNodeGraphTypeTreeItem@@H@Z
// FUNCTION: SHH 0x10cbacc0 ?Add@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEHABQAUTNodeGraphTypeTreeItem@@@Z
// FUNCTION: SHH 0x10cbae20 ?Erase@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXPAPAUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH 0x10cbaf00 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10cbafd0 ?Expand@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10cbb070 ?MoveToNewBuffer@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXXZ
// FUNCTION: SHH 0x10cbb130 ?Expand@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10cbb1d0 ?MoveToNewBuffer@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXXZ
// FUNCTION: SHH 0x10cbb280 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXABU1@@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10cbb310 ?SetAllocLength@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXH@Z
// FUNCTION: SHH 0x10cbb4c0 ?Allocate@?$TArray@UTNodeGraphTypeTreeItem@@@@CAPAUTNodeGraphTypeTreeItem@@H@Z
// FUNCTION: SHH 0x10cbb510 ??$UninitializedCopy@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z
// FUNCTION: SHH 0x10cbb580 ?SetAllocLength@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXH@Z
// FUNCTION: SHH 0x10cbb730 ?Allocate@?$TArray@PAUTNodeGraphTypeTreeItem@@@@CAPAPAUTNodeGraphTypeTreeItem@@H@Z
// FUNCTION: SHH 0x10cbb780 ?Erase@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPAUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH 0x10cbb890 ??$Add@PBUTNodeGraphTypeTreeItem@@@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPBUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH 0x10cbb8d0 ??$Move@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z
// FUNCTION: SHH 0x10cbb960 ??4?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAU0@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10cbba40 ??$placement_new@UTNodeGraphTypeTreeItem@@U1@@@YAPAUTNodeGraphTypeTreeItem@@PAXABU0@@Z
// FUNCTION: SHH 0x10cbbb00 ?Reset@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXXZ
