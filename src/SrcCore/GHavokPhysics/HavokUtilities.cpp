#include "HavokUtilities.h"
#include "HavokCharacterProxyApi.h"
#include "HavokPhysicsManager.h"
#include "HavokRigidBody.h"
#include "HavokRigidBodyApi.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "GPhysicsData.h"
#include "HavokCharacterPhysics.h"

















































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
