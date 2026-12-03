#ifndef CHUNKRESTPHYSICS_H
#define CHUNKRESTPHYSICS_H

#include "StdMathQuat.h"

struct TBoundBox;
struct TMatrix4;
struct TPlane;

namespace ChunkSystem
{
struct TRestPhysics
{
	TRestPhysics();
	void Reset();
	void Start(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane, float time);
	bool Update(TVector& currentPosition, TQuat& currentOrientation, float elapsed);

	enum TRestOrientation
	{
		REST_XNeg,
		REST_XPos,
		REST_YPos,
		REST_YNeg,
		REST_ZPos,
		REST_ZNeg,
		REST_Count
	};

private:
	void FindRestOrientationSide(const TMatrix4& world, const TBoundBox& localBound);
	void CalcRestOrientation(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane);
	void CalcRestPosition(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane);

	TVector m_sourcePosition;
	TVector m_targetPosition;
	TQuat m_sourceOrientation;
	TQuat m_targetOrientation;
	float m_elapsed;
	float m_lerpTime;
	TRestOrientation m_restOrientation;
};
}

#endif
