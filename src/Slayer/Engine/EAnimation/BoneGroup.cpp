#include "StdDynArray.hpp"

struct TBoneGroupInstance;

// FUNCTION: SHH 0x10fb0b50 ??0?$TArray@PAUTBoneGroupInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10fb0bd0 ??1?$TArray@PAUTBoneGroupInstance@@@@UAE@XZ
// FUNCTION: SHH 0x10fb0cc0 ?Clear@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10fb0d40 ?Reset@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10fb0df0 ?OnHeapSwitch@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10fb0e30 ?OnHeapReset@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10fb0ef0 ?Add@?$TArray@PAUTBoneGroupInstance@@@@QAEHABQAUTBoneGroupInstance@@@Z
// FUNCTION: SHH 0x10fb1050 ?Remove@?$TArray@PAUTBoneGroupInstance@@@@QAE_NH@Z
// FUNCTION: SHH 0x10fb35a0 ??_G?$TArray@PAUTBoneGroupInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb43f0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QAEAAPAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH 0x10fb44e0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QBEABQAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH 0x10fb45d0 ?Erase@?$TArray@PAUTBoneGroupInstance@@@@QAEXPAPAUTBoneGroupInstance@@0@Z
// FUNCTION: SHH 0x10fb46b0 ?SetAllocLength@?$TArray@PAUTBoneGroupInstance@@@@QAEXH@Z
// FUNCTION: SHH 0x10fb4860 ?Expand@?$TArray@PAUTBoneGroupInstance@@@@AAEXH@Z
// FUNCTION: SHH 0x10fb4900 ?MoveToNewBuffer@?$TArray@PAUTBoneGroupInstance@@@@AAEXXZ
// FUNCTION: SHH 0x10fb7cd0 ?Allocate@?$TArray@PAUTBoneGroupInstance@@@@CAPAPAUTBoneGroupInstance@@H@Z

template TArray<TBoneGroupInstance*>::TArray();
template TArray<TBoneGroupInstance*>::~TArray();
template void TArray<TBoneGroupInstance*>::Clear();
template void TArray<TBoneGroupInstance*>::Reset();
template void TArray<TBoneGroupInstance*>::OnHeapSwitch();
template void TArray<TBoneGroupInstance*>::OnHeapReset();
template int TArray<TBoneGroupInstance*>::Add(TBoneGroupInstance* const&);
template bool TArray<TBoneGroupInstance*>::Remove(int);
template TBoneGroupInstance*& TArray<TBoneGroupInstance*>::At(int);
template TBoneGroupInstance* const& TArray<TBoneGroupInstance*>::At(int)const ;
template void TArray<TBoneGroupInstance*>::Erase(TBoneGroupInstance**, TBoneGroupInstance**);
template void TArray<TBoneGroupInstance*>::SetAllocLength(int);
template void TArray<TBoneGroupInstance*>::Expand(int);
template void TArray<TBoneGroupInstance*>::MoveToNewBuffer();
template TBoneGroupInstance** TArray<TBoneGroupInstance*>::Allocate(int);
