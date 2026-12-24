#include "HavokShapes.h"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "HavokShapeClasses.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
static const float CONVEX_RADIUS = 0.025f;



// Holds a pointer to a Havok shape. Neither this nor the destructor changes the shape's reference count.
physics::TShape::TShape(hkpShape* shape) : m_shape(shape) // FUNCTION: SHH 0x10f9e290
{
}
physics::TShape::~TShape() // FUNCTION: SHH 0x10f9e2b0
{
}

// Creates a sphere around the origin. The radius is in game units.
physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e2c0
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* shape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	return TShape(shape);
}

// Creates a cylinder between two end points, all in game units.
physics::TShape physics::CreateShape(const physics::TCylinderProps& cylinder, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e320
{
	hkVector4 ep1 = ToHavokVector(cylinder.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(cylinder.GetEndPoint2());
	float radius = ToHavokUnits(cylinder.GetRadius());
	hkpCylinderShape* shape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	return TShape(shape);
}

// Creates a box around the origin from its half extents, with a collision margin of 2.5 cm.
physics::TShape physics::CreateShape(const physics::TBoxProps& box, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e3c0
{
	hkVector4 halfExtents = ToHavokVector(box.GetHalfExtents());
	hkpBoxShape* shape = factory::InstantiateHavokClass<hkpBoxShape>(halfExtents);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}

// Creates a sphere away from the origin. The reference to the inner sphere is never released.
physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e430
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* sphereShape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(sphereShape, trans);
	return TShape(shape);
}
// Creates a cylinder moved by an offset. The reference to the inner cylinder is never released.
physics::TShape physics::CreateShape(const physics::TCylinderProps& cylinder, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e4d0
{
	hkVector4 ep1 = ToHavokVector(cylinder.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(cylinder.GetEndPoint2());
	float radius = ToHavokUnits(cylinder.GetRadius());
	hkpCylinderShape* cylinderShape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(cylinderShape, trans);
	return TShape(shape);
}
// Creates a box away from the origin, with a collision margin of 2.5 cm.
physics::TShape physics::CreateShape(const physics::TBoxProps& box, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e5a0
{
	hkVector4 halfExtents = ToHavokVector(box.GetHalfExtents());
	hkpBoxShape* boxShape = factory::InstantiateHavokClass<hkpBoxShape>(halfExtents);
	boxShape->setRadius(CONVEX_RADIUS);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(boxShape, trans);
	boxShape->removeReference();
	return TShape(shape);
}

// Creates a capsule between two end points, all in game units.
physics::TShape physics::CreateShape(const physics::TCapsuleProps& capsule, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e650
{
	hkVector4 ep1 = ToHavokVector(capsule.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(capsule.GetEndPoint2());
	float radius = ToHavokUnits(capsule.GetRadius());
	hkpCapsuleShape* shape = factory::InstantiateHavokClass<hkpCapsuleShape>(ep1, ep2, radius);
	return TShape(shape);
}
physics::TShape physics::CreateShape(const physics::TTriangleProps& triangle, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e6f0
{
	hkVector4 v0 = ToHavokVector(triangle.GetVertices()[0]);
	hkVector4 v1 = ToHavokVector(triangle.GetVertices()[1]);
	hkVector4 v2 = ToHavokVector(triangle.GetVertices()[2]);
	hkpTriangleShape* shape = factory::InstantiateHavokClass<hkpTriangleShape>(v0, v1, v2);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}
physics::TShape physics::CreateShape(const physics::TConvexPolygonProps& poly, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e7a0
{
	hkArray<hkVector4> hkVerts;
	const TArray<TVector>& verts = poly.GetVertices();
	for (int i = 0; i < verts.Length(); ++i)
	{
		hkVerts.pushBack(ToHavokVector(verts[i]));
	}
	hkStridedVertices stridedVerts;
	stridedVerts.m_numVertices = hkVerts.getSize();
	stridedVerts.m_striding = sizeof(hkVector4);
	stridedVerts.m_vertices = &(hkVerts[0](0));
	hkArray<hkVector4> planeEquations;
	hkGeometry geo;
	hkpGeometryUtility::createConvexGeometry(stridedVerts, geo, planeEquations);
	stridedVerts.m_numVertices = geo.m_vertices.getSize();
	stridedVerts.m_striding = sizeof(hkVector4);
	stridedVerts.m_vertices = &(geo.m_vertices[0](0));
	hkpConvexVerticesShape* shape = factory::InstantiateHavokClass<hkpConvexVerticesShape>(stridedVerts, planeEquations);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}


// Creates a shape from the triangles of a collision mesh. The mesh data is not copied, so it has to stay in
// memory for as long as the shape is used.
physics::TShape physics::CreateShape(const physics::TMeshProps& mesh, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e9e0
{
	const TMeshBoundInfo::TMesh* meshData = mesh.GetMeshData();
	ASSERT(meshData);
	ASSERT(meshData->m_vertices.Length());
	ASSERT(meshData->m_indices.Length());
	hkpMeshShape* shape = factory::InstantiateHavokClass<hkpMeshShape>();
	hkpMeshShape::Subpart part;
	part.m_numVertices = meshData->m_vertices.Length() / 3;
	part.m_vertexStriding = sizeof(float) * 3;
	part.m_vertexBase = &meshData->m_vertices[0];
	part.m_numTriangles = meshData->m_indices.Length() / 3;
	part.m_indexStriding = sizeof(unsigned short) * 3;
	part.m_indexBase = &meshData->m_indices[0];
	part.m_stridingType = hkpMeshShape::INDICES_INT16;
	part.m_materialIndexBase = 0;
	shape->addSubpart(part);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}



// Creates a convex shape from the points of a collision hull, with a margin of 2.5 cm. The temporary geometry
// that is needed to find its planes is never freed.
physics::TShape physics::CreateShape(const physics::TConvexHullProps& hull, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9eb80
{
	const TMeshBoundInfo::THull* hullData = hull.GetConvexHullData();
	ASSERT(hullData);
	ASSERT(hullData->m_vertices.Length());
	hkStridedVertices verts;
	verts.m_numVertices = hullData->m_vertices.Length() / 3;
	verts.m_striding = sizeof(float) * 3;
	verts.m_vertices = &hullData->m_vertices[0];
	hkArray<hkVector4> planeEquations;
	hkGeometry* geo = factory::InstantiateHavokClass<hkGeometry>();
	hkpGeometryUtility::createConvexGeometry(verts, *geo, planeEquations);
	hkpConvexVerticesShape* shape = factory::InstantiateHavokClass<hkpConvexVerticesShape>(verts, planeEquations);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}

// Starts a shape that is made of several others. Add the parts with AddShape(), and finish with
// EndCustomShape(), which also deletes the creator.
physics::TShapeCreator* physics::BeginCustomShape() // FUNCTION: SHH 0x10f9ece0
{
	return new TShapeCreatorImpl();
}


// Combines the parts that were added into one shape and deletes the creator. Without any parts, the result
// holds a null shape.
physics::TShape physics::EndCustomShape(physics::TShapeCreator* creator) // FUNCTION: SHH 0x10f9ed80
{
	TShapeCreatorImpl* c = rtti_cast<TShapeCreatorImpl>(creator);
	ASSERT(c);
	hkpShape* shape = c->ConstructShape();
	delete c;
	return TShape(shape);
}
// Wraps a shape so that it is moved and turned. For convex shapes, turns up to 0.1 degrees are ignored.
hkpShape* physics::ApplyTransform(hkpShape* shape, const TMatrix4& tm) // FUNCTION: SHH 0x10f9ee20
{
	if (tm != TMatrix4::IDENTITY)
	{
		if (IsTypeOf(shape, hkpConvexShapeClass))
		{
			hkpConvexShape* convexShape = static_cast<hkpConvexShape*>(shape);
			TRotation rot(*tm.Get_Matrix3());
			if (MathAbs(rot.angle) <= 0.1f)
			{
				hkVector4 trans = ToHavokVector(tm.rl);
				hkpConvexTranslateShape* translateShape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(convexShape, trans);
				return translateShape;
			}
			else
			{
				hkTransform hkTM = ToHavokTransform(tm);
				hkpConvexTransformShape* transformShape = factory::InstantiateHavokClass<hkpConvexTransformShape>(convexShape, hkTM);
				return transformShape;
			}
		}
		else
		{
			hkTransform hkTM = ToHavokTransform(tm);
			hkpTransformShape* transformShape = factory::InstantiateHavokClass<hkpTransformShape>(shape, hkTM);
			return transformShape;
		}
	}
	return shape;
}
// Returns the parts as one list shape, a single part on its own, or null if there are none.
hkpShape* physics::TShapeCreatorImpl::ConstructShape() // FUNCTION: SHH 0x10f9ef80
{
	if (m_entries.Length() == 0)
		return 0;

	hkArray<hkpShape*> shapeList(m_entries.Length());
	for (int i = 0; i < m_entries.Length(); ++i)
	{
		shapeList[i] = ApplyTransform(m_entries[i].m_shape, m_entries[i].m_transform);
	}

	if (shapeList.getSize() == 1)
		return shapeList[0];

	int size = shapeList.getSize();
	hkpShape** allShapes = &shapeList[0];
	return factory::InstantiateHavokClass<hkpListShape>(allShapes, size);
}

// Adds a part to the shape, with its own position and rotation.
void physics::TShapeCreatorImpl::AddShape(const physics::TShape& shape, const TMatrix4& transform) // FUNCTION: SHH 0x10f9f0e0
{
	TEntry entry;
	entry.m_shape = shape.GetShape();
	entry.m_transform = transform;
	m_entries.Add(entry);
}


// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x10f9f680 ??_ETShapeCreator@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9f7d0 ??_ETShapeCreatorImpl@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f9f900 ??0?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f9f980 ??1?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f9fa90 ?OnHeapSwitch@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f9fad0 ?OnHeapReset@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f9fbb0 ?Add@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEHABUTEntry@TShapeCreatorImpl@physics@@@Z
// FUNCTION: SHH 0x10fa07c0 ??$rtti_cast@UTShapeCreatorImpl@physics@@@@YAPAUTShapeCreatorImpl@physics@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10fa0a00 ??_G?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa0ab0 ?At@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEAAUTEntry@TShapeCreatorImpl@physics@@H@Z
// FUNCTION: SHH 0x10fa0ba0 ?Expand@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10fa0c40 ?MoveToNewBuffer@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10fa0cc0 ?SetAllocLength@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa0e70 ?Allocate@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@CAPAUTEntry@TShapeCreatorImpl@physics@@H@Z
// FUNCTION: SHH 0x10fa0ec0 ??$UninitializedCopy@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z
// FUNCTION: SHH 0x10fa0fa0 ?Erase@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXPAUTEntry@TShapeCreatorImpl@physics@@0@Z
// FUNCTION: SHH 0x10fa10b0 ??$Move@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z



// FUNCTION: SHH 0x10f9f860 ?pushBack@?$hkArray@VhkVector4@@@@QAEXABVhkVector4@@@Z


// FUNCTION: SHH 0x10f9fe30 ??$InstantiateHavokClass@VhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpBoxShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10f9fef0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpSphereShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpSphereShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10f9ffb0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpCylinderShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpCylinderShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa0070 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpBoxShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa0830 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpConvexShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpConvexShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa08f0 ??$InstantiateHavokClass@VhkpConvexTransformShape@@PAVhkpConvexShape@@VhkTransform@@@factory@physics@@YAPAVhkpConvexTransformShape@@AAPAVhkpConvexShape@@AAVhkTransform@@@Z
// FUNCTION: SHH 0x10fa09b0 ??3hkpConvexTransformShape@@SAXPAX@Z
// FUNCTION: SHH 0x10f9f4d0 ??1hkGeometry@@QAE@XZ
// FUNCTION: SHH 0x10fa0130 ??$InstantiateHavokClass@VhkpTriangleShape@@VhkVector4@@V2@V2@@factory@physics@@YAPAVhkpTriangleShape@@AAVhkVector4@@00@Z
// FUNCTION: SHH 0x10fa0590 ??$InstantiateHavokClass@VhkpConvexVerticesShape@@UhkStridedVertices@@V?$hkArray@VhkVector4@@@@@factory@physics@@YAPAVhkpConvexVerticesShape@@AAUhkStridedVertices@@AAV?$hkArray@VhkVector4@@@@@Z
// FUNCTION: SHH 0x10fa0650 ??$InstantiateHavokClass@VhkpMeshShape@@@factory@physics@@YAPAVhkpMeshShape@@XZ
// FUNCTION: SHH 0x10fa0710 ??$InstantiateHavokClass@UhkGeometry@@@factory@physics@@YAPAUhkGeometry@@XZ
// FUNCTION: SHH 0x10fa0a40 ?releaseMemory@?$hkArray@UTriangle@hkGeometry@@@@IAEXXZ
// FUNCTION: SHH 0x10fa0430 ??_GhkpShape@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa0480 ??_EhkpSphereRepShape@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa04d0 ??_EhkpConvexShape@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa0540 ??_EhkpTriangleShape@@UAEPAXI@Z
