#include "StdDynArray.hpp"

struct TAIAStarNodeNavMeshFace;

// FUNCTION: SHH 0x106a6a30 ??0?$TArray@PAUTAIAStarNodeNavMeshFace@@@@QAE@XZ
// FUNCTION: SHH 0x106a6ab0 ??1?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAE@XZ
// FUNCTION: SHH 0x106a6ba0 ?OnHeapSwitch@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ
// FUNCTION: SHH 0x106a6be0 ?OnHeapReset@?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEXXZ
// FUNCTION: SHH 0x106a7720 ??_E?$TArray@PAUTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z

template TArray<TAIAStarNodeNavMeshFace*>::TArray();
template TArray<TAIAStarNodeNavMeshFace*>::~TArray();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapSwitch();
template void TArray<TAIAStarNodeNavMeshFace*>::OnHeapReset();
