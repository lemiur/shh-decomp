#include "StdDynArray.hpp"

struct ICharacter;

// FUNCTION: SHH 0x1069e690 ?Clear@?$TArray@PAUICharacter@@@@QAEXXZ
// FUNCTION: SHH 0x1069e710 ?Contains@?$TArray@PAUICharacter@@@@QBE_NABQAUICharacter@@@Z

template void TArray<ICharacter*>::Clear();
template bool TArray<ICharacter*>::Contains(ICharacter* const&)const ;
