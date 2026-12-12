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
			HK_WARN(0, "Couldn't update version, skipping...");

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
int g_numBodies;
}








physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, hkpRigidBody* rb) // STUB: SHH 0x10f9aec0 // /Ob1 probes: retail cap-declines ToHavokVector (a child expands in its trial). Ours charges the declined ToHavokRotation about 32 IL; 29.5 or less before the statement, or one later inline site fewer, gives retail's call and frame 0x138. hkBool/getColumn __forceinline change nothing; a direct m_allowedPenetrationDepth store changes the code.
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
	m_rigidBody->getCollidableRw()->setCollisionFilterInfo(m_props.m_myClass);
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
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), hkQuaternion(ToHavokRotation(RigidBodyWorld)));
	}
	UpdateProps(m_props);
	if (m_props.m_motionType == TRigidBodyProps::Dynamic && !m_rigidBody->isFixedOrKeyframed())
		m_rigidBody->getCollidableRw()->setAllowedPenetrationDepth(0.05f);
	SetMotionType(m_props.m_motionType);
	ClearAllocationMark();
}











physics::TRigidBody::TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, const hkpShape* shape) // STUB: SHH 0x10f9b410 // Trade for the inline ToHavokVector (havokstandard.h:32-37): one more inline site after m_constraints starves TArrayManaged() in the TArray<TConstraint*>() trial, so the ctor expands; retail keeps it a call (ours one site or one TArrayManaged IL unit over).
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
		m_rigidBody->setPositionAndRotation(ToHavokVector(RigidBodyWorld.rl), hkQuaternion(ToHavokRotation(RigidBodyWorld)));
	}
	m_rigidBody->getCollidableRw()->setCollisionFilterInfo(m_props.m_myClass);
	m_rigidBody->addEntityActivationListener(&g_EntityActivationListener);
	ClearAllocationMark();
}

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




































































void physics::TRigidBody::GetAABB(TBoundBox& output) // FUNCTION: SHH 0x10f9bee0
{
	ASSERT(m_shape);
	hkAabb aabb;
	m_shape->getAabb(m_rigidBody->getTransform(), 0.0f, aabb);
	output.m_vMin = ToSlayerVector(aabb.m_min);
	output.m_vMax = ToSlayerVector(aabb.m_max);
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
			Warning(WARNING_Programming, "Attempting to set fixed body to dynamic");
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
// FUNCTION: SHH 0x10f9db50 ??1hkErrStream@@UAE@XZ
// FUNCTION: SHH 0x10f9dcb0 ??_ETRigidBody@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9dcf0 ??0TRigidBodyProps@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9dd70 ??0TRigidBodyData@physics@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f9e0d0 ??_EhkpEntityActivationListener@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9e250 ??_GTEntityActivationListener@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9df10 ??0hkpMassProperties@@QAE@XZ // hkVector4::setZero4 inlined in retail
// FUNCTION: SHH 0x10f9dfc0 ??$InstantiateHavokClass@VhkpRigidBody@@VhkpRigidBodyCinfo@@@factory@physics@@YAPAVhkpRigidBody@@AAVhkpRigidBodyCinfo@@@Z
// FUNCTION: SHH 0x10f9e080 ??3hkpEntity@@SAXPAX@Z
