#ifndef HAVOKCHARACTERPROXYAPI_H
#define HAVOKCHARACTERPROXYAPI_H

#include "HavokRigidBodyApi.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "StdMathVector.h"

template <class T> class hkArray;
struct hkpCdPoint;
struct hkpRootCdPoint;
struct hkpSimplexSolverInput;
class hkContactPoint;
struct hkpCharacterObjectInteractionEvent;
struct hkpCharacterObjectInteractionResult;

enum hkpShapeType { HK_SHAPE_SPHERE = 3, HK_SHAPE_CAPSULE = 7, HK_SHAPE_MOPP = 0xb, HK_SHAPE_MESH = 0x14 };
const char* hkGetShapeTypeName(hkpShapeType type);

class hkpShape : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	unsigned long m_userData; /* +0x008 */
	unsigned int m_type; /* +0x00c */
	hkpShapeType getType() const { return static_cast<hkpShapeType>(m_type); }
	void setUserData(unsigned long data) { m_userData = data; }
	void getAabb(const hkTransform& localToWorld, float tolerance, class hkAabb& out) const { getAabbImpl(localToWorld, tolerance, out); }
	virtual float getMaximumProjection(const hkVector4&) const;
	virtual void castRayWithCollector(const void*, const hkpCdBody&, void*) const;
	virtual const class hkpShapeContainer* getContainer() const;
	virtual int calcSizeForSpu(const void*, int) const;
	virtual void getAabbImpl(const hkTransform&, float, class hkAabb&) const;
	virtual hkBool castRayImpl(const void*, void*) const;
};

class hkpTransformShape : public hkpShape
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpTransformShape(const hkpShape* childShape, const hkTransform& transform);
	unsigned char m_padTransformShape[0x60];
};

class hkpListShape : public hkpShape
{ public: HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE); hkpListShape(const hkpShape* const* shapeArray, int numShapes); unsigned char m_padListShape[0x60];
};
extern float hkConvexShapeDefaultRadius; class hkpSphereRepShape : public hkpShape {}; class hkpConvexShape : public hkpSphereRepShape { public: void setRadius(float radius) { m_radius = radius; } protected: float m_radius; /* +0x010 */ }; class hkpSphereShape : public hkpConvexShape { public: hkpSphereShape(float radius); }; class hkpCapsuleShape : public hkpConvexShape { public: hkpCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, float radius); void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; (&m_vertexA)[i](3) = m_radius; } protected: hkVector4 m_vertexA; hkVector4 m_vertexB; }; class hkpCylinderShape : public hkpConvexShape { public: hkpCylinderShape(const hkVector4& vertexA, const hkVector4& vertexB, float cylinderRadius, float paddingRadius = hkConvexShapeDefaultRadius); void setCylinderRadius(float radius); void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; } protected: hkVector4 m_vertexA; hkVector4 m_vertexB; };
class hkpPhantom : public hkpWorldObject
{ public: void addPhantomOverlapListener(class hkpPhantomOverlapListener* listener); void removePhantomOverlapListener(class hkpPhantomOverlapListener* listener);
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
class hkpCharacterProxy : public hkReferencedObject
{
public:
	const hkVector4& getPosition() const;
	void setPosition(const hkVector4& pos);
	const hkVector4& getLinearVelocity() const;
	hkpShapePhantom* getShapePhantom(); void setLinearVelocity(const hkVector4& vel); void checkSupport(const hkVector4& direction, struct hkpSurfaceInfo& ground);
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

hkVector4 ToHavokVector(const TVector& v);

inline hkVector4 CastVector(const TVector& v) // STUB: SHH 0x10f76f40
{

	return hkVector4(v.x, v.y, v.z, 0.0f);

}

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
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_PHANTOM);
	hkpSimpleShapePhantom(const hkpShape* shape, const hkTransform& transform, unsigned int collisionFilterInfo = 0);
	unsigned char m_padSimpleShape[0x80];
};

class hkpCachingShapePhantom : public hkpShapePhantom
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_PHANTOM);
	hkpCachingShapePhantom(const hkpShape* shape, const hkTransform& transform, unsigned int collisionFilterInfo = 0);
	unsigned char m_padCachingShape[0x80];
};

#endif
