#include "StdNodeGraph.h"
#include "StdDynArray.hpp"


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

TNodeGraphTypeTreeItem* TNodeGraphManager::AddNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // STUB: SHH 0x10cba190 // Node insertion still differs in its inline array growth and temporaries.
{
	TNodeGraphTypeTreeItemArray& items = m_aNodeGraphTreeStack.IsEmpty() ? m_aNodeGraphTreeArray : m_aNodeGraphTreeStack.Back()->m_aNodeGraphChildrenArray;
	items.Add(TNodeGraphTypeTreeItem());
	TNodeGraphTypeTreeItem* pItem = &items.Back();
	pItem->m_fnGraphNodeConstruct = fnGraphNodeConstruct;
	pItem->m_pszCaption = pszCaption;
	return pItem;

}

TNodeGraph_Base* TNodeGraphManager::CreateNodeGraph(const TString& strNodeGraph) // FUNCTION: SHH 0x10cba2b0
{
	TNodeGraphTypeTreeItem* pItem = FindNodeGraphTypeTreeItem(strNodeGraph);
	return pItem ? pItem->m_fnGraphNodeConstruct() : 0;
}

void TNodeGraphManager::PushNodeGraph(TNodeGraph_Base*(*fnGraphNodeConstruct)(), const char* pszCaption) // FUNCTION: SHH 0x10cba2f0
{
	TNodeGraphTypeTreeItem* pItem = AddNodeGraph(fnGraphNodeConstruct, pszCaption);
	m_aNodeGraphTreeStack.Add(pItem);
}
void TNodeGraphManager::PushNodeGraphGroup(const char* pszGroup) // FUNCTION: SHH 0x10cba330
{
	PushNodeGraph(0, pszGroup);
}

void TNodeGraphManager::PopNodeGraph() // STUB: SHH 0x10cba350 // The shared array Pop path leaves an extra stack slot in the caller.
{
	m_aNodeGraphTreeStack.Pop();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cba410 ??1TNodeGraphTypeTreeItem@@QAE@XZ
// FUNCTION: SHH 0x10cba440 ??_ETNodeGraphTypeTreeItemArray@@UAEPAXI@Z
// FUNCTION: SHH 0x10cba860 ??_E?$TArray@UTNodeGraphTypeTreeItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cba480 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@XZ
// STUB: SHH 0x10cba500 ??1?$TArray@UTNodeGraphTypeTreeItem@@@@UAE@XZ // The tree-item array destructor has different inlined destruction temporaries.
// FUNCTION: SHH 0x10cba600 ?OnHeapSwitch@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ
// STUB: SHH 0x10cba640 ?OnHeapReset@?$TArray@UTNodeGraphTypeTreeItem@@@@UAEXXZ // The tree-item array heap reset has different inlined destruction temporaries.
// FUNCTION: SHH 0x10cba710 ?At@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAUTNodeGraphTypeTreeItem@@H@Z
// STUB: SHH 0x10cba800 ?Pop@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEPAUTNodeGraphTypeTreeItem@@XZ // The shared Pop template computes the erase range with an extra temporary.
// STUB: SHH 0x10cba8a0 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEHABUTNodeGraphTypeTreeItem@@@Z // Tree-item insertion expands a different deep-copy sequence.
// FUNCTION: SHH 0x10cbab60 ??$Destroy@PAUTNodeGraphTypeTreeItem@@@opt@@YAXPAUTNodeGraphTypeTreeItem@@0@Z
// FUNCTION: SHH 0x10cbabd0 ?At@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEAAPAUTNodeGraphTypeTreeItem@@H@Z
// STUB: SHH 0x10cbacc0 ?Add@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEHABQAUTNodeGraphTypeTreeItem@@@Z // Tree-item pointer insertion expands a different copy sequence.
// FUNCTION: SHH 0x10cbae20 ?Erase@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXPAPAUTNodeGraphTypeTreeItem@@0@Z
// STUB: SHH 0x10cbaf00 ??0?$TArray@UTNodeGraphTypeTreeItem@@@@QAE@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10cbafd0 ?Expand@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10cbb070 ?MoveToNewBuffer@?$TArray@UTNodeGraphTypeTreeItem@@@@AAEXXZ
// FUNCTION: SHH 0x10cbb130 ?Expand@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10cbb1d0 ?MoveToNewBuffer@?$TArray@PAUTNodeGraphTypeTreeItem@@@@AAEXXZ
// STUB: SHH 0x10cbb280 ?Add@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXABU1@@Z // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10cbb310 ?SetAllocLength@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXH@Z // Tree-item array resizing expands a different allocation and move sequence.
// STUB: SHH 0x10cbb4c0 ?Allocate@?$TArray@UTNodeGraphTypeTreeItem@@@@CAPAUTNodeGraphTypeTreeItem@@H@Z // Tree-item allocation uses a different raw-storage temporary.
// FUNCTION: SHH 0x10cbb510 ??$UninitializedCopy@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z
// STUB: SHH 0x10cbb580 ?SetAllocLength@?$TArray@PAUTNodeGraphTypeTreeItem@@@@QAEXH@Z // Tree-item pointer array resizing expands a different allocation and move sequence.
// STUB: SHH 0x10cbb730 ?Allocate@?$TArray@PAUTNodeGraphTypeTreeItem@@@@CAPAPAUTNodeGraphTypeTreeItem@@H@Z // Tree-item pointer allocation uses a different raw-storage temporary.
// FUNCTION: SHH 0x10cbb780 ?Erase@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPAUTNodeGraphTypeTreeItem@@0@Z
// STUB: SHH 0x10cbb890 ??$Add@PBUTNodeGraphTypeTreeItem@@@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXPBUTNodeGraphTypeTreeItem@@0@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10cbb8d0 ??$Move@PAUTNodeGraphTypeTreeItem@@PAU1@@opt@@YAXPAUTNodeGraphTypeTreeItem@@00@Z
// STUB: SHH 0x10cbb960 ??4?$TArray@UTNodeGraphTypeTreeItem@@@@QAEAAU0@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10cbba40 ??$placement_new@UTNodeGraphTypeTreeItem@@U1@@@YAPAUTNodeGraphTypeTreeItem@@PAXABU0@@Z
// STUB: SHH 0x10cbbb00 ?Reset@?$TArray@UTNodeGraphTypeTreeItem@@@@QAEXXZ // The current caller and inline paths do not emit this template instance out of line.
