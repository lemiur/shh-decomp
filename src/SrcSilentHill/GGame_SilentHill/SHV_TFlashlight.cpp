#include "StdDynArray.hpp"

struct TLightEffectInfo;

// FUNCTION: SHH 0x10e50c40 ??0?$TArray@PAUTLightEffectInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10e50cc0 ??1?$TArray@PAUTLightEffectInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10e50db0 ?Clear@?$TArray@PAUTLightEffectInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10e50e30 ?OnHeapSwitch@?$TArray@PAUTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10e50e70 ?OnHeapReset@?$TArray@PAUTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10e50f30 ?Add@?$TArray@PAUTLightEffectInfo@@@@QAEHABQAUTLightEffectInfo@@@Z
// FUNCTION: SHH 0x10e51310 ??_E?$TArray@PAUTLightEffectInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e51350 ?Expand@?$TArray@PAUTLightEffectInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10e513f0 ?MoveToNewBuffer@?$TArray@PAUTLightEffectInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10e519e0 ?SetAllocLength@?$TArray@PAUTLightEffectInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10e51b90 ?Allocate@?$TArray@PAUTLightEffectInfo@@@@CAPAPAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x10e51be0 ?Erase@?$TArray@PAUTLightEffectInfo@@@@QAEXPAPAUTLightEffectInfo@@0@Z

template TArray<TLightEffectInfo*>::TArray();
template TArray<TLightEffectInfo*>::~TArray();
template void TArray<TLightEffectInfo*>::Clear();
template void TArray<TLightEffectInfo*>::OnHeapSwitch();
template void TArray<TLightEffectInfo*>::OnHeapReset();
template int TArray<TLightEffectInfo*>::Add(TLightEffectInfo* const&);
template void TArray<TLightEffectInfo*>::Expand(int);
template void TArray<TLightEffectInfo*>::MoveToNewBuffer();
template void TArray<TLightEffectInfo*>::SetAllocLength(int);
template TLightEffectInfo** TArray<TLightEffectInfo*>::Allocate(int);
template void TArray<TLightEffectInfo*>::Erase(TLightEffectInfo**, TLightEffectInfo**);
