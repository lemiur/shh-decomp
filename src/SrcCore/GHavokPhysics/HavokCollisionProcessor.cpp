#include "HavokCollisionProcessor.h"
#include "HavokWorld.h"
#include "HavokCharacterProxyApi.h"
#include "../../Slayer/Standard/StdMem_Track.h"
#include "HavokRigidBody.h"
#include "HavokUtilities.h"
#include "HavokPhysicsManager.h"
#include "../GCore/GObjects/IObject.h"
#include "../../Slayer/Tools/HavokTools/HavokMaterial.h"
using namespace physics;
TRagdollCollisionListener* TRagdollCollisionListener::ms_pInstance; // GLOBAL: SHH 0x11df5038
TGlobalCollisionListener::TGlobalCollisionListener(TWorld* world) // FUNCTION: SHH 0x10f78780
{
	m_world = world;
	m_world->GetHavokWorld()->addCollisionListener(this);
}
TGlobalCollisionListener::~TGlobalCollisionListener() // FUNCTION: SHH 0x10f78800
{
	m_world->GetHavokWorld()->removeCollisionListener(this);
}
void TGlobalCollisionListener::contactPointAddedCallback(hkpContactPointAddedEvent& event) // FUNCTION: SHH 0x10f78870
{
	const hkpCollidable* pCollidableA = event.m_bodyA->getRootCollidable();
	const hkpCollidable* pCollidableB = event.m_bodyB->getRootCollidable();
	TRigidBody* pRigidBodyA = GetRigidBody(pCollidableA);
	TRigidBody* pRigidBodyB = GetRigidBody(pCollidableB);

	if (!pRigidBodyB || !pRigidBodyA)
		return;








	ASSERT(pRigidBodyA && pRigidBodyB);
	IObject* pRbOwnerA = pRigidBodyA->GetOwner();
	IObject* pRbOwnerB = pRigidBodyB->GetOwner();
	TVector contactPoint = ToSlayerVector(event.m_contactPoint->getPosition());
	TVector normal = CastVector(event.m_contactPoint->getNormal());
	float time = event.m_contactPoint->getDistance();

	if (pRbOwnerA)
	{
		TEventParams_Bump BumpInOwnerA;
		BumpInOwnerA.m_contactPoint = contactPoint;
		BumpInOwnerA.m_normal = normal;
		BumpInOwnerA.m_incomingVelocity = ToSlayerVector(pRigidBodyA->GetRigidBody()->getLinearVelocity());
		BumpInOwnerA.m_rep = pRigidBodyA;
		BumpInOwnerA.m_otherRep = pRigidBodyB;
		BumpInOwnerA.m_time = time;
		BumpInOwnerA.m_pTouched = pRbOwnerB;
		BumpInOwnerA.m_surfaceMaterialId = 0;

		if (pRigidBodyB->GetUserData() == TPhysicsManager::Instance()->GetWorld())
			BumpInOwnerA.m_surfaceMaterialId = reinterpret_cast<unsigned int>(GetSurfaceMaterial(pCollidableA, pCollidableA->getShapeKey()));

		TEventOutput_Bump bumpOutOwnerA;
		pRbOwnerA->Event_Bump(BumpInOwnerA, bumpOutOwnerA);
		if (bumpOutOwnerA.m_ignoreCollision)
			event.m_status = HK_CONTACT_POINT_REJECT;
	}

	if (pRbOwnerB)
	{
		TEventParams_Bump BumpInOwnerB;
		BumpInOwnerB.m_contactPoint = contactPoint;
		BumpInOwnerB.m_normal = normal;
		BumpInOwnerB.m_incomingVelocity = ToSlayerVector(pRigidBodyB->GetRigidBody()->getLinearVelocity());
		BumpInOwnerB.m_rep = pRigidBodyB;
		BumpInOwnerB.m_otherRep = pRigidBodyA;
		BumpInOwnerB.m_time = time;
		BumpInOwnerB.m_pTouched = pRbOwnerA;
		BumpInOwnerB.m_surfaceMaterialId = 0;

		if (pRigidBodyA->GetUserData() == TPhysicsManager::Instance()->GetWorld())
			BumpInOwnerB.m_surfaceMaterialId = reinterpret_cast<unsigned int>(GetSurfaceMaterial(pCollidableB, pCollidableB->getShapeKey()));

		TEventOutput_Bump bumpOutOwnerB;
		pRbOwnerB->Event_Bump(BumpInOwnerB, bumpOutOwnerB);
		if (bumpOutOwnerB.m_ignoreCollision)
			event.m_status = HK_CONTACT_POINT_REJECT;
	}
}





// Does nothing when two bodies stop touching.
void TGlobalCollisionListener::contactPointRemovedCallback(hkpContactPointRemovedEvent& event) // FUNCTION: SHH 0x10f78e70
{

}
// Does nothing; contacts are not changed while Havok processes them.
void TGlobalCollisionListener::contactProcessCallback(hkpContactProcessEvent& event) // FUNCTION: SHH 0x10f78e80
{

}
// Does nothing when Havok confirms a new contact.
void TGlobalCollisionListener::contactPointConfirmedCallback(hkpContactPointConfirmedEvent& event) // FUNCTION: SHH 0x10f78e90
{

}
// Reports a ragdoll contact to the owners of both bodies, in the same way as the global listener.
void TRagdollCollisionListener::contactPointAddedCallback(hkpContactPointAddedEvent& event) // FUNCTION: SHH 0x10f78ea0
{
	TGlobalCollisionListener::contactPointAddedCallback(event);
}















// Returns the shared listener for ragdoll bodies, creating it on the first call. Its constructor also registers
// it for every contact in that world. The world passed in later calls is ignored.
TRagdollCollisionListener* TRagdollCollisionListener::Instance(TWorld* world) // FUNCTION: SHH 0x10f78ec0
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TRagdollCollisionListener(world);
	}
	return ms_pInstance;
}






// FUNCTION: SHH 0x10f791c0 // Compiler-generated global listener deleting destructor.
// FUNCTION: SHH 0x10f79200 // Compiler-generated ragdoll listener deleting destructor.
// Does nothing, so that a listener only has to override this if it wants to change contacts.
inline void hkpCollisionListener::contactProcessCallback(hkpContactProcessEvent& event) // FUNCTION: SHH 0x10f79150
{
}

// FUNCTION: SHH 0x10f79160 ??1hkpCollisionListener@@UAE@XZ
// FUNCTION: SHH 0x10f79180 ??_EhkpCollisionListener@@UAEPAXI@Z
