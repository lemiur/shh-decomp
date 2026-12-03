// include: c:\slayer\PC
#include "AIAStarNavMesh.h"
#include "StdDynArray.hpp"
#include "Slayer/standard/StdBitField.h"

// FUNCTION: SHH 0x105dab50 ?IsSet@?$TBitField@$0EA@@@QBE_NI@Z
template bool TBitField<64>::IsSet(unsigned int) const;

struct TAIAStarNodeNavMesh;

// FUNCTION: SHH 0x105dabd0 ??0?$TArray@UTAIAStarNodeNavMesh@@@@QAE@XZ
template TArray<TAIAStarNodeNavMesh>::TArray();
// FUNCTION: SHH 0x105dac50 ??1?$TArray@UTAIAStarNodeNavMesh@@@@UAE@XZ
template TArray<TAIAStarNodeNavMesh>::~TArray();
// FUNCTION: SHH 0x105dad80 ?Reset@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXXZ
template void TArray<TAIAStarNodeNavMesh>::Reset();
// FUNCTION: SHH 0x105dae70 ?OnHeapSwitch@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x105daeb0 ?OnHeapReset@?$TArray@UTAIAStarNodeNavMesh@@@@UAEXXZ
template void TArray<TAIAStarNodeNavMesh>::OnHeapReset();
// FUNCTION: SHH 0x105dafb0 ?SetLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXHABUTAIAStarNodeNavMesh@@@Z
template void TArray<TAIAStarNodeNavMesh>::SetLength(int, TAIAStarNodeNavMesh const&);
// FUNCTION: SHH 0x105db1d0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QAEAAUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh& TArray<TAIAStarNodeNavMesh>::At(int);
// FUNCTION: SHH 0x105db2c0 ?At@?$TArray@UTAIAStarNodeNavMesh@@@@QBEABUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh const& TArray<TAIAStarNodeNavMesh>::At(int)const ;
// FUNCTION: SHH 0x105db3b0 ?Erase@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXPAUTAIAStarNodeNavMesh@@0@Z
template void TArray<TAIAStarNodeNavMesh>::Erase(TAIAStarNodeNavMesh*, TAIAStarNodeNavMesh*);
// FUNCTION: SHH 0x105db500 ?Expand@?$TArray@UTAIAStarNodeNavMesh@@@@AAEXH@Z
template void TArray<TAIAStarNodeNavMesh>::Expand(int);
// FUNCTION: SHH 0x105db620 ?SetAllocLength@?$TArray@UTAIAStarNodeNavMesh@@@@QAEXH@Z
template void TArray<TAIAStarNodeNavMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x105db7c0 ?Allocate@?$TArray@UTAIAStarNodeNavMesh@@@@CAPAUTAIAStarNodeNavMesh@@H@Z
template TAIAStarNodeNavMesh* TArray<TAIAStarNodeNavMesh>::Allocate(int);
// FUNCTION: SHH 0x105db0f0 ??_E?$TArray@UTAIAStarNodeNavMesh@@@@UAEPAXI@Z
