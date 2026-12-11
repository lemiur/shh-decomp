#ifndef AIPATHFINDER_H
#define AIPATHFINDER_H

#include "StdMathVector.h"
#include "StdDynArray.h"
#include "AITools.h"
#include "AIAStarNavMeshFace.h"
struct TString;

struct TNM_PathNode;

struct TAIPathNode
{
	TNM_PathNode* pPathNode; /* +0x000 */
	TVector vUsePos; /* +0x010 */
}; // sizeof 0x20

struct TAIPath
{
	int currentStepIndex; /* +0x000 */
	TArray<TAIPathNode> dPathNodes; /* +0x004 */

	TAIPath() : currentStepIndex(-1) {}
	bool IsComplete() const { return dPathNodes.Length() == 0 || currentStepIndex >= dPathNodes.Length(); }
	TAIPathNode* CurrentNode() { if (currentStepIndex >= dPathNodes.Length() || currentStepIndex < 0) return 0; return &dPathNodes[currentStepIndex]; }
	unsigned int GetLength() const { return dPathNodes.Length(); }
	TAIPath& operator=(const TAIPath& otherPath)
	{
		if (this == &otherPath)
			return *this;
		dPathNodes.Clear();
		dPathNodes.Add(otherPath.dPathNodes);
		currentStepIndex = otherPath.currentStepIndex;
		m_currentSpline = otherPath.m_currentSpline;
		return *this;
	}
	void Output();
	TString ToString() const;

	TBezierCurve m_currentSpline; /* +0x030 */
}; // sizeof 0x70

struct TAIAStarNodeNavMesh;

struct TAIPathFinder
{
	TAIPathFinder(); // aipathfinder.cpp:70
	~TAIPathFinder(); // aipathfinder.cpp:75
	void Initialize(); // aipathfinder.cpp:87
	void Reset(); // aipathfinder.cpp:107
	bool HasPath(TAI* pAI, const TVector& vDestPos, EAIPathType ePathTypeOverride); // aipathfinder.cpp:317
	bool HasPath(TAI* pAI, const TVector& vDestPos, const TNMFaceLocater& destPoly, EAIPathType ePathTypeOverride); // aipathfinder.cpp:334
	bool HasSafePath(TAI* pAI, const TVector& vDestPos); // aipathfinder.cpp:374
	bool HasSafePath(TAI* pAI, const TVector& vDestPos, const TNMFaceLocater& destPoly); // aipathfinder.cpp:390
	bool FindPath(TAI* pAI, const TVector& vDest, TAIPath& path, EAIPathType ePathTypeOverride); // aipathfinder.cpp:458
	bool FindPath(TAI* pAI, const TVector& vDest, const TNMFaceLocater& destFace, TAIPath& path, EAIPathType ePathTypeOverride); // aipathfinder.cpp:509
	bool FindPath(TAI* pAI, const TNMFaceLocater& endFace, int nStartID, int nEndID, TAIPath& path, EAIPathType ePathTypeOverride); // aipathfinder.cpp:535
	bool FindPath(TAI* pAI, const TVector& vStart, const TVector& vDest, TAIPath& path, EAIPathType ePathTypeOverride); // aipathfinder.cpp:473
	bool StraightPathExists(TAI* pAI, const TVector& vEndPos, const TVector* pvStartPos, const TNMFaceLocater* pEndPoly); // aipathfinder.cpp:630
protected:
	bool BuildPath(TAIAStarNodeNavMesh* pStartNode, TAIPath& path); // aipathfinder.cpp:739
	void PrepareForAStar(const TNMFaceLocater& endFace, int nodeStart, int nodeEnd, EAIPathType ePathType); // aipathfinder.cpp:779
	void PrepareForAStarStraightPath(const TVector& vStart, const TVector& vEnd, int nodeStart, int nodeEnd); // aipathfinder.cpp:791
	bool GetClosestNodes(TAI* pAI, const TVector& vStart, const TVector& vEnd, int& nStartID, int& nEndID); // aipathfinder.cpp:125
	bool GetClosestFace(TAI* pAI, const TVector& vPos, TNMFaceLocater& faceLocator, bool bStrict); // aipathfinder.cpp:166
	bool GetClosestNodeOnFace(TAI* pAI, const TVector& vFrom, const TVector& vClosestTo, const TNMFaceLocater& face, int& nID); // aipathfinder.cpp:213
	TAIAStarNavMeshPathFind m_AStar; /* +0x000 */
	TAIAStarMapNavMeshPathFind m_AStarMap; /* +0x01C */
	TAIAStarStorageNavMesh m_AStarStorage; /* +0x060 */
	TAIAStarGoalNavMeshPathFind m_AStarGoal; /* +0x080 */
	TAIAStarNavMeshFaceStraightPath m_AStarStraightPath; /* +0x0C0 */
	TAIAStarMapNavMeshFaceStraightPath m_AStarMapStraightPath; /* +0x0DC */
	TAIAStarGoalNavMeshFaceStraightPath m_AStarGoalStraightPath; /* +0x120 */
	TAIAStarStorageNavMeshFace m_AStarStorageStraightPath; /* +0x1A0 */
}; // sizeof 0x220

#endif
