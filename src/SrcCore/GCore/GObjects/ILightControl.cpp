#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"

struct TRndLight;
struct IDynamicLight;

// FUNCTION: SHH 0x102a3b40 ??0?$TArray@PAUTRndLight@@@@QAE@XZ
// FUNCTION: SHH 0x102a3bc0 ??1?$TArray@PAUTRndLight@@@@UAE@XZ
// FUNCTION: SHH 0x102a3cb0 ?OnHeapSwitch@?$TArray@PAUTRndLight@@@@UAEXXZ
// FUNCTION: SHH 0x102a3cf0 ?OnHeapReset@?$TArray@PAUTRndLight@@@@UAEXXZ
// FUNCTION: SHH 0x102a3db0 ?Add@?$TArray@PAUTRndLight@@@@QAEHABQAUTRndLight@@@Z
// FUNCTION: SHH 0x102a3f10 ?Remove@?$TArray@PAUTRndLight@@@@QAE_NH@Z
// FUNCTION: SHH 0x102a4100 ??_E?$TArray@PAUTRndLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a4520 ?At@?$TArray@PAUTRndLight@@@@QAEAAPAUTRndLight@@H@Z
// FUNCTION: SHH 0x102a4610 ?Erase@?$TArray@PAUTRndLight@@@@QAEXPAPAUTRndLight@@0@Z
// FUNCTION: SHH 0x102a46f0 ?Expand@?$TArray@PAUTRndLight@@@@AAEXH@Z
// FUNCTION: SHH 0x102a4790 ?MoveToNewBuffer@?$TArray@PAUTRndLight@@@@AAEXXZ
// FUNCTION: SHH 0x102a8530 ?SetAllocLength@?$TArray@PAUTRndLight@@@@QAEXH@Z
// FUNCTION: SHH 0x102a86e0 ?Allocate@?$TArray@PAUTRndLight@@@@CAPAPAUTRndLight@@H@Z

template TArray<TRndLight*>::TArray();
template TArray<TRndLight*>::~TArray();
template void TArray<TRndLight*>::OnHeapSwitch();
template void TArray<TRndLight*>::OnHeapReset();
template int TArray<TRndLight*>::Add(TRndLight* const&);
template bool TArray<TRndLight*>::Remove(int);
template TRndLight*& TArray<TRndLight*>::At(int);
template void TArray<TRndLight*>::Erase(TRndLight**, TRndLight**);
template void TArray<TRndLight*>::Expand(int);
template void TArray<TRndLight*>::MoveToNewBuffer();
template void TArray<TRndLight*>::SetAllocLength(int);
template TRndLight** TArray<TRndLight*>::Allocate(int);
// FUNCTION: SHH 0x102a3340 ??1?$IInstancePtr@UIDynamicLight@@@@QAE@XZ
template IInstancePtr<IDynamicLight>::~IInstancePtr();
