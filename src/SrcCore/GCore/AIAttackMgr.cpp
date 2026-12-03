#include "StdDynArray.hpp"
#include "StdMap.h"

// FUNCTION: SHH 0x105ed4a0 ?Get@?$TMap@FM@@QBE_NABFAAM@Z
template bool TMap<short, float>::Get(short const&, float&) const;
// FUNCTION: SHH 0x105ed540 ?Set@?$TMap@FM@@QAEXABFABM@Z
template void TMap<short, float>::Set(short const&, float const&);

struct TAITrans;
struct TAIBranch;

// FUNCTION: SHH 0x105ed5f0 ??0?$TArray@PBUTAITrans@@@@QAE@XZ
// FUNCTION: SHH 0x105ed670 ??1?$TArray@PBUTAITrans@@@@UAE@XZ
// FUNCTION: SHH 0x105ed760 ?OnHeapSwitch@?$TArray@PBUTAITrans@@@@UAEXXZ
// FUNCTION: SHH 0x105ed7a0 ?OnHeapReset@?$TArray@PBUTAITrans@@@@UAEXXZ
// FUNCTION: SHH 0x105ed860 ?SetLength@?$TArray@PBUTAITrans@@@@QAEXHABQBUTAITrans@@@Z
// FUNCTION: SHH 0x105ed960 ??_G?$TArray@PBUTAITrans@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105ed9a0 ?At@?$TArray@PBUTAITrans@@@@QAEAAPBUTAITrans@@H@Z
// FUNCTION: SHH 0x105eda90 ?Erase@?$TArray@PBUTAITrans@@@@QAEXPAPBUTAITrans@@0@Z
// FUNCTION: SHH 0x105edb70 ?Expand@?$TArray@PBUTAITrans@@@@AAEXH@Z
// FUNCTION: SHH 0x105edc10 ?At@?$TArray@PAUTAIBranch@@@@QAEAAPAUTAIBranch@@H@Z
// FUNCTION: SHH 0x105edd00 ?At@?$TArray@M@@QBEABMH@Z
// FUNCTION: SHH 0x105eddf0 ?SetAllocLength@?$TArray@PBUTAITrans@@@@QAEXH@Z
// FUNCTION: SHH 0x105edfa0 ?Allocate@?$TArray@PBUTAITrans@@@@CAPAPBUTAITrans@@H@Z

template TArray<TAITrans const*>::TArray();
template TArray<TAITrans const*>::~TArray();
template void TArray<TAITrans const*>::OnHeapSwitch();
template void TArray<TAITrans const*>::OnHeapReset();
template void TArray<TAITrans const*>::SetLength(int, TAITrans const* const&);
template TAITrans const*& TArray<TAITrans const*>::At(int);
template void TArray<TAITrans const*>::Erase(TAITrans const**, TAITrans const**);
template void TArray<TAITrans const*>::Expand(int);
template TAIBranch*& TArray<TAIBranch*>::At(int);
template float const& TArray<float>::At(int)const ;
template void TArray<TAITrans const*>::SetAllocLength(int);
template TAITrans const** TArray<TAITrans const*>::Allocate(int);
