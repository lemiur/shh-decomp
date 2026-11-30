#include "IPortalTrigger.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TSectorPortalEntry;

// FUNCTION: SHH 0x102b4a70 ??0?$TArray@UTSectorPortalEntry@@@@QAE@XZ
template TArray<TSectorPortalEntry>::TArray();
// FUNCTION: SHH 0x102b4af0 ??1?$TArray@UTSectorPortalEntry@@@@UAE@XZ
template TArray<TSectorPortalEntry>::~TArray();
// FUNCTION: SHH 0x102b4bf0 ?OnHeapSwitch@?$TArray@UTSectorPortalEntry@@@@UAEXXZ
template void TArray<TSectorPortalEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x102b4c30 ?OnHeapReset@?$TArray@UTSectorPortalEntry@@@@UAEXXZ
template void TArray<TSectorPortalEntry>::OnHeapReset();
// FUNCTION: SHH 0x102b4d40 ?At@?$TArray@UTSectorPortalEntry@@@@QAEAAUTSectorPortalEntry@@H@Z
template TSectorPortalEntry& TArray<TSectorPortalEntry>::At(int);
// FUNCTION: SHH 0x102b4e30 ??$Destroy@PAUTSectorPortalEntry@@@opt@@YAXPAUTSectorPortalEntry@@0@Z
template void opt::Destroy<TSectorPortalEntry*>(TSectorPortalEntry*, TSectorPortalEntry*);
// FUNCTION: SHH 0x102b5e70 ?SetLength@?$TArray@UTSectorPortalEntry@@@@QAEXHABUTSectorPortalEntry@@@Z
template void TArray<TSectorPortalEntry>::SetLength(int, TSectorPortalEntry const&);
// FUNCTION: SHH 0x102b5fb0 ?Add@?$TArray@UTSectorPortalEntry@@@@QAEHABUTSectorPortalEntry@@@Z
template int TArray<TSectorPortalEntry>::Add(TSectorPortalEntry const&);
// FUNCTION: SHH 0x102b6190 ?Remove@?$TArray@UTSectorPortalEntry@@@@QAE_NH@Z
template bool TArray<TSectorPortalEntry>::Remove(int);
// FUNCTION: SHH 0x102b62f0 ?Erase@?$TArray@UTSectorPortalEntry@@@@QAEXPAUTSectorPortalEntry@@0@Z
template void TArray<TSectorPortalEntry>::Erase(TSectorPortalEntry*, TSectorPortalEntry*);
// FUNCTION: SHH 0x102b63e0 ?Expand@?$TArray@UTSectorPortalEntry@@@@AAEXH@Z
template void TArray<TSectorPortalEntry>::Expand(int);
// FUNCTION: SHH 0x102b6480 ?MoveToNewBuffer@?$TArray@UTSectorPortalEntry@@@@AAEXXZ
template void TArray<TSectorPortalEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x102b6500 ?SetAllocLength@?$TArray@UTSectorPortalEntry@@@@QAEXH@Z
template void TArray<TSectorPortalEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x102b6670 ?Allocate@?$TArray@UTSectorPortalEntry@@@@CAPAUTSectorPortalEntry@@H@Z
template TSectorPortalEntry* TArray<TSectorPortalEntry>::Allocate(int);
// FUNCTION: SHH 0x102b4d00 ??_G?$TArray@UTSectorPortalEntry@@@@UAEPAXI@Z
