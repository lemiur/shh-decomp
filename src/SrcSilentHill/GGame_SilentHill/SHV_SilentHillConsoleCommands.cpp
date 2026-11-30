#include "StdDynArray.hpp"

struct TDialogueTreeResponse;

// FUNCTION: SHH 0x10df73c0 ?Reset@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ
// FUNCTION: SHH 0x10df7500 ??$Add@PBQAUTDialogueTreeResponse@@@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPBQAUTDialogueTreeResponse@@0@Z

template void TArray<TDialogueTreeResponse*>::Reset();
template void TArray<TDialogueTreeResponse*>::Add<TDialogueTreeResponse* const*>(TDialogueTreeResponse* const*, TDialogueTreeResponse* const*);
// FUNCTION: SHH 0x10df7470 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeResponse*>::Add(TArray<TDialogueTreeResponse*> const&);
