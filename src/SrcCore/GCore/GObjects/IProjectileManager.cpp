#include "StdDynArray.hpp"

struct TWeaponProjectile;
struct TProjectileTemplate;

// FUNCTION: SHH 0x104be390 ??0?$TArray@PAUTWeaponProjectile@@@@QAE@XZ
// FUNCTION: SHH 0x104be410 ??1?$TArray@PAUTWeaponProjectile@@@@UAE@XZ
// FUNCTION: SHH 0x104be500 ?Clear@?$TArray@PAUTWeaponProjectile@@@@QAEXXZ
// FUNCTION: SHH 0x104be580 ?OnHeapSwitch@?$TArray@PAUTWeaponProjectile@@@@UAEXXZ
// FUNCTION: SHH 0x104be5c0 ?OnHeapReset@?$TArray@PAUTWeaponProjectile@@@@UAEXXZ
// FUNCTION: SHH 0x104be680 ?SetLength@?$TArray@PAUTWeaponProjectile@@@@QAEXHABQAUTWeaponProjectile@@@Z
// FUNCTION: SHH 0x104be780 ?Add@?$TArray@PAUTWeaponProjectile@@@@QAEHABQAUTWeaponProjectile@@@Z
// FUNCTION: SHH 0x104be8e0 ?Remove@?$TArray@PAUTWeaponProjectile@@@@QAE_NH@Z
// FUNCTION: SHH 0x104be950 ?Pop@?$TArray@PAUTWeaponProjectile@@@@QAEPAUTWeaponProjectile@@XZ
// FUNCTION: SHH 0x104be9b0 ??0?$TArray@PAUTProjectileTemplate@@@@QAE@XZ
// FUNCTION: SHH 0x104bea30 ??1?$TArray@PAUTProjectileTemplate@@@@UAE@XZ
// FUNCTION: SHH 0x104beb20 ?OnHeapSwitch@?$TArray@PAUTProjectileTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x104beb60 ?OnHeapReset@?$TArray@PAUTProjectileTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x104bec20 ?SetLength@?$TArray@PAUTProjectileTemplate@@@@QAEXHABQAUTProjectileTemplate@@@Z
// FUNCTION: SHH 0x104bfe20 ??_G?$TArray@PAUTWeaponProjectile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104bfe60 ??_E?$TArray@PAUTProjectileTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104bfea0 ?At@?$TArray@PAUTWeaponProjectile@@@@QAEAAPAUTWeaponProjectile@@H@Z
// FUNCTION: SHH 0x104bff90 ?Erase@?$TArray@PAUTWeaponProjectile@@@@QAEXPAPAUTWeaponProjectile@@0@Z
// FUNCTION: SHH 0x104c0070 ?SetAllocLength@?$TArray@PAUTWeaponProjectile@@@@QAEXH@Z
// FUNCTION: SHH 0x104c0220 ?Expand@?$TArray@PAUTWeaponProjectile@@@@AAEXH@Z
// FUNCTION: SHH 0x104c02c0 ?MoveToNewBuffer@?$TArray@PAUTWeaponProjectile@@@@AAEXXZ
// FUNCTION: SHH 0x104c0370 ?Clear@?$TArray@PAUTProjectileTemplate@@@@QAEXXZ
// FUNCTION: SHH 0x104c03f0 ?At@?$TArray@PAUTProjectileTemplate@@@@QAEAAPAUTProjectileTemplate@@H@Z
// FUNCTION: SHH 0x104c04e0 ?Erase@?$TArray@PAUTProjectileTemplate@@@@QAEXPAPAUTProjectileTemplate@@0@Z
// FUNCTION: SHH 0x104c05c0 ?Expand@?$TArray@PAUTProjectileTemplate@@@@AAEXH@Z
// FUNCTION: SHH 0x104c1900 ?Allocate@?$TArray@PAUTWeaponProjectile@@@@CAPAPAUTWeaponProjectile@@H@Z
// FUNCTION: SHH 0x104c1a30 ?Add@?$TArray@PAUTProjectileTemplate@@@@QAEHABQAUTProjectileTemplate@@@Z
// FUNCTION: SHH 0x104c1b90 ?SetAllocLength@?$TArray@PAUTProjectileTemplate@@@@QAEXH@Z
// FUNCTION: SHH 0x104c21c0 ?Reset@?$TArray@PAUTWeaponProjectile@@@@QAEXXZ
// FUNCTION: SHH 0x104c2300 ?Reset@?$TArray@PAUTProjectileTemplate@@@@QAEXXZ
// FUNCTION: SHH 0x104c2440 ?Allocate@?$TArray@PAUTProjectileTemplate@@@@CAPAPAUTProjectileTemplate@@H@Z
// FUNCTION: SHH 0x104c2490 ?MoveToNewBuffer@?$TArray@PAUTProjectileTemplate@@@@AAEXXZ
// FUNCTION: SHH 0x104c2760 ??$Add@PBQAUTWeaponProjectile@@@?$TArray@PAUTWeaponProjectile@@@@QAEXPBQAUTWeaponProjectile@@0@Z
// FUNCTION: SHH 0x104c27a0 ??$Add@PBQAUTProjectileTemplate@@@?$TArray@PAUTProjectileTemplate@@@@QAEXPBQAUTProjectileTemplate@@0@Z

template TArray<TWeaponProjectile*>::TArray();
template TArray<TWeaponProjectile*>::~TArray();
template void TArray<TWeaponProjectile*>::Clear();
template void TArray<TWeaponProjectile*>::OnHeapSwitch();
template void TArray<TWeaponProjectile*>::OnHeapReset();
template void TArray<TWeaponProjectile*>::SetLength(int, TWeaponProjectile* const&);
template int TArray<TWeaponProjectile*>::Add(TWeaponProjectile* const&);
template bool TArray<TWeaponProjectile*>::Remove(int);
template TWeaponProjectile* TArray<TWeaponProjectile*>::Pop();
template TArray<TProjectileTemplate*>::TArray();
template TArray<TProjectileTemplate*>::~TArray();
template void TArray<TProjectileTemplate*>::OnHeapSwitch();
template void TArray<TProjectileTemplate*>::OnHeapReset();
template void TArray<TProjectileTemplate*>::SetLength(int, TProjectileTemplate* const&);
template TWeaponProjectile*& TArray<TWeaponProjectile*>::At(int);
template void TArray<TWeaponProjectile*>::Erase(TWeaponProjectile**, TWeaponProjectile**);
template void TArray<TWeaponProjectile*>::SetAllocLength(int);
template void TArray<TWeaponProjectile*>::Expand(int);
template void TArray<TWeaponProjectile*>::MoveToNewBuffer();
template void TArray<TProjectileTemplate*>::Clear();
template TProjectileTemplate*& TArray<TProjectileTemplate*>::At(int);
template void TArray<TProjectileTemplate*>::Erase(TProjectileTemplate**, TProjectileTemplate**);
template void TArray<TProjectileTemplate*>::Expand(int);
template TWeaponProjectile** TArray<TWeaponProjectile*>::Allocate(int);
template int TArray<TProjectileTemplate*>::Add(TProjectileTemplate* const&);
template void TArray<TProjectileTemplate*>::SetAllocLength(int);
template void TArray<TWeaponProjectile*>::Reset();
template void TArray<TProjectileTemplate*>::Reset();
template TProjectileTemplate** TArray<TProjectileTemplate*>::Allocate(int);
template void TArray<TProjectileTemplate*>::MoveToNewBuffer();
template void TArray<TWeaponProjectile*>::Add<TWeaponProjectile* const*>(TWeaponProjectile* const*, TWeaponProjectile* const*);
template void TArray<TProjectileTemplate*>::Add<TProjectileTemplate* const*>(TProjectileTemplate* const*, TProjectileTemplate* const*);
// FUNCTION: SHH 0x104c2270 ?Add@?$TArray@PAUTWeaponProjectile@@@@QAEXABU1@@Z
template void TArray<TWeaponProjectile*>::Add(const TArray<TWeaponProjectile*>&);
// FUNCTION: SHH 0x104c23b0 ?Add@?$TArray@PAUTProjectileTemplate@@@@QAEXABU1@@Z
template void TArray<TProjectileTemplate*>::Add(TArray<TProjectileTemplate*> const&);
// FUNCTION: SHH 0x104c1820 ??4?$TArray@PAUTWeaponProjectile@@@@QAEAAU0@ABU0@@Z
template TArray<TWeaponProjectile*>& TArray<TWeaponProjectile*>::operator=(TArray<TWeaponProjectile*> const&);
// FUNCTION: SHH 0x104c1950 ??4?$TArray@PAUTProjectileTemplate@@@@QAEAAU0@ABU0@@Z
template TArray<TProjectileTemplate*>& TArray<TProjectileTemplate*>::operator=(TArray<TProjectileTemplate*> const&);
