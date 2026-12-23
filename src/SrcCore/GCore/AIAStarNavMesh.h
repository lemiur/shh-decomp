#ifndef AIASTARNAVMESH_H
#define AIASTARNAVMESH_H
#include "XMLHeader.h"
#include "AIAStarBase.h"
#include "AIAStarGetNeighborCallback.h"
#include "AIEnumValues.h"
#include "AIAStarStorageLinkedList.hpp"
#include "StdDynArray.h"
#include "StdMathVector.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"

struct TNM_PathNode;
struct TAI;
struct TAIAStarStorageNavMesh;
struct TAIAStarGetNeighborCallback;
struct TAIAStarNavMesh;

struct TAIAStarNodeNavMesh : public TAIAStarNodeBase
{
	TAIAStarNodeNavMesh() : m_bActive(false), m_pPathNode(0), m_Flags(0) {} // FUNCTION: SHH 0x105da980
	virtual ~TAIAStarNodeNavMesh() {} // FUNCTION: SHH 0x105daa50
	void Set(TNM_PathNode* pPathNode);
	void Reset();
	float GetCost();
	bool m_bActive; /* +0x020 */
	TNM_PathNode* m_pPathNode; /* +0x024 */
	unsigned int m_Flags; /* +0x028 */
}; // sizeof 0x2C

struct TAIAStarGoalNavMesh
{
	TAIAStarGoalNavMesh();
	virtual ~TAIAStarGoalNavMesh();
	void SetFloodDistance(float fDistance) { m_fFloodDistanceSq = fDistance * fDistance; }
	float GetFloodDistanceSq() { return m_fFloodDistanceSq; }
	void SetFloodStartPos(const TVector& vStart) { m_vFloodStart = vStart; }
	void SetDestNode(unsigned int destNodeID);
	bool IsAStarNodePassable(unsigned int nodeID) { return true; }
	float GetHeuristicDistance(TAIAStarNodeNavMesh* pNode);
	float GetActualCost(TAI* pAI, TAIAStarNodeNavMesh* pNode, TAIAStarNodeNavMesh* pNeighbor);
	bool IsSearchFinished(TAIAStarNodeNavMesh* pNode);
	void Initialize(void* pMap) { m_pMap = pMap; }
	unsigned int GetDestNode() { return m_destNodeID; }
protected:
	unsigned int m_destNodeID; /* +0x010 */
	void* m_pMap; /* +0x014 */
	float m_fFloodDistanceSq; /* +0x018 */
	TVector m_vFloodStart; /* +0x020 */
}; // sizeof 0x30

struct TAIAStarMapNavMesh
{
	TAIAStarMapNavMesh();
	virtual ~TAIAStarMapNavMesh();
	int GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMesh* pNode);
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage);
	void SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask);
	unsigned int GetAStarFlags(unsigned int nodeID);
	void SetupPotentialNeighbor(TAIAStarNodeNavMesh* pAStarNodeParent, TAIAStarNodeNavMesh* pAStarNodeChild) {}
	void FinalizeNeighbor(TAIAStarNodeNavMesh* pAStarNodeChild);
	void VisitedNode(TAIAStarNodeNavMesh* pAStarNode);
	void SetAStar(void* pAStar) { m_pAStar = pAStar; }
	const TVector& GetNodePosition(unsigned int nodeID) const;
	TAIAStarNodeNavMesh* GetNodeByID(unsigned int nodeID);
	void UpdatePathData(bool bResetAll);
	void SetPathType(EAIPathType ePathType) { m_ePathType = ePathType; }
	EAIPathType GetPathType() { return m_ePathType; }
	void SetGoal(void* pGoal) { m_pGoal = pGoal; }
	void SetStartNode(unsigned int nodeID) { m_startNodeID = nodeID; }
	unsigned int GetStartNode() { return m_startNodeID; }
	void SetNodeCallback(void (*pCallback)(TAIAStarNodeNavMesh*, void*), void* pData);
	void SetNeighborCallback(TAIAStarGetNeighborCallback* pCallback);
	TAIAStarGetNeighborCallback* GetNeighborCallback() { return m_pNeighborCallback; }
	void ResetVisited() { m_nNodesVisited = 0; }
	unsigned int GetNumVisited() { return m_nNodesVisited; }
	void* GetAStar() { return m_pAStar; }
	void Reset();
protected:
	TAIAStarGetNeighborCallback* m_pNeighborCallback; /* +0x004 */
	void* m_pCallbackData; /* +0x008 */
	void (*m_pCallbackFn)(TAIAStarNodeNavMesh*, void*); /* +0x00C */
	TArray<TAIAStarNodeNavMesh> m_dNodes; /* +0x010 */
	EAIPathType m_ePathType; /* +0x030 */
	void* m_pAStar; /* +0x034 */
	void* m_pGoal; /* +0x038 */
	unsigned int m_startNodeID; /* +0x03C */
	unsigned int m_nNodesVisited; /* +0x040 */
}; // sizeof 0x44

struct TAIAStarStorageNavMesh : public TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>
{
	void InitAStarStoragePlanner(TAIAStarNavMesh* pAStarNM);
	TAIAStarStorageNavMesh() : m_pMap(0) {}
	virtual TAIAStarNodeNavMesh* CreateAStarNode(unsigned int AStarNodeID);
	virtual void DestroyAStarNode(TAIAStarNodeNavMesh* pAStarNode);
	void SetMap(TAIAStarMapNavMesh* pMap) { m_pMap = pMap; }
	void ClearVisitedNodeFlags();
protected:
	TAIAStarNavMesh* m_pAIAStarNM; /* +0x014 */
	TAIAStarMapNavMesh* m_pMap; /* +0x018 */
}; // sizeof 0x1C

struct TAIAStarNavMeshPathFind;

struct TAIAStarMapNavMeshPathFind : public TAIAStarMapNavMesh
{
	TAIAStarMapNavMeshPathFind() { m_pAStar = 0; }
	void SetAStar(TAIAStarNavMeshPathFind* pAStar) { m_pAStar = pAStar; }
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMesh* pNode, int iNeighbor, TAIAStarStorageNavMesh* pStorage);
}; // sizeof 0x44

struct TAIAStarGoalNavMeshPathFind : public TAIAStarGoalNavMesh
{
	TAIAStarGoalNavMeshPathFind() {}
	float GetHeuristicDistance(TAIAStarNodeNavMesh* pNode);
	bool IsSearchFinished(TAIAStarNodeNavMesh* pNode);
	TNMFaceLocater GetCachedGoalFace() { return m_goalFace; }
	void SetCachedGoalFace(const TNMFaceLocater& face) { m_goalFace = face; }
protected:
	TNMFaceLocater m_goalFace; /* +0x030 */
}; // sizeof 0x40

struct TAIAStarNavMesh : public TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>
{
	TAIAStarNavMesh() {}
}; // sizeof 0x1C

struct TAIAStarNavMeshPathFind : public TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>
{
	TAIAStarNavMeshPathFind() {}
}; // sizeof 0x1C

#endif
