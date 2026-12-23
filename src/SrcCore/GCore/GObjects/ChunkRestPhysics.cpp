#include "ChunkRestPhysics.h"
#include "StdMathMatrix.h"
#include "StdMathBound.h"
#include "StdMathPlane.h"
#include "StdMathTransform.h"
#include "./PC/StdMathMatrix_pc.hpp"


namespace ChunkSystem
{
	static const TVector REST_SIDE_NORMALS[TRestPhysics::REST_Count] =
	{
		TVector(1.0f, 0.0f, 0.0f),
		TVector(-1.0f, 0.0f, 0.0f),
		TVector(0.0f, 1.0f, 0.0f),
		TVector(0.0f, -1.0f, 0.0f),
		TVector(0.0f, 0.0f, 1.0f),
		TVector(0.0f, 0.0f, -1.0f)
	};
}









// Starts without a motion, so Update has nothing to do.
ChunkSystem::TRestPhysics::TRestPhysics() // FUNCTION: SHH 0x10507300
{
	Reset();
}
// Clears the motion; Update then returns false.
void ChunkSystem::TRestPhysics::Reset() // FUNCTION: SHH 0x105073b0
{
	m_elapsed = 0.0f;
	m_lerpTime = 0.0f;
	m_sourcePosition.Zero();
	m_targetPosition.Zero();
	m_sourceOrientation.Identity();
	m_targetOrientation.Identity();
}
// Prepares the motion that lays a chunk flat on restPlane within time seconds. Nothing calls it.
void ChunkSystem::TRestPhysics::Start(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane, float time) // FUNCTION: SHH 0x105074e0
{
	m_elapsed = 0.0f;
	m_lerpTime = time;
	m_sourcePosition = world.GetTranslation();
	m_sourceOrientation.Set(world);
	CalcRestOrientation(world, localBound, restPlane);
	CalcRestPosition(world, localBound, restPlane);
}
// Moves the chunk along its way to the rest position. Returns false once the time is over.
bool ChunkSystem::TRestPhysics::Update(TVector& currentPosition, TQuat& currentOrientation, float elapsed) // FUNCTION: SHH 0x10507560
{
	if (m_elapsed >= m_lerpTime)
		return false;

	m_elapsed += elapsed;
	float t = MClamp(m_elapsed / m_lerpTime, 0.0f, 1.0f);
	currentOrientation = MQuatSlerp(m_sourceOrientation, m_targetOrientation, t, true);
	currentOrientation.MakeClosest(m_sourceOrientation);

	MVectorLerp(currentPosition, m_sourcePosition, m_targetPosition, t);

	return true;
}








// Works out the rotation that lays the chunk on the plane with the side that FindRestOrientationSide picked.
// This only works for the X sides: for Y and Z the table of normals has the opposite sign, so the opposite side
// ends up on the plane.
void ChunkSystem::TRestPhysics::CalcRestOrientation(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane) // FUNCTION: SHH 0x105076b0
{
	FindRestOrientationSide(world, localBound);

	TVector result;
	Matrix3Transform(&result, world.Get_Matrix3(), &(-REST_SIDE_NORMALS[m_restOrientation]));
	TVector normal(result);

	TRotation rotation;
	rotation.axis = (TVectorP(-restPlane.n.x, -restPlane.n.y, -restPlane.n.z) % TVectorP(normal)).Normal();
	rotation.angle = MACos(TVectorP(-restPlane.n.x, -restPlane.n.y, -restPlane.n.z) ^ TVectorP(normal)) * (float)(180.0 / 3.14159265358979323846);

	if (rotation.axis.IsZero())
	{
		rotation.axis.Set(0.0f, 1.0f, 0.0f);
		rotation.angle = 0.0f;
	}

	TMatrix3 rot = rotation.ToMatrix();
	TMatrix3 orig(world.rx, world.ry, world.rz);
	TMatrix4 res(orig * rot, world.rl);
	m_targetOrientation.Set(res);
}
// Picks the thinnest axis of the bounding box, and of its two sides the one that faces down more.
void ChunkSystem::TRestPhysics::FindRestOrientationSide(const TMatrix4& world, const TBoundBox& localBound) // FUNCTION: SHH 0x10507cd0
{
	float dx = localBound.GetXLength();
	float dy = localBound.GetYLength();
	float dz = localBound.GetZLength();

	float smallestAngle = 3.14159274f;
	TPlane localRestPlane;
	TPlane worldRestPlane;
	float ang[2];


	if (dx < dy && dx < dz)
	{
		localRestPlane.Set(TVector::UNITX, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		ang[0] = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		ang[1] = 3.14159274f - ang[0];

		if (ang[0] < smallestAngle)
		{
			smallestAngle = ang[0];
			m_restOrientation = REST_XNeg;
		}
		if (ang[1] < smallestAngle)
		{
			smallestAngle = ang[1];
			m_restOrientation = REST_XPos;
		}
	}
	else if (dy < dz)
	{
		localRestPlane.Set(TVector::UNITY, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		ang[0] = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		ang[1] = 3.14159274f - ang[0];

		if (ang[0] < smallestAngle)
		{
			smallestAngle = ang[0];
			m_restOrientation = REST_YNeg;
		}
		if (ang[1] < smallestAngle)
		{
			smallestAngle = ang[1];
			m_restOrientation = REST_YPos;
		}
	}
	else
	{
		localRestPlane.Set(TVector::UNITZ, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		ang[0] = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		ang[1] = 3.14159274f - ang[0];

		if (ang[0] < smallestAngle)
		{
			smallestAngle = ang[0];
			m_restOrientation = REST_ZNeg;
		}
		if (ang[1] < smallestAngle)
		{
			smallestAngle = ang[1];
			m_restOrientation = REST_ZPos;
		}
	}
}
// Finds the place straight above or below the chunk where its chosen resting side touches the plane.
void ChunkSystem::TRestPhysics::CalcRestPosition(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane) // FUNCTION: SHH 0x105081d0
{
	float offset = 0.0f;
	switch (m_restOrientation)
	{
	case REST_XNeg: offset = -localBound.m_vMin.x; break;
	case REST_XPos: offset = localBound.m_vMax.x; break;
	case REST_YNeg: offset = -localBound.m_vMin.y; break;
	case REST_YPos: offset = localBound.m_vMax.y; break;
	case REST_ZNeg: offset = -localBound.m_vMin.z; break;
	case REST_ZPos: offset = localBound.m_vMax.z; break;
	}

	TVector pos(world.rl);
	TVector dir(TVector::UNITY);
	TVector normal(restPlane.n);
	float d = restPlane.d + offset;
	float np = normal ^ pos;
	float nd = normal ^ dir;
	float t = (d - np) / nd;
	m_targetPosition = pos + dir * t;
}
