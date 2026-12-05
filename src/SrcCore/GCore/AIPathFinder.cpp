#include "AIPathFinder.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarNavMesh.h"
#include "AIAStarNavMeshFace.h"

struct TAIPathNode;

// FUNCTION: SHH 0x106abf60 ?Clear@?$TArray@UTAIPathNode@@@@QAEXXZ
template void TArray<TAIPathNode>::Clear();
// FUNCTION: SHH 0x106ac000 ?Add@?$TArray@UTAIPathNode@@@@QAEXABU1@@Z
template void TArray<TAIPathNode>::Add(TArray<TAIPathNode> const&);
// FUNCTION: SHH 0x106ac090 ?InsertAtIndex@?$TArray@UTAIPathNode@@@@QAEXHABUTAIPathNode@@@Z
template void TArray<TAIPathNode>::InsertAtIndex(int, TAIPathNode const&);
// FUNCTION: SHH 0x106ac210 ?Insert@?$TArray@UTAIPathNode@@@@QAEPAUTAIPathNode@@PAU2@ABU2@@Z
template TAIPathNode* TArray<TAIPathNode>::Insert(TAIPathNode*, TAIPathNode const&);
// FUNCTION: SHH 0x106ac590 ??$Add@PBUTAIPathNode@@@?$TArray@UTAIPathNode@@@@QAEXPBUTAIPathNode@@0@Z
template void TArray<TAIPathNode>::Add<TAIPathNode const*>(TAIPathNode const*, TAIPathNode const*);
// FUNCTION: SHH 0x106ac5d0 ?Add@?$TArray@UTAIPathNode@@@@QAEHABUTAIPathNode@@@Z
template int TArray<TAIPathNode>::Add(TAIPathNode const&);
// FUNCTION: SHH 0x106ac860 ?SetAllocLength@?$TArray@UTAIPathNode@@@@QAEXH@Z
template void TArray<TAIPathNode>::SetAllocLength(int);
// FUNCTION: SHH 0x106aca40 ?Expand@?$TArray@UTAIPathNode@@@@AAEXH@Z
template void TArray<TAIPathNode>::Expand(int);
// FUNCTION: SHH 0x106acae0 ?MoveToNewBuffer@?$TArray@UTAIPathNode@@@@AAEXXZ
template void TArray<TAIPathNode>::MoveToNewBuffer();
// FUNCTION: SHH 0x106acba0 ??$MoveBackwards@PAUTAIPathNode@@PAU1@@opt@@YAXPAUTAIPathNode@@00@Z
template void opt::MoveBackwards<TAIPathNode*, TAIPathNode*>(TAIPathNode*, TAIPathNode*, TAIPathNode*);
// FUNCTION: SHH 0x106acc00 ?Allocate@?$TArray@UTAIPathNode@@@@CAPAUTAIPathNode@@H@Z
template TAIPathNode* TArray<TAIPathNode>::Allocate(int);
// FUNCTION: SHH 0x106acc50 ??$placement_new@UTAIPathNode@@U1@@@YAPAUTAIPathNode@@PAXABU0@@Z
template TAIPathNode* placement_new<TAIPathNode, TAIPathNode>(void*, TAIPathNode const&);

// FUNCTION: SHH 0x106aabf0 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RenderDebug();
// FUNCTION: SHH 0x106aac00 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEXAAUTString@@@Z
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::DebugText(TString&);
// FUNCTION: SHH 0x106aac10 ?RenderDebug@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RenderDebug();
// FUNCTION: SHH 0x106aac20 ?DebugText@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEXAAUTString@@@Z
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::DebugText(TString&);
// FUNCTION: SHH 0x106aac30 ??0?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAE@XZ
template TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::TAStarBase();
// FUNCTION: SHH 0x106aacf0 ??1?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAE@XZ
template TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::~TAStarBase();
// FUNCTION: SHH 0x106aad60 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarMapNavMeshPathFind@@PAUTAIAStarGoalNavMeshPathFind@@PAUTAIAStarStorageNavMesh@@@Z
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::InitAStar(TAIAStarMapNavMeshPathFind*, TAIAStarGoalNavMeshPathFind*, TAIAStarStorageNavMesh*);
// FUNCTION: SHH 0x106aaf50 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106aaf80 ?SetAStarDest@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::SetAStarDest(unsigned int);
// FUNCTION: SHH 0x106aafb0 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@QAEXPAUTAI@@@Z
template void TAStarBase<TAIAStarMapNavMeshPathFind, TAIAStarGoalNavMeshPathFind, TAIAStarStorageNavMesh, TAIAStarNodeNavMesh>::RunAStar(TAI*);
// FUNCTION: SHH 0x106ab5e0 ??0?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAE@XZ
template TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::TAStarBase();
// FUNCTION: SHH 0x106ab6a0 ??1?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAE@XZ
template TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::~TAStarBase();
// FUNCTION: SHH 0x106ab710 ?InitAStar@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarMapNavMeshFaceStraightPath@@PAUTAIAStarGoalNavMeshFaceStraightPath@@PAUTAIAStarStorageNavMeshFace@@@Z
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::InitAStar(TAIAStarMapNavMeshFaceStraightPath*, TAIAStarGoalNavMeshFaceStraightPath*, TAIAStarStorageNavMeshFace*);
// FUNCTION: SHH 0x106ab900 ?SetAStarSource@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x106ab930 ?RunAStar@?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAI@@@Z
template void TAStarBase<TAIAStarMapNavMeshFaceStraightPath, TAIAStarGoalNavMeshFaceStraightPath, TAIAStarStorageNavMeshFace, TAIAStarNodeNavMeshFace>::RunAStar(TAI*);
// FUNCTION: SHH 0x106ac190 ??_G?$TAStarBase@UTAIAStarMapNavMeshPathFind@@UTAIAStarGoalNavMeshPathFind@@UTAIAStarStorageNavMesh@@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106ac1d0 ??_G?$TAStarBase@UTAIAStarMapNavMeshFaceStraightPath@@UTAIAStarGoalNavMeshFaceStraightPath@@UTAIAStarStorageNavMeshFace@@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z
