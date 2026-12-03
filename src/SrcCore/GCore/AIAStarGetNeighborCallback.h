#ifndef AIASTARGETNEIGHBORCALLBACK_H
#define AIASTARGETNEIGHBORCALLBACK_H

struct TAI;
struct TAIAStarNodeBase;

struct TAIAStarGetNeighborCallback
{
	void* m_pAStarBase; /* +0x004 */

	TAIAStarGetNeighborCallback(void* pAStarBase) : m_pAStarBase(pAStarBase) {}
	virtual unsigned int GetNeighbor(TAI*, TAIAStarNodeBase*, int) = 0;
	virtual float GetHeuristicDistance(TAIAStarNodeBase*) = 0;
	virtual bool IsSearchFinished(TAIAStarNodeBase*) = 0;
	virtual bool ValidateStartNode(TAIAStarNodeBase* pNode) { return true; }
}; // sizeof 0x8

#endif
