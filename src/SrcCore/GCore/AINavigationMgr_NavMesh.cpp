#include "AINavigationMgr_NavMesh.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "AIMovement.h"
#include "GObjects/AI.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "StdMathLineSeg.h"
#include "AIMgr.h"
#include "GObjects/ICharacter.h"
#include "AIPathKnowledgeMgr.h"
















































// FUNCTION: SHH 0x106a49b0 ??_ETAINavigationMgr_NavMesh@@UAEPAXI@Z

TAINavigationMgr_NavMesh::TAINavigationMgr_NavMesh() // FUNCTION: SHH 0x106a0620
	: m_pAI(0), m_bNavigationSet(false), m_iPrevNode(0),
	  m_fLastKnowledgeResetTime(0.0f), m_bPrevWalkableResult(false),
	  m_fNextWalkableCheckTime(0.0f), m_fLastPathTime(0.0f), m_bUsedStraightPath(false)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAINavigationMgr_NavMesh::~TAINavigationMgr_NavMesh() // FUNCTION: SHH 0x106a0720
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









void TAINavigationMgr_NavMesh::Initialize(TAI* pAI) // FUNCTION: SHH 0x106a07a0
{
	m_pAI = pAI;

	UpdateConstants();
}

void TAINavigationMgr_NavMesh::UpdateConstants() // FUNCTION: SHH 0x106a07c0 (retail reserves four more stack bytes)
{
	TAIDB_ConstantsRecord* pConstants = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	// Retail retains the constants record in an unused local.
}

void TAINavigationMgr_NavMesh::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x106a07e0
{
	UpdateConstants();
}











bool TAINavigationMgr_NavMesh::IsPathValid(const TVector& vDestPos) // FUNCTION: SHH 0x106a0800
{
	if (m_pAI->GetBrain()->Get_InvalidatePath())
	{
		m_pAI->GetBrain()->Set_InvalidatePath(false);
		return false;
	}

	if (m_pAI->GetBrain()->Get_DestIsDynamic())
	{
		float fDistSq = (m_vDestPos - vDestPos).LengthSquared();
		float fThresh = m_pAI->GetBrain()->Get_DynamicRepathThreshold();
		if (fDistSq > fThresh * fThresh)
			return false;
	}
	else
	{
		if (m_vDestPos != vDestPos)
			return false;
	}

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	for (unsigned int i = m_currentPath.currentStepIndex; i < m_currentPath.dPathNodes.Length(); ++i)
	{
		TAIPathNode& node = m_currentPath.dPathNodes[i];
		TNMArea* pArea = pNavMesh->GetArea(node.pPathNode->m_data);
		if (pArea)
		{
			TNMEdge* pEdge = pArea->GetEdge(node.pPathNode->m_data.m_edge);
			if (pEdge)
			{
				TNMFaceLocater& face1 = pEdge->m_areaface[0];
				TNMFaceLocater& face2 = pEdge->m_areaface[1];
				TNMArea* pArea1 = pNavMesh->GetArea(face1.m_area);
				TNMArea* pArea2 = pNavMesh->GetArea(face2.m_area);
				if (pArea1 && pArea2)
				{
					TNMFace* pFace1 = pArea1->GetFace(face1.m_face);
					TNMFace* pFace2 = pArea2->GetFace(face2.m_face);
					if ((pFace1 && pFace1->GetBlockerStatusChangeTime() > m_fLastPathTime) || (pFace2 && pFace2->GetBlockerStatusChangeTime() > m_fLastPathTime))
					{
						if (pFace1)
						{
							int idx = 0;
							while (IObject* pBlocker = pNavMesh->GetBlocker(face1, idx++))
							{
								if (pBlocker != m_pAI->GetCharacter()) return false;
							}
						}
						if (pFace2)
						{
							int idx = 0;
							while (IObject* pBlocker = pNavMesh->GetBlocker(face2, idx++))
							{
								if (pBlocker != m_pAI->GetCharacter()) return false;
							}
						}
					}
				}
			}
		}
	}
	return true;
}










































bool TAINavigationMgr_NavMesh::SetPathTo(const TVector& vDestPos, const TVector* vAvoidPos, float fAvoidRadius) // FUNCTION: SHH 0x106a0ca0
{
	ClearWalkableOptimizations();
	m_lastFaceWhenOptimized.Set(0xff, 0xffff);
	m_iPrevNode = 0;
	m_bUsedStraightPath = false;
	ClearHeat(m_currentPath);

	TAIWMFact pathFactQuery;
	pathFactQuery.SetFactType(FACT_Pathinfo, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFact(pathFactQuery);

	if (IsWalkable(vDestPos, 0, true))
	{
		m_bUsedStraightPath = true;
		SetupDirectMovement();
	}
	else if (TAIMgr::GetPathFinder()->FindPath(m_pAI, vDestPos, m_currentPath, PATHTYPE_INVALID))
	{
		m_pAI->GetBrain()->Set_NavMode(NAVMODE_Path);
		StringPullPath();
		HeatPath(m_currentPath);
		m_pAI->GetBrain()->Set_InvalidatePath(false);
		m_pAI->GetBrain()->Set_AdvancePath(false);
		m_pAI->GetMovement()->ClearMovement();
	}
	else
	{
		m_bNavigationSet = false;
		m_pAI->GetBrain()->Set_NavStatus(NAV_Failed);
		m_pAI->GetBrain()->Set_NavMode(NAVMODE_None);
		return false;
	}

	m_bNavigationSet = true;
	m_vDestPos = vDestPos;
	m_fLastPathTime = TAITools::GetElapsedTime();
	return true;
}




































void TAINavigationMgr_NavMesh::UpdateNavigation() // FUNCTION: SHH 0x106a0f60
{
	if (TAITools::GetElapsedTime() - m_fLastKnowledgeResetTime > 5.0)
	{
		m_pAI->GetPathKnowledgeMgr()->ClearPathKnowledge();
		m_fLastKnowledgeResetTime = TAITools::GetElapsedTime();
	}

	float fDist = (m_pAI->GetBrain()->Get_DestPos() - m_pAI->GetPosition()).Length();
	m_pAI->GetBrain()->Set_DistanceToDest(fDist);
	if (m_pAI->GetBrain()->Get_NavStatus() != NAV_Set)
	{
		m_bNavigationSet = false;
		return;
	}

	if (m_pAI->GetMovement()->IsBypassed())
		return;

	const TVector& vDestPos = m_pAI->GetBrain()->Get_DestPos();
	if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vDestPos, m_pAI->GetBrain()->Get_DestDistanceThreshold()))
	{
		SetNavDone();
		return;
	}
	else if (m_pAI->GetBrain()->Get_NavMode() == NAVMODE_Direct && m_pAI->GetMovement()->IsDone())
	{
		SetNavDone();
		return;
	}

	if (!m_bNavigationSet || !IsPathValid(vDestPos))
	{
		if (!SetPathTo(vDestPos, 0, 0.0f))
		{
			m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);



















			AI_DEBUG_MSG(0xffffffff, m_pAI, "\"Pathing\"", TString("Failed to find path."));
			return;
		}
		m_bNavigationSet = true;
	}

	if (m_pAI->GetBrain()->Get_NavMode() == NAVMODE_Direct)
	{
		if (!m_pAI->GetMovement()->IsSet())
		{
			MoveToPosition(vDestPos);
		}
		else if (m_pAI->GetMovement()->IsInvalidated())
		{
			SetupDirectMovement();
		}

		if (m_pAI->GetMovement()->IsDone())
		{
			SetNavDone();
			return;
		}
	}
	else if (m_pAI->GetBrain()->Get_NavMode() == NAVMODE_Path)
	{
		if (m_pAI->GetMovement()->IsDone() || m_pAI->GetMovement()->IsUnset() || m_pAI->GetBrain()->Get_AdvancePath())
		{
			AdvancePath(1, true);
			m_pAI->GetBrain()->Set_AdvancePath(false);
		}
		else if (m_pAI->GetMovement()->IsInvalidated())
		{
			AdvancePath(0, true);
		}
		else if (IsWalkable(vDestPos, 0, false))
		{
			SetupDirectMovement();
		}
		else
		{
			CoolPath(m_currentPath, TAITools::GetLastDelta());
			CheckNodeArrival();
		}
	}
}






























void TAINavigationMgr_NavMesh::CheckNodeArrival() // FUNCTION: SHH 0x106a1570
{
	if (m_currentPath.currentStepIndex < 0 || (unsigned int)m_currentPath.currentStepIndex >= m_currentPath.dPathNodes.Length())
		return;

	const TVector& vNodePos = m_currentPath.CurrentNode()->vUsePos;
	const TVector& vPos = m_pAI->GetPosition();
	float fDistThreshold = m_pAI->GetBrain()->Get_DestDistanceThreshold();
	if (m_pAI->GetBrain()->Get_NavMode() == NAVMODE_Path)
		fDistThreshold = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fPathNodeDistThreshold;
	if (TAITools::DistanceWithinThreshold(m_pAI, vNodePos, vPos, fDistThreshold))
		AdvancePath(1, true);
}

























































































































































































































bool TAINavigationMgr_NavMesh::StringPull_IntersectSegments(TLineSegment& E, TLineSegment& L, TVector& vIntersectPos) // STUB: SHH 0x106a2040 // TVector::Set and TLineSegment::TLineSegment are expanded in ours, called in retail
{
	TVector vEStartProj; vEStartProj.Set(E.GetStart());
	TVector vEEndProj = E.GetEnd();
	TVector vLStartProj = L.GetStart();
	TVector vLEndProj = L.GetEnd();

	TPlane p(vEStartProj, vEEndProj, vLEndProj);
	p.ProjectPoint(vEStartProj);
	p.ProjectPoint(vEEndProj);
	p.ProjectPoint(vLStartProj);
	p.ProjectPoint(vLEndProj);

	TLineSegment segEProj(vEStartProj, vEEndProj);
	TLineSegment segLProj(vLStartProj, vLEndProj);

	TVector vIntersectProj;
	if (segEProj.Intersect(segLProj, vIntersectProj))
	{
		float fELen = segEProj.GetLength();
		float fT = (vIntersectProj - vEStartProj).Length() / fELen;
		vIntersectPos = E.GetStart() + ((E.GetDir().Normal() * fELen) * fT);
		return true;
	}
	return false;
}






















































































































































































































































TNMFaceLocater TAINavigationMgr_NavMesh::GetSharedFace(TNM_PathNode* pNode1, TNM_PathNode* pNode2) // FUNCTION: SHH 0x106a3430
{
	ASSERT(pNode1);
	ASSERT(pNode2);
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMEdge* pEdgeA = pNavMesh->GetEdge(pNode1->m_data);
	TNMEdge* pEdgeB = pNavMesh->GetEdge(pNode2->m_data);
	TNMFaceLocater EdgeAFace1 = pEdgeA->GetAreaFace1();
	TNMFaceLocater EdgeAFace2 = pEdgeA->GetAreaFace2();
	TNMFaceLocater EdgeBFace1 = pEdgeB->GetAreaFace1();
	TNMFaceLocater EdgeBFace2 = pEdgeB->GetAreaFace2();
	TNMFaceLocater result;
	if (EdgeAFace1 == EdgeBFace1 && EdgeAFace1.IsValid() && EdgeBFace1.IsValid()) result = EdgeAFace1;
	else if (EdgeAFace1 == EdgeBFace2 && EdgeAFace1.IsValid() && EdgeBFace2.IsValid()) result = EdgeAFace1;
	else if (EdgeAFace2 == EdgeBFace1 && EdgeAFace2.IsValid() && EdgeBFace1.IsValid()) result = EdgeAFace2;
	else if (EdgeAFace2 == EdgeBFace2 && EdgeAFace2.IsValid() && EdgeBFace2.IsValid()) result = EdgeAFace2;
	return result;
}



















void TAINavigationMgr_NavMesh::MoveToPosition(const TVector& vPos) // FUNCTION: SHH 0x106a3700
{
	m_pAI->GetMovement()->SetMovementDest(vPos, true);
}











void TAINavigationMgr_NavMesh::SetNavDone() // FUNCTION: SHH 0x106a3730
{


	m_pAI->GetBrain()->Set_NavStatus(NAV_Complete);
	m_pAI->GetBrain()->Set_NavMode(NAVMODE_None);
	m_pAI->GetMovement()->ClearMovement();
	m_bNavigationSet = false;
}

void TAINavigationMgr_NavMesh::SetPathDone() // FUNCTION: SHH 0x106a3790
{

	SetupDirectMovement();


	ClearHeat(m_currentPath);
}











void TAINavigationMgr_NavMesh::SetupDirectMovement() // FUNCTION: SHH 0x106a37c0
{




	m_pAI->GetBrain()->Set_NavStatus(NAV_Set);
	m_pAI->GetBrain()->Set_NavMode(NAVMODE_Direct);


	MoveToPosition(m_pAI->GetBrain()->Get_DestPos());
}











void TAINavigationMgr_NavMesh::AdvancePath(unsigned int iIncrement, bool bRefreshMovement) // FUNCTION: SHH 0x106a3820
{
	if (m_currentPath.IsComplete())
	{
		SetPathDone();
		return;
	}
	m_currentPath.currentStepIndex += iIncrement;
	OptimizeCurrentPath();
	if (m_currentPath.IsComplete())
	{
		SetPathDone();
		return;
	}
	if (bRefreshMovement)
		MoveToNodeInCurrentPath(m_currentPath.currentStepIndex);
}






















void TAINavigationMgr_NavMesh::MoveToNodeInCurrentPath(unsigned int iCurrentIndex) // FUNCTION: SHH 0x106a3900
{


	if (iCurrentIndex >= m_currentPath.dPathNodes.Length())
	{
		m_pAI->GetMovement()->ClearMovement();
	}
	else
	{


		m_pAI->GetMovement()->SetMovementDest(m_currentPath.dPathNodes[iCurrentIndex].vUsePos, true);

		m_iPrevNode = iCurrentIndex;
	}
}








TNM_PathNode* TAINavigationMgr_NavMesh::GetPathNodeByID(int pathNodeID) // FUNCTION: SHH 0x106a3980
{



	TArray<TNM_PathNode>& pathNodes = TNMPathNodeManager::GetPathNodeList();
	if (pathNodeID < 0 || pathNodeID >= pathNodes.Length())
	{
		return 0;
	}
	return &pathNodes.At(pathNodeID);
}












bool TAINavigationMgr_NavMesh::IsWalkable(const TVector& vDestPos, const TVector* pStartPos, bool bNoOptimize) // FUNCTION: SHH 0x106a39c0
{
	if (!bNoOptimize && TAITools::GetElapsedTime() < m_fNextWalkableCheckTime)
		return m_bPrevWalkableResult;
	m_bPrevWalkableResult = m_pAI->IsWalkable(vDestPos, pStartPos, true, 0.0f);
	if (!bNoOptimize)
		m_fNextWalkableCheckTime = TAITools::GetElapsedTime() + 1.0;
	return m_bPrevWalkableResult;
}






















void TAINavigationMgr_NavMesh::ClearWalkableOptimizations() // FUNCTION: SHH 0x106a3a40
{
	m_fNextWalkableCheckTime = 0.0f;
}

bool TAINavigationMgr_NavMesh::SlideComplete() // FUNCTION: SHH 0x106a3a60
{
	return true;
}


// FUNCTION: SHH 0x106a49f0 ?Erase@?$TArray@UTAIPathNode@@@@QAEXPAUTAIPathNode@@0@Z
template void TArray<TAIPathNode>::Erase(TAIPathNode*, TAIPathNode*);





void TAINavigationMgr_NavMesh::HeatPath(TAIPath& path) // FUNCTION: SHH 0x106a3a70
{
	float fHeat = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fPathHeatInitial;
	for (unsigned int i = 0; i < path.dPathNodes.Length(); ++i)
		path.dPathNodes[i].pPathNode->m_fHeat += fHeat;
}











void TAINavigationMgr_NavMesh::CoolPath(TAIPath& path, float fElapsed) // FUNCTION: SHH 0x106a3b00
{
	float fCoolRate = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fPathHeatDecayRate;
	for (unsigned int i = 0; i < path.dPathNodes.Length(); ++i)
	{
		if (path.dPathNodes[i].pPathNode->m_fHeat > fCoolRate * fElapsed)
			path.dPathNodes[i].pPathNode->m_fHeat -= fCoolRate * fElapsed;
	}
}











void TAINavigationMgr_NavMesh::ClearHeat(TAIPath& path) // FUNCTION: SHH 0x106a3bd0
{
	for (unsigned int i = 0; i < path.dPathNodes.Length(); ++i)
		path.dPathNodes[i].pPathNode->m_fHeat = 0.0f;
}
