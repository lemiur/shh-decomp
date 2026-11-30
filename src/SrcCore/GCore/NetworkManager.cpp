#include "StdDynArray.hpp"

struct TNetworkedSystem;

// FUNCTION: SHH 0x102525e0 ??0?$TArray@PAUTNetworkedSystem@@@@QAE@XZ
// FUNCTION: SHH 0x10252660 ??1?$TArray@PAUTNetworkedSystem@@@@UAE@XZ
// FUNCTION: SHH 0x10252750 ?OnHeapSwitch@?$TArray@PAUTNetworkedSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10252790 ?OnHeapReset@?$TArray@PAUTNetworkedSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10252850 ?Add@?$TArray@PAUTNetworkedSystem@@@@QAEHABQAUTNetworkedSystem@@@Z
// FUNCTION: SHH 0x102529b0 ?Remove@?$TArray@PAUTNetworkedSystem@@@@QAE_NH@Z
// FUNCTION: SHH 0x10252a20 ??_E?$TArray@PAUTNetworkedSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10252a60 ?At@?$TArray@PAUTNetworkedSystem@@@@QAEAAPAUTNetworkedSystem@@H@Z
// FUNCTION: SHH 0x10252b50 ?At@?$TArray@PAUTNetworkedSystem@@@@QBEABQAUTNetworkedSystem@@H@Z
// FUNCTION: SHH 0x10252c40 ?Erase@?$TArray@PAUTNetworkedSystem@@@@QAEXPAPAUTNetworkedSystem@@0@Z
// FUNCTION: SHH 0x10252d20 ?Expand@?$TArray@PAUTNetworkedSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10252dc0 ?MoveToNewBuffer@?$TArray@PAUTNetworkedSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10252e70 ?SetAllocLength@?$TArray@PAUTNetworkedSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10253020 ?Allocate@?$TArray@PAUTNetworkedSystem@@@@CAPAPAUTNetworkedSystem@@H@Z

template TArray<TNetworkedSystem*>::TArray();
template TArray<TNetworkedSystem*>::~TArray();
template void TArray<TNetworkedSystem*>::OnHeapSwitch();
template void TArray<TNetworkedSystem*>::OnHeapReset();
template int TArray<TNetworkedSystem*>::Add(TNetworkedSystem* const&);
template bool TArray<TNetworkedSystem*>::Remove(int);
template TNetworkedSystem*& TArray<TNetworkedSystem*>::At(int);
template TNetworkedSystem* const& TArray<TNetworkedSystem*>::At(int)const ;
template void TArray<TNetworkedSystem*>::Erase(TNetworkedSystem**, TNetworkedSystem**);
template void TArray<TNetworkedSystem*>::Expand(int);
template void TArray<TNetworkedSystem*>::MoveToNewBuffer();
template void TArray<TNetworkedSystem*>::SetAllocLength(int);
template TNetworkedSystem** TArray<TNetworkedSystem*>::Allocate(int);
