#ifndef AIASTARMANHATTAN_H
#define AIASTARMANHATTAN_H

#include "AIAStarBase.h"
#include "AIAStarStorageLinkedList.hpp"
#include "StdMap.h"

struct TAI;
struct TAIAStarMap2D;
struct TAIAStarStorageManhattan;

struct TAIAStarNode2D : public TAIAStarNodeBase
{
	TAIAStarNode2D() // FUNCTION: SHH 0x105d8140
		: X(0.0f), Y(0.0f), m_Flags(0)
	{
	}
	virtual ~TAIAStarNode2D() {}
	void Set(float x, float y, float c) { X = x; Y = y; cost = c; }
	float X; /* +0x020 */
	float Y; /* +0x024 */
	float cost; /* +0x028 */
	TArray<unsigned int> m_dNeighbors; /* +0x02C */
	unsigned int m_Flags; /* +0x04C */
}; // sizeof 0x50

struct TAIAStarGoalManhattan
{
	TAIAStarGoalManhattan();
	~TAIAStarGoalManhattan();
	void SetDestNode(unsigned int destNodeID);
	bool IsAStarNodePassable(unsigned int nodeID) { return true; }
	float GetHeuristicDistance(TAIAStarNode2D* pNode);
	float GetActualCost(TAI* pAI, TAIAStarNode2D* pNode, TAIAStarNode2D* pNeighbor);
	bool IsSearchFinished(TAIAStarNode2D* pNode);
	void Initialize(TAIAStarMap2D* pMap) { m_pMap = pMap; }
protected:
	unsigned int m_destNodeID; /* +0x000 */
	TAIAStarMap2D* m_pMap; /* +0x004 */
}; // sizeof 0x8

struct TAIAStarMap2D
{
	TAIAStarMap2D();
	~TAIAStarMap2D();
	int GetNumAStarNeighbors(TAI* pAI, TAIAStarNode2D* pNode);
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNode2D* pNode, int iNeighbor, TAIAStarStorageManhattan* pStorage);
	void SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask);
	unsigned int GetAStarFlags(unsigned int nodeID);
	void SetupPotentialNeighbor(TAIAStarNode2D*, TAIAStarNode2D*) {}
	void FinalizeNeighbor(TAIAStarNode2D*) {}
	TAIAStarNode2D* GetNodeByID(unsigned int nodeID);
	void AddNode(unsigned int nodeID, float fX, float fY, float fCost, char* nodeName, TArray<unsigned int>& neighbors);
	void ClearNodes();
	struct TNode
	{
		unsigned int nodeID; /* +0x000 */
		TAIAStarNode2D* pNode; /* +0x004 */
	}; // sizeof 0x8
protected:
	TMap<unsigned int, TAIAStarMap2D::TNode*> m_dNodes; /* +0x000 */
}; // sizeof 0x40

struct TAIAStarStorageManhattan : public TAIAStarStorageLinkedList<TAIAStarNode2D, TAIAStarMap2D>
{
	TAIAStarStorageManhattan();
}; // sizeof 0x14

#endif
