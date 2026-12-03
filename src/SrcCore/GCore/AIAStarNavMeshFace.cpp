#include "AIAStarNavMeshFace.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x105de520 ??0?$TArray@G@@QAE@XZ
// FUNCTION: SHH 0x105de5a0 ??1?$TArray@G@@UAE@XZ
// FUNCTION: SHH 0x105de690 ?Clear@?$TArray@G@@QAEXXZ
// FUNCTION: SHH 0x105de710 ?OnHeapSwitch@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105de750 ?OnHeapReset@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105ded30 ??_E?$TArray@G@@UAEPAXI@Z
// FUNCTION: SHH 0x105dedb0 ?At@?$TArray@G@@QAEAAGH@Z

template TArray<unsigned short>::TArray();
template TArray<unsigned short>::~TArray();
template void TArray<unsigned short>::Clear();
template void TArray<unsigned short>::OnHeapSwitch();
template void TArray<unsigned short>::OnHeapReset();
template unsigned short& TArray<unsigned short>::At(int);

// FUNCTION: SHH 0x105de810 ??0?$TArray@UTAIAStarNodeNavMeshFace@@@@QAE@XZ
template TArray<TAIAStarNodeNavMeshFace>::TArray();
// FUNCTION: SHH 0x105de890 ??1?$TArray@UTAIAStarNodeNavMeshFace@@@@UAE@XZ
template TArray<TAIAStarNodeNavMeshFace>::~TArray();
// FUNCTION: SHH 0x105de9c0 ?Reset@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::Reset();
// FUNCTION: SHH 0x105deab0 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapSwitch();
// FUNCTION: SHH 0x105deaf0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMeshFace>::OnHeapReset();
// FUNCTION: SHH 0x105debf0 ?SetLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXHABUTAIAStarNodeNavMeshFace@@@Z
template void TArray<TAIAStarNodeNavMeshFace>::SetLength(int, TAIAStarNodeNavMeshFace const&);
// FUNCTION: SHH 0x105deea0 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEAAUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace& TArray<TAIAStarNodeNavMeshFace>::At(int);
// FUNCTION: SHH 0x105def90 ?At@?$TArray@UTAIAStarNodeNavMeshFace@@@@QBEABUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace const& TArray<TAIAStarNodeNavMeshFace>::At(int) const;
// FUNCTION: SHH 0x105df080 ?Erase@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXPAUTAIAStarNodeNavMeshFace@@0@Z
template void TArray<TAIAStarNodeNavMeshFace>::Erase(TAIAStarNodeNavMeshFace*, TAIAStarNodeNavMeshFace*);
// FUNCTION: SHH 0x105df1d0 ?Expand@?$TArray@UTAIAStarNodeNavMeshFace@@@@AAEXH@Z
template void TArray<TAIAStarNodeNavMeshFace>::Expand(int);
// FUNCTION: SHH 0x105df270 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMeshFace@@@@QAEXH@Z
template void TArray<TAIAStarNodeNavMeshFace>::SetAllocLength(int);
// FUNCTION: SHH 0x105df410 ?Allocate@?$TArray@UTAIAStarNodeNavMeshFace@@@@CAPAUTAIAStarNodeNavMeshFace@@H@Z
template TAIAStarNodeNavMeshFace* TArray<TAIAStarNodeNavMeshFace>::Allocate(int);
// FUNCTION: SHH 0x105ded70 ??_G?$TArray@UTAIAStarNodeNavMeshFace@@@@UAEPAXI@Z
