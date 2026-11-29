#include "HavokMaterial.h"
#include "HavokReflection.h"














bool physics::IsTypeOf(const hkBaseObject* obj, const hkClass& c) // FUNCTION: SHH 0x10075f40
{
	const hkClass* type = hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry()->getClassFromVirtualInstance(obj);
	return c.isSuperClass(*type);
}


// STUB: SHH 0x10075fa0 // The PC Havok shape hierarchy and inline MOPP child accessor need verified ABI declarations. (const hkpMeshShape* physics::GetMeshShape(const hkpCdBody* c))





























// STUB: SHH 0x10076030 // The PC mesh material and its studio property extension need verified ABI declarations. (const TBaseProperty* physics::GetSurfaceMaterial(const hkpCdBody* phkCdBody, unsigned int shapeKey))
















// STUB: SHH 0x10076100 ?getMeshMaterial@hkpMeshShape@@QBEPBVhkpMeshMaterial@@I@Z // Requires the Havok 5 SDK inline definition.
// STUB: SHH 0x10076180 ?getMaterialIndex@hkpMeshShape@@QBEHI@Z // Requires the Havok 5 SDK inline definition.
