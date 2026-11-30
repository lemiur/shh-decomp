#include "StdDynArray.hpp"

namespace physics { struct TSectorShape; }
struct TRndImmGeometry;
namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10fa4390 ??1?$TArray@PAUTSectorShape@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10fa4480 ?OnHeapSwitch@?$TArray@PAUTSectorShape@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10fa44c0 ?OnHeapReset@?$TArray@PAUTSectorShape@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4580 ?Add@?$TArray@PAUTSectorShape@physics@@@@QAEHABQAUTSectorShape@physics@@@Z
// FUNCTION: SHH 0x10fa47c0 ??1?$TArray@PAUTRndImmGeometry@@@@UAE@XZ
// FUNCTION: SHH 0x10fa48b0 ?Clear@?$TArray@PAUTRndImmGeometry@@@@QAEXXZ
// FUNCTION: SHH 0x10fa4930 ?OnHeapSwitch@?$TArray@PAUTRndImmGeometry@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4970 ?OnHeapReset@?$TArray@PAUTRndImmGeometry@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4a30 ?Add@?$TArray@PAUTRndImmGeometry@@@@QAEHABQAUTRndImmGeometry@@@Z
// FUNCTION: SHH 0x10fa5180 ??_G?$TArray@PAUTRndImmGeometry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa51c0 ?Clear@?$TArray@PAUTSectorShape@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10fa5240 ?At@?$TArray@PAUTSectorShape@physics@@@@QAEAAPAUTSectorShape@physics@@H@Z
// FUNCTION: SHH 0x10fa5330 ?Expand@?$TArray@PAUTSectorShape@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10fa53d0 ?MoveToNewBuffer@?$TArray@PAUTSectorShape@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10fa5480 ?Clear@?$TArray@PAUTRigidBody@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10fa5500 ?SetLength@?$TArray@PAUTRigidBody@physics@@@@QAEXHABQAUTRigidBody@physics@@@Z
// FUNCTION: SHH 0x10fa5600 ?At@?$TArray@PAUTRndImmGeometry@@@@QAEAAPAUTRndImmGeometry@@H@Z
// FUNCTION: SHH 0x10fa56f0 ?Expand@?$TArray@PAUTRndImmGeometry@@@@AAEXH@Z
// FUNCTION: SHH 0x10fa5790 ?MoveToNewBuffer@?$TArray@PAUTRndImmGeometry@@@@AAEXXZ
// FUNCTION: SHH 0x10fa5840 ?SetAllocLength@?$TArray@PAUTSectorShape@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa59f0 ?Allocate@?$TArray@PAUTSectorShape@physics@@@@CAPAPAUTSectorShape@physics@@H@Z
// FUNCTION: SHH 0x10fa5a40 ?SetAllocLength@?$TArray@PAUTRndImmGeometry@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa5bf0 ?Allocate@?$TArray@PAUTRndImmGeometry@@@@CAPAPAUTRndImmGeometry@@H@Z
// FUNCTION: SHH 0x10fa5c40 ?Erase@?$TArray@PAUTSectorShape@physics@@@@QAEXPAPAUTSectorShape@physics@@0@Z
// FUNCTION: SHH 0x10fa5d20 ?Erase@?$TArray@PAUTRndImmGeometry@@@@QAEXPAPAUTRndImmGeometry@@0@Z

template TArray<physics::TSectorShape*>::~TArray();
template void TArray<physics::TSectorShape*>::OnHeapSwitch();
template void TArray<physics::TSectorShape*>::OnHeapReset();
template int TArray<physics::TSectorShape*>::Add(physics::TSectorShape* const&);
template TArray<TRndImmGeometry*>::~TArray();
template void TArray<TRndImmGeometry*>::Clear();
template void TArray<TRndImmGeometry*>::OnHeapSwitch();
template void TArray<TRndImmGeometry*>::OnHeapReset();
template int TArray<TRndImmGeometry*>::Add(TRndImmGeometry* const&);
template void TArray<physics::TSectorShape*>::Clear();
template physics::TSectorShape*& TArray<physics::TSectorShape*>::At(int);
template void TArray<physics::TSectorShape*>::Expand(int);
template void TArray<physics::TSectorShape*>::MoveToNewBuffer();
template void TArray<physics::TRigidBody*>::Clear();
template void TArray<physics::TRigidBody*>::SetLength(int, physics::TRigidBody* const&);
template TRndImmGeometry*& TArray<TRndImmGeometry*>::At(int);
template void TArray<TRndImmGeometry*>::Expand(int);
template void TArray<TRndImmGeometry*>::MoveToNewBuffer();
template void TArray<physics::TSectorShape*>::SetAllocLength(int);
template physics::TSectorShape** TArray<physics::TSectorShape*>::Allocate(int);
template void TArray<TRndImmGeometry*>::SetAllocLength(int);
template TRndImmGeometry** TArray<TRndImmGeometry*>::Allocate(int);
template void TArray<physics::TSectorShape*>::Erase(physics::TSectorShape**, physics::TSectorShape**);
template void TArray<TRndImmGeometry*>::Erase(TRndImmGeometry**, TRndImmGeometry**);
// FUNCTION: SHH 0x10fa5140 ??_E?$TArray@PAUTSectorShape@physics@@@@UAEPAXI@Z
