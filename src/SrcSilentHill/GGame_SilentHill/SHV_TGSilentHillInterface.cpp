#include "StdDynArray.hpp"

struct TAIStateBase;
struct IInstance;

// FUNCTION: SHH 0x10dee9c0 ??0?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAE@XZ
// FUNCTION: SHH 0x10deea40 ??1?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAE@XZ
// FUNCTION: SHH 0x10deeb70 ?OnHeapSwitch@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deebb0 ?OnHeapReset@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deecb0 ?InsertAtIndex@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z
// FUNCTION: SHH 0x10def580 ??_G?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10def600 ?SetLength@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z

template TArray<TArray<TAIStateBase*> >::TArray();
template TArray<TArray<TAIStateBase*> >::~TArray();
template void TArray<TArray<TAIStateBase*> >::OnHeapSwitch();
template void TArray<TArray<TAIStateBase*> >::OnHeapReset();
template void TArray<IInstance*>::InsertAtIndex(int, IInstance* const&);
template void TArray<IInstance*>::SetLength(int, IInstance* const&);
