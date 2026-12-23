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














// Does nothing; the A* objects are shared by all instances and come from Create().
TAINavMeshFloodFiller::TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4af0
{

}
// Leaves the shared A* objects alive; OnMapUnload() deletes them.
TAINavMeshFloodFiller::~TAINavMeshFloodFiller() // FUNCTION: SHH 0x106a4b00
{

}
// Deletes the shared A* objects, so that no node data of the old map is left.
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
// Creates the shared A* objects if they don't exist yet.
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








// Starts a search at the path node nearest to vStartPos and returns the list of nodes it reached, or NULL if
// there is no node nearby. No neighbor callback is set for it, so it never gets past the start node.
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









// Sets up the shared A* objects for a flood fill from startNode. The radius is stored, but nothing uses it.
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









// Returns the index of the path node closest to vPos, or -1. Only the edges of the nearest nav mesh face are
// considered.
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



















// Creates the shared A* objects for face searches when the first flood filler is constructed.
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
// Leaves the shared A* objects alive for the next flood filler.
TAINavMeshFaceFloodFiller::~TAINavMeshFaceFloodFiller() // FUNCTION: SHH 0x106a52c0
{

}
// Clears the shared A* objects but keeps them allocated. They must exist: there is no NULL check.
void TAINavMeshFaceFloodFiller::OnMapUnload() // FUNCTION: SHH 0x106a52d0
{
	s_pAStar->Reset();
	s_pAStarGoal->Reset();
	s_pAStarStorage->ResetAStarStorage();
	s_pAStarMap->Reset();
}
// Creates whichever of the shared A* objects are missing.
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
// Sets a function that is called with pData for each nav mesh face the search visits; NULL turns it off.
void TAINavMeshFaceFloodFiller::MapSetCallback(void (*pCallback)(TAIAStarNodeNavMeshFace*, void*), void* pData) // FUNCTION: SHH 0x106a54a0
{
	s_pAStarMap->SetNodeCallback(pCallback, pData);
}
// Sets the object on whose behalf the faces are searched.
void TAINavMeshFaceFloodFiller::MapSetObject(IObject* pObj) // FUNCTION: SHH 0x106a54d0
{
	s_pAStarMap->SetObj(pObj);
}
// Sets the callback that decides which neighboring faces the flood may enter; without one it can't spread.
void TAINavMeshFaceFloodFiller::MapSetNeighborCallback(TAIAStarGetNeighborCallback* pCallback) // FUNCTION: SHH 0x106a54f0
{
	s_pAStarMap->SetNeighborCallback(pCallback);
}








// Floods the nav mesh from the face nearest to vStartPos and returns the list of faces it reached. Returns NULL
// if there is no face nearby or the neighbor callback rejects the start face. How far it spreads, and whether
// fRadius counts, is up to the neighbor callback.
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








// Floods the nav mesh from the given face and returns the list of faces it reached, or NULL if the face is
// invalid or rejected as a start by the neighbor callback.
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









// Sets up the shared A* objects for a flood fill from startNode. The neighbor callback may reject the start,
// which leaves the map without a start node.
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










// Returns the node ID of the nav mesh face nearest to vPos, or -1 if there is none.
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






// FUNCTION: SHH 0x106a5cc0 ??1?$TMap@PAUTAIAStarNodeNavMeshFace@@H@@QAE@XZ


// FUNCTION: SHH 0x106a5e00 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXXZ

// FUNCTION: SHH 0x106a5e10 ?DebugText@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXAAUTString@@@Z

// FUNCTION: SHH 0x106a5e20 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXXZ

// FUNCTION: SHH 0x106a5e30 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXAAUTString@@@Z

// FUNCTION: SHH 0x106a5e40 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAE@XZ

// FUNCTION: SHH 0x106a5eb0 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ

// FUNCTION: SHH 0x106a5f20 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAUTAIAStarNodeNavMesh@@I@Z

// FUNCTION: SHH 0x106a5f40 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEXPAUTAIAStarNodeNavMesh@@@Z

// FUNCTION: SHH 0x106a5f50 ??0?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAE@XZ

// FUNCTION: SHH 0x106a6010 ??1?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAE@XZ

// FUNCTION: SHH 0x106a6080 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarMapNavMesh@@PAUTAIAStarGoalNavMesh@@PAUTAIAStarStorageNavMesh@@@Z

// FUNCTION: SHH 0x106a6270 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z

// FUNCTION: SHH 0x106a62a0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAI@@@Z

// FUNCTION: SHH 0x106a68d0 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAE@XZ

// FUNCTION: SHH 0x106a6940 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ

// FUNCTION: SHH 0x106a69b0 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAUTAIAStarNodeNavMeshFace@@I@Z

// FUNCTION: SHH 0x106a69d0 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEXPAUTAIAStarNodeNavMeshFace@@@Z

// FUNCTION: SHH 0x106a69e0 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXXZ

// FUNCTION: SHH 0x106a6ca0 ??0?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAE@XZ

// FUNCTION: SHH 0x106a6d60 ??1?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAE@XZ

// FUNCTION: SHH 0x106a6dd0 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarMapNavMeshFace@@PAUTAIAStarGoalNavMeshFace@@PAUTAIAStarStorageNavMeshFace@@@Z

// FUNCTION: SHH 0x106a6fc0 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXI@Z

// FUNCTION: SHH 0x106a6ff0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAI@@@Z

// FUNCTION: SHH 0x106a7620 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7660 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAE@XZ
// FUNCTION: SHH 0x106a7680 ??_E?$TAStarBase@UTAIAStarMapNavMesh@@UTAIAStarGoalNavMesh@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a76c0 ??_E?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7700 ??1?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAE@XZ
// FUNCTION: SHH 0x106a7760 ??_E?$TAStarBase@UTAIAStarMapNavMeshFace@@UTAIAStarGoalNavMeshFace@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a77a0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a77e0 ??_E?$TAIAStarStorageBase@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106a7820 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXXZ

// FUNCTION: SHH 0x106a7870 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z

// FUNCTION: SHH 0x106a78f0 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@PAUTAIAStarMapNavMesh@@@Z

// FUNCTION: SHH 0x106a7950 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z

// FUNCTION: SHH 0x106a7990 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z

// FUNCTION: SHH 0x106a79c0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@I@Z

// FUNCTION: SHH 0x106a79f0 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEPAUTAIAStarNodeNavMesh@@XZ

// FUNCTION: SHH 0x106a7a80 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z

// FUNCTION: SHH 0x106a7b00 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@PAUTAIAStarMapNavMeshFace@@@Z

// FUNCTION: SHH 0x106a7b60 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z

// FUNCTION: SHH 0x106a7ba0 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z

// FUNCTION: SHH 0x106a7bd0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@I@Z

// FUNCTION: SHH 0x106a7c00 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEPAUTAIAStarNodeNavMeshFace@@XZ

// FUNCTION: SHH 0x106a7c90 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@@Z

// FUNCTION: SHH 0x106a7d00 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@@Z

// FUNCTION: SHH 0x106a7d40 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@@Z

// FUNCTION: SHH 0x106a7db0 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z

// FUNCTION: SHH 0x106a7df0 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEXAAPAUTAIAStarNodeNavMesh@@PAU2@@Z

// FUNCTION: SHH 0x106a7e70 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMesh@@UTAIAStarMapNavMesh@@@@IAEPAUTAIAStarNodeNavMesh@@PAU2@I@Z

// FUNCTION: SHH 0x106a7ec0 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@@Z

// FUNCTION: SHH 0x106a7f00 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z

// FUNCTION: SHH 0x106a7f40 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEXAAPAUTAIAStarNodeNavMeshFace@@PAU2@@Z

// FUNCTION: SHH 0x106a7fc0 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodeNavMeshFace@@UTAIAStarMapNavMeshFace@@@@IAEPAUTAIAStarNodeNavMeshFace@@PAU2@I@Z


// FUNCTION: SHH 0x106a5b30 ??_ETAIAStarStorageNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5b70 ??_ETAIAStarNavMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5c80 ??_ETAIAStarStorageNavMeshFace@@UAEPAXI@Z
// FUNCTION: SHH 0x106a5d20 ??1TAIAStarStorageNavMeshFace@@UAE@XZ
// FUNCTION: SHH 0x106a5dc0 ??_GTAIAStarNavMeshFace@@UAEPAXI@Z
