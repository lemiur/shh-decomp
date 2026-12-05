#ifndef AIASTARNAVMESHFACE_H
#define AIASTARNAVMESHFACE_H

#include "AIAStarBase.h"
#include "AIAStarNavMesh.h"
#include "AIAStarGetNeighborCallback.h"
#include "AIAStarStorageLinkedList.hpp"
#include "StdDynArray.h"
#include "StdMap.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"

struct TAI;
struct TAIAStarStorageNavMeshFace;
struct TAIAStarGoalNavMeshFace;
struct TAIAStarMapNavMeshFace;
struct TAIAStarNavMeshFace;
struct IObject;
struct TAIAStarGetNeighborCallback;

struct TAIAStarNodeNavMeshFace : public TAIAStarNodeBase
{
	TAIAStarNodeNavMeshFace() : m_bActive(false), m_FaceNode(), m_Flags(0) {} // FUNCTION: SHH 0x105de3c0
	virtual ~TAIAStarNodeNavMeshFace() {} // FUNCTION: SHH 0x105de4a0
	void Set(TNMFaceLocater& faceNode);
	void Reset();
	bool m_bActive; /* +0x020 */
	TNMFaceLocater m_FaceNode; /* +0x022 */
	unsigned int m_Flags; /* +0x028 */
}; // sizeof 0x2C

struct TAIAStarGoalNavMeshFace : public TAIAStarGoalNavMesh
{
	TAIAStarGoalNavMeshFace();
	virtual ~TAIAStarGoalNavMeshFace();
	void SetFloodDistance(float fDistance) { m_fFloodDistanceSq = fDistance * fDistance; }
	float GetFloodDistanceSq() { return m_fFloodDistanceSq; }
	void SetFloodStartPos(const TVector& vStart) { m_vFloodStart = vStart; }
	void SetDestNode(unsigned int destNodeID);
	bool IsAStarNodePassable(unsigned int nodeID) { return true; }
	float GetHeuristicDistance(TAIAStarNodeNavMeshFace* pNode);
	float GetActualCost(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, TAIAStarNodeNavMeshFace* pNeighbor);
	bool IsSearchFinished(TAIAStarNodeNavMeshFace* pNode);
	void Initialize(TAIAStarMapNavMeshFace* pMap) { m_pMap = pMap; }
	void Reset();
protected:
	unsigned int m_destNodeID; /* +0x030 */
	TAIAStarMapNavMeshFace* m_pMap; /* +0x034 */
	float m_fFloodDistanceSq; /* +0x038 */
	TVector m_vFloodStart; /* +0x040 */
}; // sizeof 0x50

struct TAIAStarMapNavMeshFace
{
	friend struct TAIAStarGoalNavMeshFace;
	TAIAStarMapNavMeshFace();
	virtual ~TAIAStarMapNavMeshFace();
	int GetNumAStarNeighbors(TAI* pAI, TAIAStarNodeNavMeshFace* pNode);
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage);
	void SetAStarFlags(unsigned int nodeID, unsigned int dwFlags, unsigned int dwMask);
	unsigned int GetAStarFlags(unsigned int nodeID);
	void SetupPotentialNeighbor(TAIAStarNodeNavMeshFace* pAStarNodeParent, TAIAStarNodeNavMeshFace* pAStarNodeChild) {}
	void FinalizeNeighbor(TAIAStarNodeNavMeshFace* pAStarNodeChild);
	void VisitedNode(TAIAStarNodeNavMeshFace* pAStarNode);
	void GetNodePosition(unsigned int nodeID, TVector& pos) const;
	TAIAStarNodeNavMeshFace* GetNodeByID(unsigned int nodeID);
	void UpdatePathData(bool bResetAll);
	void Reset();
	void SetPathType(EAIPathType ePathType) { m_ePathType = ePathType; }
	EAIPathType GetPathType() { return m_ePathType; }
	void SetGoal(TAIAStarGoalNavMeshFace* pGoal) { m_pGoal = pGoal; }
	void SetStartNode(unsigned int nodeID);
	unsigned int GetStartNode() { return m_startNodeID; }
	void SetObj(IObject* pObj) { m_pObject = pObj; }
	IObject* GetObj() { return m_pObject; }
	void SetNodeCallback(void (*pCallback)(TAIAStarNodeNavMeshFace*, void*), void* pData) { m_pCallbackFn = pCallback; m_pCallbackData = pData; }
	void SetNeighborCallback(TAIAStarGetNeighborCallback* pCallback) { m_pNeighborCallback = pCallback; }
	unsigned int FaceLocaterToNodeID(const TNMFaceLocater& areaface);
	TNMFaceLocater& GetFaceLocater(unsigned int nodeID);
protected:
	TAIAStarGetNeighborCallback* m_pNeighborCallback; /* +0x004 */
	void* m_pCallbackData; /* +0x008 */
	void (*m_pCallbackFn)(TAIAStarNodeNavMeshFace*, void*); /* +0x00C */
	TArray<TAIAStarNodeNavMeshFace> m_dNodes; /* +0x010 */
	EAIPathType m_ePathType; /* +0x030 */
	TAIAStarGoalNavMeshFace* m_pGoal; /* +0x034 */
	unsigned int m_startNodeID; /* +0x038 */
	IObject* m_pObject; /* +0x03C */
}; // sizeof 0x40

struct TAIAStarStorageNavMeshFace : public TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>
{
	static const unsigned int s_nodeCacheSize = 64;
	void InitAStarStoragePlanner(TAIAStarNavMeshFace* pAStarNM);
	TAIAStarStorageNavMeshFace() : m_pMap(0), m_iNextFreeNode(0) { ReserveCache(s_nodeCacheSize); } // FUNCTION: SHH 0x106a5bb0
	virtual TAIAStarNodeNavMeshFace* CreateAStarNode(unsigned int AStarNodeID);
	virtual void DestroyAStarNode(TAIAStarNodeNavMeshFace* pAStarNode);
	void SetMap(TAIAStarMapNavMeshFace* pMap) { m_pMap = pMap; }
	void ClearVisitedNodeFlags();
protected:
	TAIAStarNavMeshFace* m_pAIAStarNM; /* +0x014 */
	void ReserveCache(unsigned int nAddRecords);
	TAIAStarMapNavMeshFace* m_pMap; /* +0x018 */
	TArray<TAIAStarNodeNavMeshFace> m_dNodeCache; /* +0x01C */
	int m_iNextFreeNode; /* +0x03C */
	TMap<TAIAStarNodeNavMeshFace*, int> m_dNodePtrLookup; /* +0x040 */
}; // sizeof 0x80

struct TAIAStarMapNavMeshFaceStraightPath : public TAIAStarMapNavMeshFace
{
	unsigned int GetAStarNeighbor(TAI* pAI, TAIAStarNodeNavMeshFace* pNode, int iNeighbor, TAIAStarStorageNavMeshFace* pStorage);
}; // sizeof 0x40

struct TAIAStarGoalNavMeshFaceStraightPath : public TAIAStarGoalNavMeshFace
{
	TAIAStarGoalNavMeshFaceStraightPath() : m_nStartNodeID(0) { m_vStart.Zero(); m_vEnd.Zero(); } // FUNCTION: SHH 0x106aaa00
	void Initialize(TAIAStarMapNavMeshFace* pMap, const TVector& vStart, const TVector& vEnd, int nStartNodeID, int nEndNodeID)
	{
		m_pMap = pMap;
		m_vStart = vStart;
		m_vEnd = vEnd;
		m_nStartNodeID = nStartNodeID;
		m_destNodeID = nEndNodeID;
	}
	const TVector& GetStraightPathStart() { return m_vStart; }
	const TVector& GetStraightPathEnd() { return m_vEnd; }
	int GetStartNodeID() { return m_nStartNodeID; }
	int GetEndNodeID() { return m_nEndNodeID; }
protected:
	TVector m_vStart; /* +0x050 */
	TVector m_vEnd; /* +0x060 */
	int m_nStartNodeID; /* +0x070 */
	int m_nEndNodeID; /* +0x074 */
}; // sizeof 0x80

struct TAIAStarNavMeshFace : public TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>
{
	TAIAStarNavMeshFace() {}
	void Reset();
}; // sizeof 0x1C

struct TAIAStarNavMeshFaceStraightPath : public TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>
{
	TAIAStarNavMeshFaceStraightPath() {}
	void Reset();
}; // sizeof 0x1C

#endif
