#include "StdDynArray.hpp"
#include "CharScriptImplement.h"

struct TReactionTable;
struct TAttackTable;
struct TDodgeTable;
struct TAIBranch;
struct TCapsuleRef;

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
// FUNCTION: SHH 0x1058f180 ??0?$TArray@UTCapsuleRef@@@@QAE@XZ
template TArray<TCapsuleRef>::TArray();
// FUNCTION: SHH 0x1058f200 ??1?$TArray@UTCapsuleRef@@@@UAE@XZ
template TArray<TCapsuleRef>::~TArray();
// FUNCTION: SHH 0x1058f310 ?OnHeapSwitch@?$TArray@UTCapsuleRef@@@@UAEXXZ
template void TArray<TCapsuleRef>::OnHeapSwitch();
// FUNCTION: SHH 0x1058f350 ?OnHeapReset@?$TArray@UTCapsuleRef@@@@UAEXXZ
template void TArray<TCapsuleRef>::OnHeapReset();
// FUNCTION: SHH 0x1058f430 ?Add@?$TArray@UTCapsuleRef@@@@QAEHABUTCapsuleRef@@@Z
template int TArray<TCapsuleRef>::Add(TCapsuleRef const&);
// FUNCTION: SHH 0x105917e0 ?At@?$TArray@UTCapsuleRef@@@@QAEAAUTCapsuleRef@@H@Z
template TCapsuleRef& TArray<TCapsuleRef>::At(int);
// FUNCTION: SHH 0x105918d0 ?Expand@?$TArray@UTCapsuleRef@@@@AAEXH@Z
template void TArray<TCapsuleRef>::Expand(int);
// FUNCTION: SHH 0x10591970 ?MoveToNewBuffer@?$TArray@UTCapsuleRef@@@@AAEXXZ
template void TArray<TCapsuleRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x105927e0 ?SetAllocLength@?$TArray@UTCapsuleRef@@@@QAEXH@Z
template void TArray<TCapsuleRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10592a10 ?Allocate@?$TArray@UTCapsuleRef@@@@CAPAUTCapsuleRef@@H@Z
template TCapsuleRef* TArray<TCapsuleRef>::Allocate(int);
// FUNCTION: SHH 0x10592e60 ?Erase@?$TArray@UTCapsuleRef@@@@QAEXPAUTCapsuleRef@@0@Z
template void TArray<TCapsuleRef>::Erase(TCapsuleRef*, TCapsuleRef*);
// FUNCTION: SHH 0x10590d80 ??_G?$TArray@UTCapsuleRef@@@@UAEPAXI@Z
