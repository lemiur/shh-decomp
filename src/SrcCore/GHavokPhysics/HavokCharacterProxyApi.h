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

class hkpShape : public hkReferencedObject
{
public:
	unsigned long m_userData; /* +0x008 */
	unsigned int m_type; /* +0x00c */
};

class hkpTransformShape : public hkpShape
{
public:
	hkpTransformShape(const hkpShape* childShape, const hkTransform& transform);
};

class hkpListShape : public hkpShape
{
};

class hkpPhantom : public hkpWorldObject
{ public: void removePhantomOverlapListener(class hkpPhantomOverlapListener* listener);
};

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
	hkpShapePhantom* getShapePhantom();
};
struct hkpSurfaceInfo
{
	enum SupportedState
	{
		SUPPORTED = 0,
		SLIDING = 1,
		UNSUPPORTED = 2
	};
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
		Supported = 0,
		Sliding = 1,
		Unsupported = 2
	};
};

hkVector4 ToHavokVector(const TVector& v);

inline hkVector4 CastVector(const TVector& v) // STUB: SHH 0x10f76f40
{
	hkVector4 r;
	r.set(v.x, v.y, v.z, 0.0f);
	return r;
}

TProxyMoveCheckInfo::TSupportedState ConvertState(hkpSurfaceInfo::SupportedState state);

namespace factory
{
	template <class T, class A1, class A2>
	T* InstantiateHavokClass(A1& a1, A2& a2);
}
}

#endif
