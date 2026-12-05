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

enum hkpShapeType { HK_SHAPE_MOPP = 0xb, HK_SHAPE_MESH = 0x14 };
const char* hkGetShapeTypeName(hkpShapeType type);

class hkpShape : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	unsigned long m_userData; /* +0x008 */
	unsigned int m_type; /* +0x00c */
	hkpShapeType getType() const { return static_cast<hkpShapeType>(m_type); }
};

class hkpTransformShape : public hkpShape
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpTransformShape(const hkpShape* childShape, const hkTransform& transform);
};

class hkpListShape : public hkpShape
{
};
extern float hkConvexShapeDefaultRadius; class hkpSphereRepShape : public hkpShape {}; class hkpConvexShape : public hkpSphereRepShape { public: void setRadius(float radius) { m_radius = radius; } protected: float m_radius; /* +0x010 */ }; class hkpSphereShape : public hkpConvexShape { public: hkpSphereShape(float radius); }; class hkpCapsuleShape : public hkpConvexShape { public: hkpCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, float radius); void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; (&m_vertexA)[i](3) = m_radius; } protected: hkVector4 m_vertexA; hkVector4 m_vertexB; }; class hkpCylinderShape : public hkpConvexShape { public: hkpCylinderShape(const hkVector4& vertexA, const hkVector4& vertexB, float cylinderRadius, float paddingRadius = hkConvexShapeDefaultRadius); void setCylinderRadius(float radius); void setVertex(int i, const hkVector4& position) { (&m_vertexA)[i] = position; } protected: hkVector4 m_vertexA; hkVector4 m_vertexB; };
class hkpPhantom : public hkpWorldObject
{ public: void removePhantomOverlapListener(class hkpPhantomOverlapListener* listener);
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
	virtual void setShape(const hkpShape* shape);
	void setTransform(const hkTransform& transform);
	void setPosition(const hkVector4& position, float extraTolerance);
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
	template <class T, class A1, class A2>
	T* InstantiateHavokClass(A1& a1, A2& a2);
	template <class T, class A1>
	T* InstantiateHavokClass(A1& a1);
	template <class T, class A1, class A2, class A3>
	T* InstantiateHavokClass(A1& a1, A2& a2, A3& a3);
}
}

#endif
