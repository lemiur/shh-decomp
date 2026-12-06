#ifndef AIASTARFACENODENEIGHBORCALLBACKS_H
#define AIASTARFACENODENEIGHBORCALLBACKS_H

#include "AIAStarGetNeighborCallback.h"
#include "../../Slayer/Standard/StdMathBound.h"

struct TAI;
struct TAIAStarNodeBase;
struct IAIHintRegion;
struct TAIAStarNavMeshFace;
struct TNavMesh;
struct TNMFaceLocater;

struct TFaceNode_FloodFill_FaceInAIRegion : public TAIAStarGetNeighborCallback /* +0x0 */ {
	TFaceNode_FloodFill_FaceInAIRegion(void* pAStarBase) : TAIAStarGetNeighborCallback(pAStarBase), m_pRegion(0) {}
	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode) { return 1.0f; } // FUNCTION: SHH 0x106c68b0
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode) { return false; } // FUNCTION: SHH 0x106c68d0
	void SetRegion(IAIHintRegion* pRegion) { m_pRegion = pRegion; }
	unsigned int TestFace(TAIAStarNavMeshFace* pAStar, TNavMesh* pNavMesh, const TBoundBox& regionBound, const TNMFaceLocater& face);

private:
	IAIHintRegion* m_pRegion; /* +0x008 */
}; // sizeof 0xC

struct TFaceNode_FloodFill_FaceBlockedByObject : public TAIAStarGetNeighborCallback /* +0x0 */ {
	TFaceNode_FloodFill_FaceBlockedByObject(void* pAStarBase) : TAIAStarGetNeighborCallback(pAStarBase) {}
	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode) { return 1.0f; }
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode) { return false; }
}; // sizeof 0x8

struct TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap : public TAIAStarGetNeighborCallback /* +0x0 */ {
	TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap(void* pAStarBase) : TAIAStarGetNeighborCallback(pAStarBase) {}
	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode) { return 1.0f; }
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode) { return false; }
	void SetObjBound(TBoundBox& Bound) { m_ObjBound = Bound; }
	unsigned int TestFace(TAIAStarNavMeshFace* pAStar, TNavMesh* pNavMesh, TNMFaceLocater& face);

private:
	TBoundBox m_ObjBound; /* +0x008 */
}; // sizeof 0x20

struct TFaceNode_FloodFill_ObjectCenterToFaceCenter_GoalDistance : public TAIAStarGetNeighborCallback /* +0x0 */ {
	TFaceNode_FloodFill_ObjectCenterToFaceCenter_GoalDistance(void* pAStarBase) : TAIAStarGetNeighborCallback(pAStarBase) {}
	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode) { return 1.0f; }
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode) { return false; }
}; // sizeof 0x8

struct TFaceNode_FloodFill_AcceptEveryNeighbor : public TAIAStarGetNeighborCallback /* +0x0 */ {
	TFaceNode_FloodFill_AcceptEveryNeighbor(void* pAStarBase) : TAIAStarGetNeighborCallback(pAStarBase) {}
	virtual unsigned int GetNeighbor(TAI* pAI, TAIAStarNodeBase* pNode, int iNeighbor);
	virtual float GetHeuristicDistance(TAIAStarNodeBase* pNode) { return 1.0f; }
	virtual bool IsSearchFinished(TAIAStarNodeBase* pNode) { return false; }
}; // sizeof 0x8

#endif
