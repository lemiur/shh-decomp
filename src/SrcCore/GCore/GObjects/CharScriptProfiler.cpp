#include "StdHash.h"
#include "StdDynArray.hpp"

struct TProfiler;

// FUNCTION: SHH 0x10593440 ??1?$THash@H@@QAE@XZ
// FUNCTION: SHH 0x105935b0 ??0?$TArray@PAUTProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x10593630 ??0iterator@?$THash@H@@QAE@PBU1@@Z
// FUNCTION: SHH 0x105936f0 ??Eiterator@?$THash@H@@QAEAAU01@XZ
// FUNCTION: SHH 0x10593ae0 ?Clear@?$THash@H@@QAEXXZ
// FUNCTION: SHH 0x10593b80 ?FreeNode@?$THash@H@@IAEXPAUTHashNode@1@@Z

template THash<int>::~THash();
template TArray<TProfiler*>::TArray();
template THash<int>::iterator::iterator(THash<int> const*);
template THash<int>::iterator& THash<int>::iterator::operator++();
template void THash<int>::Clear();
template void THash<int>::FreeNode(THash<int>::THashNode*);
