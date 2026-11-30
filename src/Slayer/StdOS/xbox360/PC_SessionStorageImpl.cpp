#include "StdDynArray.hpp"

namespace Sessions { struct TPCSessionStorageProcess; }

// FUNCTION: SHH 0x10c147a0 ??0?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAE@XZ
// FUNCTION: SHH 0x10c14820 ??1?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAE@XZ
// FUNCTION: SHH 0x10c14910 ?OnHeapSwitch@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEXXZ
// FUNCTION: SHH 0x10c14950 ?OnHeapReset@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEXXZ
// FUNCTION: SHH 0x10c14a10 ?Add@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEHABQAUTPCSessionStorageProcess@Sessions@@@Z
// FUNCTION: SHH 0x10c15070 ?At@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEAAPAUTPCSessionStorageProcess@Sessions@@H@Z
// FUNCTION: SHH 0x10c15160 ?Erase@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEXPAPAUTPCSessionStorageProcess@Sessions@@0@Z
// FUNCTION: SHH 0x10c15240 ?Expand@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@AAEXH@Z
// FUNCTION: SHH 0x10c152e0 ?MoveToNewBuffer@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@AAEXXZ
// FUNCTION: SHH 0x10c15510 ?SetAllocLength@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEXH@Z
// FUNCTION: SHH 0x10c156c0 ?Allocate@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@CAPAPAUTPCSessionStorageProcess@Sessions@@H@Z

template TArray<Sessions::TPCSessionStorageProcess*>::TArray();
template TArray<Sessions::TPCSessionStorageProcess*>::~TArray();
template void TArray<Sessions::TPCSessionStorageProcess*>::OnHeapSwitch();
template void TArray<Sessions::TPCSessionStorageProcess*>::OnHeapReset();
template int TArray<Sessions::TPCSessionStorageProcess*>::Add(Sessions::TPCSessionStorageProcess* const&);
template Sessions::TPCSessionStorageProcess*& TArray<Sessions::TPCSessionStorageProcess*>::At(int);
template void TArray<Sessions::TPCSessionStorageProcess*>::Erase(Sessions::TPCSessionStorageProcess**, Sessions::TPCSessionStorageProcess**);
template void TArray<Sessions::TPCSessionStorageProcess*>::Expand(int);
template void TArray<Sessions::TPCSessionStorageProcess*>::MoveToNewBuffer();
template void TArray<Sessions::TPCSessionStorageProcess*>::SetAllocLength(int);
template Sessions::TPCSessionStorageProcess** TArray<Sessions::TPCSessionStorageProcess*>::Allocate(int);
// FUNCTION: SHH 0x10c14ff0 ??_E?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEPAXI@Z
