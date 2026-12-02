#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"

namespace physics { struct TRigidBody; }
struct IRagdollAttachment;
struct IDynamicMesh;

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
// FUNCTION: SHH 0x1029a350 ??0?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAE@XZ
template TArray<IInstancePtr<IRagdollAttachment> >::TArray();
// FUNCTION: SHH 0x1029a3d0 ??1?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAE@XZ
template TArray<IInstancePtr<IRagdollAttachment> >::~TArray();
// FUNCTION: SHH 0x1029a500 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::OnHeapSwitch();
// FUNCTION: SHH 0x1029a540 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::OnHeapReset();
// FUNCTION: SHH 0x1029abf0 ??1?$IInstancePtr@UIRagdollAttachment@@@@QAE@XZ
template IInstancePtr<IRagdollAttachment>::~IInstancePtr();
// FUNCTION: SHH 0x1029ad40 ?At@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEAAU?$IInstancePtr@UIRagdollAttachment@@@@H@Z
template IInstancePtr<IRagdollAttachment>& TArray<IInstancePtr<IRagdollAttachment> >::At(int);
// FUNCTION: SHH 0x1029ae30 ?Remove@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IRagdollAttachment> >::Remove(int);
// FUNCTION: SHH 0x1029af30 ?Expand@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::Expand(int);
// FUNCTION: SHH 0x1029b140 ?Erase@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEXPAU?$IInstancePtr@UIRagdollAttachment@@@@0@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::Erase(IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*);
// FUNCTION: SHH 0x1029b430 ?Allocate@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@CAPAU?$IInstancePtr@UIRagdollAttachment@@@@H@Z
template IInstancePtr<IRagdollAttachment>* TArray<IInstancePtr<IRagdollAttachment> >::Allocate(int);
// FUNCTION: SHH 0x1029c4c0 ??1?$IInstancePtr@UIDynamicMesh@@@@QAE@XZ
template IInstancePtr<IDynamicMesh>::~IInstancePtr();
// FUNCTION: SHH 0x1029acc0 ??_E?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1029b0b0 ?Add@?$TArray@PAUTRigidBody@physics@@@@QAEXABU1@@Z
template void TArray<physics::TRigidBody*>::Add(TArray<physics::TRigidBody*> const&);

// FUNCTION: SHH 0x1029a640 ?Add@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEHABU?$IInstancePtr@UIRagdollAttachment@@@@@Z
template int TArray<IInstancePtr<IRagdollAttachment> >::Add(IInstancePtr<IRagdollAttachment> const&);
// FUNCTION: SHH 0x1029afd0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@AAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1029b260 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::SetAllocLength(int);
// FUNCTION: SHH 0x1029b4c0 ??$Move@PAU?$IInstancePtr@UIRagdollAttachment@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIRagdollAttachment@@@@00@Z
template void opt::Move<IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*>(IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*);
