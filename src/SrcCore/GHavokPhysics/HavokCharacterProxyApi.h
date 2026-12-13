#ifndef HAVOKCHARACTERPROXYAPI_H
#define HAVOKCHARACTERPROXYAPI_H

#include "HavokRigidBodyApi.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "StdMathVector.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"

template <class T> class hkArray;
class hkpGskCache;
class hkpContactPointProperties;
class hkpDynamicsContactMgr;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

enum hkpContactPointAccept
{
	HK_CONTACT_POINT_ACCEPT,
	HK_CONTACT_POINT_REJECT
};

struct hkpContactPointAddedEvent
{
	enum Type
	{
		TYPE_TOI,
		TYPE_MANIFOLD
	};

	const hkpCdBody* m_bodyA;
	const hkpCdBody* m_bodyB;
	const hkEnum<Type, int> m_type;
	hkpEntity* m_callbackFiredFrom;
	const hkContactPoint* m_contactPoint;
	const hkpGskCache* m_gskCache;
	hkpContactPointProperties* m_contactPointProperties;
	float m_projectedVelocity;
	hkpContactPointAccept m_status;
	hkpDynamicsContactMgr* m_internalContactMgr;
	const hkpProcessCollisionInput* m_collisionInput;
	hkpProcessCollisionOutput* m_collisionOutput;
};


struct hkpCdPoint;
struct hkpRootCdPoint;
struct hkpSurfaceConstraintInfo
{
	hkVector4 m_plane;
	hkVector4 m_velocity;
	float m_staticFriction;
	float m_extraUpStaticFriction;
	float m_extraDownStaticFriction;
	float m_dynamicFriction;
	int m_priority;
};

struct hkpSimplexSolverInput
{
	hkVector4 m_position;
	hkVector4 m_velocity;
	hkVector4 m_maxSurfaceVelocity;
	hkVector4 m_upVector;
	float m_deltaTime;
	float m_minDeltaTime;
	hkpSurfaceConstraintInfo* m_constraints;
	int m_numConstraints;
};
class hkContactPoint;
struct hkpCharacterObjectInteractionEvent;
struct hkpCharacterObjectInteractionResult;

enum hkpShapeType { HK_SHAPE_SPHERE = 3, HK_SHAPE_CYLINDER = 4, HK_SHAPE_TRIANGLE = 5, HK_SHAPE_BOX = 6, HK_SHAPE_CAPSULE = 7, HK_SHAPE_CONVEX_VERTICES = 8, HK_SHAPE_LIST = 10, HK_SHAPE_MOPP = 0xb, HK_SHAPE_CONVEX_TRANSLATE = 13, HK_SHAPE_CONVEX_TRANSFORM = 14, HK_SHAPE_MESH = 0x14, HK_SHAPE_TRIANGLE_COLLECTION = 20, HK_SHAPE_TRANSFORM = 28 };
const char* hkGetShapeTypeName(hkpShapeType type);

class hkpShape : public hkReferencedObject
{
public:
	struct CalcSizeForSpuInput;
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpShape(hkpShapeType type) : m_userData(0) { m_type = type; } // FUNCTION: SHH 0x10fa03d0 ??0hkpShape@@QAE@W4hkpShapeType@@@Z // m_type is assigned in the body: the initializer form spills `this`
	unsigned long m_userData; /* +0x008 */
	hkEnum<hkpShapeType, unsigned int> m_type; /* +0x00c */
	hkpShapeType getType() const { return static_cast<hkpShapeType>(m_type); }
	void setUserData(unsigned long data) { m_userData = data; }
	void getAabb(const class hkTransform& localToWorld, float tolerance, class hkAabb& out) const { getAabbImpl(localToWorld, tolerance, out); }
	virtual float getMaximumProjection(const hkVector4&) const;
	virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const = 0;
	virtual const class hkpShapeContainer* getContainer() const { return 0; } // FUNCTION: SHH 0x10fa03a0 ?getContainer@hkpShape@@UBEPBVhkpShapeContainer@@XZ
	virtual int calcSizeForSpu(const CalcSizeForSpuInput&, int) const { return -1; } // FUNCTION: SHH 0x10fa03b0 ?calcSizeForSpu@hkpShape@@UBEHABUCalcSizeForSpuInput@1@H@Z
	virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const = 0;
	virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const = 0;
};

typedef unsigned int hkpShapeKey;
#define HK_INVALID_SHAPE_KEY 0xffffffff

class hkpShapeContainer
{
public:
	typedef char ShapeBuffer[512];
	virtual ~hkpShapeContainer();
	virtual int getNumChildShapes() const;
	virtual hkpShapeKey getFirstKey() const = 0;
	virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const = 0;
	virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
	virtual const hkpShape* getChildShape(hkpShapeKey key, ShapeBuffer& buffer) const = 0;
	virtual int isChildEnabled(hkpShapeKey key) const;
	virtual bool isWeldingEnabled() const;
};

class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
	virtual int getNumChildShapes() const;
	virtual hkpShapeKey getFirstKey() const;
	virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
	virtual const hkpShape* getChildShape(hkpShapeKey key, ShapeBuffer& buffer) const;
	const hkpShape* m_childShape; /* +0x004 */ const hkpShape* getChild() const { return m_childShape; }
};

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const;
	hkBool m_disableWelding; /* +0x014 */
};

class hkpTransformShape : public hkpShape
{
public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const; virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpTransformShape(const hkpShape* childShape, const hkTransform& transform);
	void setTransform(const hkTransform& transform);
	const hkpShape* getChildShape() const { return m_childShape.getChild(); }
	const hkTransform& getTransform() const { return m_transform; }

protected:
	hkpSingleShapeContainer m_childShape; /* +0x010 */
	hkQuaternion m_rotation; /* +0x020 */
	hkTransform m_transform; /* +0x030 */
};

class hkpListShape : public hkpShapeCollection
{
public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	struct ChildInfo
	{
		const hkpShape* m_shape; /* +0x000 */
		unsigned int m_collisionFilterInfo; /* +0x004 */
		int m_shapeSize; /* +0x008 */
		int m_numChildShapes; /* +0x00c */
	};

	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpListShape(const hkpShape* const* shapeArray, int numShapes);
	const hkpShape* getChildShapeInl(int i) const { return m_childInfo[i].m_shape; }
	virtual int getNumChildShapes() const;
	virtual hkpShapeKey getFirstKey() const;
	virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
	virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
	void setCollisionFilterInfo(unsigned int index, unsigned int filterInfo);
	virtual const hkpShape* getChildShape(hkpShapeKey key, ShapeBuffer& buffer) const;

	hkArray<ChildInfo> m_childInfo; /* +0x018 */
	hkVector4 m_aabbHalfExtents; /* +0x030 */
	hkVector4 m_aabbCenter; /* +0x040 */
	unsigned int m_enabledChildren[8]; /* +0x050 */
};
extern float hkConvexShapeDefaultRadius; class hkpSphereRepShape : public hkpShape { public: hkpSphereRepShape(hkpShapeType type) : hkpShape(type) {} }; class hkpConvexShape : public hkpSphereRepShape { public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const; hkpConvexShape(hkpShapeType type, float radius) : hkpSphereRepShape(type), m_radius(radius) {} float getRadius() const { return m_radius; } void setRadius(float radius) { m_radius = radius; } protected: float m_radius; /* +0x010 */ }; class hkpSphereShape : public hkpConvexShape { public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const; hkpSphereShape(float radius); unsigned int m_pad16[3]; }; class hkpCapsuleShape : public hkpConvexShape { public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const; hkpCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, float radius); const hkVector4& getVertex(int i) const { return (&m_vertexA)[i]; } void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; (&m_vertexA)[i](3) = m_radius; } protected: hkVector4 m_vertexA; hkVector4 m_vertexB; }; class hkpCylinderShape : public hkpConvexShape { public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const; hkpCylinderShape(const hkVector4& vertexA, const hkVector4& vertexB, float cylinderRadius, float paddingRadius = hkConvexShapeDefaultRadius); float getCylinderRadius() const; void setCylinderRadius(float radius); const hkVector4& getVertex(int i) const { return (&m_vertexA)[i]; } void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; } protected: float m_cylRadius; float m_cylBaseRadiusFactorForHeightFieldCollisions; hkVector4 m_vertexA; hkVector4 m_vertexB; hkVector4 m_perpendicular1; hkVector4 m_perpendicular2; };
class hkpPhantom : public hkpWorldObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_PHANTOM); // FUNCTION: SHH 0x10f75bf0
	void addPhantomOverlapListener(class hkpPhantomOverlapListener* listener); void removePhantomOverlapListener(class hkpPhantomOverlapListener* listener);
	virtual int setShape(const hkpShape* shape); virtual void* getMotionState(); virtual int getType() const; virtual void calcAabb(class hkAabb&); virtual void addOverlappingCollidable(hkpCollidable*); virtual hkBool isOverlappingCollidableAdded(hkpCollidable*); virtual void removeOverlappingCollidable(hkpCollidable*); virtual hkpPhantom* clone() const; virtual void updateShapeCollectionFilter(); virtual void deallocateInternalArrays(); unsigned char m_padPhantom[0x18];
};

inline hkpPhantom* hkGetPhantom(const hkpCollidable* collidable)
{
	if (collidable->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
		return static_cast<hkpPhantom*>(hkGetWorldObject(collidable));
	return 0;
}

class hkpShapePhantom : public hkpPhantom
{
public:
	virtual void setPositionAndLinearCast(const hkVector4&, const struct hkpLinearCastInput&, class hkpCdPointCollector&, class hkpCdPointCollector*); virtual void getClosestPoints(class hkpCdPointCollector&, const struct hkpCollisionInput*); virtual void getPenetrations(class hkpCdBodyPairCollector&, const struct hkpCollisionInput* = 0);
	void setTransform(const hkTransform& transform); const hkTransform& getTransform() const { return m_motionTransform; }
	void setPosition(const hkVector4& position, float extraTolerance); unsigned char m_padShapePhantom[0x08]; hkTransform m_motionTransform;
};
class hkpCharacterProxyCinfo
{
public:
	hkpCharacterProxyCinfo() // FUNCTION: SHH 0x10f767b0
		: m_position(0.0f, 0.0f, 0.0f, 0.0f),
		  m_velocity(0.0f, 0.0f, 0.0f, 0.0f),
		  m_dynamicFriction(1.0f),
		  m_staticFriction(0.0f),
		  m_keepContactTolerance(0.1f),
		  m_up(0.0f, 1.0f, 0.0f, 0.0f),
		  m_extraUpStaticFriction(0.0f),
		  m_extraDownStaticFriction(0.0f),
		  m_shapePhantom(0),
		  m_keepDistance(0.05f),
		  m_contactAngleSensitivity(10.0f),
		  m_userPlanes(4),
		  m_maxCharacterSpeedForSolver(10.0f),
		  m_characterStrength(3.402820018e+38f),
		  m_characterMass(0.0f),
		  m_maxSlope(1.57079637f),
		  m_penetrationRecoverySpeed(1.0f),
		  m_maxCastIterations(10),
		  m_refreshManifoldInCheckSupport(false)
	{
	}
	hkVector4 m_position;
	hkVector4 m_velocity;
	float m_dynamicFriction;
	float m_staticFriction;
	float m_keepContactTolerance;
	hkVector4 m_up;
	float m_extraUpStaticFriction;
	float m_extraDownStaticFriction;
	hkpShapePhantom* m_shapePhantom;
	float m_keepDistance;
	float m_contactAngleSensitivity;
	unsigned int m_userPlanes;
	float m_maxCharacterSpeedForSolver;
	float m_characterStrength;
	float m_characterMass;
	float m_maxSlope;
	float m_penetrationRecoverySpeed;
	int m_maxCastIterations;
	bool m_refreshManifoldInCheckSupport;
};
class hkStepInfo
{
public:
	hkPadSpu<float> m_startTime;
	hkPadSpu<float> m_endTime;
	hkPadSpu<float> m_deltaTime;
	hkPadSpu<float> m_invDeltaTime;
};

class hkpCharacterProxy : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x33);
	hkpCharacterProxy(const hkpCharacterProxyCinfo& info);
	const hkVector4& getPosition() const;
	void setPosition(const hkVector4& pos);
	const hkVector4& getLinearVelocity() const;
	hkpShapePhantom* getShapePhantom(); void setLinearVelocity(const hkVector4& vel); void checkSupport(const hkVector4& direction, struct hkpSurfaceInfo& ground);
	void addCharacterProxyListener(class hkpCharacterProxyListener* listener);
	void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4& worldGravity, hkpAllCdPointCollector& castCollector, hkpAllCdPointCollector& startPointCollector);
	unsigned char m_padCharacterProxy[0xB8];
};
struct hkpSurfaceInfo
{
	enum SupportedState
	{
		UNSUPPORTED = 0,
		SLIDING = 1,
		SUPPORTED = 2
	}; hkpSurfaceInfo() : m_supportedState(SUPPORTED), m_surfaceNormal(0.0f, 0.0f, 1.0f, 0.0f), m_surfaceVelocity(0.0f, 0.0f, 0.0f, 0.0f), m_surfaceDistance(0.0f), m_surfaceMotionType(hkpMotion::MOTION_FIXED) {} SupportedState m_supportedState; hkVector4 m_surfaceNormal; hkVector4 m_surfaceVelocity; float m_surfaceDistance; hkpMotion::MotionType m_surfaceMotionType;
};
class hkpCharacterProxyListener
{
public:
	virtual ~hkpCharacterProxyListener() {}
	virtual void processConstraintsCallback(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input) {} // FUNCTION: SHH 0x10f77e10
	virtual void contactPointAddedCallback(const hkpRootCdPoint& point) {} // FUNCTION: SHH 0x10f77e20
	virtual void contactPointRemovedCallback(const hkpRootCdPoint& point) {} // FUNCTION: SHH 0x10f77e30
	virtual void characterInteractionCallback(hkpCharacterProxy* proxy, hkpCharacterProxy* otherProxy, const hkContactPoint& contact) {} // FUNCTION: SHH 0x10f77e40
	virtual void objectInteractionCallback(hkpCharacterProxy* proxy, const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output) {} // FUNCTION: SHH 0x10f77e50
};

namespace physics
{
struct TProxyMoveCheckInfo
{
	enum TSupportedState
	{
		Unsupported = 0,
		Sliding = 1,
		Supported = 2
	}; TSupportedState m_supportedState; TVector m_surfaceNormal; TVector m_surfaceVelocity;
};


TProxyMoveCheckInfo::TSupportedState ConvertState(hkpSurfaceInfo::SupportedState state);

namespace factory
{
	template <class T>
	T* InstantiateHavokClass();
	template <class T, class A1, class A2>
	T* InstantiateHavokClass(A1& a1, A2& a2);
	template <class T, class A1>
	T* InstantiateHavokClass(A1& a1);
	template <class T, class A1, class A2, class A3>
	T* InstantiateHavokClass(A1& a1, A2& a2, A3& a3);
}
}

enum hkpCollidableAccept
{
	HK_COLLIDABLE_ACCEPT = 0,
	HK_COLLIDABLE_REJECT = 1
};

struct hkpCollidableAddedEvent
{
	const hkpPhantom* m_phantom;
	const hkpCollidable* m_collidable;
	hkpCollidableAccept m_collidableAccept;
};

struct hkpCollidableRemovedEvent
{
	const hkpPhantom* m_phantom;
	const hkpCollidable* m_collidable;
	hkBool m_collidableWasAdded;
};

struct hkpRootCdBodyPair
{
	const hkpCollidable* m_rootCollidableA;
	unsigned int m_shapeKeyA;
	const hkpCollidable* m_rootCollidableB;
	unsigned int m_shapeKeyB;
};












class hkpCdBodyPairCollector
{
public:
	static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkpCdBodyPairCollector), (HK_MEMORY_CLASS)0x1e); } }
	hkpCdBodyPairCollector() { m_earlyOut = false; }
	virtual ~hkpCdBodyPairCollector() {}
	virtual void addCdBodyPair(const hkpCdBody&, const hkpCdBody&) = 0;
	void reset() { m_earlyOut = false; }
protected:
	hkBool m_earlyOut;
};

class hkpAllCdBodyPairCollector : public hkpCdBodyPairCollector
{
public:
	static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkpAllCdBodyPairCollector), (HK_MEMORY_CLASS)0x1e); } }
	hkpAllCdBodyPairCollector() { reset(); }
	virtual ~hkpAllCdBodyPairCollector() {}
	void reset() { m_hits.setSizeUnchecked(0); hkpCdBodyPairCollector::reset(); }
	const hkArray<hkpRootCdBodyPair>& getHits() const { return m_hits; }
protected:
	virtual void addCdBodyPair(const hkpCdBody&, const hkpCdBody&);
	hkInplaceArray<hkpRootCdBodyPair, 16> m_hits;
};

class hkpSimpleShapePhantom : public hkpShapePhantom
{
public:
	hkpSimpleShapePhantom(const hkpShape* shape, const hkTransform& transform, unsigned int collisionFilterInfo = 0);
	unsigned char m_padSimpleShape[0x80];
};

class hkpCachingShapePhantom : public hkpShapePhantom
{
public:
	hkpCachingShapePhantom(const hkpShape* shape, const hkTransform& transform, unsigned int collisionFilterInfo = 0);
	unsigned char m_padCachingShape[0x80];
};

struct hkpCdPoint
{
	hkContactPoint m_contact;
	const hkpCdBody& m_cdBodyA;
	const hkpCdBody& m_cdBodyB;
};

struct hkpCharacterObjectInteractionEvent
{
	hkVector4 m_position;
	hkVector4 m_normal;
	float m_objectImpulse;
	float m_timestep;
	float m_projectedVelocity;
	float m_objectMassInv;
	hkpRigidBody* m_body;
};

struct hkpCharacterObjectInteractionResult
{
	hkVector4 m_objectImpulse;
	hkVector4 m_impulsePosition;
};

#endif
