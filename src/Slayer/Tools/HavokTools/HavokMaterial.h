#ifndef HAVOKMATERIAL_H
#define HAVOKMATERIAL_H

class hkBaseObject;
class hkClass;
class hkpCdBody;
class hkpMeshShape;
struct TBaseProperty;

namespace physics
{
	bool IsTypeOf(const hkBaseObject* obj, const hkClass& c);
	const hkpMeshShape* GetMeshShape(const hkpCdBody* c);
	const TBaseProperty* GetSurfaceMaterial(const hkpCdBody* phkCdBody, unsigned int shapeKey);
}

#endif
