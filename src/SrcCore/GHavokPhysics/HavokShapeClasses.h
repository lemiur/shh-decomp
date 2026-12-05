#ifndef HAVOKSHAPECLASSES_H
#define HAVOKSHAPECLASSES_H

#include "HavokCharacterProxyApi.h"
#include "../../Slayer/Tools/HavokTools/HavokMaterial.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"

// ABI declarations for the Havok shape classes used by HavokShapes.cpp.
extern const hkClass hkpConvexShapeClass;

class hkpShapeContainer
{
public:
	virtual ~hkpShapeContainer();
};

class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
	const hkpShape* m_childShape; /* +0x004 */ const hkpShape* getChild() const { return m_childShape; }
};

class hkpBoxShape : public hkpConvexShape
{
public:
	hkpBoxShape(const hkVector4& halfExtents, float radius = hkConvexShapeDefaultRadius);

	hkVector4 m_halfExtents; /* +0x020 */
};

class hkpTriangleShape : public hkpConvexShape
{
public:
	hkpTriangleShape(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, float radius = hkConvexShapeDefaultRadius);

	unsigned short m_weldingInfo; /* +0x014 */
	unsigned char m_weldingType; /* +0x016 */
	unsigned char m_isExtruded; /* +0x017 */
	hkVector4 m_vertexA; /* +0x020 */
	hkVector4 m_vertexB; /* +0x030 */
	hkVector4 m_vertexC; /* +0x040 */
	hkVector4 m_extrusion; /* +0x050 */
};

class hkpConvexTranslateShape : public hkpConvexShape
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpConvexTranslateShape(const hkpConvexShape* childShape, const hkVector4& translation);

	hkpSingleShapeContainer m_childShape; /* +0x014 */
	int m_childShapeSize; /* +0x01c */
	hkVector4 m_translation; /* +0x020 */
};

class hkpConvexTransformShape : public hkpConvexShape
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpConvexTransformShape(const hkpConvexShape* childShape, const hkTransform& transform);

	hkpSingleShapeContainer m_childShape; /* +0x014 */
	int m_childShapeSize; /* +0x01c */
	hkTransform m_transform; /* +0x020 */
};

extern const hkClass hkpMeshShapeClass;

class hkpMoppBvTreeShape : public hkpShape
{
public:
	const hkpShape* getChild() const { return m_child.getChild(); }
	unsigned char m_pad[0x20];
	hkpSingleShapeContainer m_child;
};

class hkpMeshMaterial
{
public:
	unsigned int m_filterInfo;
};

class hkpMeshShape : public hkpShape
{
public:
	enum MaterialIndexStridingType
	{
		MATERIAL_INDICES_INVALID = 0,
		MATERIAL_INDICES_INT8 = 1,
		MATERIAL_INDICES_INT16 = 2
	};

	struct Subpart
	{
		unsigned char m_pad0[0x11];
		hkEnum<MaterialIndexStridingType, char> m_materialIndexStridingType;
		unsigned char m_pad1[0xe];
		const void* m_materialIndexBase;
		int m_materialIndexStriding;
		const hkpMeshMaterial* m_materialBase;
		int m_materialStriding;
		unsigned char m_pad2[0x8];
	};

	inline int getMaterialIndex(unsigned int key) const;
	inline const hkpMeshMaterial* getMeshMaterial(unsigned int key) const;

	unsigned char m_pad0[0x20];
	int m_numBitsForSubpartIndex;
	hkArray<Subpart> m_subparts;
};

#endif
