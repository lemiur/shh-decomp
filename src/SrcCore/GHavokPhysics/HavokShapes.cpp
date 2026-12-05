#include "HavokShapes.h"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "HavokShapeClasses.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
static const float CONVEX_RADIUS = 0.025f;




physics::TShape::TShape(hkpShape* shape) : m_shape(shape) // FUNCTION: SHH 0x10f9e290
{
}
physics::TShape::~TShape() // FUNCTION: SHH 0x10f9e2b0
{
}


physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e2c0
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* shape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TCylinderProps& cylinder, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e320
{
	hkVector4 ep1 = ToHavokVector(cylinder.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(cylinder.GetEndPoint2());
	float radius = ToHavokUnits(cylinder.GetRadius());
	hkpCylinderShape* shape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TBoxProps& box, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e3c0
{
	hkVector4 halfExtents = ToHavokVector(box.GetHalfExtents());
	hkpBoxShape* shape = factory::InstantiateHavokClass<hkpBoxShape>(halfExtents);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e430
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* sphereShape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(sphereShape, trans);
	return TShape(shape);
}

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
physics::TShape physics::CreateShape(const physics::TConvexPolygonProps& poly, const physics::TShapeProps& props) // STUB: SHH 0x10f9e7a0
{
	return TShape(0);
}




















physics::TShape physics::CreateShape(const physics::TMeshProps& mesh, const physics::TShapeProps& props) // STUB: SHH 0x10f9e9e0
{
	return TShape(0);
}





















physics::TShape physics::CreateShape(const physics::TConvexHullProps& hull, const physics::TShapeProps& props) // STUB: SHH 0x10f9eb80
{
	return TShape(0);
}

















physics::TShapeCreator* physics::BeginCustomShape() // FUNCTION: SHH 0x10f9ece0
{
	return new TShapeCreatorImpl();
}




physics::TShape physics::EndCustomShape(physics::TShapeCreator* creator) // FUNCTION: SHH 0x10f9ed80
{
	TShapeCreatorImpl* c = rtti_cast<TShapeCreatorImpl>(creator);
	ASSERT(c);
	hkpShape* shape = c->ConstructShape();
	delete c;
	return TShape(shape);
}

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

hkpShape* physics::TShapeCreatorImpl::ConstructShape() // STUB: SHH 0x10f9ef80
{
	return 0;
}
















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
// STUB: SHH 0x10fa0cc0 ?SetAllocLength@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa0e70 ?Allocate@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@CAPAUTEntry@TShapeCreatorImpl@physics@@H@Z
// FUNCTION: SHH 0x10fa0ec0 ??$UninitializedCopy@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z
// FUNCTION: SHH 0x10fa0fa0 ?Erase@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXPAUTEntry@TShapeCreatorImpl@physics@@0@Z
// FUNCTION: SHH 0x10fa10b0 ??$Move@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z

template physics::TShapeCreatorImpl::TEntry& TArray<physics::TShapeCreatorImpl::TEntry>::At(int);

// FUNCTION: SHH 0x10f9f860 ?pushBack@?$hkArray@VhkVector4@@@@QAEXABVhkVector4@@@Z
template void hkArray<hkVector4>::pushBack(const hkVector4&);

// FUNCTION: SHH 0x10f9fe30 ??$InstantiateHavokClass@VhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpBoxShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10f9fef0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpSphereShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpSphereShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10f9ffb0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpCylinderShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpCylinderShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa0070 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpBoxShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa0830 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpConvexShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpConvexShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10fa08f0 ??$InstantiateHavokClass@VhkpConvexTransformShape@@PAVhkpConvexShape@@VhkTransform@@@factory@physics@@YAPAVhkpConvexTransformShape@@AAPAVhkpConvexShape@@AAVhkTransform@@@Z
// FUNCTION: SHH 0x10fa09b0 ??3hkpConvexTransformShape@@SAXPAX@Z
