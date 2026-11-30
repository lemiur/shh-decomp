#include "SHV_WpnComWallRecoil.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TWeaponRecoilData;

// FUNCTION: SHH 0x10ee9830 ??0?$TArray@UTWeaponRecoilData@@@@QAE@XZ
template TArray<TWeaponRecoilData>::TArray();
// FUNCTION: SHH 0x10ee98b0 ??1?$TArray@UTWeaponRecoilData@@@@UAE@XZ
template TArray<TWeaponRecoilData>::~TArray();
// FUNCTION: SHH 0x10ee99b0 ?OnHeapSwitch@?$TArray@UTWeaponRecoilData@@@@UAEXXZ
template void TArray<TWeaponRecoilData>::OnHeapSwitch();
// FUNCTION: SHH 0x10ee99f0 ?OnHeapReset@?$TArray@UTWeaponRecoilData@@@@UAEXXZ
template void TArray<TWeaponRecoilData>::OnHeapReset();
// FUNCTION: SHH 0x10ee9d00 ?At@?$TArray@UTWeaponRecoilData@@@@QAEAAUTWeaponRecoilData@@H@Z
template TWeaponRecoilData& TArray<TWeaponRecoilData>::At(int);
// FUNCTION: SHH 0x10ee9df0 ??$Destroy@PAUTWeaponRecoilData@@@opt@@YAXPAUTWeaponRecoilData@@0@Z
template void opt::Destroy<TWeaponRecoilData*>(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea3e0 ?SetLength@?$TArray@UTWeaponRecoilData@@@@QAEXHABUTWeaponRecoilData@@@Z
template void TArray<TWeaponRecoilData>::SetLength(int, TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea560 ?Add@?$TArray@UTWeaponRecoilData@@@@QAEHABUTWeaponRecoilData@@@Z
template int TArray<TWeaponRecoilData>::Add(TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea7c0 ?Erase@?$TArray@UTWeaponRecoilData@@@@QAEXPAUTWeaponRecoilData@@0@Z
template void TArray<TWeaponRecoilData>::Erase(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea8c0 ?SetAllocLength@?$TArray@UTWeaponRecoilData@@@@QAEXH@Z
template void TArray<TWeaponRecoilData>::SetAllocLength(int);
// FUNCTION: SHH 0x10eeaa30 ?Expand@?$TArray@UTWeaponRecoilData@@@@AAEXH@Z
template void TArray<TWeaponRecoilData>::Expand(int);
// FUNCTION: SHH 0x10eeaad0 ?Allocate@?$TArray@UTWeaponRecoilData@@@@CAPAUTWeaponRecoilData@@H@Z
template TWeaponRecoilData* TArray<TWeaponRecoilData>::Allocate(int);
// FUNCTION: SHH 0x10eeab20 ?MoveToNewBuffer@?$TArray@UTWeaponRecoilData@@@@AAEXXZ
template void TArray<TWeaponRecoilData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ee9cc0 ??_G?$TArray@UTWeaponRecoilData@@@@UAEPAXI@Z
