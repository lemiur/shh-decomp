#include "HavokUtilities.h"
#include "HavokCharacterProxyApi.h"
#include "HavokPhysicsManager.h"
#include "HavokRigidBody.h"
#include "HavokRigidBodyApi.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "GPhysicsData.h"
#include "HavokCharacterPhysics.h"
#include "StdMathTransform.h"
#include "HavokPhantom.h"





// Converts a rotation around an axis to a vector along that axis, with the angle in radians as its length.
hkVector4 physics::ToHavokVector(const TRotation& rot) // FUNCTION: SHH 0x10fa1190
{
	hkVector4 axis(rot.axis.x, rot.axis.y, rot.axis.z, 0.0f);
	axis.normalize3();

	float angle = rot.angle * (float)(3.14159265358979323846 / 180.0);
	axis(0) *= angle; axis(1) *= angle; axis(2) *= angle;
	return axis;
}

// Returns the rigid body that a collidable belongs to, or null if it belongs to something else.
physics::TRigidBody* physics::GetRigidBody(const hkpCollidable* c) // FUNCTION: SHH 0x10fa12f0
{
	hkpRigidBody* rb = hkGetRigidBody(c);
	if (rb)
		return rtti_cast<TRigidBody>(reinterpret_cast<TRTTI*>(rb->getUserData()));
	return 0;
}
physics::TPhantom* physics::GetPhantom(const hkpCollidable* c) // FUNCTION: SHH 0x10fa1340
{
	hkpPhantom* phantom = hkGetPhantom(c);
	if (phantom)
		return rtti_cast<TPhantom>(reinterpret_cast<TRTTI*>(phantom->getUserData()));
	return 0;
}
physics::TCharacterProxy* physics::GetCharacterProxy(const hkpCollidable* c) // FUNCTION: SHH 0x10fa1390
{
	hkpPhantom* phantom = hkGetPhantom(c);
	if (phantom)
		return rtti_cast<TCharacterProxy>(reinterpret_cast<TRTTI*>(phantom->getUserData()));
	return 0;
}
physics::TCollisionRep* physics::GetRep(const hkpCollidable* c) // FUNCTION: SHH 0x10fa13e0
{
	unsigned long data = 0;
	if (hkpRigidBody* r = hkGetRigidBody(c))
		data = r->getUserData();
	if (hkpPhantom* p = hkGetPhantom(c))
		data = p->getUserData();
	return reinterpret_cast<TCollisionRep*>(data);
}
IObject* physics::GetOwner(const hkpCollidable* c) // FUNCTION: SHH 0x10fa1460
{
	TCollisionRep* rep = GetRep(c);
	if (rep)
		return rep->GetOwner();
	return 0;
}
IObject* physics::GetOwner(hkpCharacterProxy* c) // FUNCTION: SHH 0x10fa1490
{
	hkpShapePhantom* phantom = c->getShapePhantom();
	if (phantom && phantom->getUserData())
		return reinterpret_cast<TCollisionRep*>(phantom->getUserData())->GetOwner();
	return 0;
}
// Adds a body to the physics world without waking it, and tells it so. A body in the world is left alone.
void physics::AddToWorld(hkpRigidBody* pEntity) // FUNCTION: SHH 0x10fa14e0
{
	if (!pEntity->getWorld())
	{
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->addEntity(pEntity, HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE);

		TRigidBody* rb = reinterpret_cast<TRigidBody*>(pEntity->getUserData());
		if (rb)
			rb->Event_AddedToWorld();
	}
}
// Adds a phantom to the physics world, unless it is already in it.
void physics::AddToWorld(hkpPhantom* phantom) // FUNCTION: SHH 0x10fa1570
{
	if (!phantom->getWorld())
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->addPhantom(phantom);
}
// Takes a body out of the physics world and tells it so. Does nothing if it is not in the world.
void physics::RemoveFromWorld(hkpRigidBody* pEntity) // FUNCTION: SHH 0x10fa15e0
{
	if (pEntity->getWorld())
	{
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->removeEntity(pEntity);

		TRigidBody* rb = reinterpret_cast<TRigidBody*>(pEntity->getUserData());
		if (rb)
			rb->Event_RemovedFromWorld();
	}
}
// Takes a phantom out of the physics world, if it is there.
void physics::RemoveFromWorld(hkpPhantom* phantom) // FUNCTION: SHH 0x10fa1670
{
	int index = TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getPhantoms().indexOf(phantom);
	if (index != -1)
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->removePhantom(phantom);
}

// Returns the last valid key of up to 8 nested shape keys, or -1 if there is none.
unsigned int physics::GetLastShapeKeyFromHierarchy(const unsigned int* keys) // FUNCTION: SHH 0x10fa1770
{
	enum { INVALID_SHAPE_KEY = -1, MAX_SHAPE_KEYS = 8 };
	unsigned int lastKey = INVALID_SHAPE_KEY;
	for (int i = 0; i < MAX_SHAPE_KEYS && keys[i] != INVALID_SHAPE_KEY; ++i)
		lastKey = keys[i];
	return lastKey;
}

// FUNCTION: SHH 0x10fa1940 ??$rtti_cast@UTCharacterProxy@physics@@@@YAPAUTCharacterProxy@physics@@PAUTRTTI@@@Z

