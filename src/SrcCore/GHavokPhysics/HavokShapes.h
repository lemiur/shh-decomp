#ifndef HAVOKSHAPES_H
#define HAVOKSHAPES_H

#include "../GCore/GObjects/GPhysicsData.h"
#include "../GCore/GObjects/GPhysicsInterface.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "StdMathMatrix.h"

class hkpShape;
struct TVector;

namespace physics
{
struct TCylinderProps;
struct TBoxProps;
struct TCapsuleProps;
struct TTriangleProps;
struct TMeshProps;
struct TConvexPolygonProps;
struct TConvexHullProps;

struct TShape {
	TShape(hkpShape* shape); // havokshapes.cpp:15
	~TShape(); // havokshapes.cpp:18
	hkpShape* GetShape() const { return m_shape; } // havokshapes.h:23
private:
	hkpShape* m_shape; /* +0x000 */
}; // sizeof 0x4

struct TShapeCreatorImpl : public physics::TShapeCreator /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TShapeCreatorImpl, physics::TShapeCreator) // FUNCTION: SHH 0x10f9f6d0 // FUNCTION: SHH 0x10f9f700 // FUNCTION: SHH 0x10f9f780 // FUNCTION: SHH 0x10f9f7b0
	hkpShape* ConstructShape(); // havokshapes.cpp:221
private:
	virtual void AddShape(const physics::TShape& shape, const TMatrix4& transform); // override, havokshapes.cpp:241
public:
	struct TEntry {
		hkpShape* m_shape; /* +0x000 */
		TMatrix4 m_transform; /* +0x010 */
	}; // sizeof 0x50
private:
	TArray<physics::TShapeCreatorImpl::TEntry> m_entries; /* +0x004 */
}; // sizeof 0x24

TShape CreateShape(const TSphereProps& sphere, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TCylinderProps& cylinder, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TBoxProps& box, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TSphereProps& sphere, const TVector& translation, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TCylinderProps& cylinder, const TVector& translation, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TBoxProps& box, const TVector& translation, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TCapsuleProps& capsule, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TTriangleProps& triangle, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TConvexPolygonProps& poly, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TMeshProps& mesh, const TShapeProps& props = TShapeProps());
TShape CreateShape(const TConvexHullProps& hull, const TShapeProps& props = TShapeProps());
hkpShape* ApplyTransform(hkpShape* shape, const TMatrix4& tm);
}

#endif
