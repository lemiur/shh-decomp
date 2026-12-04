#ifndef AIASTARPATHNODENEIGHBORCALLBACKS_H
#define AIASTARPATHNODENEIGHBORCALLBACKS_H

#include "AIAStarGetNeighborCallback.h"

struct TPathNode_PathFind_Standard : public TAIAStarGetNeighborCallback
{
	TPathNode_PathFind_Standard(void* pAStarBase);

	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode);
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode);
};

struct TPathNode_FloodFill_AcceptAllNodes : public TAIAStarGetNeighborCallback
{
	TPathNode_FloodFill_AcceptAllNodes(void* pAStarBase);

	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode);
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode);
};

#endif
