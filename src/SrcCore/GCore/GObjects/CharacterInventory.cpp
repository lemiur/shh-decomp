#include "StdDynArray.hpp"

struct IPickup;

// FUNCTION: SHH 0x10511e50 ??0?$TArray@PAUIPickup@@@@QAE@XZ
// FUNCTION: SHH 0x10511ed0 ?Clear@?$TArray@PAUIPickup@@@@QAEXXZ
// FUNCTION: SHH 0x10511f50 ?Remove@?$TArray@PAUIPickup@@@@QAE_NH@Z
// FUNCTION: SHH 0x10511fc0 ?Idx@?$TArray@PAUIPickup@@@@QBEHABQAUIPickup@@@Z
// FUNCTION: SHH 0x10512020 ?At@?$TArray@PAUIPickup@@@@QAEAAPAUIPickup@@H@Z

template TArray<IPickup*>::TArray();
template void TArray<IPickup*>::Clear();
template bool TArray<IPickup*>::Remove(int);
template int TArray<IPickup*>::Idx(IPickup* const&)const ;
template IPickup*& TArray<IPickup*>::At(int);
