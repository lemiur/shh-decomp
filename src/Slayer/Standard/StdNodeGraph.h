#ifndef STDNODEGRAPH_H
#define STDNODEGRAPH_H

#include "StdDynArray.h"
#include "StdString.h"

struct TNodeGraph_Base;
struct TNodeGraphTypeTreeItem;

struct TNodeGraphTypeTreeItemArray : public TArray<TNodeGraphTypeTreeItem>
{
	TNodeGraphTypeTreeItem* FindNodeGraphTypeTreeItem(const TString& strNodeGraph);
};

struct TNodeGraphTypeTreeItem
{
	typedef TNodeGraph_Base* (*TFnGraphNodeConstruct)();

	const char* m_pszCaption;
	TFnGraphNodeConstruct m_fnGraphNodeConstruct;
	TNodeGraphTypeTreeItemArray m_aNodeGraphChildrenArray;
};

struct TNodeGraphManager
{
	virtual void DefineNodeGraphs() = 0;
	virtual TNodeGraph_Base* CreateNodeGraph(const TString& strNodeGraph);
	TNodeGraphTypeTreeItem* FindNodeGraphTypeTreeItem(const TString& strNodeGraph)
	{
		return m_aNodeGraphTreeArray.FindNodeGraphTypeTreeItem(strNodeGraph);
	}

	TNodeGraphTypeTreeItemArray m_aNodeGraphTreeArray;
protected:
	virtual TNodeGraphTypeTreeItem* AddNodeGraph(TNodeGraphTypeTreeItem::TFnGraphNodeConstruct fnGraphNodeConstruct, const char* pszCaption);
	virtual void PushNodeGraph(TNodeGraphTypeTreeItem::TFnGraphNodeConstruct fnGraphNodeConstruct, const char* pszCaption);
	virtual void PushNodeGraphGroup(const char* pszGroup);
	virtual void PopNodeGraph();

	TArray<TNodeGraphTypeTreeItem*> m_aNodeGraphTreeStack;
};

#endif
