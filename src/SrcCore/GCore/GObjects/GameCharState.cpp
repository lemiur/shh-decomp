#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdTimer.h"

struct TIDString;
struct TProfiler;

// FUNCTION: SHH 0x10587330 ?FindItem@?$TArray@UTIDString@@@@QBE_NABUTIDString@@AAH@Z
// FUNCTION: SHH 0x10587b10 ?Clear@?$TArray@F@@QAEXXZ
// FUNCTION: SHH 0x10587b90 ??$ClearAndDelete@U?$TArray@PAUTProfiler@@@@@@YAXAAU?$TArray@PAUTProfiler@@@@@Z

template bool TArray<TIDString>::FindItem(TIDString const&, int&)const ;
template void TArray<short>::Clear();
template void ClearAndDelete<TArray<TProfiler*> >(TArray<TProfiler*>&);
