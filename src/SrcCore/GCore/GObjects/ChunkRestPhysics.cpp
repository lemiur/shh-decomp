#include "ChunkRestPhysics.h"
#include "StdMathMatrix.h"
#include "StdMathBound.h"
#include "StdMathPlane.h"
#include "StdMathTransform.h"

void Matrix4Transform(TPlane* pDst, const TMatrix4* pMat, const TPlane* pSrc);

namespace ChunkSystem
{
	static const TVector REST_NORMALS[TRestPhysics::REST_Count] =
	{
		TVector(-1.0f, 0.0f, 0.0f),
		TVector(1.0f, 0.0f, 0.0f),
		TVector(0.0f, 1.0f, 0.0f),
		TVector(0.0f, -1.0f, 0.0f),
		TVector(0.0f, 0.0f, 1.0f),
		TVector(0.0f, 0.0f, -1.0f)
	};
}










ChunkSystem::TRestPhysics::TRestPhysics() // FUNCTION: SHH 0x10507300
{
	Reset();
}

void ChunkSystem::TRestPhysics::Reset() // FUNCTION: SHH 0x105073b0
{
	m_elapsed = 0.0f;
	m_lerpTime = 0.0f;
	m_sourcePosition.Zero();
	m_targetPosition.Zero();
	m_sourceOrientation.Identity();
	m_targetOrientation.Identity();
}

void ChunkSystem::TRestPhysics::Start(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane, float time) // FUNCTION: SHH 0x105074e0
{
	m_elapsed = 0.0f;
	m_lerpTime = time;
	m_sourcePosition = world.GetTranslation();
	m_sourceOrientation.Set(world);
	CalcRestOrientation(world, localBound, restPlane);
	CalcRestPosition(world, localBound, restPlane);
}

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











void ChunkSystem::TRestPhysics::CalcRestOrientation(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane) // FUNCTION: SHH 0x105076b0
{
	FindRestOrientationSide(world, localBound);

	TVector result;
	Matrix3Transform(&result, world.Get_Matrix3(), &(-REST_NORMALS[m_restOrientation]));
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

void ChunkSystem::TRestPhysics::FindRestOrientationSide(const TMatrix4& world, const TBoundBox& localBound) // STUB: SHH 0x10507cd0
{
	float dx = localBound.m_vMax.x - localBound.m_vMin.x;
	float dy = localBound.m_vMax.y - localBound.m_vMin.y;
	float dz = localBound.m_vMax.z - localBound.m_vMin.z;

	float minAngle = 3.14159274f;
	TPlane localRestPlane;
	TPlane worldRestPlane;
	float posAngle;
	float negAngle;

	if (dx < dy && dx < dz)
	{
		localRestPlane.Set(TVector::UNITX, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		posAngle = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		negAngle = 3.14159274f - posAngle;

		if (posAngle < minAngle)
		{
			minAngle = posAngle;
			m_restOrientation = REST_XNeg;
		}
		if (negAngle < minAngle)
		{
			minAngle = negAngle;
			m_restOrientation = REST_XPos;
		}
	}
	else if (dy < dz)
	{
		localRestPlane.Set(TVector::UNITY, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		posAngle = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		negAngle = 3.14159274f - posAngle;

		if (posAngle < minAngle)
		{
			minAngle = posAngle;
			m_restOrientation = REST_YNeg;
		}
		if (negAngle < minAngle)
		{
			minAngle = negAngle;
			m_restOrientation = REST_YPos;
		}
	}
	else
	{
		localRestPlane.Set(TVector::UNITZ, 0.0f);
		Matrix4Transform(&worldRestPlane, &world, &localRestPlane);

		posAngle = MACos(TVector::UNITY ^ TVector(worldRestPlane.n));
		negAngle = 3.14159274f - posAngle;

		if (posAngle < minAngle)
		{
			minAngle = posAngle;
			m_restOrientation = REST_ZNeg;
		}
		if (negAngle < minAngle)
		{
			minAngle = negAngle;
			m_restOrientation = REST_ZPos;
		}
	}
}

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
// STUB: SHH 0x10508840 ??LTVectorP@@QBE?AU0@ABU0@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10508950 ?Matrix4Transform@@YAXPAUTPlane@@PBUTMatrix4@@PBU1@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x105092d0 ?ProjectPoint@TPlane@@QBEXAAUTVector@@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10509390 ??DTPlane@@QBEMABUTVector@@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10509440 ?Compute@TPlane@@QAEXABUTVector@@00M@Z // Needs the corresponding declaration, inline body or caller.
