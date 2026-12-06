#include "HavokRigidBody.h"
#include "HavokRigidBodyApi.h"
#include "HavokUtilities.h"
#include "HavokConstraints.h"
#include "HavokPhysicsManager.h"
#include "../GCore/GObjects/IObject.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"


























































void _CreateHavokNativeFile(int type, TString, TString, bool, bool) // STUB: SHH 0x10f9ab60
{



























































}













namespace physics
{
struct TEntityActivationListener : public hkpEntityActivationListener
{






	virtual void entityDeactivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e110
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_DeactivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (unsigned long)pEntity->getCollidableRw());
		}
	}







	virtual void entityActivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e1b0
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_ActivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0x55, 0x55, 0xff), (unsigned long)pEntity->getCollidableRw());
		}
	}
};

TEntityActivationListener g_EntityActivationListener;
}








physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, hkpRigidBody* rb) // STUB: SHH 0x10f9aec0
	: TCollisionRep(owner), m_props(props)
{














































}











physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, const hkpShape* shape) // STUB: SHH 0x10f9b410
	: TCollisionRep(owner), m_props(props)
{

























}

physics::TRigidBody::~TRigidBody() // STUB: SHH 0x10f9b7a0
{






















}

void physics::TRigidBody::Teleport(const TMatrix4& transform) // FUNCTION: SHH 0x10f9b9b0
{
	SetWorldTransform(transform);
}

float physics::TRigidBody::GetMass() const // FUNCTION: SHH 0x10f9b9d0
{
	return m_rigidBody->getMass();
}

void physics::TRigidBody::Init() // FUNCTION: SHH 0x10f9ba00
{
	if (m_enabled)
		AddToWorld();
	UpdateLinkedObject();



}

void physics::TRigidBody::PreStep(float invElapsed) // FUNCTION: SHH 0x10f9ba30
{
	ApplyKeyframe(invElapsed);
}

void physics::TRigidBody::PostStep(float elapsed) // FUNCTION: SHH 0x10f9ba50
{
	UpdateLinkedObject();
}

void physics::TRigidBody::UpdateLists() // FUNCTION: SHH 0x10f9ba70
{
	DisablePreStep();
	DisablePostStep();
	if (!IsEnabled() || !m_rigidBody->getWorld() || (m_props.m_motionType == TRigidBodyProps::Dynamic && !m_rigidBody->isActive()))
		return;
	if (m_props.m_motionType == TRigidBodyProps::Keyframed)
		EnablePreStep();
	if ((m_props.m_motionType == TRigidBodyProps::Dynamic && m_rigidBody->isActive()) || (m_linkedObject && m_linkedObject != m_owner && m_props.m_motionType == TRigidBodyProps::Keyframed))
		EnablePostStep();
}

void physics::TRigidBody::Event_AddedToWorld() // FUNCTION: SHH 0x10f9bb60
{
	UpdateLists();
}


void physics::TRigidBody::Event_RemovedFromWorld() // FUNCTION: SHH 0x10f9bb80
{
	UpdateLists();
}


void physics::TRigidBody::AddToWorld() // FUNCTION: SHH 0x10f9bba0
{
	physics::SetAllocationMark(11);
	physics::AddToWorld(m_rigidBody);
	physics::ClearAllocationMark();
}

void physics::TRigidBody::RemoveFromWorld() // FUNCTION: SHH 0x10f9bbd0
{
	physics::RemoveFromWorld(m_rigidBody);
	hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (unsigned long)m_rigidBody->getCollidableRw());

}

void physics::TRigidBody::Enable() // FUNCTION: SHH 0x10f9bc30
{
	m_enabled = true;
	AddToWorld();
}

void physics::TRigidBody::EnableConstraints() // FUNCTION: SHH 0x10f9bc50
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Enable();
}

void physics::TRigidBody::Disable() // FUNCTION: SHH 0x10f9bcb0
{
	m_enabled = false;
	RemoveFromWorld();
}

void physics::TRigidBody::DisableConstraints() // FUNCTION: SHH 0x10f9bcd0
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Disable();
}




void physics::TRigidBody::CreateWorldTransform(TMatrix4& transform) const // FUNCTION: SHH 0x10f9bd30
{
	if (m_identityTransform)
		transform = ToSlayerTransform(m_rigidBody->getTransform());
	else
	{
		TMatrix4 rigidBodyTransform = ToSlayerTransform(m_rigidBody->getTransform());
		transform = m_ToSlayerTransform * rigidBodyTransform;
	}
}

void physics::TRigidBody::CreateRigidBodyTransform(TMatrix4& rigidBodyTransform, const TMatrix4& FromSlayerObject) const // FUNCTION: SHH 0x10f9be10
{
	if (m_identityTransform)
		rigidBodyTransform = FromSlayerObject;
	else
		rigidBodyTransform = m_InitialOffset * FromSlayerObject;
}


void physics::TRigidBody::UpdateLinkedObject() // FUNCTION: SHH 0x10f9be90
{
	if (m_linkedObject)
	{
		TMatrix4 tm;
		CreateWorldTransform(tm);
		m_linkedObject->Mtx_SetWorld(tm, false);
	}
}

void physics::TRigidBody::GetAABB(TBoundBox& output) // STUB: SHH 0x10f9bee0
{





}

void physics::TRigidBody::SetLinkedObject(IObject* object) // FUNCTION: SHH 0x10f9c020
{
	m_linkedObject = object;
	UpdateLists();
}

const char* physics::TRigidBody::GetName() const // FUNCTION: SHH 0x10f9c040
{
	return m_rigidBody->getName();
}

void physics::TRigidBody::ApplyKeyframe(float invElapsed) // FUNCTION: SHH 0x10f9c060
{
	if (!m_keyframeDirty)
		return;
	m_keyframeDirty = false;
	hkTransform tm;
	tm.setRotation(ToHavokRotation(m_keyframeTarget));
	tm.getTranslation() = ToHavokVector(m_keyframeTarget.rl);
	const hkTransform& current = m_rigidBody->getTransform();
	hkQuaternion q;
	q.set(tm.getRotation());
	hkpKeyFrameUtility::applyHardKeyFrame(tm.getTranslation(), q, invElapsed, m_rigidBody);
}

void physics::TRigidBody::Construct(const hkpShape* shape, IObject* owner) // STUB: SHH 0x10f9c170
{














































































}

bool physics::TRigidBody::IsFixedOrKeyframed() const // FUNCTION: SHH 0x10f9c640
{
	return m_rigidBody->isFixedOrKeyframed();
}

bool physics::TRigidBody::IsFixed() const // FUNCTION: SHH 0x10f9c670
{
	return m_rigidBody->isFixed();
}


bool physics::TRigidBody::IsActive() const // FUNCTION: SHH 0x10f9c6b0
{
	return m_rigidBody->isActive();
}


void physics::TRigidBody::UpdateProps(const physics::TRigidBodyProps& props) // FUNCTION: SHH 0x10f9c6e0
{
	m_props = props;
	if (props.m_overrideData && !m_rigidBody->isFixedOrKeyframed())
	{
		m_rigidBody->setMass(props.m_data.m_mass);
		m_rigidBody->setLinearDamping(props.m_data.m_linearDamping);
		m_rigidBody->setAngularDamping(ToHavokUnits(props.m_data.m_angularDamping));
		m_rigidBody->getMaterial().setFriction(props.m_data.m_friction);
		m_rigidBody->getMaterial().setRestitution(props.m_data.m_restitution);
		if (m_rigidBody->getWorld())
		{
			TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->updateCollisionFilterOnEntity(m_rigidBody, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
		}
	}
}

void physics::TRigidBody::SetWorldTarget(const TMatrix4& world) // FUNCTION: SHH 0x10f9c8d0
{
	m_keyframeDirty = true;
	m_keyframeTarget = world;
}

TMatrix4 physics::TRigidBody::GetWorldTransform() const // FUNCTION: SHH 0x10f9c900
{
	return ToSlayerTransform(m_rigidBody->getTransform());
}

TVector physics::TRigidBody::GetLinearVelocity() const // FUNCTION: SHH 0x10f9c940
{
	return ToSlayerVector(m_rigidBody->getLinearVelocity());
}

TVector physics::TRigidBody::GetAngularVelocity() const // FUNCTION: SHH 0x10f9c970
{
	return ToSlayerVector(m_rigidBody->getAngularVelocity());
}

void physics::TRigidBody::SetWorldTransform(const TMatrix4& world) // FUNCTION: SHH 0x10f9c9a0
{
	m_rigidBody->setTransform(ToHavokTransform(world));
}

void physics::TRigidBody::SetLinearVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9c9e0
{
	m_rigidBody->setLinearVelocity(ToHavokVector(velocity));
}

void physics::TRigidBody::SetAngularVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9ca50 // Verify the Havok activation and angular-velocity call sites.
{
	m_rigidBody->setAngularVelocity(hkVector4(velocity.x, velocity.y, velocity.z, 0.0f));


}

void physics::TRigidBody::ApplyLinearImpulse(const TVector& impulse) // FUNCTION: SHH 0x10f9cb00
{
	m_rigidBody->applyLinearImpulse(ToHavokVector(impulse));
}

void physics::TRigidBody::ApplyPointImpulse(const TVector& impulse, const TVector& point) // FUNCTION: SHH 0x10f9cb70
{
	m_rigidBody->applyPointImpulse(ToHavokVector(impulse), ToHavokVector(point));
}

void physics::TRigidBody::ApplyAngularImpulse(const TRotation& impulse) // FUNCTION: SHH 0x10f9cbf0
{
	m_rigidBody->applyAngularImpulse(ToHavokVector(impulse));
}

void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force) // FUNCTION: SHH 0x10f9cc60
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force));
}

void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force, const TVector& point) // FUNCTION: SHH 0x10f9ccd0
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force), ToHavokVector(point));
}

void physics::TRigidBody::ApplyTorque(float elapsed, const TRotation& torque) // FUNCTION: SHH 0x10f9cd60
{
	m_rigidBody->applyTorque(elapsed, ToHavokVector(torque));
}

physics::TRigidBodyProps::TMotionType physics::TRigidBody::GetMotionType() // FUNCTION: SHH 0x10f9cdd0
{
	if (m_rigidBody)
	{
		switch (m_rigidBody->getMotionType())
		{
		case hkpMotion::MOTION_FIXED:
			return TRigidBodyProps::Fixed;
		case hkpMotion::MOTION_KEYFRAMED:
			return TRigidBodyProps::Keyframed;
		}
	}
	return TRigidBodyProps::Dynamic;
}


void physics::TRigidBody::SetMotionType(physics::TRigidBodyProps::TMotionType eMotionType) // STUB: SHH 0x10f9ce20
{































}


unsigned int physics::TRigidBody::GetActualPhysClass() const // FUNCTION: SHH 0x10f9d040
{
	if (!m_rigidBody)
		return 0;
	return hkpGroupFilter::getLayerFromFilterInfo(m_rigidBody->getCollisionFilterInfo());


}


void physics::TRigidBody::EnablePreStep() // FUNCTION: SHH 0x10f9d080
{
	TPhysicsManager::Instance()->MoveToPreStepList(this);
}


void physics::TRigidBody::DisablePreStep() // FUNCTION: SHH 0x10f9d0d0
{
	m_PreStepNode.RemoveFromList();
}


void physics::TRigidBody::EnablePostStep() // FUNCTION: SHH 0x10f9d0f0
{
	TPhysicsManager::Instance()->MoveToPostStepList(this);
}


void physics::TRigidBody::DisablePostStep() // FUNCTION: SHH 0x10f9d140
{
	m_PostStepNode.RemoveFromList();
}

void physics::TRigidBody::Deactivate() // FUNCTION: SHH 0x10f9d160
{
	if (m_rigidBody && m_rigidBody->isActive())
		m_rigidBody->deactivate();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f9dcb0 ??_ETRigidBody@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9dcf0 ??0TRigidBodyProps@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9dd70 ??0TRigidBodyData@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9e0d0 ??_EhkpEntityActivationListener@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9e250 ??_GTEntityActivationListener@physics@@UAEPAXI@Z
