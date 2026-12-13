#ifndef HAVOKSHAPECLASSES_H
#define HAVOKSHAPECLASSES_H

#include "HavokCharacterProxyApi.h"
#include "../../Slayer/Tools/HavokTools/HavokMaterial.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"

// ABI declarations for the Havok shape classes used by HavokShapes.cpp.
extern const hkClass hkpConvexShapeClass;

class hkpBoxShape : public hkpConvexShape
{
public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	hkpBoxShape(const hkVector4& halfExtents, float radius = hkConvexShapeDefaultRadius);
	const hkVector4& getHalfExtents() const { return m_halfExtents; }

	hkVector4 m_halfExtents; /* +0x020 */
};

class hkpTriangleShape : public hkpConvexShape
{
public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	hkpTriangleShape(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, float radius = hkConvexShapeDefaultRadius) // FUNCTION: SHH 0x10fa0200 ??0hkpTriangleShape@@QAE@ABVhkVector4@@00M@Z
		: hkpConvexShape(HK_SHAPE_TRIANGLE, radius)
	{
		m_vertexA = v0;
		m_vertexB = v1;
		m_vertexC = v2;
		m_weldingInfo = 0;
		m_weldingType = 6; // HK_WELDING_TYPE_ANTIPARALLEL
		m_extrusion.setZero4();
		m_isExtruded = 0; // retail stores this after the extrusion
	}
	virtual int calcSizeForSpu(const CalcSizeForSpuInput&, int) const { return 0x60; } // FUNCTION: SHH 0x10fa0520 ?calcSizeForSpu@hkpTriangleShape@@UBEHABUCalcSizeForSpuInput@hkpShape@@H@Z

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
public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const; virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpConvexTranslateShape(const hkpConvexShape* childShape, const hkVector4& translation);
	const hkpConvexShape* getChildShape() const { return static_cast<const hkpConvexShape*>(m_childShape.getChild()); }
	const hkVector4& getTranslation() const { return m_translation; }

	hkpSingleShapeContainer m_childShape; /* +0x014 */
	int m_childShapeSize; /* +0x01c */
	hkVector4 m_translation; /* +0x020 */
};

class hkpConvexTransformShape : public hkpConvexShape
{
public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const; virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpConvexTransformShape(const hkpConvexShape* childShape, const hkTransform& transform);
	const hkpConvexShape* getChildShape() const { return static_cast<const hkpConvexShape*>(m_childShape.getChild()); }
	const hkTransform& getTransform() const { return m_transform; }

	hkpSingleShapeContainer m_childShape; /* +0x014 */
	int m_childShapeSize; /* +0x01c */
	hkTransform m_transform; /* +0x020 */
};

extern const hkClass hkpMeshShapeClass;

class hkpMoppCode : public hkReferencedObject
{
};

class hkpMoppCodeStreamer
{
public:
	static hkpMoppCode* readMoppCodeFromArchive(class hkIArchive& input);
	static void writeMoppCodeToArchive(const hkpMoppCode* code, class hkOArchive& output);
};

class hkpMoppCompilerInput
{
public:
	hkpMoppCompilerInput();
	hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;
	float m_relativeFitToleranceOfInternalNodes;
	float m_absoluteFitToleranceOfInternalNodes;
	float m_absoluteFitToleranceOfTriangles;
	hkBool m_useShapeKeys;
	hkBool m_enablePrimitiveSplitting;
	hkBool m_enableChunkSubdivision;
	hkBool m_enableInterleavedBuilding;
	hkBool m_cachePrimitiveExtents;
	hkBool m_embedTerminals;
	unsigned char* m_embeddedMaterialIndices;
};

struct hkpMoppCodeReindexedTerminal;

class hkpMoppUtility
{
public:
	static hkpMoppCode* buildCode(const hkpShapeContainer* shapeContainer, const hkpMoppCompilerInput& req, hkArray<hkpMoppCodeReindexedTerminal>* reindexInfo = 0);
};

class hkpMoppBvTreeShape : public hkpShape
{
public: virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const class hkpCdBody&, class hkpRayHitCollector&) const; virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const; // pure in hkpShape; defined in the Havok library
	hkpMoppBvTreeShape(const hkpShapeCollection* shapeCollection, const hkpMoppCode* code);
	const hkpShape* getChild() const { return m_child.getChild(); }
	const hkpShapeCollection* getShapeCollection() const { return static_cast<const hkpShapeCollection*>(m_child.getChild()); }
	unsigned char m_pad[0x20];
	hkpSingleShapeContainer m_child;
	unsigned char m_pad2[0x8];
};

extern float hkDefaultTriangleDegeneracyTolerance;

class hkpMeshMaterial
{
public:
	static void* operator new[](unsigned int nbytes) { return hkThreadMemory::getInstance().allocate(nbytes, (HK_MEMORY_CLASS)2); }
	unsigned int m_filterInfo;
};

class hkpMeshShape : public hkpShapeCollection
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);

	enum IndexStridingType
	{
		INDICES_INVALID = 0,
		INDICES_INT16 = 1,
		INDICES_INT32 = 2,
		INDICES_MAX_ID = 3
	};

	enum MaterialIndexStridingType
	{
		MATERIAL_INDICES_INVALID = 0,
		MATERIAL_INDICES_INT8 = 1,
		MATERIAL_INDICES_INT16 = 2
	};

	struct Subpart
	{
		Subpart()
		{
			m_materialIndexStridingType = MATERIAL_INDICES_INT8;
			m_materialIndexStriding = 0;
			m_materialStriding = 0;
			m_numMaterials = 1;
			m_materialBase = 0;
			m_materialIndexBase = 0;
			m_triangleOffset = -1;
			m_flipAlternateTriangles = 0;
		}

		const float* m_vertexBase;
		int m_vertexStriding;
		int m_numVertices;
		const void* m_indexBase;
		hkEnum<IndexStridingType, signed char> m_stridingType;
		hkEnum<MaterialIndexStridingType, signed char> m_materialIndexStridingType;
		int m_indexStriding;
		int m_flipAlternateTriangles;
		int m_numTriangles;
		const void* m_materialIndexBase;
		int m_materialIndexStriding;
		const hkpMeshMaterial* m_materialBase;
		int m_materialStriding;
		int m_numMaterials;
		int m_triangleOffset;
	};

	hkpMeshShape(float radius = hkConvexShapeDefaultRadius, int numBitsForSubpartIndex = 12);
	virtual float getMaximumProjection(const hkVector4&) const;
	virtual void castRayWithCollector(const struct hkpShapeRayCastInput&, const hkpCdBody&, class hkpRayHitCollector&) const;
	virtual const hkpShapeContainer* getContainer() const;
	virtual int calcSizeForSpu(const CalcSizeForSpuInput&, int) const;
	virtual void getAabbImpl(const hkTransform&, float, hkAabb&) const;
	virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	virtual void addSubpart(const Subpart& part);
	virtual hkpShapeKey getFirstKey() const;
	virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
	virtual const hkpShape* getChildShape(hkpShapeKey key, ShapeBuffer& buffer) const;
	virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;

	inline int getMaterialIndex(unsigned int key) const;
	inline const hkpMeshMaterial* getMeshMaterial(unsigned int key) const;
	void setRadius(float r) { m_radius = r; }

	unsigned char m_pad0[0x18];
	int m_numBitsForSubpartIndex;
	hkArray<Subpart> m_subparts;
	hkArray<unsigned short> m_weldingInfo;
	unsigned char m_weldingType;
	float m_radius;
	int m_pad[3];
};

struct hkGeometry
{
	static void* operator new(unsigned int nbytes) { return hkThreadMemory::getInstance().allocateChunkConstSize(static_cast<int>(nbytes), HK_MEMORY_CLASS_COLLIDE); }
	static void* operator new(unsigned int, void* p) { return p; }
	static void operator delete(void*, void*) {}
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE, hkGeometry)

	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

struct hkStridedVertices
{
	const float* m_vertices;
	int m_numVertices;
	int m_striding;
};

enum hkpGeomConvexHullMode
{
	HK_GEOM_CONVEXHULL_MODE_INVALID = 0,
	HK_GEOM_CONVEXHULL_MODE_FAST = 1,
	HK_GEOM_CONVEXHULL_MODE_ACCURATE_BUT_SLOW = 2,
	HK_GEOM_CONVEXHULL_MODE_MAX_ID = 3
};

class hkpGeometryUtility
{
public:
	static void createConvexGeometry(const hkStridedVertices& input, hkGeometry& geometryOut, hkArray<hkVector4>& planeEquationsOut, hkpGeomConvexHullMode mode = HK_GEOM_CONVEXHULL_MODE_FAST);
};

class hkpConvexVerticesShape : public hkpConvexShape
{
public: virtual void getAabbImpl(const class hkTransform&, float, class hkAabb&) const; virtual hkBool castRayImpl(const struct hkpShapeRayCastInput&, struct hkpShapeRayCastOutput&) const;
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE);
	hkpConvexVerticesShape(const hkStridedVertices& vertsIn, const hkArray<hkVector4>& planeEquations, float radius = hkConvexShapeDefaultRadius);
	void getOriginalVertices(hkArray<hkVector4>& vertices) const;

	unsigned char m_pad[0x4c];
};

#endif
