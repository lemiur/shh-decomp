#ifndef AIASTARPLANNER_H
#define AIASTARPLANNER_H

#include "AIAStarBase.h"
#include "AIAStarStorageLinkedList.hpp"
#include "AIWorldState.h"
#include "AIEnumValues.h"
#include "StdDynArray.h"
#include "Slayer/standard/StdPool.h"

struct TAI;
struct TString;
struct TAIAStarPlanner;
struct TAIActionBase;
struct TAIGoalBase;
struct TAIAStarStoragePlanner;

struct TAIAStarNodePlanner : public TAIAStarNodeBase
{
	TAIAStarNodePlanner();
	virtual ~TAIAStarNodePlanner();
	TAIWorldState m_worldStateCur; /* +0x020 */
	TAIWorldState m_worldStateGoal; /* +0x054 */
	TAIAStarPlanner* m_pAStar; /* +0x088 */
	virtual void RenderDebug(TAI* pAI) const;
	virtual void DebugText(TString& text, TAI* pAI) const;
}; // sizeof 0x8C

struct TAIAStarMapPlanner
{
	TAIAStarMapPlanner();
	~TAIAStarMapPlanner();
	int GetNumAStarNeighbors(TAI* pAI, TAIAStarNodePlanner* pAStarNode);
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNodePlanner* pAStarNode, int iNeighbor, TAIAStarStoragePlanner* pAStarStorage);
	void SetAStarFlags(unsigned int AStarNodeID, unsigned int dwFlags, unsigned int dwMask);
	unsigned int GetAStarFlags(unsigned int AStarNodeID);
	void SetupPotentialNeighbor(TAIAStarNodeBase* pAStarNodeParent, TAIAStarNodeBase* pAStarNodeChild) {}
	void FinalizeNeighbor(TAIAStarNodeBase* pAStarNodeChild) {}
	void VisitedNode(TAIAStarNodeBase* pNode) {}
	void BuildEffectActionsTable();
	void InitAStarMapPlanner(TAI* pAI);
	TAIActionBase* GetAIAction(unsigned int AStarNodeID);
protected:
	TAI* m_pAI; /* +0x000 */
	TArray<TArray<EAIActionType> > m_dEffectActions; /* +0x004 */
	TArray<EAIActionType> m_dNeighborActions; /* +0x024 */
	int m_nNeighborActions; /* +0x044 */
	bool m_bEffectTableBuilt; /* +0x048 */
}; // sizeof 0x4C

struct TAIAStarGoalPlanner
{
	TAIAStarGoalPlanner();
	~TAIAStarGoalPlanner();
	void SetDestNode(unsigned int nodeID) { m_AStarNodeDestID = nodeID; }
	float GetHeuristicDistance(TAIAStarNodePlanner* pAStarNode);
	float GetActualCost(TAI* pAI, TAIAStarNodePlanner* pAStarNodeA, TAIAStarNodePlanner* pAStarNodeB);
	bool IsSearchFinished(TAIAStarNodePlanner* pAStarNode);
	bool IsAStarNodePassable(unsigned int nodeID) { return true; }
	void InitAStarGoalPlanner(TAI* pAI, TAIAStarMapPlanner* pAStarMapPlanner, TAIGoalBase* pGoal);
	bool IsPlanValid(TAIAStarNodePlanner* pAStarNode);
protected:
	unsigned int m_AStarNodeDestID; /* +0x000 */
	TAIAStarMapPlanner* m_pAStarMapPlanner; /* +0x004 */
	TAIGoalBase* m_pAIGoal; /* +0x008 */
	TAI* m_pAI; /* +0x00C */
}; // sizeof 0x10

struct TAIAStarStoragePlanner : public TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>
{
	void InitAStarStoragePlanner(TAIAStarPlanner* pAStarMachine);
	virtual TAIAStarNodePlanner* CreateAStarNode(unsigned int AStarNodeID);
	virtual void DestroyAStarNode(TAIAStarNodePlanner* pAStarNode);
protected:
	TAIAStarPlanner* m_pAIAStarMachine; /* +0x014 */
	TSimplePool<TAIAStarNodePlanner> m_NodePool; /* +0x018 */
}; // sizeof 0x38

struct TAIAStarPlanner : public TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>
{
	TAIAStarPlanner();
}; // sizeof 0x1C

#endif
