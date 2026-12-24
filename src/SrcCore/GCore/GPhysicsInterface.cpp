#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "GOPhysics.h"
#include <HavokPhysicsManager.h>
#include "../GHavokPhysics/HavokWorld.h"
#include "../GHavokPhysics/HavokCollisionTests.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include <HavokCollisionSystem.h>
#include "IObject.h"
#include "StdMem_Track.h"
// include: c:\slayer\PC\SrcCore\GHavokPhysics
#include "../GHavokPhysics/HavokRigidBody.h"
#include "GObjects/GPhysicsInterface.h"
#include "../GHavokPhysics/HavokRigidBodyApi.h"
#include "../GHavokPhysics/HavokWorldApi.h"
#include "THavokRagdollManager.h"
#include "../GHavokPhysics/HavokRagdoll.h"
#include "HavokCharacterPhysics.h"
#include "ICharacter.h"
#include "../GMesh/GMMesh.h"
#include "../GHavokPhysics/HavokCharacterProxyApi.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
namespace physics { namespace sim { bool GetCharacterProxyVelocity(IObject* pObject, TVector& vVelocity); } }


// Returns true if the level geometry or an object of the scene class, such as a static mesh, blocks the line.
static bool SimpleSceneRayTrace(const TVector& from, const TVector& to) // FUNCTION: SHH 0x102233b0 static SimpleSceneRayTrace
{
	physics::tests::TWorldTraceOutput output;
	return physics::tests::LineTrace(output, from, to, 1 << PHYSICS_CLASS_SCENE, 0);
}

// Gives an object its physics interface, which holds its rigid bodies, phantoms and character proxy. Does
// nothing if it has one already.
void physics::InitPhysics(IObject* object, const physics::TObjectParams& params) // FUNCTION: SHH 0x10223190
{
	if (!object->m_physicsRep)
	{
		object->m_physicsRep = new TObjectInterface(object, params);
	}
}
// Deletes an object's physics interface with all its bodies. Safe to call if it has none.
void physics::ReleasePhysics(IObject* object) // FUNCTION: SHH 0x10223220
{
	delete object->m_physicsRep;
	object->m_physicsRep = 0;
}


// Creates the physics manager, which must exist before any other physics function is used.
void physics::system::Init() // FUNCTION: SHH 0x10223280
{
	TPhysicsManager::Initialize();
}
// Deletes the physics manager.
void physics::system::UnInit() // FUNCTION: SHH 0x10223290
{
	TPhysicsManager::Uninitialize();
}
// Has no effect: the simulation is allowed to run from the start, and nothing ever stops it.
void physics::system::StartSimulation() // FUNCTION: SHH 0x102232a0
{
	TPhysicsManager::Instance()->StartSimulation();
}



// Loads the collision geometry of a level ahead of time.
void physics::world::PreCache(const TString& map) // FUNCTION: SHH 0x102232e0
{
	TPhysicsManager::Instance()->GetWorld()->PreCache(map);
}
// Creates the collision for the level geometry. The line of sight test it gives the renderer is never used.
void physics::world::Init(const TString& map) // FUNCTION: SHH 0x10223340
{
	TPhysicsManager::Instance()->GetWorld()->Init(map);
	TRndDeviceManager::SetRayTraceCallback(SimpleSceneRayTrace);
}

// Returns the direction and strength of gravity in the physics world.
TVector physics::world::GetGravity() // FUNCTION: SHH 0x10223400
{
	return ToSlayerVector(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getGravity());
}


// Adds a rigid body with the given shape to an object and returns it. The object must have its physics
// interface; it deletes the body in the end.
physics::TRigidBody* physics::collision::CreateRigidBody(IObject* object, const physics::TRigidBodyProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223470
{
	return object->m_physicsRep->CreateRigidBody(props, shape);
}
physics::TPhantom* physics::collision::CreatePhantom(IObject* object, const physics::TPhantomProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223490
{
	return object->m_physicsRep->CreatePhantom(props, shape);
}

// Creates the shape that moves a character through the level. An older one is replaced but not deleted.
physics::TCharacterProxy* physics::collision::CreateCharacterProxy(IObject* object, const physics::TCharacterProxyProps& props) // FUNCTION: SHH 0x102234b0
{
	return object->m_physicsRep->CreateCharacterProxy(props);
}










// Deletes a rigid body, phantom or character proxy and takes it off its owner. The owner also loses all its
// ragdoll constraints.
void physics::collision::DeletePhysicsEntity(physics::TCollisionRep* rep) // FUNCTION: SHH 0x102234d0
{

	rep->GetOwner()->GetPhysics()->DeleteCollision(rep);
}

// Stores whether the bodies of an object may collide with each other. Nothing reads this setting, so it has no
// effect.
void physics::sim::AllowInterEntityCollision(IObject* object, bool allow) // FUNCTION: SHH 0x10223500
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->AllowInterEntityCollision(allow);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TVector& linearDelta) // FUNCTION: SHH 0x10223540
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostVelocityDelta(linearDelta);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TRotation& angularDelta) // FUNCTION: SHH 0x10223570
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostAngularDelta(angularDelta);
}
// Pushes each rigid body of the object with the full impulse. Does nothing for an object without physics.
void physics::sim::ApplyLinearImpulse(IObject* object, const TVector& impulse) { // FUNCTION: SHH 0x102235a0
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyLinearImpulse(impulse);
}
// Pushes each rigid body of the object at a point in the world, which can also make it spin.
void physics::sim::ApplyPointImpulse(IObject* object, const TVector& impulse, const TVector& point) { // FUNCTION: SHH 0x10223610
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyPointImpulse(impulse, point);
}
// Makes each rigid body of the object spin, as from a sudden twist.
void physics::sim::ApplyAngularImpulse(IObject* object, const TRotation& impulse) { // FUNCTION: SHH 0x10223690
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyAngularImpulse(impulse);
}
// Applies a force to each rigid body of the object for the given number of seconds.
void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force) { // FUNCTION: SHH 0x10223700
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force);
}
// Applies a force at a point in the world to each rigid body of the object, for the given seconds.
void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force, const TVector& point) { // FUNCTION: SHH 0x10223780
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force, point);
}
// Applies a turning force to each rigid body of the object for the given number of seconds.
void physics::sim::ApplyTorque(IObject* object, float elapsed, const TRotation& torque) { // FUNCTION: SHH 0x10223800
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyTorque(elapsed, torque);
}
void physics::sim::SetupRagdoll(IObject* object) // FUNCTION: SHH 0x10223880
{
	if (!object || !object->m_physicsRep)
		return;
	if (object->Mesh()->GetRagdollMgr())
	{
		THavokRagdollManager* ragdollMgr = object->Mesh()->GetRagdollMgr();
		physics::TRagdoll* pRagdoll = ragdollMgr->GetRagdoll();
		if (pRagdoll)
		{
			pRagdoll->SetOwner(object);
			if (!pRagdoll->IsRagdollSetup())
				pRagdoll->SetupRagdoll();
		}
	}
}
void physics::sim::StartRagdoll(IObject* object, float elapsed) // FUNCTION: SHH 0x10223920
{
	if (!object || !object->m_physicsRep)
		return;
	if (object->Mesh()->GetRagdollMgr())
	{
		THavokRagdollManager* ragdollMgr = object->Mesh()->GetRagdollMgr();
		physics::TRagdoll* pRagdoll = ragdollMgr->GetRagdoll();
		if (pRagdoll)
			pRagdoll->StartRagdoll(elapsed);
	}
}


















































































// Gets the current velocity of a character's proxy. Returns false and leaves vVelocity alone if the object has
// none.
bool physics::sim::GetCharacterProxyVelocity(IObject* pObject, TVector& vVelocity) // FUNCTION: SHH 0x102239b0
{
	if (pObject->m_physicsRep && pObject->m_physicsRep->GetCharacterProxy())
	{
		hkpCharacterProxy* pProxy = pObject->m_physicsRep->GetCharacterProxy()->GetProxy();
		if (pProxy)
		{
			vVelocity = physics::ToSlayerVector(pProxy->getLinearVelocity());
			return true;
		}
	}
	return false;
}

// Gets the box around all rigid bodies of an object in the world. Returns false if it has none.
bool physics::helpers::GetObjectAABB(TBoundBox& bound, const IObject* pObj) // FUNCTION: SHH 0x10223a40
{
	ASSERT(pObj);
	ASSERT(pObj->m_physicsRep);
	bool bValidBound = false;


	bound.Reset();


	hkTransform identityMtx;

	identityMtx.setIdentity();
	TArray<physics::TRigidBody*>& dRigidBodies = pObj->m_physicsRep->GetRigidBodies();
	for (unsigned int iBody = 0; iBody < (unsigned int)dRigidBodies.Length(); ++iBody)
	{
		physics::TRigidBody* pBody = dRigidBodies[iBody];

		hkTransform worldMtx(pBody->GetRigidBody()->getTransform());
		hkAabb AABB;
		pBody->GetShape()->getAabb(worldMtx, 0.0f, AABB);

		bound.AddPoint(physics::ToSlayerVector(AABB.m_min));
		bound.AddPoint(physics::ToSlayerVector(AABB.m_max));

		bValidBound = true;
	}


	return bValidBound;
}

// Gets the box around the character's movement bounds in local space. Always returns true.
bool physics::helpers::GetCharacterAABB(TBoundBox& bound, const ICharacter* pCharacter) // FUNCTION: SHH 0x10223cf0
{
	ASSERT(pCharacter);
	ASSERT(pCharacter->m_physicsRep);
	bound.Reset();

	const TCharacterProxy* pProxy = pCharacter->m_physicsRep->GetCharacterProxy();
	ASSERT(pProxy);

	pProxy->GetBoundShapeManager().CalculateGroupBound(0, bound);

	return true;
}





// Draws the physics debug view with the given flags.
void physics::debug::RenderScene(int eRenderFlags) // FUNCTION: SHH 0x10223e20
{
	TPhysicsManager::Instance()->RenderDebug(eRenderFlags);
}
void physics::debug::DumpObjectsToLog() // FUNCTION: SHH 0x10223e70
{
	TPhysicsManager::Instance()->DumpObjectsToLog();
}
bool physics::debug::SnapshotWorld() // FUNCTION: SHH 0x10223eb0
{
	return TPhysicsManager::Instance()->GetWorld()->SnapshotWorld();
}



// FUNCTION: SHH 0x102244a0 (no PDB evidence: ??0hkMatrix3@@QAE@XZ)

// FUNCTION: SHH 0x102244c0 ??4hkVector4@@QAEXABV0@@Z

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10224a40 ?At@?$TArray@PAUTRigidBody@physics@@@@QAEAAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH 0x10224b30 ?At@?$TArray@PAUTRigidBody@physics@@@@QBEABQAUTRigidBody@physics@@H@Z




// FUNCTION: SHH 0x10224430 ?SetPostVelocityDelta@TObjectInterface@physics@@QAEXABUTVector@@@Z




// FUNCTION: SHH 0x10224710 ??0hkTransform@@QAE@ABV0@@Z

// FUNCTION: SHH 0x10224260 ?ToSlayerVector@physics@@YA?AUTVector@@ABVhkVector4@@@Z







// FUNCTION: SHH 0x102242f0 ?mul4@hkVector4@@QAEXM@Z








// FUNCTION: SHH 0x102243a0 ?CastVector@physics@@YA?AUTVector@@ABVhkVector4@@@Z




// FUNCTION: SHH 0x10224510 ?setIdentity@hkMatrix3@@QAEXXZ








// FUNCTION: SHH 0x102245a0







