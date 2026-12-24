#include "HavokCharacterPhysics.h"
#include "HavokCharacterProxyApi.h"
#include "HavokPhysicsManager.h"
#include "HavokUtilities.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "StdOperatorNew.h"
#ifndef FALSE
#define FALSE 0
#endif
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
namespace physics
{
struct TCharacterProxyListener : public hkReferencedObject, public hkpCharacterProxyListener
{
	TCharacterProxyListener(TCharacterProxy* owner) : m_owner(owner) {}
	virtual void processConstraintsCallback(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input);
	virtual void objectInteractionCallback(hkpCharacterProxy* proxy, const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output);
	virtual void characterInteractionCallback(hkpCharacterProxy* proxy, hkpCharacterProxy* otherProxy, const hkContactPoint& contact);
	TCharacterProxy* m_owner;
};
struct TCharacterProxyPointCollector : public hkpAllCdPointCollector { virtual void addCdPoint(const hkpCdPoint& event); };
}
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#define TOTAL_CONSTRAINTS 28
#define MAXIMUM_STORED_CHARACTERPROXY_BOUNDS 20
#include "../GMesh/GMMesh.h"
#include "../GMesh/GMAttachment.h"
#define BOUNDSHAPE_FLAG_BOUND_TO_ATTACHMENT BOUNDSHAPE_FLAG_HAS_ATTACHMENT
#define BOUNDSHAPE_FLAG_BOUND_TO_BONE BOUNDSHAPE_FLAG_HAS_BONE
#include "HavokCollisionTests.h"
#include "HavokCollisionSystem.h"
#include "HavokPhantom.h"
#include "../GCore/GObjects/GO.h"
#include "../GCore/GObjects/CameraTools.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "../GCore/GObjects/CharScriptImplement.h"
#include "../GCore/GObjects/GCharGrappling.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"


















































// Keeps a contact point only if it touches a rigid body or another character proxy. Other contacts, such as
// those with plain phantoms, are dropped.
void physics::TCharacterProxyPointCollector::addCdPoint(const hkpCdPoint& event) // FUNCTION: SHH 0x10f6db00
{
	const hkpCollidable* collidable = event.m_cdBodyB.getRootCollidable();
	if (hkGetRigidBody(collidable) || GetCharacterProxy(collidable))
	{
		hkpAllCdPointCollector::addCdPoint(event);
	}
}
// Lets the owner filter the contacts, then gives those with game objects priority 2 and all others priority 3.
void physics::TCharacterProxyListener::processConstraintsCallback(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input) // FUNCTION: SHH 0x10f6db80
{
	m_owner->GetOwner()->Event_ProcessProxyConstraints(manifold, input);

	for (int i = MMin(input.m_numConstraints - 1, manifold.getSize() - 1); i >= 0; --i)
	{
		TCollisionRep* rep = GetRep(manifold[i].m_rootCollidableB);
		if (rep && rep->GetOwner())
		{
			input.m_constraints[i].m_priority = 2;
		}
		else
		{
			input.m_constraints[i].m_priority = 3;
		}
	}
















	ASSERTMSG(input.m_numConstraints <= TOTAL_CONSTRAINTS, TString("Too many constraints for proxy! (%d/%d) Object %s", input.m_numConstraints, TOTAL_CONSTRAINTS, *m_owner->GetOwner()->m_instanceName.ToString()));
}
void physics::TCharacterProxyListener::objectInteractionCallback(hkpCharacterProxy* proxy, const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output) // FUNCTION: SHH 0x10f6dd80
{
	if (input.m_body)
	{
		IObject* self = GetOwner(proxy);
		IObject* other;


		ASSERT(self == m_owner->GetOwner());
		other = GetOwner(input.m_body->getCollidable());
		if (self && other)
			self->Event_ProxyObjectInteraction(input, output);
	}
	else
	{
		output.m_objectImpulse.setZero4();
	}
}
void physics::TCharacterProxyListener::characterInteractionCallback(hkpCharacterProxy* proxy, hkpCharacterProxy* otherProxy, const hkContactPoint& contact) // FUNCTION: SHH 0x10f6de70
{





}
// Finds the named attachment or bone, if one is set, and creates the shape. Returns false on failure.
bool physics::TBoundShapeSetupData::Init() // FUNCTION: SHH 0x10f6de80
{
	SetAllocationMark(12);
	if (m_idsBoneOrAttachmentName != TIDStringLiteral("THISISANINVALIDBOUNDNAME"))
	{
		if (m_bBoundToAttachment)
		{
			m_pAttachment = m_pOwner->Attachment_Get(m_idsBoneOrAttachmentName, false);



			ASSERTMSG(m_pAttachment, TString("INVALID ATTACHMENT NAME %s cannot create proxy bound shape", m_idsBoneOrAttachmentName.ToCharPtr()));
			if (!m_pAttachment)
				return false;
		}
		else
		{
			TGMMesh* pMesh = m_pOwner->Mesh();
			if (!pMesh)
				return false;
			m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), m_idsBoneOrAttachmentName);





			ASSERTMSG(m_boneIndex >= 0, TString("INVALID BONE NAME %s cannot create proxy bound shape", m_idsBoneOrAttachmentName.ToCharPtr()));
			if (m_boneIndex < 0)
				return false;
		}
	}
	m_pShape = CreateShape();
	ClearAllocationMark();
	return m_pShape != NULL;

}


// Works out the BOUNDSHAPE_FLAG_ bits for this data: attachment, bone, offset, updating and valid.
unsigned int physics::TBoundShapeSetupData::GetFlags() const // FUNCTION: SHH 0x10f6e190
{

	ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data"));

	unsigned int operationFlags = BOUNDSHAPE_FLAG_NONE;

	if (m_pAttachment)
		operationFlags |= BOUNDSHAPE_FLAG_HAS_ATTACHMENT;

	if (m_boneIndex >= 0)
		operationFlags |= BOUNDSHAPE_FLAG_HAS_BONE;

	if (m_offset != TMatrix4::IDENTITY)
		operationFlags |= BOUNDSHAPE_FLAG_HAS_OFFSET;

	if (m_bStartBoundUpdate)
		operationFlags |= BOUNDSHAPE_FLAG_UPDATING;

	if (m_pShape)
		operationFlags |= BOUNDSHAPE_FLAG_VALID;



	return operationFlags;







}
// Releases the shape, if there is one.
void physics::TBoundShapeSetupData::RemoveShapeReference() // FUNCTION: SHH 0x10f6e2e0
{
	if (!m_pShape)
		return;
	ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data"));
	m_pShape->removeReference();
	m_pShape = 0;
}
// Returns whether this is a cylinder, capsule or sphere, or BOUND_TYPE_INVALID for an unknown class.
EBoundType physics::TBoundShapeSetupData::GetBoundType() // FUNCTION: SHH 0x10f6e3e0
{
	if (IsTypeOf(TBoundCylinderSetupData::GetRTTI()))
		return BOUND_TYPE_CYLINDER;
	if (IsTypeOf(TBoundCapsuleSetupData::GetRTTI()))
		return BOUND_TYPE_CAPSULE;
	if (IsTypeOf(TBoundSphereSetupData::GetRTTI()))
		return BOUND_TYPE_SPHERE;









	ASSERTMSG(FALSE, TString("Get Bound Type FAILED you need to add to GetBoundType in struct TBoundShapeSetupData"));
	return BOUND_TYPE_INVALID;
}
// Releases the shape and deletes the setup data, leaving the bound invalid.
void physics::TBoundShape::RemoveBound() // FUNCTION: SHH 0x10f6e570
{
	ASSERTMSG(((m_operationFlags != BOUNDSHAPE_FLAG_NONE)&&(m_operationFlags & BOUNDSHAPE_FLAG_VALID)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName"));
	m_operationFlags = BOUNDSHAPE_FLAG_NONE;
	if (m_pSetupData)
	{
		m_pSetupData->RemoveShapeReference();
		delete m_pSetupData;
		m_pSetupData = 0;
	}
}

// Returns the bound's world transform, relative to the owner's origin. An offset alone keeps its own rotation.
void physics::TBoundShape::GetSlayerTransform(TMatrix4& chararacterLocalTransform) // FUNCTION: SHH 0x10f6e6b0
{
	TVector boundLocation;

	ASSERTMSG(((m_operationFlags != BOUNDSHAPE_FLAG_NONE)&&(m_operationFlags & BOUNDSHAPE_FLAG_VALID)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName"));
	ASSERTMSG(!((m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_ATTACHMENT) && (m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_BONE)), TString("MUTUALLY EXCLUSIVE FLAGS IN BOUND SHAPE"));

	if (m_operationFlags & BOUNDSHAPE_FLAG_HAS_OFFSET)
	{
		chararacterLocalTransform = GetOffset();
		boundLocation = chararacterLocalTransform.rl;
		if (m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_ATTACHMENT)
		{
			boundLocation = GetAttachment()->GetModelTransform() * boundLocation;
			chararacterLocalTransform = chararacterLocalTransform * GetAttachment()->GetWorld();
		}
		else if (m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_BONE)
		{

			TGMMesh* pMesh = GetOwner()->Mesh();
			ASSERT(pMesh);
			TMatrix4 temp;
			TAnimationAPI::Skel_GetBoneTransformInModelSpace(pMesh->GetSkelInst(), GetBoneIndex(), temp);
			boundLocation = temp * boundLocation;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pMesh->GetSkelInst(), GetBoneIndex(), temp);
			chararacterLocalTransform = chararacterLocalTransform * temp;
		}
		TMatrix4 temp(GetOwner()->Mtx_GetWorld());
		temp.rl = TVector::ZERO;
		boundLocation = temp * boundLocation;
		chararacterLocalTransform.rl = boundLocation;
	}
	else if (m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_ATTACHMENT)
	{
		chararacterLocalTransform = GetAttachment()->GetWorld();
		TMatrix4 temp(GetOwner()->Mtx_GetWorld());
		temp.rl = TVector::ZERO;
		chararacterLocalTransform.rl = temp * GetAttachment()->GetModelTransform().rl;
	}
	else if (m_operationFlags & BOUNDSHAPE_FLAG_BOUND_TO_BONE)
	{
		TGMMesh* pMesh = GetOwner()->Mesh();
		ASSERT(pMesh);
		TMatrix4 temp;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pMesh->GetSkelInst(), GetBoneIndex(), temp);
		chararacterLocalTransform = GetOwner()->Mtx_GetWorld();
		chararacterLocalTransform.rl = TVector::ZERO;
		temp.rl = chararacterLocalTransform * temp.rl;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pMesh->GetSkelInst(), GetBoneIndex(), chararacterLocalTransform);
		chararacterLocalTransform.rl = temp.rl;
	}
	else
	{
		chararacterLocalTransform = GetOwner()->Mtx_GetWorld();
		chararacterLocalTransform.rl = TVector::ZERO;
	}
}
// Takes ownership of the setup data, whose shape must already exist, and copies its flags.
void physics::TBoundShape::SetUpBound(physics::TBoundShapeSetupData* pInitInfo) // FUNCTION: SHH 0x10f6efa0
{
	m_operationFlags = pInitInfo->GetFlags();
	m_pSetupData = pInitInfo;
}
// Stores a new offset for the bound. An identity matrix counts as no offset.
void physics::TBoundShape::UpdateBoundOffset(const TMatrix4& offset) // FUNCTION: SHH 0x10f6efd0
{
	ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName"));
	if (offset == TMatrix4::IDENTITY)
		m_operationFlags &= ~BOUNDSHAPE_FLAG_HAS_OFFSET;
	else
		m_operationFlags |= BOUNDSHAPE_FLAG_HAS_OFFSET;
	m_pSetupData->SetOffset(offset);
}
// Takes ownership of a bound and wraps its shape in a Havok transform shape at the bound's current place.
void physics::TBoundTransform::SetUpBoundTransfom(physics::TBoundShape* pBoundShape) // FUNCTION: SHH 0x10f6f100
{
	SetAllocationMark(12);
	m_pBoundShape = pBoundShape;
	TMatrix4 slayerTM;
	m_pBoundShape->GetSlayerTransform(slayerTM);
	hkTransform havokTM = ToHavokTransform(slayerTM);
	hkpShape* pShape = m_pBoundShape->GetShape();
	m_pTransformShape = factory::InstantiateHavokClass<hkpTransformShape, hkpShape*, hkTransform>(pShape, havokTM);
	ClearAllocationMark();
}
// Moves the Havok shape to follow its attachment, bone or owner. Does nothing if updating is off.
void physics::TBoundTransform::UpdateTransformShape() // FUNCTION: SHH 0x10f6f190
{




	ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization"));
	ASSERT(BoundInPhantom());
	if (BoundUpdating())
	{
		TMatrix4 characterLocalMat;
		m_pBoundShape->GetSlayerTransform(characterLocalMat);
		hkTransform transform = ToHavokTransform(characterLocalMat);
		m_pTransformShape->setTransform(transform);
	}
}
// Deletes the bound and releases its transform shape, which makes the slot free for reuse.
void physics::TBoundTransform::RemoveBoundTransform() // FUNCTION: SHH 0x10f6f390
{
	if (m_pBoundShape)
	{
		delete m_pBoundShape;
		m_pBoundShape = 0;
	}
	if (m_pTransformShape)
	{
		m_pTransformShape->removeReference();
		m_pTransformShape = 0;
	}
}
// Turns the per-step following of the attachment, bone or owner on or off for this bound.
void physics::TBoundTransform::SetBoundUpdating(bool bBoundUpdating) // FUNCTION: SHH 0x10f6f410
{
	ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization"));
	if (bBoundUpdating)
		m_pBoundShape->AddOperationFlag(BOUNDSHAPE_FLAG_UPDATING);
	else
		m_pBoundShape->RemoveOperationFlag(BOUNDSHAPE_FLAG_UPDATING);
}
// Copies the two pointers without adding a reference. The shape key is not copied.
physics::TBoundTransform::TBoundTransform(const physics::TBoundTransform& other) // FUNCTION: SHH 0x10f6f530
{
	m_pTransformShape = other.m_pTransformShape;
	m_pBoundShape = other.m_pBoundShape;
}
// Marks the bound as part of the phantom or not. The phantom's shape itself is not rebuilt here.
void physics::TBoundTransform::SetBoundInPhantom(bool bInPhantom) // FUNCTION: SHH 0x10f6f560
{
	if (!m_pBoundShape)
		return;





	ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization"));
	if (bInPhantom)
		m_pBoundShape->AddOperationFlag(BOUNDSHAPE_FLAG_IN_PHANTOM);
	else
		m_pBoundShape->RemoveOperationFlag(BOUNDSHAPE_FLAG_IN_PHANTOM);
}


// Creates the Havok phantom that carries every bound marked as in the phantom, as one list shape. It starts at
// the owner's position without rotation, and its user data points back to the character proxy.
void physics::TBoundShapeManager::CreatePhantom() // FUNCTION: SHH 0x10f6f680
{
	SetupListShape(&m_pListShape);
	TMatrix4 dummy;
	dummy.Identity();
	dummy.rl = m_pOwner->Mtx_GetWorld().rl;
	hkTransform transform = ToHavokTransform(dummy);
	m_pPhantom = new hkpSimpleShapePhantom(m_pListShape, transform, 0);
	m_pPhantom->setUserData((unsigned long)m_pProxyOwner);

























}
// Stores a bound in the first free slot from the end and returns its handle. It is not in the phantom yet.
int physics::TBoundShapeManager::AddBoundShape(physics::TBoundShapeSetupData* pBoundShapeSetupData) // FUNCTION: SHH 0x10f6f7e0
{





	ASSERTMSG(m_dBoundTransforms.Length() < MAXIMUM_STORED_CHARACTERPROXY_BOUNDS, TString("Too many stored bound shapes 20 maximum, this is a hack till I fix the problem this restriction will not stay around"));
	TBoundShape* pBoundShape = new TBoundShape();
	pBoundShape->SetUpBound(pBoundShapeSetupData);
	for (int i = m_dBoundTransforms.Length() - 1; i >= 0; --i)
	{
		if (!m_dBoundTransforms[i].BoundValid())
		{
			m_dBoundTransforms[i].SetUpBoundTransfom(pBoundShape);
			return i;
		}
	}
	TBoundTransform newTransform;
	int newHandle = m_dBoundTransforms.Length();
	m_dBoundTransforms.Add(newTransform);
	m_dBoundTransforms[newHandle].SetUpBoundTransfom(pBoundShape);
	return newHandle;
}
// Makes a stored bound part of the phantom and rebuilds the phantom's shape. Always returns true.
bool physics::TBoundShapeManager::AddBoundShapeToPhantom(int boundHandle) // FUNCTION: SHH 0x10f6fa00
{






	ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName"));
	if (m_dBoundTransforms[boundHandle].BoundInPhantom())
	{

		ASSERTMSG(FALSE, TString("Bound already added to phantom you can ignore this assert it is safe but you should check if the bound is in the phantom using BoundShapeInPhantom"));
	}
	else
	{
		m_dBoundTransforms[boundHandle].SetBoundInPhantom(true);
		++m_numerOfBoundsInThePhantom;
	}
	UpdatePhantomShape();
	return true;


}
// Builds one list shape from the bounds in the phantom. With no bounds, destroys the phantom and gives null.
void physics::TBoundShapeManager::SetupListShape(hkpListShape** ppListShape) // FUNCTION: SHH 0x10f6fc00
{
	SetAllocationMark(12);
	hkArray<hkpShape*> ShapeArray;
	for (int i = 0, shapeKey = 0; i < m_dBoundTransforms.Length(); ++i)
	{
		if (m_dBoundTransforms[i].BoundValid() && m_dBoundTransforms[i].BoundInPhantom())
		{
			ShapeArray.pushBack(m_dBoundTransforms[i].GetTransformShape());
			m_dBoundTransforms[i].SetShapeKey(shapeKey);
			++shapeKey;
		}
	}
	int ShapeSize = ShapeArray.getSize();
	if (ShapeSize == 0)
	{
		DestroyPhantom();
		*ppListShape = 0;
		ClearAllocationMark();
		return;
	}
	hkpShape** ppShape = &ShapeArray[0];
	*ppListShape = factory::InstantiateHavokClass<hkpListShape>(ppShape, ShapeSize);
	for (int i = 0; i < m_dBoundTransforms.Length(); ++i)
	{
		if (m_dBoundTransforms[i].BoundValid() && m_dBoundTransforms[i].BoundInPhantom())
		{
			(*ppListShape)->setCollisionFilterInfo(m_dBoundTransforms[i].GetShapeKey(), m_dBoundTransforms[i].GetPhysicsClass());
		}
	}
	ClearAllocationMark();




}
void physics::TBoundShapeManager::RemoveBoundShapeFromPhantom(int boundHandle) // FUNCTION: SHH 0x10f6ff30
{
	ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName"));
	if (!m_dBoundTransforms[boundHandle].BoundInPhantom())
	{

		ASSERTMSG(FALSE, TString("Bound not in phantom you can ignore this assert it is safe but you should check if the bound is in the phantom using BoundShapeInPhantom"));
	}
	else
	{
		m_dBoundTransforms[boundHandle].SetBoundInPhantom(false);
		--m_numerOfBoundsInThePhantom;
	}
	UpdatePhantomShape();




}
// Returns true if the handle is in range and its slot holds a valid bound.
bool physics::TBoundShapeManager::BoundShapeExists(int boundHandle) // FUNCTION: SHH 0x10f70130 // Verify the restored flag comparison and relocation to TArray::At.
{
	if (boundHandle < 0 || boundHandle >= m_dBoundTransforms.Length())
		return false;
	return m_dBoundTransforms[boundHandle].BoundValid();



}
// Moves the shapes of all bounds that are in the phantom and set to follow their attachment, bone or owner.
void physics::TBoundShapeManager::UpdateBounds() // FUNCTION: SHH 0x10f701a0
{
	for (int i = m_dBoundTransforms.Length() - 1; i >= 0; --i)
	{
		if (m_dBoundTransforms[i].BoundValid() && m_dBoundTransforms[i].BoundUpdating() && m_dBoundTransforms[i].BoundInPhantom())
			m_dBoundTransforms[i].UpdateTransformShape();
	}






}
// Deletes all bounds and rebuilds the phantom's shape, which destroys the phantom as it is now empty.
void physics::TBoundShapeManager::RemoveAllBounds() // FUNCTION: SHH 0x10f702a0
{
	for (unsigned int i = 0; i < (unsigned int)m_dBoundTransforms.Length(); i++)
		m_dBoundTransforms.At(i).RemoveBoundTransform();
	m_dBoundTransforms.Reset();
	UpdatePhantomShape();


}
// Rebuilds the phantom's list shape after a change to the bounds. Does nothing without a phantom.
void physics::TBoundShapeManager::UpdatePhantomShape() // FUNCTION: SHH 0x10f70300
{
	if (m_pPhantom)
	{
		hkpListShape* pListShape;
		SetupListShape(&pListShape);
		if (m_pListShape)
			m_pListShape->removeReference();
		m_pListShape = pListShape;
		if (m_pPhantom)
			m_pPhantom->setShape(pListShape);
	}





}
// Releases the phantom and its list shape. The stored bounds are kept.
void physics::TBoundShapeManager::DestroyPhantom() // FUNCTION: SHH 0x10f70360
{
	if (m_pPhantom)
	{
		if (m_pListShape)
		{
			m_pListShape->removeReference();
			m_pListShape = 0;
		}
		m_pPhantom->removeReference();
		m_pPhantom = 0;
	}
}
// Changes the collision class of every valid bound in a group.
void physics::TBoundShapeManager::ChangeGroupFilterInfo(unsigned int groupID, PHYSICS_CLASS myClass) // FUNCTION: SHH 0x10f703b0
{
	for (int i = m_dBoundTransforms.Length() - 1; i >= 0; --i)
	{
		if (m_dBoundTransforms[i].BoundValid() && m_dBoundTransforms[i].GetGroupID() == groupID)
			ChangeFilterInfo(i, myClass);
	}


}
// Returns true if any valid bound belongs to the group.
bool physics::TBoundShapeManager::GroupIDExists(unsigned int groupID) // FUNCTION: SHH 0x10f70460
{
	for (int i = m_dBoundTransforms.Length() - 1; i >= 0; i--)
	{
		if (BoundShapeExists(i) && GetGroupID(i) == groupID)
			return true;
	}
	return false;


}
// Computes a box around the shapes of a group in their own local space, ignoring the bounds' offsets.
void physics::TBoundShapeManager::CalculateGroupBound(unsigned int groupID, TBoundBox& bbox) const // FUNCTION: SHH 0x10f704c0
{
	ASSERT(m_pListShape);
	bbox.Reset();
	for (int i = m_dBoundTransforms.Length() - 1; i >= 0; --i)
	{
		if (m_dBoundTransforms[i].BoundValid() && m_dBoundTransforms[i].GetGroupID() == groupID)
		{
			hkAabb aabb;
			m_dBoundTransforms[i].GetBoundShape()->getAabb(hkTransform::getIdentity(), 0.0f, aabb);
			bbox.AddPoint(ToSlayerVector(aabb.m_min));
			bbox.AddPoint(ToSlayerVector(aabb.m_max));
		}
	}



}
// Changes the collision class of one bound, and passes it to Havok if the bound is in the phantom.
void physics::TBoundShapeManager::ChangeFilterInfo(int boundHandle, PHYSICS_CLASS myClass) // FUNCTION: SHH 0x10f70720
{
	ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName"));
	m_dBoundTransforms[boundHandle].SetPhysicsClass(myClass);
	if (BoundShapeInPhantom(boundHandle))
	{
		m_pListShape->setCollisionFilterInfo(m_dBoundTransforms[boundHandle].GetShapeKey(), m_dBoundTransforms[boundHandle].GetPhysicsClass());
	}
}
// Creates a Havok sphere with the stored radius.
hkpShape* physics::TBoundSphereSetupData::CreateShape() // FUNCTION: SHH 0x10f708a0
{
	float radius = ToHavokUnits(m_radius);
	hkpShape* pShape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	return pShape;
}
// Creates a Havok capsule between the two end points, or returns null if a bone or attachment is missing.
hkpShape* physics::TBoundCapsuleSetupData::CreateShape() // FUNCTION: SHH 0x10f708e0
{

	if (!TBoundCapsuleCylinderSetupData::CreateShape())
		return 0;


	hkVector4 ep1 = ToHavokVector(m_ep1);
	hkVector4 ep2 = ToHavokVector(m_ep2);
	float radius = ToHavokUnits(m_radius);
	hkpShape* pShape = factory::InstantiateHavokClass<hkpCapsuleShape>(ep1, ep2, radius);
	return pShape;
}
// Creates a Havok cylinder between the two end points, or returns null if a bone or attachment is missing.
hkpShape* physics::TBoundCylinderSetupData::CreateShape() // FUNCTION: SHH 0x10f70980
{

	if (!TBoundCapsuleCylinderSetupData::CreateShape())
		return 0;


	hkVector4 ep1 = ToHavokVector(m_ep1);
	hkVector4 ep2 = ToHavokVector(m_ep2);
	float radius = ToHavokUnits(m_radius);
	hkpShape* pShape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	return pShape;
}
// Works out the two end points for the subclasses. Returns 1 for success, not a real shape, or null.
hkpShape* physics::TBoundCapsuleCylinderSetupData::CreateShape() // FUNCTION: SHH 0x10f70a20
{
	if (m_idsBoneOrAttachment2Name != TIDStringLiteral("THISISANINVALIDBOUNDNAME"))
	{
		if (m_bBoundToAttachment)
		{
			m_pAttachment2 = m_pOwner->Attachment_Get(m_idsBoneOrAttachment2Name, false);

			ASSERTMSG(m_pAttachment2, TString("INVALID ATTACHMENT NAME %s cannot create proxy bound shape", m_idsBoneOrAttachment2Name.ToCharPtr()));
			if (!m_pAttachment2)
				return NULL;
		}
		else
		{
			TGMMesh* pMesh = m_pOwner->Mesh();
			if (!pMesh)
				return NULL;

			m_boneIndex2 = TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), m_idsBoneOrAttachment2Name);



			ASSERTMSG(m_boneIndex2 >= 0, TString("INVALID BONE NAME %s cannot create proxy bound shape", m_idsBoneOrAttachment2Name.ToCharPtr()));
			if (m_boneIndex2 < 0)
				return NULL;
		}
	}

	if (m_bEndPointConstructor)
	{
		if (m_pAttachment2)
		{
			m_pAttachment = m_pAttachment2;
		}
		else
		{
			m_boneIndex = m_boneIndex2;
		}
	}
	else if (m_pAttachment)
	{
		m_ep1 = m_pAttachment->GetModelTransform().rl;
		m_ep2 = m_pAttachment2->GetModelTransform().rl - m_ep1;
		m_ep1 = TVector::ZERO;
	}
	else if (m_boneIndex >= 0)
	{
		TGMMesh* pMesh = m_pOwner->Mesh();
		TMatrix4 boneMat;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pMesh->GetSkelInst(), m_boneIndex, boneMat);
		m_ep1 = boneMat.rl;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pMesh->GetSkelInst(), m_boneIndex2, boneMat);
		m_ep2 = boneMat.rl - m_ep1;
		m_ep1 = TVector::ZERO;
	}

	return reinterpret_cast<hkpShape*>(1);


















}
// Starts without a Havok proxy; that is created when the first bound is added to the phantom.
physics::TCharacterProxy::TCharacterProxy(IObject* owner, const physics::TCharacterProxyProps& props) // FUNCTION: SHH 0x10f71210
	: TCollisionRep(owner), m_props(props), m_startingProps(props), m_disabledProps(props), m_proxy(0), m_boundShapeManager(owner, 0), m_newOffset(TVector::ZERO), m_timer(1.0f), m_totalTime(0.0f), m_OffsetSmoothing(0.0f), m_pListener(0), m_bTranslationEnabled(true)
{
	SetEntityNodeData(this);
	m_boundShapeManager.SetCharacerProxy(this);
}
// Destroys the Havok proxy and with it all bounds.
physics::TCharacterProxy::~TCharacterProxy() // FUNCTION: SHH 0x10f713e0
{
	DestroyHavokProxy();
}
// Creates the Havok proxy at the owner's position, with a maximum slope of 80 degrees, and its listener.
void physics::TCharacterProxy::CreateHavokProxy() // FUNCTION: SHH 0x10f71470
{
	SetAllocationMark(12);
	TPhysicsManager::Instance()->RegisterEntity(this);
	hkpCharacterProxyCinfo info;
	info.m_position = ToHavokVector(m_owner->Mtx_GetWorld().rl);
	info.m_staticFriction = 0.0f;
	info.m_dynamicFriction = 1.0f;
	info.m_userPlanes = 4;
	info.m_shapePhantom = m_boundShapeManager.GetOrCreatePhantom();
	info.m_maxSlope = 1.3962634f;
	info.m_keepDistance = (float)(INCH_TO_METER * 2.0);
	info.m_up.setNeg4(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getGravity());
	info.m_up.normalize3();
	m_proxy = factory::InstantiateHavokClass<hkpCharacterProxy>(info);
	TCharacterProxy* const pThis = this;
	m_pListener = factory::InstantiateHavokClass<TCharacterProxyListener>(pThis);
	m_proxy->addCharacterProxyListener(m_pListener);
	m_disabledProps.m_myClass = (PHYSICS_CLASS)1;
	ClearAllocationMark();




}
// Takes the proxy out of the physics world and destroys it, along with all bounds, phantom and listener.
void physics::TCharacterProxy::DestroyHavokProxy() // FUNCTION: SHH 0x10f71730
{





	TPhysicsManager::Instance()->UnregisterEntity(this);
	RemoveFromWorld(m_boundShapeManager.GetOrCreatePhantom());
	TPhysicsManager::Instance()->RemoveFromActiveList(this);
	m_boundShapeManager.RemoveAllBounds();
	m_boundShapeManager.DestroyPhantom();
	ASSERT(m_proxy->m_referenceCount == 1);
	operator_new::Delete(m_pListener);
	m_proxy->removeReference();
	m_proxy = 0;
	m_pListener = 0;
}
// Always returns 2, the height by which a character's bounds are raised above its origin.
float physics::TCharacterProxy::GetVerticalOffset() const // FUNCTION: SHH 0x10f71880
{
	return 2.0f;
}
// Makes a bound collide with the world, and creates the Havok proxy if there is none yet.
bool physics::TCharacterProxy::AddBoundShapeToPhantom(int boundHandle) // FUNCTION: SHH 0x10f718a0
{
	if (!m_boundShapeManager.AddBoundShapeToPhantom(boundHandle))
		return false;
	if (m_boundShapeManager.GetNumberOfBoundsInPhantom() > 0 && !ProxyInWorld())
		CreateHavokProxy();
	return true;





}
// Takes a bound out of the phantom. Before the last one goes, the Havok proxy and all bounds are destroyed.
void physics::TCharacterProxy::RemoveBoundShapeFromPhantom(int boundHandle) // FUNCTION: SHH 0x10f71900
{
	if (m_boundShapeManager.GetNumberOfBoundsInPhantom() == 1 && ProxyInWorld())
		DestroyHavokProxy();
	m_boundShapeManager.RemoveBoundShapeFromPhantom(boundHandle);


}
// Stores new collision settings and has Havok filter the phantom again if it is in the world.
void physics::TCharacterProxy::UpdateProps(const physics::TCharacterProxyProps& props) // FUNCTION: SHH 0x10f71960
{
	m_props = props;
	if (m_boundShapeManager.GetOrCreatePhantom()->getWorld())
	{
		TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->updateCollisionFilterOnPhantom(
			m_boundShapeManager.GetOrCreatePhantom(),
			HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
	}





}



























// Moves the proxy through the world for one physics step, before the rest of the simulation. The velocity comes
// from the owner's requested movement, plus its vertical speed and gravity while it is in the air. Also updates
// the distance to the ground. A disabled proxy only follows its owner's position.
void physics::TCharacterProxy::PreStep(float elapsed) // FUNCTION: SHH 0x10f71a40
{
	if (!IsEnabled())
	{
		m_proxy->setPosition(ToHavokVector(m_owner->Mtx_GetPosition()));
		return;
	}

	ICharacter* pCharacterOwner = rtti_cast<ICharacter>(m_owner);
	hkVector4 down(0.0f, -1.0f, 0.0f, 0.0f);
	const float OneOverElapsed = 1.0 / elapsed;
	TVector additionalVelocity(0.0f, 0.0f, 0.0f);
	TVector additionalLinearDelta(0.0f, 0.0f, 0.0f);
	TVector desiredVelocity(0.0f, 0.0f, 0.0f);

	const hkpShapePhantom* pPhantom = m_boundShapeManager.GetPhantom();
	if (!pPhantom || !pPhantom->getWorld())
		return;

	m_bSupported = false;
	hkpSurfaceInfo groundInfo;
	m_proxy->checkSupport(down, groundInfo);
	pCharacterOwner->m_DistanceToGround = groundInfo.m_surfaceDistance;
	m_bSupported = groundInfo.m_supportedState == hkpSurfaceInfo::SUPPORTED;

	if (m_props.m_myClass != PHYSICS_CLASS_PLAYER && m_props.m_myClass != PHYSICS_CLASS_AI)
		m_bSupported = true;

	if (!m_bSupported)
		pCharacterOwner->m_DistanceToGround = 1.0e38f;

	m_owner->Event_PreProxyPhysics(elapsed, additionalVelocity, additionalLinearDelta);
	const TVector& PostVelocityDelta = m_physics->GetPostVelocityDelta();
	desiredVelocity += (PostVelocityDelta + additionalLinearDelta) * OneOverElapsed;

	float gravityScale = m_owner->m_scaleGravity;
	hkpWorld* pHavokWorld = Instance()->GetWorld()->GetHavokWorld();

	hkVector4 gravity = pHavokWorld->getGravity();

	if ((m_owner->m_enableGravity || (pCharacterOwner && pCharacterOwner->pScriptData->m_grappleManager->IsDriver())) && !m_bSupported)
	{
		gravity.mul4(gravityScale);
		TVector g = ToSlayerVector(gravity);

		// R36: The original computes the vertical velocity twice.
		float DotResult = TVector::UNITY ^ (m_owner->GetVelocity() + additionalVelocity);
		desiredVelocity += TVector::UNITY * (TVector::UNITY ^ (m_owner->GetVelocity() + additionalVelocity));
		desiredVelocity += g * elapsed;
	}

	hkVector4 vel(0.0f, 0.0f, 0.0f, 0.0f);
	if (m_bTranslationEnabled)
		vel = ToHavokVector(desiredVelocity);

	hkStepInfo si;
	si.m_deltaTime = elapsed;
	si.m_invDeltaTime = OneOverElapsed;

	TCharacterProxyPointCollector startCollector;
	TCharacterProxyPointCollector castCollector;
	m_proxy->setLinearVelocity(vel);
	m_proxy->integrateWithCollectors(si, gravity, castCollector, startCollector);
}
// Moves the owner to where the proxy ended up, keeps the player's feet on the floor and updates the bounds.
void physics::TCharacterProxy::PostStep(float elapsed) // FUNCTION: SHH 0x10f726c0
{
	if (!IsEnabled())
		return;

	hkpWorld* pHavokWorld = TPhysicsManager::Instance()->GetWorld()->GetHavokWorld();

	m_owner->SetVelocity(ToSlayerVector(m_proxy->getLinearVelocity()));

	TVector proxyPosition = ToSlayerVector(m_proxy->getPosition());

	m_owner->Event_PostProxyPhysics(elapsed, proxyPosition);

	TMatrix4 world = m_owner->Mtx_GetWorld();
	world.rl = proxyPosition;














	ASSERT(rtti_cast<ICharacter>( m_owner ));
	ICharacter* pCharacterOwner = static_cast<ICharacter*>(m_owner);

	if (m_props.m_myClass == PHYSICS_CLASS_PLAYER && TGO::GetPlayer() == m_owner)
	{
		if (m_owner->m_enableGravity)
		{
			const float Radius = 14.0f;
			const float UpDistance = Radius * 1.1f;
			const float DownDistance = Radius * 1.1f;
			const float CastDistance = DownDistance + UpDistance;

			TVector From = proxyPosition;
			From.y += UpDistance;

			TVector To = proxyPosition;
			To.y -= DownDistance;

			unsigned int TestAgainst = (1 << PHYSICS_CLASS_SCENE) | (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_SOLID);
			tests::TWorldTraceOutput output;

			if (tests::SphereTrace(output, From, To, Radius, TestAgainst, NULL))
			{
				float DistanceScale = output.m_details.t;
				float DistanceToSurface = CastDistance * DistanceScale - UpDistance + Radius;

				if (DistanceToSurface > 0.0)
				{
					pCharacterOwner->m_PhysicsOffset.y = -DistanceToSurface;
				}
				else
				{
					pCharacterOwner->m_PhysicsOffset.y = Smooth(pCharacterOwner->m_PhysicsOffset.y, 0.0f, m_OffsetSmoothing, 0.05f, elapsed);
				}
			}
			else
			{
				pCharacterOwner->m_PhysicsOffset.y = Smooth(pCharacterOwner->m_PhysicsOffset.y, 0.0f, m_OffsetSmoothing, 0.05f, elapsed);
			}
		}
		else
		{
			pCharacterOwner->m_PhysicsOffset.y = Smooth(pCharacterOwner->m_PhysicsOffset.y, 0.0f, m_OffsetSmoothing, 0.05f, elapsed);
		}
	}

	pCharacterOwner->Mtx_SetWorldNoInterp(world, false);

	{
		const TArray<TPhantom*>& dPhantoms = GetOwner()->m_physicsRep->GetPhantoms();
		for (int iPhantom = 0, n = dPhantoms.Length(); iPhantom < n; ++iPhantom)
		{
			TPhantom* pPhantom = dPhantoms.At(iPhantom);
			pPhantom->Teleport(world, false);
		}
	}











	TTimerManager::PushTimer(__FILE__, __LINE__, "PostPhysics");
	TEventParams_PostPhysics postPhysics;
	m_owner->Event_PostPhysics(postPhysics);
	m_boundShapeManager.UpdateBounds();

	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Does nothing.
void physics::TCharacterProxy::Init() // FUNCTION: SHH 0x10f72d80
{
}
// Restores the starting collision settings and puts the proxy back into the world at its owner's position.
void physics::TCharacterProxy::Enable() // FUNCTION: SHH 0x10f72d90
{
	m_enabled = true;
	UpdateProps(m_startingProps);
	Teleport(m_owner->Mtx_GetPosition());
	AddToWorld(m_boundShapeManager.GetOrCreatePhantom());
	TPhysicsManager::Instance()->MoveToActiveList(this);
}
void physics::TCharacterProxy::Disable() // FUNCTION: SHH 0x10f72e40
{
	UpdateProps(m_disabledProps);
	m_enabled = false;
	RemoveFromWorld(m_boundShapeManager.GetOrCreatePhantom());
	TPhysicsManager::Instance()->RemoveFromActiveList(this);


















	ASSERT(rtti_cast<ICharacter>( m_owner ));
	ICharacter* pChar = (ICharacter*)m_owner;
	pChar->m_PhysicsOffset.y = 0.0f;
	m_OffsetSmoothing = 0.0f;
}
// Moves the proxy to a position in game units, without clearing its velocity.
void physics::TCharacterProxy::UpdatePosition(const TVector& position) // FUNCTION: SHH 0x10f72f40
{
	m_proxy->setPosition(ToHavokVector(position));
}
// Returns the proxy's position in game units. The Havok proxy must exist.
TVector physics::TCharacterProxy::GetPosition() const // FUNCTION: SHH 0x10f72f80
{
	return ToSlayerVector(m_proxy->getPosition());
}
// Moves the proxy to a position in Havok units, without clearing its velocity.
void physics::TCharacterProxy::UpdatePosition(const hkVector4& position) // FUNCTION: SHH 0x10f72fb0
{
	m_proxy->setPosition(position);
}
// Moves the proxy to a position, stops it, and checks again whether it stands on something.
void physics::TCharacterProxy::Teleport(const TVector& position) // FUNCTION: SHH 0x10f72fd0
{
	m_proxy->setPosition(ToHavokVector(position));
	m_proxy->setLinearVelocity(hkVector4(0.0f, 0.0f, 0.0f, 0.0f));

	hkVector4 down(0.0f, -1.0f, 0.0f, 0.0f);
	hkpSurfaceInfo groundInfo;
	m_proxy->checkSupport(down, groundInfo);

	m_bSupported = (groundInfo.m_supportedState == hkpSurfaceInfo::SUPPORTED);
	ICharacter* pChar = rtti_cast<ICharacter>(m_owner);
	pChar->m_DistanceToGround = groundInfo.m_surfaceDistance;













}
// Converts Havok's ground support state to the engine's own enum.
physics::TProxyMoveCheckInfo::TSupportedState physics::ConvertState(hkpSurfaceInfo::SupportedState state) // FUNCTION: SHH 0x10f73100
{
	switch (state)
	{
	case hkpSurfaceInfo::UNSUPPORTED:
		return TProxyMoveCheckInfo::Unsupported;
	case hkpSurfaceInfo::SLIDING:
		return TProxyMoveCheckInfo::Sliding;
	case hkpSurfaceInfo::SUPPORTED:
		return TProxyMoveCheckInfo::Supported;
	}
	ASSERT(FALSE);
	return TProxyMoveCheckInfo::Unsupported;
}
// Looks for a surface next to the proxy in a direction and gives its support state, normal and velocity.
void physics::TCharacterProxy::CheckMovement(physics::TProxyMoveCheckInfo& output, const TVector& direction) const // FUNCTION: SHH 0x10f73170
{
	hkpSurfaceInfo groundInfo;
	hkVector4 dir = CastVector(direction);
	dir.mul4(dir.lengthInverse3());
	m_proxy->checkSupport(dir, groundInfo);
	output.m_supportedState = ConvertState(groundInfo.m_supportedState);
	output.m_surfaceNormal = CastVector(groundInfo.m_surfaceNormal);
	output.m_surfaceVelocity = ToSlayerVector(groundInfo.m_surfaceVelocity);

}
// Returns the proxy's velocity in game units per second.
TVector physics::TCharacterProxy::GetVelocity() const // FUNCTION: SHH 0x10f73290
{
	return ToSlayerVector(m_proxy->getLinearVelocity());
}
// Returns the length of the proxy's velocity, in game units per second.
float physics::TCharacterProxy::GetSpeed() const // FUNCTION: SHH 0x10f732c0
{
	return GetVelocity().Length();
}
// Returns the radius of a sphere, cylinder or capsule bound in game units, or -1 for other shapes.
float physics::TCharacterProxy::GetBoundRadius(int boundHandle) // FUNCTION: SHH 0x10f732f0
{
	const hkpShape* pShape = m_boundShapeManager.GetBoundShape(boundHandle);
	if (pShape->m_type == HK_SHAPE_SPHERE)
	{
		const hkpSphereShape* pSphere = static_cast<const hkpSphereShape*>(pShape);
		return ToSlayerUnits(pSphere->getRadius());
	}
	if (pShape->m_type == HK_SHAPE_CYLINDER)
	{
		const hkpCylinderShape* pCylinder = static_cast<const hkpCylinderShape*>(pShape);
		return ToSlayerUnits(pCylinder->getCylinderRadius());
	}
	if (pShape->m_type == HK_SHAPE_CAPSULE)
	{
		const hkpCapsuleShape* pCapsule = static_cast<const hkpCapsuleShape*>(pShape);
		return ToSlayerUnits(pCapsule->getRadius());
	}
	return -1.0f;





}
// Gives the first end point of a cylinder or capsule in its own space, or the origin for a sphere.
void physics::TCharacterProxy::GetBoundEndPoint1(int boundHandle, TVector& ep1) // FUNCTION: SHH 0x10f73400
{
	const hkpShape* pShape = m_boundShapeManager.GetBoundShape(boundHandle);
	if (pShape->m_type == HK_SHAPE_SPHERE)
	{
		const hkpSphereShape* pSphere = static_cast<const hkpSphereShape*>(pShape);
		ep1 = TVector(0.0f, 0.0f, 0.0f);
	}
	else if (pShape->m_type == HK_SHAPE_CYLINDER)
	{
		const hkpCylinderShape* pCylinder = static_cast<const hkpCylinderShape*>(pShape);
		ep1 = ToSlayerVector(pCylinder->getVertex(0));
	}
	else if (pShape->m_type == HK_SHAPE_CAPSULE)
	{
		const hkpCapsuleShape* pCapsule = static_cast<const hkpCapsuleShape*>(pShape);
		ep1 = ToSlayerVector(pCapsule->getVertex(0));
	}








}
// Gives the second end point of a cylinder or capsule in its own space, or the origin for a sphere.
void physics::TCharacterProxy::GetBoundEndPoint2(int boundHandle, TVector& ep2) // FUNCTION: SHH 0x10f73580
{
	const hkpShape* pShape = m_boundShapeManager.GetBoundShape(boundHandle);
	if (pShape->m_type == HK_SHAPE_SPHERE)
	{
		const hkpSphereShape* pSphere = static_cast<const hkpSphereShape*>(pShape);
		ep2 = TVector(0.0f, 0.0f, 0.0f);
	}
	else if (pShape->m_type == HK_SHAPE_CYLINDER)
	{
		const hkpCylinderShape* pCylinder = static_cast<const hkpCylinderShape*>(pShape);
		ep2 = ToSlayerVector(pCylinder->getVertex(1));
	}
	else if (pShape->m_type == HK_SHAPE_CAPSULE)
	{
		const hkpCapsuleShape* pCapsule = static_cast<const hkpCapsuleShape*>(pShape);
		ep2 = ToSlayerVector(pCapsule->getVertex(1));
	}










}
// Returns the proxy's position in game units, or zero if there is no Havok proxy.
TVector physics::TCharacterProxy::GetSlayerPosition() const // FUNCTION: SHH 0x10f73700
{
	if (m_proxy)
		return ToSlayerVector(m_proxy->getPosition());
	return TVector::ZERO;
}


// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x10f76350 ??1TCollisionRep@physics@@MAE@XZ
// FUNCTION: SHH 0x10f766a0 ??_ETCharacterProxy@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f766e0 ?lengthInverse3@hkVector4@@QBEMXZ
// FUNCTION: SHH 0x10f769f0 ??_GhkpCdPointCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f76a50 ?deallocateChunkConstSize@hkThreadMemory@@QAEXPAXHW4HK_MEMORY_CLASS@@@Z
// FUNCTION: SHH 0x10f76af0 ?constSizeToRow@hkThreadMemory@@SAHH@Z
// FUNCTION: SHH 0x10f76c90 ??1hkpCdPointCollector@@UAE@XZ
// FUNCTION: SHH 0x10f76cb0 ??0hkpAllCdPointCollector@@QAE@XZ
// FUNCTION: SHH 0x10f76d80 ??_GhkpAllCdPointCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f76e40 ??0hkpSurfaceInfo@@QAE@XZ
// FUNCTION: SHH 0x10f77020 ??1TCharacterProxyPointCollector@physics@@UAE@XZ
// FUNCTION: SHH 0x10f770a0 ??_GTCharacterProxyPointCollector@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f772c0 ??0?$TArray@UTBoundTransform@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f77340 ??1?$TArray@UTBoundTransform@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f77440 ?Reset@?$TArray@UTBoundTransform@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10f77500 ?OnHeapSwitch@?$TArray@UTBoundTransform@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f77540 ?OnHeapReset@?$TArray@UTBoundTransform@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f77610 ?SetAllocLength@?$TArray@UTBoundTransform@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10f77e60 ??_EhkpCharacterProxyListener@@UAEPAXI@Z
// FUNCTION: SHH 0x10f77ea0 ??_GTCharacterProxyListener@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f77f10 ??$Delete@UTCharacterProxyListener@physics@@@operator_new@@YAXPAUTCharacterProxyListener@physics@@@Z
// FUNCTION: SHH 0x10f77f60 ??_G?$TArray@UTBoundTransform@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f78010 ?At@?$TArray@UTBoundTransform@physics@@@@QBEABUTBoundTransform@physics@@H@Z
// FUNCTION: SHH 0x10f78100 ?Add@?$TArray@UTBoundTransform@physics@@@@QAEHABUTBoundTransform@physics@@@Z
// FUNCTION: SHH 0x10f782c0 ?Erase@?$TArray@UTBoundTransform@physics@@@@QAEXPAUTBoundTransform@physics@@0@Z
// FUNCTION: SHH 0x10f783b0 ?Allocate@?$TArray@UTBoundTransform@physics@@@@CAPAUTBoundTransform@physics@@H@Z
// FUNCTION: SHH 0x10f78400 ??$Destroy@PAUTBoundTransform@physics@@@opt@@YAXPAUTBoundTransform@physics@@0@Z
// FUNCTION: SHH 0x10f78460 ??$UninitializedCopy@PAUTBoundTransform@physics@@PAU12@@opt@@YAXPAUTBoundTransform@physics@@00@Z
// FUNCTION: SHH 0x10f78590 ?Expand@?$TArray@UTBoundTransform@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10f78630 ?MoveToNewBuffer@?$TArray@UTBoundTransform@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10f786b0 ??$MoveOpt@PAUTBoundTransform@physics@@PAU12@@detail@opt@@YAXPAUTBoundTransform@physics@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f78770 ??_ETCharacterProxyListener@physics@@W7AEPAXI@Z









// FUNCTION: SHH 0x10f77890 ??1?$hkArray@PAVhkpShape@@@@QAE@XZ

// FUNCTION: SHH 0x10f778b0 ?pushBack@?$hkArray@PAVhkpShape@@@@QAEXABQAVhkpShape@@@Z

// FUNCTION: SHH 0x10f78520 ?releaseMemory@?$hkArray@PAVhkpShape@@@@IAEXXZ

// FUNCTION: SHH 0x10f77fa0 ?releaseMemory@?$hkArray@UhkpRootCdPoint@@@@IAEXXZ


// FUNCTION: SHH 0x10f76fd0 ?Instance@TPhysicsManager@physics@@SAPAU12@XZ
// FUNCTION: SHH 0x10f77780 ??$InstantiateHavokClass@VhkpTransformShape@@PAVhkpShape@@VhkTransform@@@factory@physics@@YAPAVhkpTransformShape@@AAPAVhkpShape@@AAVhkTransform@@@Z
// FUNCTION: SHH 0x10f77840 ??3hkpTransformShape@@SAXPAX@Z
// FUNCTION: SHH 0x10f77920 ??$InstantiateHavokClass@VhkpListShape@@PAPAVhkpShape@@H@factory@physics@@YAPAVhkpListShape@@AAPAPAVhkpShape@@AAH@Z
// FUNCTION: SHH 0x10f779e0 ??$InstantiateHavokClass@VhkpSphereShape@@M@factory@physics@@YAPAVhkpSphereShape@@AAM@Z
// FUNCTION: SHH 0x10f77aa0 ??$InstantiateHavokClass@VhkpCapsuleShape@@VhkVector4@@V2@M@factory@physics@@YAPAVhkpCapsuleShape@@AAVhkVector4@@0AAM@Z
// FUNCTION: SHH 0x10f77b60 ??$InstantiateHavokClass@VhkpCylinderShape@@VhkVector4@@V2@M@factory@physics@@YAPAVhkpCylinderShape@@AAVhkVector4@@0AAM@Z
// FUNCTION: SHH 0x10f77c30 ??$InstantiateHavokClass@VhkpCharacterProxy@@VhkpCharacterProxyCinfo@@@factory@physics@@YAPAVhkpCharacterProxy@@AAVhkpCharacterProxyCinfo@@@Z
// FUNCTION: SHH 0x10f77cf0 ??3hkpCharacterProxy@@SAXPAX@Z
// FUNCTION: SHH 0x10f77d40 ??$InstantiateHavokClass@UTCharacterProxyListener@physics@@QAUTCharacterProxy@2@@factory@physics@@YAPAUTCharacterProxyListener@1@ABQAUTCharacterProxy@1@@Z
// FUNCTION: SHH 0x10f77160 ??1TEventParams_PostPhysics@@QAE@XZ
