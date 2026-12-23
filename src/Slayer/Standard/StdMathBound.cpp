// StdMathBound.cpp -- bounds and distances for axis-aligned boxes.
// flags: /O2 /Ob2
#include "StdMathBound.h"
#include "StdMathPlane.h"
#include "./PC/StdMathMatrix_pc.hpp"

// Writes the six planes of the box's sides to pDst, with their normals pointing outward, in the order -x, +x,
// -y, +y, -z, +z.
void TBoundBox::GeneratePlanes(TPlane* pDst) const // FUNCTION: SHH 0x10c8b370
{
	pDst[0].Set(TVector(-1.0f, 0.0f, 0.0f), -m_vMin.x);
	pDst[1].Set(TVector(1.0f, 0.0f, 0.0f), m_vMax.x);
	pDst[2].Set(TVector(0.0f, -1.0f, 0.0f), -m_vMin.y);
	pDst[3].Set(TVector(0.0f, 1.0f, 0.0f), m_vMax.y);
	pDst[4].Set(TVector(0.0f, 0.0f, -1.0f), -m_vMin.z);
	pDst[5].Set(TVector(0.0f, 0.0f, 1.0f), m_vMax.z);
}
// Returns the distance from a point outside the box to its surface, or 1.0e38 for a point inside or on it.
float TBoundBox::ClosestDistanceToPoint(const TVector& vPoint) const // FUNCTION: SHH 0x10c8b510
{
	float fDistance = 1.0e38f;
	TVector vClosest(vPoint);
	TPlane tpList[6];
	GeneratePlanes(tpList);

	for (int i = 0; i < 6; ++i)
	{
		if (!tpList[i].IsPointInside(vClosest, 0.0001f))
		{
			tpList[i].ProjectPoint(vClosest);
		}
	}

	if (!vClosest.Compare(vPoint, 0.0001f))
	{
		fDistance = (vClosest - vPoint).Length();
	}


	return fDistance;
}
