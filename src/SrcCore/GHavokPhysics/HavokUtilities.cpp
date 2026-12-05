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






hkVector4 physics::ToHavokVector(const TRotation& rot) // FUNCTION: SHH 0x10fa1190
{
	hkVector4 axis(rot.axis.x, rot.axis.y, rot.axis.z, 0.0f);
	axis.normalize3();

	float angle = rot.angle * (float)(3.14159265358979323846 / 180.0);
	axis(0) *= angle; axis(1) *= angle; axis(2) *= angle;
	return axis;
}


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
physics::TCollisionRep* physics::GetRep(const hkpCollidable* c) // STUB: SHH 0x10fa13e0 // Frame 0x14 against retail 0x0c: the two inline hkGetRigidBody/hkGetPhantom expansions reserve two dwords retail does not.
{
	TCollisionRep* rep = 0;
	hkpRigidBody* rb = hkGetRigidBody(c);
	if (rb) rep = reinterpret_cast<TCollisionRep*>(rb->getUserData());
	hkpPhantom* phantom = hkGetPhantom(c);
	if (phantom) rep = reinterpret_cast<TCollisionRep*>(phantom->getUserData());
	return rep;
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

void physics::AddToWorld(hkpPhantom* phantom) // FUNCTION: SHH 0x10fa1570
{
	if (!phantom->getWorld())
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->addPhantom(phantom);
}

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

void physics::RemoveFromWorld(hkpPhantom* phantom) // FUNCTION: SHH 0x10fa1670
{
	int index = TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getPhantoms().indexOf(phantom);
	if (index != -1)
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->removePhantom(phantom);
}


unsigned int physics::GetLastShapeKeyFromHierarchy(const unsigned int* keys) // FUNCTION: SHH 0x10fa1770
{
	enum { INVALID_SHAPE_KEY = -1, MAX_SHAPE_KEYS = 8 };
	unsigned int lastKey = INVALID_SHAPE_KEY;
	for (int i = 0; i < MAX_SHAPE_KEYS && keys[i] != INVALID_SHAPE_KEY; ++i)
		lastKey = keys[i];
	return lastKey;
}

// FUNCTION: SHH 0x10fa1940 ??$rtti_cast@UTCharacterProxy@physics@@@@YAPAUTCharacterProxy@physics@@PAUTRTTI@@@Z
template physics::TCharacterProxy* rtti_cast<physics::TCharacterProxy>(TRTTI*);
