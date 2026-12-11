#ifndef AINAVIGATIONMGR_NAVMESH_H
#define AINAVIGATIONMGR_NAVMESH_H

#include "AIDebug.h"
#include "AIPathFinder.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"

struct TAI;
struct TLineSegment;

struct TAINavigationMgr_NavMesh : public TAIObjectBase
{
	TAINavigationMgr_NavMesh();
	virtual ~TAINavigationMgr_NavMesh();
	void Initialize(TAI* pAI);
	void UpdateNavigation();
	const TAIPath& GetCurrentPath() { return m_currentPath; }
	int GetPreviousNodeIndex() { return m_iPrevNode; }
	TNM_PathNode* GetPathNodeByID(int pathNodeID);
	virtual void NotifyDatabaseRefreshed();

protected:
	void AdvancePath(unsigned int iIncrement, bool bRefreshMovement);
	void MoveToNodeInCurrentPath(unsigned int iCurrentIndex);
	void MoveToPosition(const TVector& vPos);
	bool SetPathTo(const TVector& vDestPos, const TVector* vAvoidPos, float fAvoidRadius);
	void SetNavDone();
	void SetPathDone();
	void SetupDirectMovement();
	bool IsPathValid(const TVector& vDestPos);
	bool SlideComplete();
	void StringPullPath();
	bool OptimizeCurrentPath();
	void CheckNodeArrival();
	void GetDirectionAverage(TVector&);
	bool IsWalkable(const TVector& vDestPos, const TVector* pStartPos, bool bNoOptimize);
	void ClearWalkableOptimizations();
	void UpdateConstants();
	TNMFaceLocater GetSharedFace(TNM_PathNode* pNode1, TNM_PathNode* pNode2);
	void HeatPath(TAIPath& path);
	void CoolPath(TAIPath& path, float fElapsed);
	void ClearHeat(TAIPath& path);
	bool StringPull_IntersectSegments(TLineSegment& E, TLineSegment& L, TVector& vIntersectPos);

	TAI* m_pAI; /* +0x004 */
	TVector m_vDestPos; /* +0x010 */
	bool m_bNavigationSet; /* +0x020 */
	TAIPath m_currentPath; /* +0x030 */
	unsigned int m_iPrevNode; /* +0x0A0 */
	TNMFaceLocater m_lastFaceWhenOptimized; /* +0x0A4 */
	float m_fLastKnowledgeResetTime; /* +0x0A8 */
	bool m_bPrevWalkableResult; /* +0x0AC */
	float m_fNextWalkableCheckTime; /* +0x0B0 */
	float m_fLastPathTime; /* +0x0B4 */
	bool m_bUsedStraightPath; /* +0x0B8 */
}; // sizeof 0xC0

#endif
