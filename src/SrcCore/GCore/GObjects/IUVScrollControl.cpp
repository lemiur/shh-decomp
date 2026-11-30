#include "StdDynArray.hpp"

struct TRndMeshStatic;
struct TCinematic;

// FUNCTION: SHH 0x102bb310 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@XZ
// FUNCTION: SHH 0x102bb390 ??1?$TArray@PAUTRndMeshStatic@@@@UAE@XZ
// FUNCTION: SHH 0x102bb480 ?OnHeapSwitch@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb4c0 ?OnHeapReset@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb580 ?SetLength@?$TArray@PAUTRndMeshStatic@@@@QAEXHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bb980 ??_G?$TArray@PAUTRndMeshStatic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102bba00 ?At@?$TArray@PAUTRndMeshStatic@@@@QAEAAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bbaf0 ?Erase@?$TArray@PAUTRndMeshStatic@@@@QAEXPAPAUTRndMeshStatic@@0@Z
// FUNCTION: SHH 0x102bbbd0 ?Expand@?$TArray@PAUTRndMeshStatic@@@@AAEXH@Z
// FUNCTION: SHH 0x102bbdc0 ?At@?$TArray@PAUTCinematic@@@@QAEAAPAUTCinematic@@H@Z
// FUNCTION: SHH 0x102bcfc0 ?SetAllocLength@?$TArray@PAUTRndMeshStatic@@@@QAEXH@Z
// FUNCTION: SHH 0x102bd710 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102bd7e0 ?Reset@?$TArray@PAUTRndMeshStatic@@@@QAEXXZ
// FUNCTION: SHH 0x102bd920 ?Add@?$TArray@PAUTRndMeshStatic@@@@QAEHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bda80 ?Allocate@?$TArray@PAUTRndMeshStatic@@@@CAPAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bdce0 ?MoveToNewBuffer@?$TArray@PAUTRndMeshStatic@@@@AAEXXZ
// FUNCTION: SHH 0x102bdd90 ??$Add@PBQAUTRndMeshStatic@@@?$TArray@PAUTRndMeshStatic@@@@QAEXPBQAUTRndMeshStatic@@0@Z

template TArray<TRndMeshStatic*>::TArray();
template TArray<TRndMeshStatic*>::~TArray();
template void TArray<TRndMeshStatic*>::OnHeapSwitch();
template void TArray<TRndMeshStatic*>::OnHeapReset();
template void TArray<TRndMeshStatic*>::SetLength(int, TRndMeshStatic* const&);
template TRndMeshStatic*& TArray<TRndMeshStatic*>::At(int);
template void TArray<TRndMeshStatic*>::Erase(TRndMeshStatic**, TRndMeshStatic**);
template void TArray<TRndMeshStatic*>::Expand(int);
template TCinematic*& TArray<TCinematic*>::At(int);
template void TArray<TRndMeshStatic*>::SetAllocLength(int);
template TArray<TRndMeshStatic*>::TArray(TArray<TRndMeshStatic*> const&);
template void TArray<TRndMeshStatic*>::Reset();
template int TArray<TRndMeshStatic*>::Add(TRndMeshStatic* const&);
template TRndMeshStatic** TArray<TRndMeshStatic*>::Allocate(int);
template void TArray<TRndMeshStatic*>::MoveToNewBuffer();
template void TArray<TRndMeshStatic*>::Add<TRndMeshStatic* const*>(TRndMeshStatic* const*, TRndMeshStatic* const*);
