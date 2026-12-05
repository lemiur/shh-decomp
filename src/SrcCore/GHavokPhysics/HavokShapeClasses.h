#ifndef HAVOKSHAPECLASSES_H
#define HAVOKSHAPECLASSES_H

#include "HavokCharacterProxyApi.h"
#include "../../Slayer/Tools/HavokTools/HavokMaterial.h"

// ABI declarations for the Havok shape classes used by HavokShapes.cpp.
extern float hkConvexShapeDefaultRadius;
extern const hkClass hkpConvexShapeClass;

class hkpSphereRepShape : public hkpShape
{
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
	void setRadius(float radius) { m_radius = radius; }

protected:
	float m_radius; /* +0x010 */
};

class hkpSphereShape : public hkpConvexShape
{
public:
	hkpSphereShape(float radius);
};

class hkpCylinderShape : public hkpConvexShape
{
public:
	hkpCylinderShape(const hkVector4& vertexA, const hkVector4& vertexB, float cylinderRadius, float paddingRadius = hkConvexShapeDefaultRadius);
};

class hkpCapsuleShape : public hkpConvexShape
{
public:
	hkpCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, float radius);
};

class hkpBoxShape : public hkpConvexShape
{
public:
	hkpBoxShape(const hkVector4& halfExtents, float radius = hkConvexShapeDefaultRadius);
};

class hkpTriangleShape : public hkpConvexShape
{
public:
	hkpTriangleShape(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, float radius = hkConvexShapeDefaultRadius);
};

class hkpConvexTranslateShape : public hkpConvexShape
{
public:
	hkpConvexTranslateShape(const hkpConvexShape* childShape, const hkVector4& translation);
};

class hkpConvexTransformShape : public hkpConvexShape
{
public:
	hkpConvexTransformShape(const hkpConvexShape* childShape, const hkTransform& transform);
};

#endif
