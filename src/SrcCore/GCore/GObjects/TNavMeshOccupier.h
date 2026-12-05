#ifndef TNAVMESHOCCUPIER_H
#define TNAVMESHOCCUPIER_H
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"
#include "../AINavMeshFloodFiller.h"
#include "../AIAStarFaceNodeNeighborCallbacks.h"
#include "StdDynArray.h"
struct IObject;
struct TVector;
struct TNavMeshOccupier {
	bool m_bNMUpdateOnce; /* +0x000 */
	bool m_bNMUpdateEveryTick; /* +0x001 */
	bool m_bManagedTick; /* +0x002 */
	bool m_bFloodFillBlocking; /* +0x003 */
	TNMFaceLocater m_NM_NearestFace; /* +0x004 */
	TNMEdgeLocater m_NM_NearestEdge; /* +0x008 */
	TAINavMeshFaceFloodFiller m_NavFaceSearch; /* +0x00C */
	TFaceNode_FloodFill_FaceBlockedByObject m_AStarCallback_FaceBlocked; /* +0x010 */
	TFaceNode_FloodFill_FaceAABBToObjectAABB_Overlap m_AStarCallback_AABBOverlap; /* +0x018 */
	int m_TickTimerUnBlock; /* +0x038 */
	int m_TickTimerReTest; /* +0x03C */
	bool m_bDoUnBlocking; /* +0x040 */
	bool m_bForceUpdateIfMoving; /* +0x041 */
	bool m_bUseRigidBodyVel; /* +0x042 */
	float m_fNodeShiftEdgeBuffer; /* +0x044 */
private:
	void UpdateNavmesh(IObject* pObj); // tnavmeshoccupier.cpp:746
public:
	unsigned int m_blockerID; /* +0x048 */
	TArray<TNMFaceLocater> m_BlockedFaces; /* +0x04C */
	TNavMeshOccupier(); // tnavmeshoccupier.cpp:274
	~TNavMeshOccupier(); // tnavmeshoccupier.cpp:280
	void RegisterObject(IObject* pObj); // tnavmeshoccupier.cpp:294
	void UnregisterBlocker(); // tnavmeshoccupier.cpp:320
	void Reset(); // tnavmeshoccupier.cpp:286
	unsigned int GetBlockerID() { return m_blockerID; } // tnavmeshoccupier.h:48
	const TNMFaceLocater& GetNearestFace() { return m_NM_NearestFace; } // tnavmeshoccupier.h:50
	const TNMEdgeLocater& GetNearestEdge() { return m_NM_NearestEdge; }
	void UpdateCurrentFace(IObject* pObj); // tnavmeshoccupier.cpp:714
	void ProcessBlockedNodes(IObject* pObj); // tnavmeshoccupier.cpp:428
	void ResetBlockedFaces(IObject* pObj); // tnavmeshoccupier.cpp:632
	void UpdateOnce() { m_bNMUpdateOnce = true; } // tnavmeshoccupier.h:57
	void UpdateOn() { m_bNMUpdateEveryTick = true; } // tnavmeshoccupier.h:58
	void UpdateOff() { m_bNMUpdateEveryTick = false; }
	bool IsUpdateOn() const { return m_bNMUpdateEveryTick; }
	void ManageTickOn() { m_bManagedTick = true; }
	void ManageTickOff() { m_bManagedTick = false; }
	void FloodFillBlockingOn() { m_bFloodFillBlocking = true; }
	void FloodFillBlockingOff() { m_bFloodFillBlocking = false; }
	void UseRigidBodyVelocity(bool bState) { m_bUseRigidBodyVel = bState; } // tnavmeshoccupier.h:73
	void Tick(IObject* pObj); // tnavmeshoccupier.cpp:867
	void ManagedTick(IObject* pObj); // tnavmeshoccupier.cpp:879
	void BlockNavMesh(IObject* pObj); // tnavmeshoccupier.cpp:385
	void UnBlockNavMesh(IObject* pObj); // tnavmeshoccupier.cpp:694
	void FindNearestFace(IObject* pObj); // tnavmeshoccupier.cpp:332
	bool IsMoving(IObject* pObj); // tnavmeshoccupier.cpp:931
	void GetObjectPosition(IObject* pObj, TVector& vPos); // tnavmeshoccupier.cpp:730
	static float GetObjectMass(IObject* pObj); // tnavmeshoccupier.cpp:892
};
#endif
