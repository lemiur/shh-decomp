#ifndef HAVOKRIGIDBODYAPI_H
#define HAVOKRIGIDBODYAPI_H

#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "StdMathMatrix.h"
#include "StdMathVector.h"

struct TMatrix4;
struct TVector;
struct TRotation;
class hkpWorld;

__declspec(align(16)) class hkQuaternion { public: hkQuaternion() {} hkQuaternion(const class hkRotation& r) { set(r); } float getReal() const { return m_vec(3); } const float& operator()(int i) const { return m_vec(i); } void set(const class hkRotation& r); inline void setInverseMul(const hkQuaternion& q0, const hkQuaternion& q1); hkBool isOk() const; void normalize() { m_vec.normalize4(); } void setMul(const hkQuaternion& a, const hkQuaternion& b); void operator=(const hkQuaternion& q) { m_vec = q.m_vec; } hkVector4 m_vec; }; inline void hkQuaternion::setInverseMul(const hkQuaternion& q0, const hkQuaternion& q1) { m_vec.setCross(q1.m_vec, q0.m_vec); m_vec.addMul4(q0.getReal(), q1.m_vec); m_vec.subMul4(q1.getReal(), q0.m_vec); m_vec(3) = q0.m_vec.dot4(q1.m_vec); }
inline void hkVector4::setRotatedDir(const hkQuaternion& quat, const hkVector4& direction) { hkVector4 half; *reinterpret_cast<hkQuadReal*>(&half) = hkQuadRealMinusHalf; float r = quat.getReal(); hkVector4 qreal; qreal.set(r, r, r, r); hkVector4 q2minus1; q2minus1.setAddMul4(half, qreal, qreal); hkVector4 ret; ret.setMul4(direction, q2minus1); const float imagDotDir = quat.m_vec.dot3(direction); ret.addMul4(imagDotDir, quat.m_vec); hkVector4 imagCrossDir; imagCrossDir.setCross(quat.m_vec, direction); ret.addMul4(imagCrossDir, qreal); setAdd4(ret, ret); }
class hkRotation : public hkMatrix3
{
public:
	void set(const hkQuaternion& qi);
	void setAxisAngle(const hkVector4& axis, float angle);
	hkBool isOrthonormal(float epsilon) const;
	void renormalize();
};

extern float hkTransformIdentity[];
__declspec(align(16)) class hkTransform
{
public:
	hkTransform() {} hkTransform(const hkTransform& t); hkTransform(const hkQuaternion& q, const hkVector4& t) { m_translation = t; m_rotation.set(q); } void get4x4ColumnMajor(float* p) const; static const hkTransform& getIdentity() { return reinterpret_cast<const hkTransform&>(hkTransformIdentity); } // FUNCTION: SHH 0x10f9a750 ??0hkTransform@@QAE@ABVhkQuaternion@@ABVhkVector4@@@Z
	hkVector4& getTranslation() { return m_translation; } const hkVector4& getTranslation() const { return m_translation; } const hkRotation& getRotation() const { return m_rotation; } const hkVector4& getColumn(int i) const { return reinterpret_cast<const hkVector4*>(this)[i]; }
	hkVector4& getColumn(int i) { return reinterpret_cast<hkVector4*>(this)[i]; }
	void setIdentity() { m_rotation.setIdentity(); m_translation.setZero4(); } void setRotation(const hkRotation& r) { m_rotation = r; } void setTranslation(const hkVector4& t) { m_translation = t; }

private:
	hkRotation m_rotation;
	hkVector4 m_translation;
};
// Copies the rotation and the translation, column by column.
inline hkTransform::hkTransform(const hkTransform& t) // Havok 5.0 SDK hkTransform.inl
{
	const hkVector4 r0 = t.m_rotation.getColumn(0);
	const hkVector4 r1 = t.m_rotation.getColumn(1);
	const hkVector4 r2 = t.m_rotation.getColumn(2);
	const hkVector4 r3 = t.m_rotation.getColumn(3);
	m_rotation.getColumn(0) = r0;
	m_rotation.getColumn(1) = r1;
	m_rotation.getColumn(2) = r2;
	m_rotation.getColumn(3) = r3;
}
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
class hkColor
{
public:
	static int rgbFromChars(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
};

class hkpEntity;
// Is told when a rigid body falls asleep or wakes up.
class hkpEntityActivationListener
{
public:
	virtual ~hkpEntityActivationListener() {}
	virtual void entityDeactivatedCallback(hkpEntity* entity) = 0;
	virtual void entityActivatedCallback(hkpEntity* entity) = 0;
};

enum hkpEntityActivation
{
	HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE = 0,
	HK_ENTITY_ACTIVATION_DO_ACTIVATE = 1
};

enum hkpUpdateCollisionFilterOnEntityMode
{
	HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK = 0,
	HK_UPDATE_FILTER_ON_ENTITY_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;
class hkpShapeContainer;
class hkpBvTreeShape;
class hkAabb;
class hkpCollidable;
class hkpCdBody;
class hkpShape;

class hkpCollidableCollidableFilter
{
public:
	virtual ~hkpCollidableCollidableFilter() {}
	virtual hkBool isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const = 0;
};

class hkpShapeCollectionFilter
{
public:
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const = 0;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& collectionBodyA, const hkpCdBody& collectionBodyB, const hkpShapeContainer& containerShapeA, const hkpShapeContainer& containerShapeB, unsigned int keyA, unsigned int keyB) const = 0;
	virtual int numShapeKeyHitsLimitBreached(const hkpCollisionInput& input, const hkpCdBody& bodyA, const hkpCdBody& bodyB, const hkpBvTreeShape* bvTreeShapeB, hkAabb& aabb, unsigned int* shapeKeysInOut, int shapeKeysCapacity) const = 0;
	virtual ~hkpShapeCollectionFilter() {}
};

class hkpRayShapeCollectionFilter
{
public:
	virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const = 0;
	virtual ~hkpRayShapeCollectionFilter() {}
};

class hkpRayCollidableFilter
{
public:
	virtual ~hkpRayCollidableFilter() {}
	virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const = 0;
};

class hkpCollisionFilter : public hkReferencedObject,
	public hkpCollidableCollidableFilter,
	public hkpShapeCollectionFilter,
	public hkpRayShapeCollectionFilter,
	public hkpRayCollidableFilter
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x26);
	hkpCollisionFilter();
	virtual ~hkpCollisionFilter() {}
	virtual hkBool isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const = 0;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const = 0;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& collectionBodyA, const hkpCdBody& collectionBodyB, const hkpShapeContainer& containerShapeA, const hkpShapeContainer& containerShapeB, unsigned int keyA, unsigned int keyB) const = 0;
	virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const = 0;
	virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const = 0;
	virtual int numShapeKeyHitsLimitBreached(const hkpCollisionInput& input, const hkpCdBody& bodyA, const hkpCdBody& bodyB, const hkpBvTreeShape* bvTreeShapeB, hkAabb& aabb, unsigned int* shapeKeysInOut, int shapeKeysCapacity) const { return shapeKeysCapacity; }
	unsigned int m_padBase[2]; /* +0x18..+0x1F */
	unsigned int m_type; /* +0x20 */
	unsigned int m_pad[3]; /* +0x24..+0x2F */
};
// Decides what may collide, by a table of 32 layers and by system groups (see calcFilterInfo()).
class hkpGroupFilter : public hkpCollisionFilter
{
public:
	hkpGroupFilter();
	virtual ~hkpGroupFilter();
	void enableCollisionsBetween(int layerA, int layerB);
	void disableCollisionsBetween(int layerA, int layerB);
	void enableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);
	void disableCollisionsUsingBitfield(unsigned int layerBitsA, unsigned int layerBitsB);
	static inline int getLayerFromFilterInfo(unsigned int filterInfo)
	{
		return filterInfo & 0x1f;
	}
	int getNewSystemGroup() { return ++m_nextFreeSystemGroup; }
	static inline unsigned int calcFilterInfo(int layer, int systemGroup = 0, int subSystemId = 0, int subSystemDontCollideWith = 0)
	{
		return (subSystemId << 5) | (subSystemDontCollideWith << 10) | (systemGroup << 16) | layer;
	}
	virtual hkBool isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& collectionBodyA, const hkpCdBody& collectionBodyB, const hkpShapeContainer& containerShapeA, const hkpShapeContainer& containerShapeB, unsigned int keyA, unsigned int keyB) const;
	virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const;
	virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const;
	int m_nextFreeSystemGroup; /* +0x30 */
	unsigned int m_collisionLookupTable[32]; /* +0x34 */
	unsigned int m_padAlign[3]; /* +0xB4..+0xBF */
	hkVector4 m_pad256[4]; /* +0xC0..+0xFF */
	virtual int dummyUnused() { return 0; }
};
// A shape during collision detection. A child shape points to the body that it is a part of.
class hkpCdBody
{
public:
	const class hkpShape* m_shape; /* +0x000 */
	unsigned int m_shapeKey; /* +0x004 */
	const void* m_motion; /* +0x008 */
	const hkpCdBody* m_parent; /* +0x00C */
	const class hkpShape* getShape() const { return m_shape; } unsigned int getShapeKey() const { return m_shapeKey; } const class hkpCollidable* getRootCollidable() const { const hkpCdBody* body = this; while (body->m_parent != 0) { body = body->m_parent; } return reinterpret_cast<const hkpCollidable*>(body); }
};

class hkpCollidable : public hkpCdBody
{
public:
	signed char m_ownerOffset; /* +0x010 */
	unsigned char m_forceCollideOntoPpu; /* +0x011 */
	unsigned short m_shapeSizeOnSpu; /* +0x012 */
	unsigned int m_broadPhaseHandleId; /* +0x014 */
	signed char m_broadPhaseType; /* +0x018 */
	signed char m_broadPhaseOwnerOffset; /* +0x019 */
	unsigned short m_objectQualityType; /* +0x01A */
	unsigned int m_collisionFilterInfo; /* +0x1C (entity +0x2C) */
	unsigned char m_padCollidable[0x28]; /* +0x20..+0x47 */
	float m_allowedPenetrationDepth; /* +0x48 */
	unsigned char m_padCollidable2[4]; /* +0x4C..+0x4F */

	void* getOwner() const { return const_cast<char*>(reinterpret_cast<const char*>(this) + m_ownerOffset); }
	int getType() const { return m_broadPhaseType; }
	void setCollisionFilterInfo(unsigned int info) { m_collisionFilterInfo = info; }
	void setAllowedPenetrationDepth(float val) { m_allowedPenetrationDepth = val; }
};

class hkpWorldObject : public hkReferencedObject
{
public:
	enum BroadPhaseType
	{
		BROAD_PHASE_INVALID = 0,
		BROAD_PHASE_ENTITY = 1,
		BROAD_PHASE_PHANTOM = 2,
		BROAD_PHASE_BORDER = 3
	};

	hkpWorld* m_world; /* +0x008 */
	unsigned long m_userData; /* +0x00C */
	hkpCollidable m_collidable; /* +0x010 */
	unsigned char m_padWorldObj[0x10]; /* +0x060..+0x06F */
	const char* m_name; /* +0x070 */
	unsigned char m_padWorldObj2[0x0C]; /* +0x074..+0x07F */

	virtual int setShape(const class hkpShape* shape);
	virtual void* getMotionState();
	hkpWorld* getWorld() const { return m_world; }
	unsigned long getUserData() const { return m_userData; }
	void setUserData(unsigned long data) { m_userData = data; }
	hkpCollidable* getCollidableRw() { return &m_collidable; }
	const hkpCollidable* getCollidable() const { return &m_collidable; }
	const char* getName() const { return m_name; }
	void setAllowedPenetrationDepth(float d) { m_collidable.m_allowedPenetrationDepth = d; }
	void setName(const char* name) { m_name = name; }
	void addReference();
	void removeReference();
};

class hkpMotion : public hkReferencedObject
{
public:
	enum MotionType
	{
		MOTION_INVALID = 0,
		MOTION_DYNAMIC = 1,
		MOTION_SPHERE_INERTIA = 2,
		MOTION_STABILIZED_SPHERE_INERTIA = 3,
		MOTION_BOX_INERTIA = 4,
		MOTION_STABILIZED_BOX_INERTIA = 5,
		MOTION_KEYFRAMED = 6,
		MOTION_FIXED = 7,
		MOTION_THIN_BOX_INERTIA = 8,
		MOTION_CHARACTER = 9,
		MOTION_MAX_ID = 10
	};

	struct MotionTypeEnum { unsigned char m_storage; operator MotionType() const { return (MotionType)m_storage; } hkBool operator==(MotionType e) const { return m_storage == (unsigned char)e; } hkBool operator!=(MotionType e) const { return m_storage != (unsigned char)e; } MotionTypeEnum& operator=(MotionType e) { m_storage = (unsigned char)e; return *this; } } m_type; /* +0x008 */
	unsigned char m_padMotion0[0x07]; /* +0x009..+0x00F */
	hkTransform m_transform; /* +0x010 */
	unsigned char m_padMotion1a[0x64]; /* +0x050..+0x0B3 */
	float m_linearDamping; /* +0x0B4 */
	float m_angularDamping; /* +0x0B8 */
	unsigned char m_padMotion1b[0x14]; /* +0x0BC..+0x0CF */
	hkVector4 m_linearVelocity; /* +0x0D0 */
	hkVector4 m_angularVelocity; /* +0x0E0 */
	unsigned char m_padMotion2[0x30]; /* +0x0F0..+0x11F */

	MotionType getType() const { return (MotionType)m_type; }
	float getMass() const;
	const hkTransform& getTransform() const { return m_transform; }
	const hkVector4& getLinearVelocity() const { return m_linearVelocity; }
	const hkVector4& getAngularVelocity() const { return m_angularVelocity; }

	// hkpMotion virtual table slots 3..23 (0x0C..0x5C):
	virtual void m_vt03() {}
	virtual void m_vt04() {}
	virtual void m_vt05() {}
	virtual void m_vt06() {}
	virtual void m_vt07() {}
	virtual void m_vt08() {}
	virtual void m_vt09() {}
	virtual void m_vt10() {}
	virtual void m_vt11() {}
	virtual void m_vt12() {}
	virtual void m_vt13() {}
	virtual void m_vt14() {}
	virtual void m_vt15() {}
	virtual void setLinearVelocity(const hkVector4& newVel); // slot 16 (+0x40)
	virtual void setAngularVelocity(const hkVector4& newVel); // slot 17 (+0x44)
	virtual void applyLinearImpulse(const hkVector4& imp); // slot 18 (+0x48)
	virtual void applyPointImpulse(const hkVector4& imp, const hkVector4& p); // slot 19 (+0x4C)
	virtual void applyAngularImpulse(const hkVector4& imp); // slot 20 (+0x50)
	virtual void applyForce(const float deltaTime, const hkVector4& force); // slot 22 (+0x58)
	virtual void applyForce(const float deltaTime, const hkVector4& force, const hkVector4& p); // slot 21 (+0x54)
	virtual void applyTorque(const float deltaTime, const hkVector4& torque); // slot 23 (+0x5C)
};

enum hkpCollidableQualityType
{
	HK_COLLIDABLE_QUALITY_INVALID = 0,
	HK_COLLIDABLE_QUALITY_FIXED = 1,
	HK_COLLIDABLE_QUALITY_KEYFRAMED = 2,
	HK_COLLIDABLE_QUALITY_DEBRIS = 3,
	HK_COLLIDABLE_QUALITY_MOVING = 4,
	HK_COLLIDABLE_QUALITY_CRITICAL = 5,
	HK_COLLIDABLE_QUALITY_BULLET = 6,
	HK_COLLIDABLE_QUALITY_USER = 7,
	HK_COLLIDABLE_QUALITY_CHARACTER = 8,
	HK_COLLIDABLE_QUALITY_KEYFRAMED_REPORTING = 9,
	HK_COLLIDABLE_QUALITY_MAX_ID = 10
};
// A pointer and a 16-bit size, as Havok keeps them for short lists such as the listeners of a body.
template <class T>
class hkSmallArray
{
public:
	hkSmallArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
	int indexOf(const T& t) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i] == t)
				return i;
		}
		return -1;
	}
	T* m_data;
	unsigned short m_size;
	unsigned short m_capacityAndFlags;
private:
	enum { DONT_DEALLOCATE_FLAG = 0x8000 };
};

class hkpEntity : public hkpWorldObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_ENTITY);
	struct hkpMaterial { unsigned char m_responseType; float m_friction; float m_restitution; void setFriction(float f) { m_friction = f; } void setRestitution(float r) { m_restitution = r; } } m_material; /* +0x080..+0x08B */

	struct ExtendedListeners
	{
		static void* operator new(unsigned int nbytes)
		{
			return hkThreadMemory::getInstance().allocateChunkConstSize(nbytes, HK_MEMORY_CLASS_DYNAMICS);
		}
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DYNAMICS, ExtendedListeners);
		hkSmallArray<hkpEntityActivationListener*> m_activationListeners;
		hkSmallArray<class hkpEntityListener*> m_entityListeners;
	};

	unsigned char m_padEntity[0x40]; /* +0x08C..+0x0CB */
	ExtendedListeners* m_extendedListeners; /* +0x0CC */
	hkpMotion m_motion; /* +0x0D0 */
	unsigned char m_padEntity2[0x10]; /* +0x1F0..+0x1FF */

	hkpMotion& getMotion() { return m_motion; }
	hkpMaterial& getMaterial() { return m_material; }
	hkBool isFixed() const { return m_motion.m_type == hkpMotion::MOTION_FIXED; }
	hkBool isKeyframed() const { return m_motion.m_type == hkpMotion::MOTION_KEYFRAMED; }
	hkBool isFixedOrKeyframed() const { return isFixed() || isKeyframed(); } // FUNCTION: SHH 0x10f7b540
	virtual void deallocateInternalArrays();
	hkBool isActive() const;
	void activate();
	void deactivate();
	void addCollisionListener(class hkpCollisionListener* cl);
	const hkSmallArray<hkpEntityActivationListener*>& getEntityActivationListeners() const // FUNCTION: SHH 0x10f9de30
	{
		if (!m_extendedListeners)
			const_cast<hkpEntity*>(this)->m_extendedListeners = new ExtendedListeners;
		return m_extendedListeners->m_activationListeners;
	}
	void addEntityActivationListener(hkpEntityActivationListener* el);
	void removeEntityActivationListener(hkpEntityActivationListener* el);
};

class hkpRigidBody : public hkpEntity
{
public:
	hkpRigidBody(const class hkpRigidBodyCinfo& info);
	float getMass() const { return m_motion.getMass(); }
	void setMass(float m);
	void setLinearDamping(float d) { m_motion.m_linearDamping = d; }
	void setAngularDamping(float d) { m_motion.m_angularDamping = d; }
	void setFriction(float f) { m_material.setFriction(f); }
	void setRestitution(float r) { m_material.setRestitution(r); }
	const hkTransform& getTransform() const { return m_motion.getTransform(); }
	const hkVector4& getPosition() const { return getTransform().getTranslation(); }
	void setTransform(const hkTransform& transform);
	void setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation);
	const hkVector4& getLinearVelocity() const { return m_motion.getLinearVelocity(); }
	const hkVector4& getAngularVelocity() const { return m_motion.getAngularVelocity(); }
	inline void setLinearVelocity(const hkVector4& newVel) { activate(); getMotion().setLinearVelocity(newVel); }
	inline void setAngularVelocity(const hkVector4& newVel) { activate(); getMotion().setAngularVelocity(newVel); }
	inline void applyLinearImpulse(const hkVector4& imp) { activate(); getMotion().applyLinearImpulse(imp); }
	inline void applyPointImpulse(const hkVector4& imp, const hkVector4& p) { activate(); getMotion().applyPointImpulse(imp, p); }
	inline void applyAngularImpulse(const hkVector4& imp) { activate(); getMotion().applyAngularImpulse(imp); }
	inline void applyForce(const float deltaTime, const hkVector4& force) { activate(); getMotion().applyForce(deltaTime, force); }
	inline void applyForce(const float deltaTime, const hkVector4& force, const hkVector4& p) { activate(); getMotion().applyForce(deltaTime, force, p); }
	inline void applyTorque(const float deltaTime, const hkVector4& torque) { activate(); getMotion().applyTorque(deltaTime, torque); }
	hkpMotion::MotionType getMotionType() const { return m_motion.getType(); }
	void setMotionType(hkpMotion::MotionType newState, hkpEntityActivation preferredActivationState, hkpUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode);
	unsigned int getCollisionFilterInfo() const { return getCollidable()->m_collisionFilterInfo; } void setCollisionFilterInfo(unsigned int info) { m_collidable.m_collisionFilterInfo = info; }
	virtual hkpRigidBody* clone() const;
	void setQualityType(hkpCollidableQualityType type) { m_collidable.m_objectQualityType = static_cast<unsigned short>(type); }
};
// Returns the rigid body or phantom that a collidable is part of.
inline hkpWorldObject* hkGetWorldObject(const hkpCollidable* collidable)
{
	return reinterpret_cast<hkpWorldObject*>(collidable->getOwner());
}
// Returns the rigid body that a collidable is part of, or null for anything else, such as a phantom.
inline hkpRigidBody* hkGetRigidBody(const hkpCollidable* collidable)
{
	if (collidable->getType() == hkpWorldObject::BROAD_PHASE_ENTITY)
		return static_cast<hkpRigidBody*>(hkGetWorldObject(collidable));
	return 0;
}
// A bone of a skeleton: its name, and whether its translation is locked.
class hkaBone
{
public:
	const char* m_name; /* +0x000 */
	int m_lockTranslation; /* +0x004 */
};
// A transform made of translation, rotation and scale, as Havok uses it for the bones of a pose.
__declspec(align(16)) class hkQsTransform {
public: // Transform export
	hkQsTransform() {} hkQsTransform(const hkVector4& translation, const hkQuaternion& rotation) { m_translation = translation; m_rotation.m_vec = rotation.m_vec; m_scale.set(1.0f, 1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x10f9a5e0 ??0hkQsTransform@@QAE@ABVhkVector4@@ABVhkQuaternion@@@Z
	inline hkQsTransform(const hkQsTransform& other) { m_translation = other.m_translation; m_rotation.m_vec = other.m_rotation.m_vec; m_scale = other.m_scale; } // FUNCTION: SHH 0x10f8fdd0
	inline void setIdentity() { m_translation.setZero4(); m_rotation.m_vec.set(0.0f, 0.0f, 0.0f, 1.0f); m_scale.set(1.0f, 1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x10f8fcb0
 const hkVector4& getTranslation() const { return m_translation; }
	void setTranslation(const hkVector4& t) { m_translation = t; } const hkVector4& getScale() const { return m_scale; } void setScale(const hkVector4& s) { m_scale = s; } const hkQuaternion& getRotation() const { return m_rotation; } void setRotation(const hkQuaternion& r) { m_rotation = r; } void setRotation(const hkVector4& r) { m_rotation.m_vec = r; }
	inline void setInterpolate4(const hkQsTransform& a, const hkQsTransform& b, float t) { m_scale.setInterpolate4(a.m_scale, b.m_scale, t); m_translation.setInterpolate4(a.m_translation, b.m_translation, t); const float oneMinusT = 1.0f - t; const float signedT = (a.m_rotation.m_vec.dot4(b.m_rotation.m_vec) < 0.0f) ? -t : t; hkVector4 v; v.setMul4(signedT, b.m_rotation.m_vec); v.addMul4(oneMinusT, a.m_rotation.m_vec); v.mul4(v.lengthInverse4()); m_rotation.m_vec = v; }
	void setInverse(const hkQsTransform& a); void setMul(const hkQsTransform& a, const hkQsTransform& b); void setMulInverseMul(const hkQsTransform& a, const hkQsTransform& b) { hkQsTransform h; h.setInverse(a); setMul(h, b); } void get4x4ColumnMajor(float* matrix) const; hkBool set4x4ColumnMajor(const float* p);
	inline hkQsTransform& operator=(const hkQsTransform& transform) { m_translation = transform.m_translation; m_rotation.m_vec = transform.m_rotation.m_vec; m_scale = transform.m_scale; return *this; } // FUNCTION: SHH 0x10f8fec0
	inline void setZero() { m_translation.setZero4(); m_rotation.m_vec.setZero4(); m_scale.setZero4(); }
	inline void blendAddMul(const hkQsTransform& other, float weight) { m_translation.addMul4(weight, other.m_translation); m_scale.addMul4(weight, other.m_scale); const float signedWeight = (m_rotation.m_vec.dot4(other.m_rotation.m_vec) < 0.0f) ? -weight : weight; m_rotation.m_vec.addMul4(signedWeight, other.m_rotation.m_vec); }
	inline void fastRenormalize(float weight) { float invWeight = 1.0 / weight; m_translation.mul4(invWeight); m_scale.mul4(invWeight); m_rotation.m_vec.normalize4(); } // FUNCTION: SHH 0x10f9a6d0 ?fastRenormalize@hkQsTransform@@QAEXM@Z
	hkVector4 m_translation; /* +0x000 */
	hkQuaternion m_rotation; /* +0x010 */
	hkVector4 m_scale; /* +0x020 */
};
// Sets this rotation to a * b, which turns by b first and then by a.
inline void hkQuaternion::setMul(const hkQuaternion& a, const hkQuaternion& b) // FUNCTION: SHH 0x10f9a480
{
	hkVector4 result;
	result.setCross(a.m_vec, b.m_vec);
	result.addMul4(a.getReal(), b.m_vec);
	result.addMul4(b.getReal(), a.m_vec);
	const float real = a.getReal() * b.getReal() - a.m_vec.dot3(b.m_vec);
	m_vec = result;
	m_vec(3) = real;
}
// Sets this transform to a * b, which applies b first. The scale of a does not affect the translation of b.
inline void hkQsTransform::setMul(const hkQsTransform& a, const hkQsTransform& b) // FUNCTION: SHH 0x10f9a3f0
{
	hkVector4 rotatedTranslation;
	rotatedTranslation.setRotatedDir(a.m_rotation, b.m_translation);
	m_translation.setAdd4(a.m_translation, rotatedTranslation);
	m_rotation.setMul(a.m_rotation, b.m_rotation);
	m_scale.setMul4(a.m_scale, b.m_scale);
}

template <class T>
class hkPadSpu
{
public:
	inline hkPadSpu() {}
	inline hkPadSpu(T e) : m_storage(e) {}
	inline void operator=(T e) { m_storage = e; }
	inline operator T() const { return m_storage; }
	T m_storage;
};

template <class T>
class hkFixedArray
{
public:
	T* begin() { return m_data; }
	const T* begin() const { return m_data; }
	T& operator[](int i) { return m_data[i]; }
	const T& operator[](int i) const { return m_data[i]; }
protected:
	hkPadSpu<T*> m_data;
	int m_debugSize;
};
// A temporary array on Havok's own stack, which is freed when the buffer goes out of scope.
template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	hkLocalBuffer(int n, const char* what = 0) { this->m_data = hkAllocateStack<T>(n, what); }
	~hkLocalBuffer() { hkDeallocateStack<T>(this->begin()); }
};

class hkaSkeletonUtils
{
public:
	static void transformLocalPoseToModelPose(int numBones, const short* parentIndices, const hkQsTransform* poseLocal, hkQsTransform* poseModelOut); static void transformLocalPoseToWorldPose(int numBones, const short* parentIndices, const hkQsTransform& worldFromModel, const hkQsTransform* poseLocal, hkQsTransform* poseWorldOut); static void transformModelPoseToLocalPose(int numBones, const short* parentIndices, const hkQsTransform* poseModel, hkQsTransform* poseLocalOut);
};

class hkaSkeleton
{
public:
	const char* m_name; /* +0x000 */
	short* m_parentIndices; /* +0x004 */
	int m_numParentIndices; /* +0x008 */
	hkaBone** m_bones; /* +0x00C */
	int m_numBones; /* +0x010 */
	hkQsTransform* m_referencePose; /* +0x014 */
	int m_numReferencePose; /* +0x018 */
};
class hkaPose {
public: enum PoseSpace { MODEL_SPACE = 0, LOCAL_SPACE = 1 }; enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE }; private: enum { F_BONE_LOCAL_DIRTY = 1, F_BONE_MODEL_DIRTY = 2, F_BONE_INTERNAL_FLAG1 = 4 }; int isFlagOn(int boneIdx, signed char flag) const; void setFlagOn(int boneIdx, signed char flag) const; void setFlagOff(int boneIdx, signed char flag) const; void makeAllChildrenLocalSpace(int boneIdx) const; void makeFirstChildrenModelSpace(int boneIdx) const; public:
	hkaPose(const hkaSkeleton* skeleton); hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkArray<hkQsTransform>& pose); void setPoseModelSpace(const hkArray<hkQsTransform>& poseModelSpace); static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); return mem.allocateChunkConstSize(static_cast<int>(nbytes), HK_MEMORY_CLASS_UTILITIES); } static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkaPose), HK_MEMORY_CLASS_UTILITIES); } } void syncLocalSpace() const; const hkQsTransform& getBoneLocalSpace(int boneIdx) const; const hkQsTransform& getBoneModelSpace(int boneIdx) const; void setBoneLocalSpace(int boneIdx, const hkQsTransform& transform); void setBoneModelSpace(int boneIdx, const hkQsTransform& transform, PropagateOrNot propagateOrNot);
	void syncModelSpace() const; void setToReferencePose(); private: const hkQsTransform& calculateBoneModelSpace(int boneIdx) const; public:
	const hkaSkeleton* m_skeleton; /* +0x000 */
	const hkaSkeleton* getSkeleton() const { return m_skeleton; }
	const hkArray<hkQsTransform>& getPoseLocalSpace() const; const hkArray<hkQsTransform>& getPoseModelSpace() const; hkArray<hkQsTransform>& writeAccessPoseLocalSpace();
	hkQsTransform& accessBoneLocalSpace(int boneIdx); hkQsTransform& accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);
private: mutable hkArray<hkQsTransform> m_localPose, m_modelPose; mutable hkArray<signed char> m_boneFlags; mutable hkBool m_modelInSync, m_localInSync; };
class hkpConstraintInstance;
class hkpPhysicsSystem : public hkReferencedObject
{
public:
	const hkArray<hkpRigidBody*>& getRigidBodies() const { return m_rigidBodies; }
	const hkArray<class hkpConstraintInstance*>& getConstraints() const { return m_constraints; }
	const hkArray<class hkpPhantom*>& getPhantoms() const { return m_phantoms; }
	const char* getName() const { return m_name; }
	hkArray<hkpRigidBody*> m_rigidBodies; /* +0x008 */
	hkArray<class hkpConstraintInstance*> m_constraints; /* +0x014 */
	hkArray<class hkpAction*> m_actions; /* +0x020 */
	hkArray<class hkpPhantom*> m_phantoms; /* +0x02C */
	const char* m_name; /* +0x038 */
	unsigned long m_userData; /* +0x03C */
	hkBool m_active; /* +0x040 */
};
class hkpWorldCinfo;
// A ragdoll: its rigid bodies, the constraints between them and the skeleton that they belong to.
class hkaRagdollInstance : public hkReferencedObject
{
public:
	hkArray<hkpRigidBody*> m_rigidBodies; /* +0x008 */
	hkArray<hkpConstraintInstance*> m_constraints; /* +0x014 */
	hkArray<int> m_boneToRigidBodyMap; /* +0x020 */
	const hkaSkeleton* m_skeleton; /* +0x02C */
	virtual hkaRagdollInstance* clone(int mode = 0) const;

	int getNumBones() const { return m_skeleton->m_numBones; }
	const hkaSkeleton* getSkeleton() const { return m_skeleton; }
	const hkArray<hkpRigidBody*>& getRigidBodyArray() const { return m_rigidBodies; }
	const hkArray<hkpConstraintInstance*>& getConstraintArray() const { return m_constraints; }
	hkpConstraintInstance* getConstraintOfBone(int boneIndex) const
	{
		int cIdx = m_boneToRigidBodyMap[boneIndex] - 1;
		return cIdx < 0 ? 0 : m_constraints[cIdx];
	}
	hkpRigidBody* getRigidBodyOfBone(int boneIndex) const
	{
		int rbIdx = m_boneToRigidBodyMap[boneIndex];
		return rbIdx < 0 ? 0 : m_rigidBodies[rbIdx];
	}
	hkpWorld* getWorld() const
	{
		hkpRigidBody* rb = m_rigidBodies[0];
		if (rb)
			return rb->getWorld();
		else
			return 0;
	}
	hkResult addToWorld(hkpWorld* world, hkBool updateFilter) const;
	hkResult removeFromWorld() const;
	void setPoseModelSpace(const hkQsTransform* poseModelSpaceIn, const hkQsTransform& worldFromModel); void getPoseModelSpace(hkQsTransform* poseModelSpaceOut, const hkQsTransform& worldFromModel) const;
};
class hkpKeyFrameUtility { public: static void applyHardKeyFrame(const hkVector4& nextPosition, const hkQuaternion& nextOrientation, float invDeltaTime, hkpRigidBody* body); };

class hkpPhysicsData : public hkReferencedObject
{
public:
	const hkArray<hkpPhysicsSystem*>& getPhysicsSystems() const { return m_systems; }
protected:
	hkpWorldCinfo* m_worldCinfo;
	hkArray<hkpPhysicsSystem*> m_systems;
};

struct hkaRagdollUtils
{
	static hkResult reorderAndAlignForRagdoll(hkArray<hkpRigidBody*>& rigidBodies, hkArray<hkpConstraintInstance*>& constraints, hkBool reorderBodies = false);
};

namespace physics
{
void SetAllocationMark(int mark);
void ClearAllocationMark();
inline TMatrix4 ToSlayerTransform(const hkTransform& tm) { TMatrix4 out; const hkVector4& col0 = tm.getColumn(0); const hkVector4& col1 = tm.getColumn(1); const hkVector4& col2 = tm.getColumn(2); out.rx.Set(col0(0), col0(1), col0(2)); out.ry.Set(col1(0), col1(1), col1(2)); out.rz.Set(col2(0), col2(1), col2(2)); out.rl = ToSlayerVector(tm.getTranslation()); return out; }

hkVector4 ToHavokVector(const TRotation& rot);
}
// Returns a value other than 0 if the flag is set for this bone.
inline int hkaPose::isFlagOn(int boneIdx, signed char flag) const
{
	return m_boneFlags[boneIdx] & flag;
}
// Sets a flag for one bone.
inline void hkaPose::setFlagOn(int boneIdx, signed char flag) const
{
	m_boneFlags[boneIdx] |= flag;
}
// Clears a flag for one bone.
inline void hkaPose::setFlagOff(int boneIdx, signed char flag) const
{
	m_boneFlags[boneIdx] &= static_cast<signed char>(~flag);
}
// Returns the bone's transform in model space, and calculates it first if it is out of date.
inline const hkQsTransform& hkaPose::getBoneModelSpace(int boneIdx) const
{
	if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
		return m_modelPose[boneIdx];
	else
		return calculateBoneModelSpace(boneIdx);
}

__declspec(align(16)) class hkpRigidBodyCinfo
{
public:
	hkpRigidBodyCinfo();
	unsigned int m_collisionFilterInfo; /* +0x000 */
	const hkpShape* m_shape; /* +0x004 */
	signed char m_collisionResponse; /* +0x008 */
	unsigned short m_processContactCallbackDelay; /* +0x00A */
	hkVector4 m_position; /* +0x010 */
	hkQuaternion m_rotation; /* +0x020 */
	hkVector4 m_linearVelocity; /* +0x030 */
	hkVector4 m_angularVelocity; /* +0x040 */
	hkMatrix3 m_inertiaTensor; /* +0x050 */
	hkVector4 m_centerOfMass; /* +0x080 */
	float m_mass; /* +0x090 */
	float m_linearDamping; /* +0x094 */
	float m_angularDamping; /* +0x098 */
	float m_friction; /* +0x09C */
	float m_restitution; /* +0x0A0 */
	float m_maxLinearVelocity; /* +0x0A4 */
	float m_maxAngularVelocity; /* +0x0A8 */
	float m_allowedPenetrationDepth; /* +0x0AC */
	signed char m_motionType; /* +0x0B0 */
	signed char m_rigidBodyDeactivatorType; /* +0x0B1 */
	signed char m_solverDeactivation; /* +0x0B2 */
	signed char m_qualityType; /* +0x0B3 */
	signed char m_autoRemoveLevel; /* +0x0B4 */
	signed char m_numUserDatasInContactPointProperties; /* +0x0B5 */
	hkBool m_forceCollideOntoPpu; /* +0x0B6 */
};

__declspec(align(16)) struct hkpMassProperties
{
	hkpMassProperties() : m_volume(0.0f), m_mass(0.0f) { m_centerOfMass.setZero4(); m_inertiaTensor.setZero(); }
	float m_volume; /* +0x000 */
	float m_mass; /* +0x004 */
	hkVector4 m_centerOfMass; /* +0x010 */
	hkMatrix3 m_inertiaTensor; /* +0x020 */
};

class hkpInertiaTensorComputer
{
public:
	static void computeShapeVolumeMassProperties(const hkpShape* shape, float mass, hkpMassProperties& result);
	static void optimizeInertiasOfConstraintTree(hkpConstraintInstance* const* constraints, int numConstraints, hkpRigidBody* rootBody, float inertiaFactorHint = 1.5f);
};

class hkpGroupFilterUtil
{
public:
	static void disableCollisionsBetweenConstraintBodies(const hkpConstraintInstance* const* constraints, int numConstraints, int systemGroup);
};

#endif
