#include "HavokMaterial.h"
#include "HavokReflection.h"
#include "HavokSystemApi.h"
#include "../../../SrcCore/GHavokPhysics/HavokShapeClasses.h"
#include "XMLHeader.h"





// A Havok mesh material that also points to the engine's surface properties of a face.
struct TPhysicsMeshMaterial : public hkpMeshMaterial
{
	const TBaseProperty* m_pMaterial;
};
// Returns the material index of the triangle that the shape key stands for, or -1 if its part has none.
int hkpMeshShape::getMaterialIndex(unsigned int key) const // FUNCTION: SHH 0x10076180
{
	int partIndex = key >> (32 - m_numBitsForSubpartIndex);
	const Subpart& part = m_subparts[partIndex];
	if (part.m_materialIndexBase)
	{
		int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
		const char* basePtr = reinterpret_cast<const char*>(part.m_materialIndexBase) + triangleIndex * part.m_materialIndexStriding;
		int materialIndex = (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8) ? *reinterpret_cast<const unsigned char*>(basePtr) : *reinterpret_cast<const unsigned short*>(basePtr);
		return materialIndex;
	}
	return -1;
}
// Returns the material of the triangle that the shape key stands for, or 0 when its part has no materials.
const hkpMeshMaterial* hkpMeshShape::getMeshMaterial(unsigned int key) const // FUNCTION: SHH 0x10076100
{
	int matIdx = getMaterialIndex(key);
	if (matIdx != -1)
	{
		int partIndex = key >> (32 - m_numBitsForSubpartIndex);
		const Subpart& part = m_subparts[partIndex];
		return reinterpret_cast<const hkpMeshMaterial*>(reinterpret_cast<const char*>(part.m_materialBase) + part.m_materialStriding * matIdx);
	}
	return 0;
}
// Returns true when the object is of class c or of a class derived from it.
bool physics::IsTypeOf(const hkBaseObject* obj, const hkClass& c) // FUNCTION: SHH 0x10075f40
{
	const hkClass* type = hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry()->getClassFromVirtualInstance(obj);
	return c.isSuperClass(*type);
}
// Returns the triangle mesh of a body, also when it is wrapped in a MOPP tree, or 0 for any other shape.
const hkpMeshShape* physics::GetMeshShape(const hkpCdBody* c) // FUNCTION: SHH 0x10075fa0
{
	if (!c) return 0;
	const hkpShape* shape = c->m_shape;
	if (!shape) return 0;
	if (shape->getType() == HK_SHAPE_MOPP)
	{
		const hkpMoppBvTreeShape* mopp = static_cast<const hkpMoppBvTreeShape*>(shape);
		const hkpShape* child = mopp->getChild();
		if (child->getType() == HK_SHAPE_MESH && IsTypeOf(child, hkpMeshShapeClass))
		{
			return static_cast<const hkpMeshShape*>(child);
		}
	}
	else if (shape->getType() == HK_SHAPE_MESH)
	{
		return static_cast<const hkpMeshShape*>(shape);
	}
	return 0;
}
// Returns the surface properties of the triangle that was hit, or 0 when the body is not a triangle mesh.
const TBaseProperty* physics::GetSurfaceMaterial(const hkpCdBody* phkCdBody, unsigned int shapeKey) // FUNCTION: SHH 0x10076030
{
	if (shapeKey == 0xffffffff) return 0;
	const hkpMeshShape* meshShape = GetMeshShape(phkCdBody);
	if (!meshShape) return 0;
	if (meshShape->m_subparts.isEmpty()) return 0;
	const hkpMeshMaterial* pMat = meshShape->getMeshMaterial(shapeKey);
	const TPhysicsMeshMaterial* pPhysMat = static_cast<const TPhysicsMeshMaterial*>(pMat);
	return pPhysMat->m_pMaterial;
}
