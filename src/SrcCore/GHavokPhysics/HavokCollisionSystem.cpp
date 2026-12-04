#include "StdDynArray.hpp"
#include "HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "HavokPhysicsManager.h"
#include "HavokRigidBody.h"
#include "HavokUtilities.h"
#include "HavokRigidBodyApi.h"
#include "IObject.h"

























































































bool physics::TObjectInterface::IsCollisionEnabled() const // FUNCTION: SHH 0x10f79850
{
	bool enabled = false;
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
	{
		if (m_rigidBodies[i]->IsEnabled())
			enabled = true;
	}
	return enabled;
}


void physics::TObjectInterface::Teleport(const TMatrix4& transform, bool translation) // FUNCTION: SHH 0x10f798c0
{
	if (m_updating)
		return;

	if (m_characterProxy)
		m_characterProxy->UpdatePosition(ToHavokVector(transform.rl));
}

















































































































































































































































































































void physics::TObjectInterface::PreStepSimulation(float invElapsed) // STUB: SHH 0x10f7ac60 // The owner velocity lookup creates an extra receiver temporary before the delta is scaled.
{
	m_desiredVelocity = m_parent->GetVelocity() + m_linearDelta * invElapsed;
}

void physics::TObjectInterface::PostStepSimulation(float elapsed) // FUNCTION: SHH 0x10f7acd0
{
	m_linearDelta.Zero();
}


bool physics::TObjectInterface::RequiresSimulationUpdate() const // FUNCTION: SHH 0x10f7ad20
{
	if (!m_phantoms.IsEmpty() || m_characterProxy)
		return true;

	for (int i = 0; i < m_rigidBodies.Length(); ++i)
	{
		if (m_rigidBodies[i]->GetProps().m_motionType != TRigidBodyProps::Fixed)
			return true;
	}
	return false;
}
void physics::TObjectInterface::NotifyUpdate() // FUNCTION: SHH 0x10f7ada0
{
	TPhysicsManager::Instance()->NotifyEntityAdded(this);
}


void physics::TObjectInterface::DeactivateRigidBodies() // FUNCTION: SHH 0x10f7adf0
{
	for (int i = 0; i < m_rigidBodies.Length(); ++i)
		m_rigidBodies[i]->Deactivate();
}

namespace physics { struct TRigidBody; }
namespace physics { struct TPhantom; }
namespace physics { struct TConstraint; }
namespace physics { struct TCollisionRep; }
class hkpPhysicsSystem;

// FUNCTION: SHH 0x10f7b5e0 ?Remove@?$TArray@PAUTRigidBody@physics@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f7b650 ??0?$TArray@PAUTPhantom@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f7b6d0 ??1?$TArray@PAUTPhantom@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f7b7c0 ?OnHeapSwitch@?$TArray@PAUTPhantom@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f7b800 ?OnHeapReset@?$TArray@PAUTPhantom@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f7b8c0 ?Add@?$TArray@PAUTPhantom@physics@@@@QAEHABQAUTPhantom@physics@@@Z
// FUNCTION: SHH 0x10f7ba20 ?Remove@?$TArray@PAUTPhantom@physics@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f7ba90 ??0?$TArray@PAUTConstraint@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f7bb10 ??1?$TArray@PAUTConstraint@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f7bc00 ?Clear@?$TArray@PAUTConstraint@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10f7bc80 ?OnHeapSwitch@?$TArray@PAUTConstraint@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f7bcc0 ?OnHeapReset@?$TArray@PAUTConstraint@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f7bd80 ?Add@?$TArray@PAUTConstraint@physics@@@@QAEHABQAUTConstraint@physics@@@Z
// FUNCTION: SHH 0x10f7bee0 ?Add@?$TArray@PAUTCollisionRep@physics@@@@QAEHABQAUTCollisionRep@physics@@@Z
// FUNCTION: SHH 0x10f7c0c0 ?At@?$TArray@PAUTPhantom@physics@@@@QAEAAPAUTPhantom@physics@@H@Z
// FUNCTION: SHH 0x10f7c1b0 ?Erase@?$TArray@PAUTPhantom@physics@@@@QAEXPAPAUTPhantom@physics@@0@Z
// FUNCTION: SHH 0x10f7c290 ?Expand@?$TArray@PAUTPhantom@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10f7c330 ?MoveToNewBuffer@?$TArray@PAUTPhantom@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10f7c3e0 ?At@?$TArray@PAUTConstraint@physics@@@@QAEAAPAUTConstraint@physics@@H@Z
// FUNCTION: SHH 0x10f7c4d0 ?Expand@?$TArray@PAUTConstraint@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10f7c570 ?MoveToNewBuffer@?$TArray@PAUTConstraint@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10f7c620 ?At@?$TArray@PAVhkpPhysicsSystem@@@@QBEABQAVhkpPhysicsSystem@@H@Z
// FUNCTION: SHH 0x10f7c710 ?Expand@?$TArray@PAUTCollisionRep@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10f7c7b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionRep@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10f7c860 ?SetAllocLength@?$TArray@PAUTPhantom@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10f7ca10 ?Allocate@?$TArray@PAUTPhantom@physics@@@@CAPAPAUTPhantom@physics@@H@Z
// FUNCTION: SHH 0x10f7ca60 ?SetAllocLength@?$TArray@PAUTConstraint@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10f7cc10 ?Allocate@?$TArray@PAUTConstraint@physics@@@@CAPAPAUTConstraint@physics@@H@Z
// FUNCTION: SHH 0x10f7cc60 ?SetAllocLength@?$TArray@PAUTCollisionRep@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10f7ce10 ?Allocate@?$TArray@PAUTCollisionRep@physics@@@@CAPAPAUTCollisionRep@physics@@H@Z
// FUNCTION: SHH 0x10f7ce60 ?Erase@?$TArray@PAUTConstraint@physics@@@@QAEXPAPAUTConstraint@physics@@0@Z
// FUNCTION: SHH 0x10f7cf40 ?Erase@?$TArray@PAUTCollisionRep@physics@@@@QAEXPAPAUTCollisionRep@physics@@0@Z

template bool TArray<physics::TRigidBody*>::Remove(int);
template TArray<physics::TPhantom*>::TArray();
template TArray<physics::TPhantom*>::~TArray();
template void TArray<physics::TPhantom*>::OnHeapSwitch();
template void TArray<physics::TPhantom*>::OnHeapReset();
template int TArray<physics::TPhantom*>::Add(physics::TPhantom* const&);
template bool TArray<physics::TPhantom*>::Remove(int);
template TArray<physics::TConstraint*>::TArray();
template TArray<physics::TConstraint*>::~TArray();
template void TArray<physics::TConstraint*>::Clear();
template void TArray<physics::TConstraint*>::OnHeapSwitch();
template void TArray<physics::TConstraint*>::OnHeapReset();
template int TArray<physics::TConstraint*>::Add(physics::TConstraint* const&);
template int TArray<physics::TCollisionRep*>::Add(physics::TCollisionRep* const&);
template physics::TPhantom*& TArray<physics::TPhantom*>::At(int);
template void TArray<physics::TPhantom*>::Erase(physics::TPhantom**, physics::TPhantom**);
template void TArray<physics::TPhantom*>::Expand(int);
template void TArray<physics::TPhantom*>::MoveToNewBuffer();
template physics::TConstraint*& TArray<physics::TConstraint*>::At(int);
template void TArray<physics::TConstraint*>::Expand(int);
template void TArray<physics::TConstraint*>::MoveToNewBuffer();
template hkpPhysicsSystem* const& TArray<hkpPhysicsSystem*>::At(int)const ;
template void TArray<physics::TCollisionRep*>::Expand(int);
template void TArray<physics::TCollisionRep*>::MoveToNewBuffer();
template void TArray<physics::TPhantom*>::SetAllocLength(int);
template physics::TPhantom** TArray<physics::TPhantom*>::Allocate(int);
template void TArray<physics::TConstraint*>::SetAllocLength(int);
template physics::TConstraint** TArray<physics::TConstraint*>::Allocate(int);
template void TArray<physics::TCollisionRep*>::SetAllocLength(int);
template physics::TCollisionRep** TArray<physics::TCollisionRep*>::Allocate(int);
template void TArray<physics::TConstraint*>::Erase(physics::TConstraint**, physics::TConstraint**);
template void TArray<physics::TCollisionRep*>::Erase(physics::TCollisionRep**, physics::TCollisionRep**);
// FUNCTION: SHH 0x10f7c040 ??_G?$TArray@PAUTPhantom@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f7c080 ??_G?$TArray@PAUTConstraint@physics@@@@UAEPAXI@Z
