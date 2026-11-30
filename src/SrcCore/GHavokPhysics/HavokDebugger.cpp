#include "StdHash.h"

namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f8bb10 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10f8bbe0 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAE?AU01@H@Z

template THash<physics::TCollisionRep*>::iterator& THash<physics::TCollisionRep*>::iterator::operator++();
template THash<physics::TCollisionRep*>::iterator THash<physics::TCollisionRep*>::iterator::operator++(int);
