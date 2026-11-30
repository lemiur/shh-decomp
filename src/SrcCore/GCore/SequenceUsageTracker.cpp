#include "StdHashString.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10250290 ??_E?$THashString@I$0DF@@@UAEPAXI@Z
// FUNCTION: SHH 0x102502d0 ??1?$THashString@I$0DF@@@UAE@XZ
// FUNCTION: SHH 0x102503d0 ?HashKey@?$THashString@I$0DF@@@QBEIPBD@Z
// FUNCTION: SHH 0x102504a0 ?Clear@?$THashString@I$0DF@@@QAEXXZ
// FUNCTION: SHH 0x10250e50 ?Add@?$TArray@PAU?$THashString@I$0DF@@@@@QAEHABQAU?$THashString@I$0DF@@@@Z
// FUNCTION: SHH 0x102512b0 ?Expand@?$TArray@PAU?$THashString@I$0DF@@@@@AAEXH@Z
// FUNCTION: SHH 0x10251350 ?MoveToNewBuffer@?$TArray@PAU?$THashString@I$0DF@@@@@AAEXXZ
// FUNCTION: SHH 0x10251600 ?SetAllocLength@?$TArray@PAU?$THashString@I$0DF@@@@@QAEXH@Z
// FUNCTION: SHH 0x102517b0 ?Allocate@?$TArray@PAU?$THashString@I$0DF@@@@@CAPAPAU?$THashString@I$0DF@@@H@Z
// FUNCTION: SHH 0x102518e0 ?Erase@?$TArray@PAU?$THashString@I$0DF@@@@@QAEXPAPAU?$THashString@I$0DF@@@0@Z

template THashString<unsigned int, 53>::~THashString();
template unsigned int THashString<unsigned int, 53>::HashKey(char const*)const ;
template void THashString<unsigned int, 53>::Clear();
template int TArray<THashString<unsigned int, 53>*>::Add(THashString<unsigned int, 53>* const&);
template void TArray<THashString<unsigned int, 53>*>::Expand(int);
template void TArray<THashString<unsigned int, 53>*>::MoveToNewBuffer();
template void TArray<THashString<unsigned int, 53>*>::SetAllocLength(int);
template THashString<unsigned int, 53>** TArray<THashString<unsigned int, 53>*>::Allocate(int);
template void TArray<THashString<unsigned int, 53>*>::Erase(THashString<unsigned int, 53>**, THashString<unsigned int, 53>**);
