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
#include "HavokCharacterProxyApi.h"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "HavokDebugger.h"
#include "StdFile.h"
#include <stdio.h>




















































// Converts a Havok animation or skeleton file to the binary layout of the PC, or of the Xbox 360 or PlayStation
// 3 if one of the flags is set. The data is first updated to the current Havok version. Only the animation
// container of the file is written. There is no check for a missing input file.
void _CreateHavokNativeFile(int type, TString nonNativeFileName, TString nativeFileName, bool bTargetXbox360, bool bTargetPS3) // FUNCTION: SHH 0x10f9ab60
{
	int nonNativeDataSize = StdFile::Length(nonNativeFileName.GetBufPtr());
	char* pNonNativeData = new char[nonNativeDataSize];




	{
		FILE* nonNativeFile = NULL;
		nonNativeFile = fopen(nonNativeFileName.GetBufPtr(), "rb");
		fread(pNonNativeData, 1, nonNativeDataSize, nonNativeFile);
		fclose(nonNativeFile);











		hkBinaryPackfileReader reader;
		reader.loadEntireFileInplace(pNonNativeData, nonNativeDataSize);


		if (hkVersionUtil::updateToCurrentVersion(reader, hkVersionRegistry::getInstance()) != HK_SUCCESS)
			HK_WARN(0, "Couldn't update version, skipping.\n");

		hkRootLevelContainer* container = static_cast<hkRootLevelContainer*>(reader.getContents(hkRootLevelContainerClass.getName()));

		hkOstream nativeFile(nativeFileName.GetBufPtr());
		hkBinaryPackfileWriter writer;
		hkPackfileWriter::Options options;
		options.m_writeMetaInfo = false;

		if (bTargetXbox360)
			options.m_layout = hkStructureLayout::Xbox360LayoutRules;
		else if (bTargetPS3)
			options.m_layout = hkStructureLayout::GccPs3LayoutRules;

		if (type == RESOURCETYPE_SKELETON_ANIM)
		{
			hkaAnimationContainer* ac = static_cast<hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
			writer.setContents(ac, hkaAnimationContainerClass);
		}
		else if (type == RESOURCETYPE_SKELETON_MODEL)
		{
			hkaAnimationContainer* ac = static_cast<hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
			writer.setContents(ac, hkaAnimationContainerClass);
		}


		writer.save(nativeFile.getStreamWriter(), options);
	}

	delete[] pNonNativeData;


}













namespace physics
{
struct TEntityActivationListener : public hkpEntityActivationListener
{




	// Tells the owner that its body has come to rest and stops updating the body after each step. The Visual
	// Debugger shows a resting body in green.
	virtual void entityDeactivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e110
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_DeactivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (hkUlong)pEntity->getCollidableRw(), 0);
		}
	}





	// Tells the owner that its body has started to move and updates it after each step again. The Visual
	// Debugger shows a moving body in red.
	virtual void entityActivatedCallback(hkpEntity* pEntity) // FUNCTION: SHH 0x10f9e1b0
	{
		TRigidBody* rb = (TRigidBody*)pEntity->getUserData();
		if (rb)
		{
			rb->GetOwner()->Event_ActivatedByPhysics();
			rb->UpdateLists();
			hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0x55, 0x55, 0xff), (hkUlong)pEntity->getCollidableRw(), 0);
		}
	}
};

TEntityActivationListener g_EntityActivationListener;
int g_numBodies;
}





// Wraps a Havok body that was loaded from a file. The body's place in the file is kept as its offset from the
// owner, and the body is moved to where the owner is. It is not in the world until Init() or Enable() is
// called.
physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, hkpRigidBody* rb) // FUNCTION: SHH 0x10f9aec0
	: TCollisionRep(owner), m_keyframeTarget(true), m_keyframeDirty(false), m_linkedObject(0), m_meshRefIndex(0), m_props(props), m_identityTransform(false), m_ToSlayerTransform(true), m_InitialOffset(true), m_rigidBody(0), m_shape(0)
{
	m_PreStepNode.SetEntityNodeData(this);
	m_PostStepNode.SetEntityNodeData(this);
	SetAllocationMark(11);
	m_pSurfaceMaterial = props.m_pSurfaceMaterial;
	++g_numBodies;
	Instance()->RegisterEntity(this);
	rb->addReference();
	m_rigidBody = rb;
	m_rigidBody->setUserData(reinterpret_cast<unsigned long>(this));
	m_shape = rb->getCollidable()->getShape();
	const_cast<hkpShape*>(m_shape)->setUserData(reinterpret_cast<unsigned long>(this));
	m_rigidBody->m_collidable.setCollisionFilterInfo(m_props.m_myClass);
	m_rigidBody->addEntityActivationListener(&g_EntityActivationListener);
	if (owner)
	{
		m_InitialOffset = ToSlayerTransform(m_rigidBody->getTransform());
		m_identityTransform = Matrix4Compare(m_InitialOffset, TMatrix4::IDENTITY, 0.01f);
		if (m_identityTransform)
			m_InitialOffset.Identity();
		else
			Matrix4Inverse(&m_ToSlayerTransform, &m_InitialOffset);
		TMatrix4 RigidBodyWorld;
		CreateRigidBodyTransform(RigidBodyWorld, owner->Mtx_GetWorld());
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), ToHavokRotation(RigidBodyWorld));
	}
	UpdateProps(m_props);
	if (m_props.m_motionType == TRigidBodyProps::Dynamic && !m_rigidBody->isFixedOrKeyframed())
		m_rigidBody->m_collidable.setAllowedPenetrationDepth(0.05f);
	SetMotionType(m_props.m_motionType);
	ClearAllocationMark();
}









// Creates a Havok body with the given shape and settings at the owner's position. It is not in the world until
// Init() or Enable() is called. Adds a reference to the shape.
physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, const hkpShape* shape) // FUNCTION: SHH 0x10f9b410
	: TCollisionRep(owner), m_keyframeTarget(true), m_keyframeDirty(false), m_linkedObject(0), m_meshRefIndex(0), m_props(props), m_identityTransform(false), m_ToSlayerTransform(true), m_InitialOffset(true), m_rigidBody(0), m_shape(shape)
{
	m_PreStepNode.SetEntityNodeData(this);
	m_PostStepNode.SetEntityNodeData(this);
	SetAllocationMark(11);
	m_pSurfaceMaterial = props.m_pSurfaceMaterial;
	++g_numBodies;
	if (this == reinterpret_cast<TRigidBody*>(0xf1c8f260))
	{
		int i = 1; // RULE-EXCEPTION: R36, retail leaves a debug address breakpoint guard
	}
	TPhysicsManager::Instance()->RegisterEntity(this);
	shape->addReference();
	Construct(shape, owner);
	if (owner)
	{
		TMatrix4 RigidBodyWorld;
		CreateRigidBodyTransform(RigidBodyWorld, owner->Mtx_GetWorld());
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), ToHavokRotation(RigidBodyWorld));
	}
	m_rigidBody->m_collidable.setCollisionFilterInfo(m_props.m_myClass);
	m_rigidBody->addEntityActivationListener(&g_EntityActivationListener);
	ClearAllocationMark();
}
// Takes the body out of the world, tells its constraints that it is gone, and releases body and shape.
physics::TRigidBody::~TRigidBody() // FUNCTION: SHH 0x10f9b7a0
{
	--g_numBodies;
	if (this == reinterpret_cast<TRigidBody*>(0xf1c8f260))
	{
		int i = 1; // RULE-EXCEPTION: R36, retail leaves a debug address breakpoint guard
	}
	RemoveFromWorld();
	if (m_rigidBody->getEntityActivationListeners().indexOf(&g_EntityActivationListener) >= 0)
		m_rigidBody->removeEntityActivationListener(&g_EntityActivationListener);
	for (int i = 0; i < m_constraints.Length(); ++i)
		m_constraints[i]->RemoveReference(this);
	m_constraints.Clear();
	Disable();
	TPhysicsManager::Instance()->UnregisterEntity(this);
	m_rigidBody->removeReference();
	if (m_shape)
		m_shape->removeReference();
	m_shape = 0;
	m_rigidBody = 0;
}
// Moves the body to a new place at once; the same as SetWorldTransform().
void physics::TRigidBody::Teleport(const TMatrix4& transform) // FUNCTION: SHH 0x10f9b9b0
{
	SetWorldTransform(transform);
}
// Returns the mass of the Havok body.
float physics::TRigidBody::GetMass() const // FUNCTION: SHH 0x10f9b9d0
{
	return m_rigidBody->getMass();
}
// Adds the body to the world if it is enabled, and moves the linked object to it.
void physics::TRigidBody::Init() // FUNCTION: SHH 0x10f9ba00
{
	if (m_enabled)
		AddToWorld();
	UpdateLinkedObject();



}
// Gives a keyframed body the velocity that takes it to its target within the coming step.
void physics::TRigidBody::PreStep(float invElapsed) // FUNCTION: SHH 0x10f9ba30
{
	ApplyKeyframe(invElapsed);
}
// Moves the linked object to where the physics step has left the body.
void physics::TRigidBody::PostStep(float elapsed) // FUNCTION: SHH 0x10f9ba50
{
	UpdateLinkedObject();
}
// Chooses whether the body is updated before and after each step, by its motion type and activity.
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
// Starts the updates that the body needs in each step, now that it is in the world.
void physics::TRigidBody::Event_AddedToWorld() // FUNCTION: SHH 0x10f9bb60
{
	UpdateLists();
}

// Stops the updates in each step, now that the body has left the world.
void physics::TRigidBody::Event_RemovedFromWorld() // FUNCTION: SHH 0x10f9bb80
{
	UpdateLists();
}

// Adds the body to the physics world, unless it is already there. It starts asleep.
void physics::TRigidBody::AddToWorld() // FUNCTION: SHH 0x10f9bba0
{
	physics::SetAllocationMark(11);
	physics::AddToWorld(m_rigidBody);
	physics::ClearAllocationMark();
}
// Takes the body out of the physics world. It stays enabled.
void physics::TRigidBody::RemoveFromWorld() // FUNCTION: SHH 0x10f9bbd0
{
	physics::RemoveFromWorld(m_rigidBody);
	hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x55, 0xff, 0x55, 0xff), (hkUlong)m_rigidBody->getCollidableRw(), 0);

}
// Enables the body and adds it to the world. Its constraints have to be enabled separately.
void physics::TRigidBody::Enable() // FUNCTION: SHH 0x10f9bc30
{
	m_enabled = true;
	AddToWorld();
}
// Enables all constraints of the body. Each only works if the body at its other end is enabled as well.
void physics::TRigidBody::EnableConstraints() // FUNCTION: SHH 0x10f9bc50
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Enable();
}
// Disables the body and takes it out of the world. Its constraints have to be disabled separately.
void physics::TRigidBody::Disable() // FUNCTION: SHH 0x10f9bcb0
{
	m_enabled = false;
	RemoveFromWorld();
}
// Disables all constraints of the body.
void physics::TRigidBody::DisableConstraints() // FUNCTION: SHH 0x10f9bcd0
{
	for (int i = 0; i < m_constraints.Length(); i++)
		m_constraints[i]->Disable();
}


// Computes where the owner has to be for the body's current position, by taking away the offset between the
// two.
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
// Computes where the body has to be for a given transform of its owner, by adding the offset between them.
void physics::TRigidBody::CreateRigidBodyTransform(TMatrix4& rigidBodyTransform, const TMatrix4& FromSlayerObject) const // FUNCTION: SHH 0x10f9be10
{
	if (m_identityTransform)
		rigidBodyTransform = FromSlayerObject;
	else
		rigidBodyTransform = m_InitialOffset * FromSlayerObject;
}

// Moves the linked object to where the body is now. Does nothing without a linked object.
void physics::TRigidBody::UpdateLinkedObject() // FUNCTION: SHH 0x10f9be90
{
	if (m_linkedObject)
	{
		TMatrix4 tm;
		CreateWorldTransform(tm);
		m_linkedObject->Mtx_SetWorld(tm, false);
	}
}



































































// Returns the box around the body in world space and game units.
void physics::TRigidBody::GetAABB(TBoundBox& output) // FUNCTION: SHH 0x10f9bee0
{
	ASSERT(m_shape);
	hkAabb aabb;
	m_shape->getAabb(m_rigidBody->getTransform(), 0.0f, aabb);
	output.m_vMin = ToSlayerVector(aabb.m_min);
	output.m_vMax = ToSlayerVector(aabb.m_max);
}
// Sets the object that the body moves along with it, or null for none.
void physics::TRigidBody::SetLinkedObject(IObject* object) // FUNCTION: SHH 0x10f9c020
{
	m_linkedObject = object;
	UpdateLists();
}
// Returns the name that the Havok body has, for example from the collision file.
const char* physics::TRigidBody::GetName() const // FUNCTION: SHH 0x10f9c040
{
	return m_rigidBody->getName();
}
// Sets the velocity that takes the body to its target in one step. Does nothing without a new target.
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
// Creates the Havok body from the shape and settings. Raises the inertia of an axis that has very little.
void physics::TRigidBody::Construct(const hkpShape* shape, IObject* owner) // FUNCTION: SHH 0x10f9c170
{
	hkpRigidBodyCinfo info;
	info.m_shape = shape;
	info.m_linearDamping = m_props.m_data.m_linearDamping;
	info.m_angularDamping = m_props.m_data.m_angularDamping;
	info.m_friction = m_props.m_data.m_friction;
	info.m_restitution = m_props.m_data.m_restitution;
	info.m_maxLinearVelocity = ToHavokUnits(m_props.m_data.m_maxLinearVelocity);
	if (m_props.IsKeyframed())
		info.m_maxLinearVelocity = 5000.0f;
	if (0.0 == m_props.m_data.m_mass)
	{
		info.m_mass = m_props.m_data.m_mass;
	}
	else
	{
		hkpMassProperties massProps;
		hkpInertiaTensorComputer::computeShapeVolumeMassProperties(shape, m_props.m_data.m_mass, massProps);
		info.m_inertiaTensor = massProps.m_inertiaTensor;
		info.m_mass = massProps.m_mass;
		info.m_centerOfMass = massProps.m_centerOfMass;
		float a = info.m_inertiaTensor(0, 0);
		float b = info.m_inertiaTensor(1, 1);
		float c = info.m_inertiaTensor(2, 2);
		float max = MMax(a, MMax(b, c));
		float min = MMin(a, MMin(b, c));
		if (min <= max * 0.1f)
		{
			if (min == a)
				info.m_inertiaTensor(0, 0) = (max + min) * 0.2f;
			else if (min == b)
				info.m_inertiaTensor(1, 1) = (max + min) * 0.2f;
			else
				info.m_inertiaTensor(2, 2) = (max + min) * 0.2f;
		}
	}
	switch (m_props.m_motionType)
	{
	case TRigidBodyProps::Dynamic:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_MOVING;
		break;
	case TRigidBodyProps::Fixed:
		info.m_motionType = hkpMotion::MOTION_FIXED;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_FIXED;
		break;
	case TRigidBodyProps::Projectile:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_BULLET;
		break;
	case TRigidBodyProps::Keyframed:
		info.m_motionType = hkpMotion::MOTION_KEYFRAMED;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_KEYFRAMED;
		break;
	default:
		info.m_motionType = hkpMotion::MOTION_DYNAMIC;
		info.m_qualityType = HK_COLLIDABLE_QUALITY_DEBRIS;
		break;
	}
	m_rigidBody = factory::InstantiateHavokClass<hkpRigidBody>(info);
	m_rigidBody->setName(*m_props.m_data.m_name);
	m_rigidBody->setUserData(reinterpret_cast<unsigned long>(this));
	const_cast<hkpShape*>(m_shape)->setUserData(reinterpret_cast<unsigned long>(this));
	UpdateLists();
}
// Returns true if collisions can't move the body, because it is fixed or follows keyframes.
bool physics::TRigidBody::IsFixedOrKeyframed() const // FUNCTION: SHH 0x10f9c640
{
	return m_rigidBody->isFixedOrKeyframed();
}
// Returns true if the body never moves.
bool physics::TRigidBody::IsFixed() const // FUNCTION: SHH 0x10f9c670
{
	return m_rigidBody->isFixed();
}

// Returns true if the body is awake.
bool physics::TRigidBody::IsActive() const // FUNCTION: SHH 0x10f9c6b0
{
	return m_rigidBody->isActive();
}

// Stores new settings. m_overrideData applies most to a movable body too, but scales angular damping by 0.0254.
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
// Sets where a keyframed body has to be after the next physics step.
void physics::TRigidBody::SetWorldTarget(const TMatrix4& world) // FUNCTION: SHH 0x10f9c8d0
{
	m_keyframeDirty = true;
	m_keyframeTarget = world;
}
// Returns the transform of the Havok body itself, without taking away its offset from the owner.
TMatrix4 physics::TRigidBody::GetWorldTransform() const // FUNCTION: SHH 0x10f9c900
{
	return ToSlayerTransform(m_rigidBody->getTransform());
}
// Returns the velocity in game units per second.
TVector physics::TRigidBody::GetLinearVelocity() const // FUNCTION: SHH 0x10f9c940
{
	return ToSlayerVector(m_rigidBody->getLinearVelocity());
}
// Returns the spin along its axis, but converted like a distance: 39.37 times the radians per second.
TVector physics::TRigidBody::GetAngularVelocity() const // FUNCTION: SHH 0x10f9c970
{
	return ToSlayerVector(m_rigidBody->getAngularVelocity());
}
// Moves the Havok body itself to a new place at once, ignoring its offset from the owner.
void physics::TRigidBody::SetWorldTransform(const TMatrix4& world) // FUNCTION: SHH 0x10f9c9a0
{
	m_rigidBody->setTransform(ToHavokTransform(world));
}
// Sets the velocity in game units per second.
void physics::TRigidBody::SetLinearVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9c9e0
{
	m_rigidBody->setLinearVelocity(ToHavokVector(velocity));
}
// Sets the spin as a vector along its axis, in radians per second.
void physics::TRigidBody::SetAngularVelocity(const TVector& velocity) // FUNCTION: SHH 0x10f9ca50 // Verify the Havok activation and angular-velocity call sites.
{
	m_rigidBody->setAngularVelocity(hkVector4(velocity.x, velocity.y, velocity.z, 0.0f));


}
// Pushes the body through its center of mass, with an impulse in game units.
void physics::TRigidBody::ApplyLinearImpulse(const TVector& impulse) // FUNCTION: SHH 0x10f9cb00
{
	m_rigidBody->applyLinearImpulse(ToHavokVector(impulse));
}
// Pushes the body at a point in world space, with an impulse in game units, so that it may start to spin.
void physics::TRigidBody::ApplyPointImpulse(const TVector& impulse, const TVector& point) // FUNCTION: SHH 0x10f9cb70
{
	m_rigidBody->applyPointImpulse(ToHavokVector(impulse), ToHavokVector(point));
}
// Makes the body spin around the rotation's axis. The strength is its angle, converted to radians.
void physics::TRigidBody::ApplyAngularImpulse(const TRotation& impulse) // FUNCTION: SHH 0x10f9cbf0
{
	m_rigidBody->applyAngularImpulse(ToHavokVector(impulse));
}
// Applies a force to the center of mass for the given time.
void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force) // FUNCTION: SHH 0x10f9cc60
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force));
}
// Applies a force at a point in world space for the given time.
void physics::TRigidBody::ApplyForce(float elapsed, const TVector& force, const TVector& point) // FUNCTION: SHH 0x10f9ccd0
{
	m_rigidBody->applyForce(elapsed, ToHavokVector(force), ToHavokVector(point));
}
// Applies a torque for the given time. The strength is the rotation's angle, converted to radians.
void physics::TRigidBody::ApplyTorque(float elapsed, const TRotation& torque) // FUNCTION: SHH 0x10f9cd60
{
	m_rigidBody->applyTorque(elapsed, ToHavokVector(torque));
}
// Returns Fixed, Keyframed, or Dynamic for everything else, including projectiles.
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



























// Makes the body fixed, keyframed or dynamic. A fixed body can't become dynamic: that only logs a warning and
// leaves the body fixed, although the stored settings then say dynamic.
void physics::TRigidBody::SetMotionType(physics::TRigidBodyProps::TMotionType eMotionType) // FUNCTION: SHH 0x10f9ce20
{
	switch (eMotionType)
	{
	case TRigidBodyProps::Fixed:
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_FIXED);
		m_rigidBody->setMotionType(hkpMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case TRigidBodyProps::Keyframed:
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_KEYFRAMED);
		m_rigidBody->setMotionType(hkpMotion::MOTION_KEYFRAMED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case TRigidBodyProps::Dynamic:
		if (m_rigidBody->getMotionType() == hkpMotion::MOTION_FIXED)
		{
			Warning(WARNING_Programming, "Attempting to set fixed body to dynamic!");
			break;
		}
		m_rigidBody->setQualityType(HK_COLLIDABLE_QUALITY_MOVING);
		m_rigidBody->setMotionType(hkpMotion::MOTION_DYNAMIC, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	default:
		ASSERTMSG(NULL, TString("Bad motion type for %s.", m_owner->m_instanceName.ToCharPtr()));
		break;
	}
	m_props.m_motionType = eMotionType;
	UpdateLists();
}

// Returns the collision class that the Havok body really uses, or 0 if there is no body.
unsigned int physics::TRigidBody::GetActualPhysClass() const // FUNCTION: SHH 0x10f9d040
{
	if (!m_rigidBody)
		return 0;
	return hkpGroupFilter::getLayerFromFilterInfo(m_rigidBody->getCollisionFilterInfo());


}

// Has the body updated before each physics step.
void physics::TRigidBody::EnablePreStep() // FUNCTION: SHH 0x10f9d080
{
	TPhysicsManager::Instance()->MoveToPreStepList(this);
}

// Stops updating the body before each physics step.
void physics::TRigidBody::DisablePreStep() // FUNCTION: SHH 0x10f9d0d0
{
	m_PreStepNode.RemoveFromList();
}

// Has the body updated after each physics step.
void physics::TRigidBody::EnablePostStep() // FUNCTION: SHH 0x10f9d0f0
{
	TPhysicsManager::Instance()->MoveToPostStepList(this);
}

// Stops updating the body after each physics step.
void physics::TRigidBody::DisablePostStep() // FUNCTION: SHH 0x10f9d140
{
	m_PostStepNode.RemoveFromList();
}
// Puts the body to sleep if it is awake.
void physics::TRigidBody::Deactivate() // FUNCTION: SHH 0x10f9d160
{
	if (m_rigidBody && m_rigidBody->isActive())
		m_rigidBody->deactivate();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f9db50 ??1hkErrStream@@UAE@XZ
// FUNCTION: SHH 0x10f9dcb0 ??_ETRigidBody@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9dcf0 ??0TRigidBodyProps@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9dd70 ??0TRigidBodyData@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9e0d0 ??_EhkpEntityActivationListener@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9e250 ??_GTEntityActivationListener@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9df10 ??0hkpMassProperties@@QAE@XZ // hkVector4::setZero4 inlined in retail
// FUNCTION: SHH 0x10f9dfc0 ??$InstantiateHavokClass@VhkpRigidBody@@VhkpRigidBodyCinfo@@@factory@physics@@YAPAVhkpRigidBody@@AAVhkpRigidBodyCinfo@@@Z
// FUNCTION: SHH 0x10f9e080 ??3hkpEntity@@SAXPAX@Z
