#include "StdDynArray.hpp"
#include "StdHash.h"
#include "IFXHandleManager.h"

struct TFXHandle;

// FUNCTION: SHH 0x105962b0 ?Clear@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x10597220 ??Eiterator@?$THash@PAUTFXHandle@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10597290 ??Eiterator@?$THash@PAUTFXHandle@@@@QAEAAU01@XZ

template void TArray<TFXHandle*>::Clear();
template THash<TFXHandle*>::iterator THash<TFXHandle*>::iterator::operator++(int);
template THash<TFXHandle*>::iterator& THash<TFXHandle*>::iterator::operator++();
// FUNCTION: SHH 0x105960a0 ??1?$THash@PAUTFXHandle@@@@QAE@XZ
template THash<TFXHandle*>::~THash();
// FUNCTION: SHH 0x10596210 ?Clear@?$THash@PAUTFXHandle@@@@QAEXXZ
template void THash<TFXHandle*>::Clear();
// FUNCTION: SHH 0x105971d0 ??0iterator@?$THash@PAUTFXHandle@@@@QAE@PBU1@@Z
template THash<TFXHandle*>::iterator::iterator(THash<TFXHandle*> const*);
// FUNCTION: SHH 0x10598040 ?FreeNode@?$THash@PAUTFXHandle@@@@IAEXPAUTHashNode@1@@Z
template void THash<TFXHandle*>::FreeNode(THash<TFXHandle*>::THashNode*);

// FUNCTION: SHH 0x10596020 ??0?$THash@PAUTFXHandle@@@@QAE@I@Z
template THash<TFXHandle*>::THash(unsigned int);
