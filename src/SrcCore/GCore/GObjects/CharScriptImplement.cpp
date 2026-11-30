#include "StdDynArray.hpp"

struct TReactionTable;
struct TAttackTable;
struct TDodgeTable;
struct TAIBranch;

// FUNCTION: SHH 0x1058f000 ??0?$TArray@PAUTReactionTable@@@@QAE@XZ
// FUNCTION: SHH 0x1058f080 ??0?$TArray@PAUTAttackTable@@@@QAE@XZ
// FUNCTION: SHH 0x1058f100 ??0?$TArray@PAUTDodgeTable@@@@QAE@XZ
// FUNCTION: SHH 0x105905d0 ??0?$TArray@PAUTAIBranch@@@@QAE@XZ
// FUNCTION: SHH 0x10590650 ??1?$TArray@PAUTAIBranch@@@@UAE@XZ
// FUNCTION: SHH 0x10590740 ?OnHeapSwitch@?$TArray@PAUTAIBranch@@@@UAEXXZ
// FUNCTION: SHH 0x10590780 ?OnHeapReset@?$TArray@PAUTAIBranch@@@@UAEXXZ
// FUNCTION: SHH 0x10590e80 ??_E?$TArray@PAUTAIBranch@@@@UAEPAXI@Z

template TArray<TReactionTable*>::TArray();
template TArray<TAttackTable*>::TArray();
template TArray<TDodgeTable*>::TArray();
template TArray<TAIBranch*>::TArray();
template TArray<TAIBranch*>::~TArray();
template void TArray<TAIBranch*>::OnHeapSwitch();
template void TArray<TAIBranch*>::OnHeapReset();
