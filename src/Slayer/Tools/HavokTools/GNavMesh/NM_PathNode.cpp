#include "nm_pathnode.h"
#include "nm_face.h"
#include "tnavmesh.h"
#include "../../../Standard/StdDynArray.hpp"
bool TNMPathNodeManager::s_bGenerated;
TArray<TNM_PathNode> TNMPathNodeManager::s_dNodeList;
unsigned int TNMPathNodeManager::m_dPathNodeAreaBaseIdx[255];


void TNMPathNodeManager::CleanupList() // FUNCTION: SHH 0x10073f90
{
	s_dNodeList.Clear();
	s_bGenerated = false;
}



// STUB: SHH 0x10073fb0 // The adjacency-building pass still needs the edge attributes and degeneracy checks. (void TNMPathNodeManager::GeneratePathNodeList())














































































































































































void TNMPathNodeManager::GetPathNodeIdx(TNMEdgeLocater areaedge, unsigned int& pathnodeidx) // FUNCTION: SHH 0x10074aa0
{
	pathnodeidx = m_dPathNodeAreaBaseIdx[areaedge.GetAreaIndex()] + areaedge.GetEdgeIndex();


}

void TNMPathNodeManager::GetPathNodeIdx(TNMFaceLocater areaface, TArray<unsigned int>& pathnodeidx) // STUB: SHH 0x10074ad0 // The face edge-index clamp and navmesh access still expand differently.
{
	TNavMesh* navMesh = TNavMesh::GetSingleton();
	TNMFace* face = navMesh->GetFace(areaface);
	unsigned char areaIdx = areaface.GetAreaIndex();
	unsigned short edge0 = face->GetEdgeIdx(0);
	unsigned short edge1 = face->GetEdgeIdx(1);
	unsigned short edge2 = face->GetEdgeIdx(2);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[areaIdx] + edge0);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[areaIdx] + edge1);
	pathnodeidx.Add(m_dPathNodeAreaBaseIdx[areaIdx] + edge2);
}

// STUB: SHH 0x10075230 ??3@YAXPAX0@Z // The throwing placement-new cleanup site in the path-node build remains open.


// Compiler-generated in this object:
// STUB: SHH 0x10075240 ??0TNM_PathNode@@QAE@ABU0@@Z // The original path-node insertion site that emits the copy constructor remains open.
// FUNCTION: SHH 0x10075df0 ??_E?$TArray@UTNM_PathNode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10074f50 ?Clear@?$TArray@UTNM_PathNode@@@@QAEXXZ
// STUB: SHH 0x10074ff0 ?Add@?$TArray@UTNM_PathNode@@@@QAEHABUTNM_PathNode@@@Z // The path-node insertion loop has yet to instantiate this array append.
// STUB: SHH 0x10075320 ?At@?$TArray@UTNM_PathNode@@@@QAEAAUTNM_PathNode@@H@Z // The adjacency-building pass has yet to instantiate mutable path-node indexing.
// STUB: SHH 0x10075410 ?SetAllocLength@?$TArray@UTNM_PathNode@@@@QAEXH@Z // The path-node insertion loop has yet to instantiate buffer resizing.
// STUB: SHH 0x10075570 ?Expand@?$TArray@UTNM_PathNode@@@@AAEXH@Z // The path-node insertion loop has yet to instantiate capacity expansion.
// STUB: SHH 0x10075610 ?MoveToNewBuffer@?$TArray@UTNM_PathNode@@@@AAEXXZ // The path-node insertion loop has yet to instantiate the buffer move.
// STUB: SHH 0x10075690 ?At@?$TArray@UTNMFace@@@@QAEAAUTNMFace@@H@Z // The adjacency-building pass has yet to instantiate mutable face indexing.
// STUB: SHH 0x10075780 ?At@?$TArray@UTNMEdgeAtr@@@@QAEAAUTNMEdgeAtr@@H@Z // The adjacency-building pass has yet to instantiate mutable edge-attribute indexing.
// STUB: SHH 0x10075870 ?At@?$TArray@UTNMArea@@@@QAEAAUTNMArea@@H@Z // The adjacency-building pass has yet to instantiate mutable area indexing.
// STUB: SHH 0x10075970 ?Erase@?$TArray@UTNM_PathNode@@@@QAEXPAUTNM_PathNode@@0@Z // The PC adjacency cleanup loop that erases path nodes remains open.
// STUB: SHH 0x10075a80 ?Allocate@?$TArray@UTNM_PathNode@@@@CAPAUTNM_PathNode@@H@Z // The path-node insertion loop has yet to instantiate allocation.
// STUB: SHH 0x10075ad0 ??$UninitializedCopy@PAUTNM_PathNode@@PAU1@@opt@@YAXPAUTNM_PathNode@@00@Z // The original array buffer growth has yet to emit the path-node copy algorithm.
// STUB: SHH 0x10075b90 ??$Move@PAUTNM_PathNode@@PAU1@@opt@@YAXPAUTNM_PathNode@@00@Z // The original adjacency cleanup has yet to emit the path-node move algorithm.
// FUNCTION: SHH 0x10075c50 ??0?$TArray@UTNM_PathNode@@@@QAE@XZ
// FUNCTION: SHH 0x10075cd0 ?OnHeapSwitch@?$TArray@UTNM_PathNode@@@@UAEXXZ
// STUB: SHH 0x10075d10 ?OnHeapReset@?$TArray@UTNM_PathNode@@@@UAEXXZ // The shared TArray::OnHeapReset uses a different path-node destruction sequence.
// STUB: SHH 0x10075e30 ??1?$TArray@UTNM_PathNode@@@@UAE@XZ // The shared TArray destructor uses a different path-node buffer cleanup sequence.
