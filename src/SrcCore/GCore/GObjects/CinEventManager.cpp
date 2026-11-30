#include "StdDynArray.hpp"

struct TCinEventNode;

// FUNCTION: SHH 0x107436e0 ??0?$TArray@PAUTCinEventNode@@@@QAE@XZ
// FUNCTION: SHH 0x10743760 ??1?$TArray@PAUTCinEventNode@@@@UAE@XZ
// FUNCTION: SHH 0x10743850 ?Clear@?$TArray@PAUTCinEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x107438d0 ?OnHeapSwitch@?$TArray@PAUTCinEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x10743910 ?OnHeapReset@?$TArray@PAUTCinEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x107448f0 ??_E?$TArray@PAUTCinEventNode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10744930 ?At@?$TArray@PAUTCinEventNode@@@@QAEAAPAUTCinEventNode@@H@Z
// FUNCTION: SHH 0x107489e0 ?Add@?$TArray@PAUTCinEventNode@@@@QAEHABQAUTCinEventNode@@@Z
// FUNCTION: SHH 0x10748fc0 ?Reset@?$TArray@PAUTCinEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10749100 ?Erase@?$TArray@PAUTCinEventNode@@@@QAEXPAPAUTCinEventNode@@0@Z
// FUNCTION: SHH 0x107491e0 ?Expand@?$TArray@PAUTCinEventNode@@@@AAEXH@Z
// FUNCTION: SHH 0x10749280 ?MoveToNewBuffer@?$TArray@PAUTCinEventNode@@@@AAEXXZ
// FUNCTION: SHH 0x10749530 ?SetAllocLength@?$TArray@PAUTCinEventNode@@@@QAEXH@Z
// FUNCTION: SHH 0x107496e0 ?Allocate@?$TArray@PAUTCinEventNode@@@@CAPAPAUTCinEventNode@@H@Z
// FUNCTION: SHH 0x10749730 ??$Add@PBQAUTCinEventNode@@@?$TArray@PAUTCinEventNode@@@@QAEXPBQAUTCinEventNode@@0@Z

template TArray<TCinEventNode*>::TArray();
template TArray<TCinEventNode*>::~TArray();
template void TArray<TCinEventNode*>::Clear();
template void TArray<TCinEventNode*>::OnHeapSwitch();
template void TArray<TCinEventNode*>::OnHeapReset();
template TCinEventNode*& TArray<TCinEventNode*>::At(int);
template int TArray<TCinEventNode*>::Add(TCinEventNode* const&);
template void TArray<TCinEventNode*>::Reset();
template void TArray<TCinEventNode*>::Erase(TCinEventNode**, TCinEventNode**);
template void TArray<TCinEventNode*>::Expand(int);
template void TArray<TCinEventNode*>::MoveToNewBuffer();
template void TArray<TCinEventNode*>::SetAllocLength(int);
template TCinEventNode** TArray<TCinEventNode*>::Allocate(int);
template void TArray<TCinEventNode*>::Add<TCinEventNode* const*>(TCinEventNode* const*, TCinEventNode* const*);
// FUNCTION: SHH 0x10749070 ?Add@?$TArray@PAUTCinEventNode@@@@QAEXABU1@@Z
template void TArray<TCinEventNode*>::Add(TArray<TCinEventNode*> const&);
// FUNCTION: SHH 0x10748900 ??4?$TArray@PAUTCinEventNode@@@@QAEAAU0@ABU0@@Z
template TArray<TCinEventNode*>& TArray<TCinEventNode*>::operator=(TArray<TCinEventNode*> const&);
