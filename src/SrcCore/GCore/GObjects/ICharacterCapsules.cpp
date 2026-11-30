#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../GScriptCore/ScriptCharacter.h"

namespace physics { struct TRigidBody; }
struct TRegisterCapsule;

// FUNCTION: SHH 0x10563990 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10563a10 ??0?$TArray@PAUTRegisterCapsule@@@@QAE@XZ
// FUNCTION: SHH 0x10563a90 ??1?$TArray@PAUTRegisterCapsule@@@@UAE@XZ
// FUNCTION: SHH 0x10563b80 ?OnHeapSwitch@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10563bc0 ?OnHeapReset@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10563c80 ?Add@?$TArray@PAUTRegisterCapsule@@@@QAEHABQAUTRegisterCapsule@@@Z
// FUNCTION: SHH 0x10563de0 ?Remove@?$TArray@PAUTRegisterCapsule@@@@QAE_NH@Z
// FUNCTION: SHH 0x10563e50 ??1?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10563f40 ?Clear@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10563fc0 ?OnHeapSwitch@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10564000 ?OnHeapReset@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
// FUNCTION: SHH 0x105640c0 ?Add@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEHABQBUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH 0x10564730 ??_G?$TArray@PAUTRegisterCapsule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105647b0 ?At@?$TArray@UTCollisionDef@scripting@@@@QBEABUTCollisionDef@scripting@@H@Z
// FUNCTION: SHH 0x10565070 ?At@?$TArray@PAUTRegisterCapsule@@@@QAEAAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10565160 ?At@?$TArray@PAUTRegisterCapsule@@@@QBEABQAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10565250 ?Erase@?$TArray@PAUTRegisterCapsule@@@@QAEXPAPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH 0x10565330 ?Expand@?$TArray@PAUTRegisterCapsule@@@@AAEXH@Z
// FUNCTION: SHH 0x105653d0 ?MoveToNewBuffer@?$TArray@PAUTRegisterCapsule@@@@AAEXXZ
// FUNCTION: SHH 0x10565480 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEAAPBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10565570 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QBEABQBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10565660 ?SetAllocLength@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10565810 ?Expand@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x105658b0 ?MoveToNewBuffer@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10566020 ?SetAllocLength@?$TArray@PAUTRegisterCapsule@@@@QAEXH@Z
// FUNCTION: SHH 0x105661d0 ?Allocate@?$TArray@PAUTRegisterCapsule@@@@CAPAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10566220 ?Erase@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXPAPBUTCapsule@TMeshCapsuleInfo@@0@Z
// FUNCTION: SHH 0x10566300 ?Allocate@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@CAPAPBUTCapsule@TMeshCapsuleInfo@@H@Z

template TArray<physics::TRigidBody*>::TArray();
template TArray<TRegisterCapsule*>::TArray();
template TArray<TRegisterCapsule*>::~TArray();
template void TArray<TRegisterCapsule*>::OnHeapSwitch();
template void TArray<TRegisterCapsule*>::OnHeapReset();
template int TArray<TRegisterCapsule*>::Add(TRegisterCapsule* const&);
template bool TArray<TRegisterCapsule*>::Remove(int);
template TArray<TMeshCapsuleInfo::TCapsule const*>::~TArray();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Clear();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::OnHeapSwitch();
template void TArray<TMeshCapsuleInfo::TCapsule const*>::OnHeapReset();
template int TArray<TMeshCapsuleInfo::TCapsule const*>::Add(TMeshCapsuleInfo::TCapsule const* const&);
template scripting::TCollisionDef const& TArray<scripting::TCollisionDef>::At(int)const ;
template TRegisterCapsule*& TArray<TRegisterCapsule*>::At(int);
template TRegisterCapsule* const& TArray<TRegisterCapsule*>::At(int)const ;
template void TArray<TRegisterCapsule*>::Erase(TRegisterCapsule**, TRegisterCapsule**);
template void TArray<TRegisterCapsule*>::Expand(int);
template void TArray<TRegisterCapsule*>::MoveToNewBuffer();
template TMeshCapsuleInfo::TCapsule const*& TArray<TMeshCapsuleInfo::TCapsule const*>::At(int);
template TMeshCapsuleInfo::TCapsule const* const& TArray<TMeshCapsuleInfo::TCapsule const*>::At(int)const ;
template void TArray<TMeshCapsuleInfo::TCapsule const*>::SetAllocLength(int);
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Expand(int);
template void TArray<TMeshCapsuleInfo::TCapsule const*>::MoveToNewBuffer();
template void TArray<TRegisterCapsule*>::SetAllocLength(int);
template TRegisterCapsule** TArray<TRegisterCapsule*>::Allocate(int);
template void TArray<TMeshCapsuleInfo::TCapsule const*>::Erase(TMeshCapsuleInfo::TCapsule const**, TMeshCapsuleInfo::TCapsule const**);
template TMeshCapsuleInfo::TCapsule const** TArray<TMeshCapsuleInfo::TCapsule const*>::Allocate(int);
// FUNCTION: SHH 0x10564770 ??_G?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEPAXI@Z
