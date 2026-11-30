#include "StdDynArray.hpp"

struct IStreamedCinematicManager;

// FUNCTION: SHH 0x10757e50 ?Clear@?$TArray@PAUIStreamedCinematicManager@@@@QAEXXZ
// FUNCTION: SHH 0x10757ed0 ?Reset@?$TArray@PAUIStreamedCinematicManager@@@@QAEXXZ
// FUNCTION: SHH 0x10757f80 ?Add@?$TArray@PAUIStreamedCinematicManager@@@@QAEHABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x107580e0 ?Sort@?$TArray@PAUIStreamedCinematicManager@@@@QAEXP6AHPBQAUIStreamedCinematicManager@@0@Z@Z
// FUNCTION: SHH 0x10758110 ?Sort@?$TArray@PAUIStreamedCinematicManager@@@@QAEXHHP6AHPBQAUIStreamedCinematicManager@@0@Z@Z
// FUNCTION: SHH 0x10758220 ?Expand@?$TArray@PAUIStreamedCinematicManager@@@@AAEXH@Z
// FUNCTION: SHH 0x107582c0 ?MoveToNewBuffer@?$TArray@PAUIStreamedCinematicManager@@@@AAEXXZ
// FUNCTION: SHH 0x10758370 ?SetAllocLength@?$TArray@PAUIStreamedCinematicManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10758520 ?Allocate@?$TArray@PAUIStreamedCinematicManager@@@@CAPAPAUIStreamedCinematicManager@@H@Z

template void TArray<IStreamedCinematicManager*>::Clear();
template void TArray<IStreamedCinematicManager*>::Reset();
template int TArray<IStreamedCinematicManager*>::Add(IStreamedCinematicManager* const&);
template void TArray<IStreamedCinematicManager*>::Sort(int (__cdecl*)(IStreamedCinematicManager* const*, IStreamedCinematicManager* const*));
template void TArray<IStreamedCinematicManager*>::Sort(int, int, int (__cdecl*)(IStreamedCinematicManager* const*, IStreamedCinematicManager* const*));
template void TArray<IStreamedCinematicManager*>::Expand(int);
template void TArray<IStreamedCinematicManager*>::MoveToNewBuffer();
template void TArray<IStreamedCinematicManager*>::SetAllocLength(int);
template IStreamedCinematicManager** TArray<IStreamedCinematicManager*>::Allocate(int);
