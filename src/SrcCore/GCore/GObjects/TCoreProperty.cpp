#include "../IInstancePtr.hpp"
#include "IInstance.h"
#include "StdDynArray.hpp"
#include "StdHash.h"

// FUNCTION: SHH 0x10324780 ?Clear@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXXZ
// FUNCTION: SHH 0x10324940 ??0iterator@?$THash@PAE@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10324990 ??Eiterator@?$THash@PAE@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10324a00 ??Eiterator@?$THash@PAE@@QAEAAU01@XZ
// FUNCTION: SHH 0x10324b90 ?Add@?$TArray@PAE@@QAEHABQAE@Z
// FUNCTION: SHH 0x10324cf0 ?Expand@?$TArray@PAE@@AAEXH@Z
// FUNCTION: SHH 0x10324d90 ?MoveToNewBuffer@?$TArray@PAE@@AAEXXZ
// FUNCTION: SHH 0x10324e40 ?SetAllocLength@?$TArray@PAE@@QAEXH@Z
// FUNCTION: SHH 0x10324ff0 ?Allocate@?$TArray@PAE@@CAPAPAEH@Z
// FUNCTION: SHH 0x10325040 ?Erase@?$TArray@PAE@@QAEXPAPAE0@Z

template void TArray<IInstancePtr<IInstance> >::Clear();
template THash<unsigned char*>::iterator::iterator(THash<unsigned char*> const*);
template THash<unsigned char*>::iterator THash<unsigned char*>::iterator::operator++(int);
template THash<unsigned char*>::iterator& THash<unsigned char*>::iterator::operator++();
template int TArray<unsigned char*>::Add(unsigned char* const&);
template void TArray<unsigned char*>::Expand(int);
template void TArray<unsigned char*>::MoveToNewBuffer();
template void TArray<unsigned char*>::SetAllocLength(int);
template unsigned char** TArray<unsigned char*>::Allocate(int);
template void TArray<unsigned char*>::Erase(unsigned char**, unsigned char**);
