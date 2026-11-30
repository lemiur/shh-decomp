#include "StdDynArray.hpp"

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10224a40 ?At@?$TArray@PAUTRigidBody@physics@@@@QAEAAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH 0x10224b30 ?At@?$TArray@PAUTRigidBody@physics@@@@QBEABQAUTRigidBody@physics@@H@Z

template physics::TRigidBody*& TArray<physics::TRigidBody*>::At(int);
template physics::TRigidBody* const& TArray<physics::TRigidBody*>::At(int)const ;
