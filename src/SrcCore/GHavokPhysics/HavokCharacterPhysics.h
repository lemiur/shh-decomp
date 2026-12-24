#ifndef HAVOKCHARACTERPHYSICS_H
#define HAVOKCHARACTERPHYSICS_H

#include "StdRtti.h"
#include "StdAssert.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdMathVector.h"
#include "StdDynArray.hpp"
#include "../GCore/GOPhysics.h"
#include "../GCore/GObjects/GPhysicsData.h"

class hkpShape;
class hkpTransformShape;
class hkpShapePhantom;
class hkpListShape;
class hkpCharacterProxy;
class hkVector4;
struct IObject;
struct TGMAttachment; struct TBoundBox;








#define BOUNDSHAPE_FLAG_HAS_ATTACHMENT 0x10
#define BOUNDSHAPE_FLAG_HAS_BONE 0x20
#define BOUNDSHAPE_FLAG_HAS_OFFSET 0x40
#define BOUNDSHAPE_FLAG_NONE 0
#define BOUNDSHAPE_FLAG_VALID 2
#define BOUNDSHAPE_FLAG_UPDATING 4
#define BOUNDSHAPE_FLAG_IN_PHANTOM 8
#define BOUNDSHAPE_FLAG_BOUND_NO_TRANSFORM 0x80

namespace physics
{
struct TCharacterProxy;
struct TCharacterProxyListener;
struct TProxyMoveCheckInfo;
















// Describes one collision bound of a character: its owner, collision class, group and offset, and the bone or
// attachment it follows. Subclasses create the Havok shape and add its size.
struct TBoundShapeSetupData : public TRTTI /* +0x0 */
{
	RTTI_DECLARE_NO_ID(TBoundShapeSetupData, TRTTI) // FUNCTION: SHH 0x10573400 // FUNCTION: SHH 0x10573430 // FUNCTION: SHH 0x105734d0 // FUNCTION: SHH 0x10573500
	IObject* m_pOwner; /* +0x004 */
	TIDString m_idsBoneOrAttachmentName; /* +0x008 */
	TGMAttachment* m_pAttachment; /* +0x014 */
	TMatrix4 m_offset; /* +0x020 */
	int m_boneIndex; /* +0x060 */
	bool m_bBoundToAttachment; /* +0x064 */
	bool m_bStartBoundUpdate; /* +0x065 */
	hkpShape* m_pShape; /* +0x068 */
	PHYSICS_CLASS m_myClass; /* +0x06C */
	unsigned int m_groupID; /* +0x070 */
	virtual hkpShape* CreateShape() = 0; // vtbl slot 5
	void SetPhysicsClass(PHYSICS_CLASS myClass) { m_myClass = myClass; }
	void SetOffset(const TMatrix4& offset) { m_offset = offset; }
	bool Init(); // havokcharacterphysics.cpp:158
	unsigned int GetFlags() const; // havokcharacterphysics.cpp:196
	hkpShape* GetShape() const { ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data")); return m_pShape; } // FUNCTION: SHH 0x10f75860
	IObject* GetOwner() const { ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data")); return m_pOwner; } // FUNCTION: SHH 0x10f74fb0
	TGMAttachment* GetAttachment() const { ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data")); return m_pAttachment; } // FUNCTION: SHH 0x10f751e0
	const TMatrix4& GetOffset() const { ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data")); return m_offset; } // FUNCTION: SHH 0x10f75410
	int GetBoneIndex() const { ASSERTMSG(m_pShape != NULL, TString("You are trying to set up a bound with invalid or uninitialized set up data")); return m_boneIndex; } // FUNCTION: SHH 0x10f75640
	PHYSICS_CLASS GetPhysicsClass() const { return m_myClass; }
	void RemoveShapeReference(); // havokcharacterphysics.cpp:229
	EBoundType GetBoundType(); // havokcharacterphysics.cpp:238

	unsigned int GetGroupID() { return m_groupID; }
	TBoundShapeSetupData(unsigned int groupdID, const TMatrix4& offset, bool bBoundToAttachment, TIDString boneOrAttachmentName, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate)
		: m_pOwner(pOwner), m_idsBoneOrAttachmentName(boneOrAttachmentName), m_pAttachment(0), m_offset(offset), m_boneIndex(-1), m_bBoundToAttachment(bBoundToAttachment), m_bStartBoundUpdate(bStartBoundUpdate), m_pShape(0), m_myClass(myClass), m_groupID(groupdID)
	{
	}
	TBoundShapeSetupData(unsigned int groupdID, const TMatrix4& offset, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10573780
		: m_pOwner(pOwner), m_idsBoneOrAttachmentName(TIDStringLiteral("THISISANINVALIDBOUNDNAME")), m_pAttachment(0), m_offset(offset), m_boneIndex(-1), m_bBoundToAttachment(false), m_bStartBoundUpdate(bStartBoundUpdate), m_pShape(0), m_myClass(myClass), m_groupID(groupdID)
	{
	}
	virtual ~TBoundShapeSetupData() { if (m_pShape) RemoveShapeReference(); }
}; // sizeof 0x80




















// One collision bound of a character: its setup data, which it owns, and flags that say whether it is valid,
// follows its bone and is part of the phantom.
struct TBoundShape
{
protected:
	friend struct TBoundTransform; friend struct TBoundShapeManager;
	physics::TBoundShapeSetupData* m_pSetupData; /* +0x000 */
	unsigned int m_operationFlags; /* +0x004 */
	hkpShape* GetShape() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetShape(); } // FUNCTION: SHH 0x10f75750
	void SetOperationsFlags(const unsigned int& operationFlags) { m_operationFlags = operationFlags; }
	const unsigned int& GetOperationFlags() { return m_operationFlags; }
	void AddOperationFlag(const unsigned int& operationFlags) { ASSERTMSG(!((operationFlags == BOUNDSHAPE_FLAG_NONE)||(operationFlags & BOUNDSHAPE_FLAG_VALID)||(operationFlags & BOUNDSHAPE_FLAG_BOUND_NO_TRANSFORM)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName")); m_operationFlags |= operationFlags; } // FUNCTION: SHH 0x10f75970
	void RemoveOperationFlag(const unsigned int& operationFlags) { ASSERTMSG(!((operationFlags == BOUNDSHAPE_FLAG_NONE)||(operationFlags & BOUNDSHAPE_FLAG_VALID)||(operationFlags & BOUNDSHAPE_FLAG_BOUND_NO_TRANSFORM)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName")); m_operationFlags &= ~operationFlags; } // FUNCTION: SHH 0x10f75ab0
	void SetUpBound(physics::TBoundShapeSetupData* pInitInfo); // havokcharacterphysics.cpp:330
	void RemoveBound(); // havokcharacterphysics.cpp:259
	void SetPhysicsClass(PHYSICS_CLASS myClass) { m_pSetupData->SetPhysicsClass(myClass); }
	IObject* GetOwner() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetOwner(); } // FUNCTION: SHH 0x10f74e90
	TGMAttachment* GetAttachment() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetAttachment(); } // FUNCTION: SHH 0x10f750c0
	const TMatrix4& GetOffset() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetOffset(); } // FUNCTION: SHH 0x10f752f0
	int GetBoneIndex() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetBoneIndex(); } // FUNCTION: SHH 0x10f75520
	EBoundType GetBoundType() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetBoundType(); } // FUNCTION: SHH 0x10575080
	physics::TBoundShapeSetupData* GetSetupData() { return m_pSetupData; }
public:




	TBoundShape() : m_pSetupData(0), m_operationFlags(BOUNDSHAPE_FLAG_NONE) {}
	~TBoundShape() { RemoveBound(); }
	bool BoundInited() { return m_pSetupData != 0; }
	void GetSlayerTransform(TMatrix4& chararacterLocalTransform); // havokcharacterphysics.cpp:272
	bool BoundValid() { return (m_operationFlags & BOUNDSHAPE_FLAG_VALID) > 0; }
	bool BoundUpdating() { ASSERTMSG(((m_operationFlags != BOUNDSHAPE_FLAG_NONE)&&(m_operationFlags & BOUNDSHAPE_FLAG_VALID)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName")); return (m_operationFlags & BOUNDSHAPE_FLAG_UPDATING) > 0; } // FUNCTION: SHH 0x10574a50
	bool BoundInPhantom() { ASSERTMSG(((m_operationFlags != BOUNDSHAPE_FLAG_NONE)&&(m_operationFlags & BOUNDSHAPE_FLAG_VALID)), TString("USE OF PROTECTED FLAG IN BOUND SHAPE functionName")); return (m_operationFlags & BOUNDSHAPE_FLAG_IN_PHANTOM) > 0; } // FUNCTION: SHH 0x10574cf0
	PHYSICS_CLASS GetPhysicsClass() const { return m_pSetupData->GetPhysicsClass(); }
	unsigned int GetGroupID() { ASSERTMSG(m_pSetupData, TString("Invalid access TBoundShape not yet inited in functionName")); return m_pSetupData->GetGroupID(); } // FUNCTION: SHH 0x10f75fd0
	void UpdateBoundOffset(const TMatrix4& offset); // havokcharacterphysics.cpp:336
}; // sizeof 0x8

// A bound together with the Havok transform shape that places it. An empty one is a free slot.
struct TBoundTransform
{
protected:
	friend struct TBoundShapeManager;
	hkpTransformShape* m_pTransformShape; /* +0x000 */
	physics::TBoundShape* m_pBoundShape; /* +0x004 */
	unsigned int m_myKey; /* +0x008 */
	hkpTransformShape* GetTransformShape() { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pTransformShape; } // FUNCTION: SHH 0x10f75c60
	void SetBoundInPhantom(bool bInPhantom); // havokcharacterphysics.cpp:408
	void SetBoundUpdating(bool bBoundUpdating); // havokcharacterphysics.cpp:389
	void SetUpBoundTransfom(physics::TBoundShape* pBoundShape); // havokcharacterphysics.cpp:350
	void UpdateTransformShape(); // havokcharacterphysics.cpp:362
	void RemoveBoundTransform(); // havokcharacterphysics.cpp:375
	void SetPhysicsClass(PHYSICS_CLASS myClass) { m_pBoundShape->SetPhysicsClass(myClass); }
	physics::TBoundShapeSetupData* GetSetupData() const { return m_pBoundShape ? m_pBoundShape->GetSetupData() : 0; }
	const hkpShape* GetBoundShape() const { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pBoundShape->GetShape(); } // FUNCTION: SHH 0x10f76230
	void SetShapeKey(unsigned int shapeKey) { m_myKey = shapeKey; }
	unsigned int GetShapeKey() { return m_myKey; }
public:

	bool BoundValid() const { return m_pBoundShape && m_pBoundShape->BoundValid(); }
	bool BoundUpdating() const { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pBoundShape->BoundUpdating(); } // FUNCTION: SHH 0x10574930
	bool BoundInPhantom() const { return m_pBoundShape && m_pBoundShape->BoundInPhantom(); }
	PHYSICS_CLASS GetPhysicsClass() const { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pBoundShape->GetPhysicsClass(); } // FUNCTION: SHH 0x10f75d80
	EBoundType GetBoundType() const { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pBoundShape->GetBoundType(); } // FUNCTION: SHH 0x10574f60
	unsigned int GetGroupID() const { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); return m_pBoundShape->GetGroupID(); } // FUNCTION: SHH 0x10f75eb0
	void UpdateBoundOffset(const TMatrix4& offset) { ASSERTMSG(m_pTransformShape && m_pBoundShape, TString("TBoundTransform referenced without initialization")); m_pBoundShape->UpdateBoundOffset(offset); } // FUNCTION: SHH 0x105752e0
	TBoundTransform() : m_pTransformShape(0), m_pBoundShape(0), m_myKey(0xffffffff) {}
	~TBoundTransform() { RemoveBoundTransform(); } // FUNCTION: SHH 0x10f75c40
	TBoundTransform(const physics::TBoundTransform& other); // havokcharacterphysics.cpp:402
}; // sizeof 0xC



// Owns the bounds of one character and the Havok phantom built from them. A bound is known by its handle, the
// index in the list, and collides only once it is added to the phantom.
struct TBoundShapeManager
{
protected:
	friend struct TCharacterProxy;
	TArray<physics::TBoundTransform> m_dBoundTransforms; /* +0x000 */
	hkpShapePhantom* m_pPhantom; /* +0x020 */
	IObject* m_pOwner; /* +0x024 */
	physics::TCharacterProxy* m_pProxyOwner; /* +0x028 */
	hkpListShape* m_pListShape; /* +0x02C */
	int m_numerOfBoundsInThePhantom; /* +0x030 */
	void CreatePhantom(); // havokcharacterphysics.cpp:423
	void DestroyPhantom(); // havokcharacterphysics.cpp:619
	void SetupListShape(hkpListShape** ppListShape); // havokcharacterphysics.cpp:510
	void UpdatePhantomShape(); // havokcharacterphysics.cpp:600
	physics::TBoundShapeSetupData* GetSetupData(int boundHandle) { return m_dBoundTransforms[boundHandle].GetSetupData(); }
	const hkpShape* GetBoundShape(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); return m_dBoundTransforms[boundHandle].GetBoundShape(); } // FUNCTION: SHH 0x10f77180
	hkpShape* GetListShape() const { return (hkpShape*)m_pListShape; }
	hkpShapePhantom* GetOrCreatePhantom() { if (!m_pPhantom) CreatePhantom(); return m_pPhantom; }
public:



	void CalculateGroupBound(unsigned int groupID, TBoundBox& bbox) const; // havokcharacterphysics.cpp:656
	const hkpShapePhantom* GetPhantom() const { return m_pPhantom; }
	int AddBoundShape(physics::TBoundShapeSetupData* pBoundShapeSetupData); // havokcharacterphysics.cpp:459
	// Deletes a bound and frees its handle for reuse. The phantom keeps its old shape until it is rebuilt.
	void RemoveBoundShape(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); m_dBoundTransforms.At(boundHandle).RemoveBoundTransform(); } // FUNCTION: SHH 0x105746b0
	bool AddBoundShapeToPhantom(int boundHandle); // havokcharacterphysics.cpp:485
	void RemoveBoundShapeFromPhantom(int boundHandle); // havokcharacterphysics.cpp:545
	void SetBoundUpdating(int boundHandle, bool bBoundUpdating) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); m_dBoundTransforms.At(boundHandle).SetBoundUpdating(bBoundUpdating); } // FUNCTION: SHH 0x10574570
	void ChangeFilterInfo(int boundHandle, PHYSICS_CLASS myClass); // havokcharacterphysics.cpp:675
	PHYSICS_CLASS GetPhysicsClass(int boundHandle) const { return m_dBoundTransforms[boundHandle].GetPhysicsClass(); }
	bool BoundShapeExists(int boundHandle); // havokcharacterphysics.cpp:565
	bool BoundShapeInPhantom(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); return m_dBoundTransforms[boundHandle].BoundInPhantom(); } // FUNCTION: SHH 0x10574b80
	int NumberOfBoundShapes() const { return m_dBoundTransforms.Length(); }
	void UpdateBounds(); // havokcharacterphysics.cpp:575
	void RemoveAllBounds(); // havokcharacterphysics.cpp:590
	int GetNumberOfBoundsInPhantom() { return m_numerOfBoundsInThePhantom; }
	EBoundType GetBoundType(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); return m_dBoundTransforms[boundHandle].GetBoundType(); } // FUNCTION: SHH 0x10574e20
	void SetCharacerProxy(physics::TCharacterProxy* pProxyOwner) { ASSERTMSG(m_pProxyOwner == NULL, TString("TBoundShapeManager already has a character proxy")); m_pProxyOwner = pProxyOwner; } // FUNCTION: SHH 0x10f76380
	unsigned int GetGroupID(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); return m_dBoundTransforms[boundHandle].GetGroupID(); } // FUNCTION: SHH 0x10f760f0
	void ChangeGroupFilterInfo(unsigned int groupID, PHYSICS_CLASS myClass); // havokcharacterphysics.cpp:633
	bool GroupIDExists(unsigned int groupID); // havokcharacterphysics.cpp:644
	bool BoundUpdating(int boundHandle) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); return m_dBoundTransforms[boundHandle].BoundUpdating(); } // FUNCTION: SHH 0x105747f0
	void UpdateBoundOffset(int boundHandle, const TMatrix4& offset) { ASSERTMSG((boundHandle < m_dBoundTransforms.Length())&&(boundHandle >= 0), TString("Invalid TBoundHandle in functionName")); m_dBoundTransforms[boundHandle].UpdateBoundOffset(offset); } // FUNCTION: SHH 0x105751a0
	TBoundShapeManager(IObject* pOwner, physics::TCharacterProxy* pProxyOwner)
		: m_pPhantom(0), m_pOwner(pOwner), m_pProxyOwner(pProxyOwner), m_pListShape(0), m_numerOfBoundsInThePhantom(0)
	{
		m_dBoundTransforms.SetAllocLength(20);
	}
	~TBoundShapeManager() { RemoveAllBounds(); DestroyPhantom(); } // FUNCTION: SHH 0x10f764a0
}; // sizeof 0x34


// Setup data for a sphere bound with a radius.
struct TBoundSphereSetupData : public physics::TBoundShapeSetupData /* +0x0 */
{
protected:
	virtual hkpShape* CreateShape(); // override, havokcharacterphysics.cpp:685
	float m_radius; /* +0x080 */
public:
	RTTI_DECLARE_NO_ID(TBoundSphereSetupData, physics::TBoundShapeSetupData) // FUNCTION: SHH 0x105735d0 // FUNCTION: SHH 0x10573600 // FUNCTION: SHH 0x10573680 // FUNCTION: SHH 0x105736b0
	float GetRadius() { return m_radius; }
	TBoundSphereSetupData(unsigned int groupdID, const TMatrix4& offset, float radius, bool bBoundToAttachment, TIDString boneOrAttachmentName, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate)
		: TBoundShapeSetupData(groupdID, offset, bBoundToAttachment, boneOrAttachmentName, pOwner, myClass, bStartBoundUpdate), m_radius(radius)
	{
	}
	TBoundSphereSetupData(unsigned int groupdID, float radius, const TMatrix4& offset, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate)
		: TBoundShapeSetupData(groupdID, offset, pOwner, myClass, bStartBoundUpdate), m_radius(radius)
	{
	}
}; // sizeof 0x90
// Shared base of the capsule and cylinder bounds: adds two end points and a second bone or attachment.
struct TBoundCapsuleCylinderSetupData : public physics::TBoundSphereSetupData /* +0x0 */
{
protected:
	virtual hkpShape* CreateShape(); // override, havokcharacterphysics.cpp:720
	TGMAttachment* m_pAttachment2; /* +0x090 */
	int m_boneIndex2; /* +0x094 */
	TIDString m_idsBoneOrAttachment2Name; /* +0x098 */
	TVector m_ep1; /* +0x0B0 */
	TVector m_ep2; /* +0x0C0 */
	bool m_bEndPointConstructor; /* +0x0D0 */
public:
	RTTI_DECLARE_NO_ID(TBoundCapsuleCylinderSetupData, physics::TBoundSphereSetupData) // FUNCTION: SHH 0x10573aa0 // FUNCTION: SHH 0x10573ad0 // FUNCTION: SHH 0x10573b50 // FUNCTION: SHH 0x10573b80
	const TIDString& GetEndpoint2NameData() { return m_idsBoneOrAttachment2Name; }
	TGMAttachment* GetEndpoint2Attachment() { return m_pAttachment2; }
	int GetEndpoint2BoneIndex() { return m_boneIndex2; }
	const TVector& GetEndpoint1() { return m_ep1; }
	const TVector& GetEndpoint2() { return m_ep2; }
	TBoundCapsuleCylinderSetupData(unsigned int groupdID, const TMatrix4& offset, float radius, bool bBoundToAttachment, TIDString name1, TIDString name2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10573f90
		: TBoundSphereSetupData(groupdID, offset, radius, bBoundToAttachment, name1, pOwner, myClass, bStartBoundUpdate),
		  m_pAttachment2(0), m_boneIndex2(-1), m_idsBoneOrAttachment2Name(name2), m_ep1(0.0f, 0.0f, 0.0f), m_ep2(0.0f, 0.0f, 0.0f), m_bEndPointConstructor(false)
	{
	}
	TBoundCapsuleCylinderSetupData(unsigned int groupdID, const TMatrix4& offset, float radius, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10573dd0
		: TBoundSphereSetupData(groupdID, radius, offset, pOwner, myClass, bStartBoundUpdate),
		  m_pAttachment2(0), m_boneIndex2(-1), m_idsBoneOrAttachment2Name(TIDStringLiteral("THISISANINVALIDBOUNDNAME")), m_ep1(ep1), m_ep2(ep2), m_bEndPointConstructor(false)
	{
	}
	TBoundCapsuleCylinderSetupData(bool bBoundToAttachment, TIDString name, unsigned int groupdID, const TMatrix4& offset, float radius, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10573880
		: TBoundSphereSetupData(groupdID, radius, offset, pOwner, myClass, bStartBoundUpdate),
		  m_pAttachment2(0), m_boneIndex2(-1), m_idsBoneOrAttachment2Name(TIDStringLiteral("THISISANINVALIDBOUNDNAME")), m_ep1(ep1), m_ep2(ep2), m_bEndPointConstructor(true)
	{
		m_idsBoneOrAttachment2Name = name;
		m_bBoundToAttachment = bBoundToAttachment;
	}
}; // sizeof 0xE0
// Setup data for a capsule bound, given by two bone or attachment names or by two points.
struct TBoundCapsuleSetupData : public physics::TBoundCapsuleCylinderSetupData /* +0x0 */
{
protected:
	virtual hkpShape* CreateShape(); // override, havokcharacterphysics.cpp:692
public:
	RTTI_DECLARE_NO_ID(TBoundCapsuleSetupData, physics::TBoundCapsuleCylinderSetupData) // FUNCTION: SHH 0x105742f0 // FUNCTION: SHH 0x10574320 // FUNCTION: SHH 0x105743a0 // FUNCTION: SHH 0x105743d0
	TBoundCapsuleSetupData(unsigned int groupdID, const TMatrix4& offset, float radius, bool bBoundToAttachment, TIDString name1, TIDString name2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10574490
		: TBoundCapsuleCylinderSetupData(groupdID, offset, radius, bBoundToAttachment, name1, name2, pOwner, myClass, bStartBoundUpdate)
	{
	}
	TBoundCapsuleSetupData(unsigned int groupdID, float radius, const TMatrix4& offset, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10574430
		: TBoundCapsuleCylinderSetupData(groupdID, offset, radius, ep1, ep2, pOwner, myClass, bStartBoundUpdate)
	{
	}
	TBoundCapsuleSetupData(bool bBoundToAttachment, TIDString name, unsigned int groupdID, float radius, const TMatrix4& offset, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate)
		: TBoundCapsuleCylinderSetupData(bBoundToAttachment, name, groupdID, offset, radius, ep1, ep2, pOwner, myClass, bStartBoundUpdate)
	{
	}
}; // sizeof 0xE0
// Setup data for a cylinder bound, given by two bone or attachment names or by two points.
struct TBoundCylinderSetupData : public physics::TBoundCapsuleCylinderSetupData /* +0x0 */
{
protected:
	virtual hkpShape* CreateShape(); // override, havokcharacterphysics.cpp:706
public:
	RTTI_DECLARE_NO_ID(TBoundCylinderSetupData, physics::TBoundCapsuleCylinderSetupData) // FUNCTION: SHH 0x10573c90 // FUNCTION: SHH 0x10573cc0 // FUNCTION: SHH 0x10573d40 // FUNCTION: SHH 0x10573d70
	TBoundCylinderSetupData(unsigned int groupdID, const TMatrix4& offset, float radius, bool bBoundToAttachment, TIDString name1, TIDString name2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10574210
		: TBoundCapsuleCylinderSetupData(groupdID, offset, radius, bBoundToAttachment, name1, name2, pOwner, myClass, bStartBoundUpdate)
	{
	}
	TBoundCylinderSetupData(unsigned int groupdID, float radius, const TMatrix4& offset, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate) // FUNCTION: SHH 0x10573f30
		: TBoundCapsuleCylinderSetupData(groupdID, offset, radius, ep1, ep2, pOwner, myClass, bStartBoundUpdate)
	{
	}
	TBoundCylinderSetupData(bool bBoundToAttachment, TIDString name, unsigned int groupdID, float radius, const TMatrix4& offset, const TVector& ep1, const TVector& ep2, IObject* pOwner, PHYSICS_CLASS myClass, bool bStartBoundUpdate)
		: TBoundCapsuleCylinderSetupData(bBoundToAttachment, name, groupdID, offset, radius, ep1, ep2, pOwner, myClass, bStartBoundUpdate)
	{
	}
}; // sizeof 0xE0
// A character's body in the physics world, which slides along obstacles and carries its collision bounds.
struct TCharacterProxy : public physics::TCollisionRep /* +0x0 */, public TEntityNode<physics::TCharacterProxy> /* +0x1C */
{
	RTTI_DECLARE_NO_ID(TCharacterProxy, physics::TCollisionRep) // FUNCTION: SHH 0x10f76510 // FUNCTION: SHH 0x10f76540 // FUNCTION: SHH 0x10f765c0 // FUNCTION: SHH 0x10f765f0
	TCharacterProxy(IObject* owner, const physics::TCharacterProxyProps& props); // havokcharacterphysics.cpp:797
	virtual ~TCharacterProxy(); // override, havokcharacterphysics.cpp:804
	void Init(); // havokcharacterphysics.cpp:1096
	void UpdatePosition(const hkVector4& position); // havokcharacterphysics.cpp:1155
	void UpdatePosition(const TVector& position); // havokcharacterphysics.cpp:1140
	void PreStep(float elapsed); // havokcharacterphysics.cpp:896
	void PostStep(float elapsed); // havokcharacterphysics.cpp:1003
	TVector GetPosition() const; // havokcharacterphysics.cpp:1150
	virtual void Enable(); // override, havokcharacterphysics.cpp:1104
	virtual void Disable(); // override, havokcharacterphysics.cpp:1120
	void UpdateProps(const physics::TCharacterProxyProps& props); // havokcharacterphysics.cpp:882
	void Teleport(const TVector& position); // havokcharacterphysics.cpp:1165
	void CheckMovement(physics::TProxyMoveCheckInfo& output, const TVector& direction) const; // havokcharacterphysics.cpp:1197
	const physics::TCharacterProxyProps& GetProps() const { return m_props; }
	virtual unsigned int GetPhysClass() const { return m_props.m_myClass; } // FUNCTION: SHH 0x10f76610
	virtual void* GetUserData() const { return m_props.m_userData; } // FUNCTION: SHH 0x10f76630
	hkpCharacterProxy* GetProxy() const { return m_proxy; }
	TVector GetVelocity() const; // havokcharacterphysics.cpp:1208
	float GetSpeed() const; // havokcharacterphysics.cpp:1213
	bool ShouldAttachToGround() const { return m_attachToGround; }
	void SetAttachToGround(bool attach) { m_attachToGround = attach; }
	int AddBoundShape(physics::TBoundShapeSetupData* pBoundShapeSetupData) { return m_boundShapeManager.AddBoundShape(pBoundShapeSetupData); }
	void RemoveBoundShape(int boundHandle) { m_boundShapeManager.RemoveBoundShape(boundHandle); }
	bool AddBoundShapeToPhantom(int boundHandle); // havokcharacterphysics.cpp:859
	void RemoveBoundShapeFromPhantom(int boundHandle); // havokcharacterphysics.cpp:873
	void SetBoundUpdating(int boundHandle, bool bBoundUpdating) { m_boundShapeManager.SetBoundUpdating(boundHandle, bBoundUpdating); }
	void ChangeFilterInfo(int boundHandle, PHYSICS_CLASS myClass) { m_boundShapeManager.ChangeFilterInfo(boundHandle, myClass); }
	void ChangeGroupFilterInfo(unsigned int groupID, PHYSICS_CLASS myClass) { m_boundShapeManager.ChangeGroupFilterInfo(groupID, myClass); }
	bool BoundShapeExists(int boundHandle) { return m_boundShapeManager.BoundShapeExists(boundHandle); }
	bool BoundShapeInPhantom(int boundHandle) { return m_boundShapeManager.BoundShapeInPhantom(boundHandle); }
	int NumberOfBoundShapes() { return m_boundShapeManager.NumberOfBoundShapes(); }
	void RemoveAllBound() { m_boundShapeManager.RemoveAllBounds(); }
	int GetNumberOfBoundsInPhantom() { return m_boundShapeManager.GetNumberOfBoundsInPhantom(); }
	EBoundType GetBoundType(int boundHandle) { return m_boundShapeManager.GetBoundType(boundHandle); }
	unsigned int GetGroupID(int boundHandle) { return m_boundShapeManager.GetGroupID(boundHandle); }
	float GetBoundRadius(int boundHandle); // havokcharacterphysics.cpp:1218
	void GetBoundEndPoint1(int boundHandle, TVector& ep1); // havokcharacterphysics.cpp:1242
	void GetBoundEndPoint2(int boundHandle, TVector& ep2); // havokcharacterphysics.cpp:1267
	bool GroupIDExists(unsigned int groupID) { return m_boundShapeManager.GroupIDExists(groupID); }
	bool BoundUpdating(int boundHandle) { return m_boundShapeManager.BoundUpdating(boundHandle); }
	void UpdateBoundOffset(int boundHandle, const TMatrix4& offset) { m_boundShapeManager.UpdateBoundOffset(boundHandle, offset); }
	void OffsetProxy(const TVector& offset, float timeToSetOffset) { m_newOffset = offset; m_timer = 0.0f; m_totalTime = timeToSetOffset; }
	TVector GetSlayerPosition() const; // havokcharacterphysics.cpp:1294
	virtual bool IsEnable() { return TCollisionRep::IsEnabled() && m_proxy != 0; } // FUNCTION: SHH 0x10f76650
	void SetTranslationEnabled(bool bEnable) { m_bTranslationEnabled = bEnable; }
	bool GetTranslationEnabled() { return m_bTranslationEnabled; }
	const physics::TBoundShapeManager& GetBoundShapeManager() const { return m_boundShapeManager; }
	bool IsSupported() { return m_bSupported; }
	float GetVerticalOffset() const; hkpShape* GetProxyShape() const { return m_boundShapeManager.GetListShape(); } // havokcharacterphysics.cpp:854
protected:
	void CreateHavokProxy(); // havokcharacterphysics.cpp:809
	void DestroyHavokProxy(); // havokcharacterphysics.cpp:835
	bool ProxyInWorld() { return m_proxy != 0; }
private:
	physics::TCharacterProxyProps m_props; /* +0x030 */
	physics::TCharacterProxyProps m_startingProps; /* +0x070 */
	physics::TCharacterProxyProps m_disabledProps; /* +0x0B0 */
	hkpCharacterProxy* m_proxy; /* +0x0F0 */
	physics::TBoundShapeManager m_boundShapeManager; /* +0x0F4 */
	TVector m_newOffset; /* +0x130 */
	float m_timer; /* +0x140 */
	float m_totalTime; /* +0x144 */
	float m_OffsetSmoothing; /* +0x148 */
	physics::TCharacterProxyListener* m_pListener; /* +0x14C */
	bool m_attachToGround; /* +0x150 */
	bool m_bTranslationEnabled; /* +0x151 */
	bool m_bSupported; /* +0x152 */
}; // sizeof 0x160
}

#endif
