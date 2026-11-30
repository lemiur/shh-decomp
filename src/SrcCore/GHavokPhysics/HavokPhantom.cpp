#include "IObject.h"
#include "StdDynArray.hpp"

struct TOverlapData;
namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f941a0 ?Remove@?$TArray@UTOverlapData@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f94610 ?Clear@?$TArray@PAUTCollisionRep@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10f94690 ?Contains@?$TArray@PAUTCollisionRep@physics@@@@QBE_NABQAUTCollisionRep@physics@@@Z

template bool TArray<TOverlapData>::Remove(int);
template void TArray<physics::TCollisionRep*>::Clear();
template bool TArray<physics::TCollisionRep*>::Contains(physics::TCollisionRep* const&)const ;
