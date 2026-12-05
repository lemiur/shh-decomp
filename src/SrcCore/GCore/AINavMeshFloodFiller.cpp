// include: c:\slayer\PC
#include "AINavMeshFloodFiller.h"
#include "StdDynArray.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarNavMesh.h"
#include "AIAStarNavMeshFace.h"
#include "StdMap.h"
#include "StdTimer.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include <float.h>

// GLOBAL: SHH 0x11a9dcb8
TAIAStarNavMesh* TAINavMeshFloodFiller::s_pAStar = 0;
// GLOBAL: SHH 0x11a9dcbc
TAIAStarGoalNavMesh* TAINavMeshFloodFiller::s_pAStarGoal = 0;
// GLOBAL: SHH 0x11a9dcc0
TAIAStarMapNavMesh* TAINavMeshFloodFiller::s_pAStarMap = 0;
// GLOBAL: SHH 0x11a9dcc4
TAIAStarStorageNavMesh* TAINavMeshFloodFiller::s_pAStarStorage = 0;

// GLOBAL: SHH 0x11a9dcc8
TAIAStarNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStar = 0;
// GLOBAL: SHH 0x11a9dccc
TAIAStarGoalNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarGoal = 0;
// GLOBAL: SHH 0x11a9dcd0
TAIAStarMapNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarMap = 0;
// GLOBAL: SHH 0x11a9dcd4
TAIAStarStorageNavMeshFace* TAINavMeshFaceFloodFiller::s_pAStarStorage = 0;















TAINavMeshFloodFiller::TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4af0
{

}

TAINavMeshFloodFiller::~TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4b00
{

}

void TAINavMeshFloodFiller::OnMapUnload() // FUNCTION: SHH 0x106a4b10
{
	delete s_pAStarStorage;
	delete s_pAStarMap;
	delete s_pAStarGoal;
	delete s_pAStar;

	s_pAStarStorage = 0;
	s_pAStarMap = 0;
	s_pAStarGoal = 0;
	s_pAStar = 0;
}

void TAINavMeshFloodFiller::Create() // FUNCTION: SHH 0x106a4c00
{
	if (!s_pAStar)
	{
		s_pAStar = new TAIAStarNavMesh;
		s_pAStarGoal = new TAIAStarGoalNavMesh;
		s_pAStarMap = new TAIAStarMapNavMesh;
		s_pAStarStorage = new TAIAStarStorageNavMesh;
		s_pAStarMap->SetAStar(s_pAStar);
	}
}










TAIAStarNodeNavMesh* TAINavMeshFloodFiller::FloodFill(const TVector& vStartPos, float fRadius) // FUNCTION: SHH 0x106a4db0
{
	int startNode = GetClosestNode(vStartPos);
	if (startNode == -1)
	{
		return 0;
	}

	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}

	return s_pAStarStorage->GetClosedListHead();
}










void TAINavMeshFloodFiller::PrepareForAStar(int startNode, float fRadius) // FUNCTION: SHH 0x106a4e20
{




	s_pAStarMap->UpdatePathData(false);



	s_pAStarMap->SetPathType(PATHTYPE_Standard);
	s_pAStarStorage->SetMap(s_pAStarMap);
	s_pAStarGoal->Initialize(s_pAStarMap);
	s_pAStarGoal->SetFloodDistance(fRadius);
	s_pAStarMap->SetGoal(s_pAStarGoal);
	s_pAStarMap->SetStartNode(startNode);









	s_pAStar->InitAStar(s_pAStarMap, s_pAStarGoal, s_pAStarStorage);
	s_pAStar->SetAStarSource(startNode);
}











int TAINavMeshFloodFiller::GetClosestNode(const TVector& vPos) // FUNCTION: SHH 0x106a4f00
{
	unsigned int i = 0;
	float fBestDistSq = FLT_MAX;
	TNMFaceLocater nearestFace;
	TArray<unsigned int> dPathNodeIndices;
	int iBestNode = -1;
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TArray<TNM_PathNode>& dNodeList = TNMPathNodeManager::GetPathNodeList();
	float fNearestDist;






	pNavMesh->GetNearestFace(vPos, nearestFace, fNearestDist, TVector::UNITY, false);
	TNMPathNodeManager::GetPathNodeIdx(nearestFace, dPathNodeIndices);



	for (i = 0; i < (unsigned int)dPathNodeIndices.Length(); ++i)
	{
		float fDistSq = (dNodeList[dPathNodeIndices[i]].m_vLocation - vPos).LengthSquared();
		if (fDistSq < fBestDistSq)
		{
			fBestDistSq = fDistSq;
			iBestNode = dPathNodeIndices.At(i);
		}
	}



	return iBestNode;
}




















TAINavMeshFaceFloodFiller::TAINavMeshFaceFloodFiller() // FUNCTION: SHH 0x106a5140
{
	if (!s_pAStar)
	{
		s_pAStar = new TAIAStarNavMeshFace;
		s_pAStarGoal = new TAIAStarGoalNavMeshFace;
		s_pAStarMap = new TAIAStarMapNavMeshFace;
		s_pAStarStorage = new TAIAStarStorageNavMeshFace;
	}
}

TAINavMeshFaceFloodFiller::~TAINavMeshFaceFloodFiller() // FUNCTION: SHH 0x106a52c0
{

}

void TAINavMeshFaceFloodFiller::OnMapUnload() // FUNCTION: SHH 0x106a52d0
{
	s_pAStar->Reset();
	s_pAStarGoal->Reset();
	s_pAStarStorage->ResetAStarStorage();
	s_pAStarMap->Reset();
}

void TAINavMeshFaceFloodFiller::Create() // FUNCTION: SHH 0x106a5310
{
	if (!s_pAStar)
		s_pAStar = new TAIAStarNavMeshFace;

	if (!s_pAStarGoal)
		s_pAStarGoal = new TAIAStarGoalNavMeshFace;

	if (!s_pAStarMap)
		s_pAStarMap = new TAIAStarMapNavMeshFace;

	if (!s_pAStarStorage)
		s_pAStarStorage = new TAIAStarStorageNavMeshFace;
}

void TAINavMeshFaceFloodFiller::MapSetCallback(void (*pCallback)(TAIAStarNodeNavMeshFace*, void*), void* pData) // FUNCTION: SHH 0x106a54a0
{
	s_pAStarMap->SetNodeCallback(pCallback, pData);
}

void TAINavMeshFaceFloodFiller::MapSetObject(IObject* pObj) // FUNCTION: SHH 0x106a54d0
{
	s_pAStarMap->SetObj(pObj);
}

void TAINavMeshFaceFloodFiller::MapSetNeighborCallback(TAIAStarGetNeighborCallback* pCallback) // FUNCTION: SHH 0x106a54f0
{
	s_pAStarMap->SetNeighborCallback(pCallback);
}











TAIAStarNodeNavMeshFace* TAINavMeshFaceFloodFiller::FloodFill(const TVector& vStartPos, float fRadius) // FUNCTION: SHH 0x106a5510
{
	Create();

	int startNode = GetClosestNode(vStartPos);
	if (startNode == -1)
	{
		return 0;
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_NavMeshFloodFill_Prepare2");
	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	return s_pAStarStorage->GetClosedListHead();
}










TAIAStarNodeNavMeshFace* TAINavMeshFaceFloodFiller::FloodFill(const TNMFaceLocater& areaface, float fRadius) // FUNCTION: SHH 0x106a55b0
{
	int startNode = s_pAStarMap->FaceLocaterToNodeID(areaface);
	if (startNode == -1)
	{
		return 0;
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_NavMeshFloodFill_Prepare3");
	PrepareForAStar(startNode, fRadius);
	if (s_pAStarMap->GetStartNode() != (unsigned int)-1)
	{
		s_pAStar->RunAStar(0);
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);

	return s_pAStarStorage->GetClosedListHead();
}











void TAINavMeshFaceFloodFiller::PrepareForAStar(int startNode, float fRadius) // FUNCTION: SHH 0x106a5650
{




	s_pAStarMap->UpdatePathData(false);



	s_pAStarMap->SetPathType(PATHTYPE_Standard);
	s_pAStarStorage->SetMap(s_pAStarMap);
	s_pAStarGoal->Initialize(s_pAStarMap);
	s_pAStarGoal->SetFloodDistance(fRadius);
	s_pAStarMap->SetGoal(s_pAStarGoal);
	s_pAStarMap->SetStartNode(startNode);









	s_pAStar->InitAStar(s_pAStarMap, s_pAStarGoal, s_pAStarStorage);
	s_pAStar->SetAStarSource(s_pAStarMap->GetStartNode());
}











int TAINavMeshFaceFloodFiller::GetClosestNode(const TVector& vPos) // FUNCTION: SHH 0x106a5740
{
	unsigned int i = 0; // original unused local (copy-pasted from TAINavMeshFloodFiller::GetClosestNode)
	float fBestDistSq = FLT_MAX; // original unused local
	TNMFaceLocater faceLocater;
	TArray<unsigned int> dPathNodeIndices; // original unused local
	int nodeId = -1; // original unused local
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	float fNearestDist;







	pNavMesh->GetNearestFace(vPos, faceLocater, fNearestDist, TVector::UNITY, false);

	return s_pAStarMap->FaceLocaterToNodeID(faceLocater);
}

// FUNCTION: SHH 0x106a6a30 ??0?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QAE@XZ
// FUNCTION: SHH 0x106a6ab0 ??1?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAE@XZ
// FUNCTION: SHH 0x106a6ba0 ?OnHeapSwitch@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ
// FUNCTION: SHH 0x106a6be0 ?OnHeapReset@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ
// FUNCTION: SHH 0x106a7720 ??_E?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z

template TArray<TAIAStarNodeNavMeshFace*>::TArray();
template TArray<TAIAStarNodeNavMeshFace*>::~TArray();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapSwitch();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapReset();

// FUNCTION: SHH 0x106a5cc0 ??1?$TMap@PAUTAIAStarNodeNavMeshFace@@H@@QAE@XZ
template TMap<TAIAStarNodeNavMeshFace*, int>::~TMap();

// FUNCTION: SHH 0x106a5e00 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RenderDebug();
// FUNCTION: SHH 0x106a5e10 ?DebugText@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXAAUTString@@@Z
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::DebugText(TString&);
// FUNCTION: SHH 0x106a5e20 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RenderDebug();
// FUNCTION: SHH 0x106a5e30 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXAAUTString@@@Z
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::DebugText(TString&);
// FUNCTION: SHH 0x106a5e40 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a5eb0 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::~TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a5f20 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAUTAIAStarNodeNavMesh@@I@Z
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::CreateAStarNode(unsigned int);
// FUNCTION: SHH 0x106a5f40 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEXPAUTAIAStarNodeNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::DestroyAStarNode(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a5f50 ??0?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAE@XZ
template TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::TAStarBase();
// FUNCTION: SHH 0x106a6010 ??1?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAE@XZ
template TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::~TAStarBase();
// FUNCTION: SHH 0x106a6080 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarMapNavMesh@@PAUTAIAStarGoalNavMesh@@PAUTAIAStarStorageNavMesh@@@Z
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::InitAStar(TAIAStarMapNavMesh*, TAIAStarGoalNavMesh*, TAIAStarStorageNavMesh*);
// FUNCTION: SHH 0x106a6270 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106a62a0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAI@@@Z
template void TAStarBase<TAIAStarMapNavMesh, TAIAStarGoalNavMesh, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RunAStar(TAI*);
// FUNCTION: SHH 0x106a68d0 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a6940 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::~TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x106a69b0 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAUTAIAStarNodeNavMeshFace@@I@Z
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::CreateAStarNode(unsigned int);
// FUNCTION: SHH 0x106a69d0 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEXPAUTAIAStarNodeNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::DestroyAStarNode(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a69e0 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXXZ
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::ResetAStarStorage();
// FUNCTION: SHH 0x106a6ca0 ??0?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAE@XZ
template TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::TAStarBase();
// FUNCTION: SHH 0x106a6d60 ??1?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAE@XZ
template TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::~TAStarBase();
// FUNCTION: SHH 0x106a6dd0 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarMapNavMeshFace@@PAUTAIAStarGoalNavMeshFace@@PAUTAIAStarStorageNavMeshFace@@@Z
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::InitAStar(TAIAStarMapNavMeshFace*, TAIAStarGoalNavMeshFace*, TAIAStarStorageNavMeshFace*);
// FUNCTION: SHH 0x106a6fc0 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106a6ff0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAI@@@Z
template void TAStarBase<TAIAStarMapNavMeshFace, TAIAStarGoalNavMeshFace, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RunAStar(TAI*);
// FUNCTION: SHH 0x106a7620 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7660 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ
// FUNCTION: SHH 0x106a7680 ??_E?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a76c0 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7700 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ
// FUNCTION: SHH 0x106a7760 ??_E?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a77a0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a77e0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7820 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXXZ
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::ResetAStarStorage();
// FUNCTION: SHH 0x106a7870 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToOpenList(TAIAStarNodeNavMesh*, TAIAStarMapNavMesh*);
// FUNCTION: SHH 0x106a78f0 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToClosedList(TAIAStarNodeNavMesh*, TAIAStarMapNavMesh*);
// FUNCTION: SHH 0x106a7950 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromClosedList(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7990 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInOpenList(unsigned int);
// FUNCTION: SHH 0x106a79c0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInClosedList(unsigned int);
// FUNCTION: SHH 0x106a79f0 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@XZ
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveCheapestOpenNode();
// FUNCTION: SHH 0x106a7a80 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToOpenList(TAIAStarNodeNavMeshFace*, TAIAStarMapNavMeshFace*);
// FUNCTION: SHH 0x106a7b00 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToClosedList(TAIAStarNodeNavMeshFace*, TAIAStarMapNavMeshFace*);
// FUNCTION: SHH 0x106a7b60 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromClosedList(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7ba0 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInOpenList(unsigned int);
// FUNCTION: SHH 0x106a7bd0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInClosedList(unsigned int);
// FUNCTION: SHH 0x106a7c00 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@XZ
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveCheapestOpenNode();
// FUNCTION: SHH 0x106a7c90 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::ClearList(TAIAStarNodeNavMeshFace*&);
// FUNCTION: SHH 0x106a7d00 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromOpenList(TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7d40 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::ClearList(TAIAStarNodeNavMesh*&);
// FUNCTION: SHH 0x106a7db0 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::AddToList(TAIAStarNodeNavMesh*&, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7df0 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::RemoveFromList(TAIAStarNodeNavMesh*&, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x106a7e70 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEPAUTAIAStarNodeNavMesh@@PAU2@I@Z
template TAIAStarNodeNavMesh* TAIAStarStorageLinkedList<TAIAStarNodeNavMesh, TAIAStarMapNavMesh>::FindInList(TAIAStarNodeNavMesh*, unsigned int);
// FUNCTION: SHH 0x106a7ec0 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromOpenList(TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7f00 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::AddToList(TAIAStarNodeNavMeshFace*&, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7f40 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::RemoveFromList(TAIAStarNodeNavMeshFace*&, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x106a7fc0 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEPAUTAIAStarNodeNavMeshFace@@PAU2@I@Z
template TAIAStarNodeNavMeshFace* TAIAStarStorageLinkedList<TAIAStarNodeNavMeshFace, TAIAStarMapNavMeshFace>::FindInList(TAIAStarNodeNavMeshFace*, unsigned int);

// FUNCTION: SHH 0x106a5b30 ??_ETAIAStarStorageNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5b70 ??_ETAIAStarNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5c80 ??_ETAIAStarStorageNavMeshFace@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5d20 ??1TAIAStarStorageNavMeshFace@@UAE@XZ
// FUNCTION: SHH 0x106a5dc0 ??_GTAIAStarNavMeshFace@@UAEPAXI@Z
