#include "StdDynArray.hpp"

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x1029a870 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1029a940 ??1?$TArray@PAUTRigidBody@physics@@@@UAE@XZ
// FUNCTION: SHH 0x1029aa30 ?OnHeapSwitch@?$TArray@PAUTRigidBody@physics@@@@UAEXXZ
// FUNCTION: SHH 0x1029aa70 ?OnHeapReset@?$TArray@PAUTRigidBody@physics@@@@UAEXXZ
// FUNCTION: SHH 0x1029b480 ??$Add@PBQAUTRigidBody@physics@@@?$TArray@PAUTRigidBody@physics@@@@QAEXPBQAUTRigidBody@physics@@0@Z
// FUNCTION: SHH 0x1029b560 ?Add@?$TArray@PAUTRigidBody@physics@@@@QAEHABQAUTRigidBody@physics@@@Z
// FUNCTION: SHH 0x1029b6c0 ?SetAllocLength@?$TArray@PAUTRigidBody@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x1029b870 ?Erase@?$TArray@PAUTRigidBody@physics@@@@QAEXPAPAUTRigidBody@physics@@0@Z
// FUNCTION: SHH 0x1029b950 ?Expand@?$TArray@PAUTRigidBody@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x1029b9f0 ?Allocate@?$TArray@PAUTRigidBody@physics@@@@CAPAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH 0x1029ba40 ?MoveToNewBuffer@?$TArray@PAUTRigidBody@physics@@@@AAEXXZ

template TArray<physics::TRigidBody*>::TArray(TArray<physics::TRigidBody*> const&);
template TArray<physics::TRigidBody*>::~TArray();
template void TArray<physics::TRigidBody*>::OnHeapSwitch();
template void TArray<physics::TRigidBody*>::OnHeapReset();
template void TArray<physics::TRigidBody*>::Add<physics::TRigidBody* const*>(physics::TRigidBody* const*, physics::TRigidBody* const*);
template int TArray<physics::TRigidBody*>::Add(physics::TRigidBody* const&);
template void TArray<physics::TRigidBody*>::SetAllocLength(int);
template void TArray<physics::TRigidBody*>::Erase(physics::TRigidBody**, physics::TRigidBody**);
template void TArray<physics::TRigidBody*>::Expand(int);
template physics::TRigidBody** TArray<physics::TRigidBody*>::Allocate(int);
template void TArray<physics::TRigidBody*>::MoveToNewBuffer();
// FUNCTION: SHH 0x1029ad00 ??_E?$TArray@PAUTRigidBody@physics@@@@UAEPAXI@Z
