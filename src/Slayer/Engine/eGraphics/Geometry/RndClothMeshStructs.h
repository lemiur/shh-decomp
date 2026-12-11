#ifndef RNDCLOTHMESHSTRUCTS_H
#define RNDCLOTHMESHSTRUCTS_H

#include "../../../Standard/StdMathVector.h"

struct TRndClothMeshVector : public TVector
{
	TRndClothMeshVector() { Set(0.0f, 0.0f, 0.0f, 1.0f); }
	TRndClothMeshVector(float pX, float pY, float pZ, float pW) { Set(pX, pY, pZ, pW); }
	TRndClothMeshVector(const TVector& pSrc) { Set(pSrc); }
	void Set(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; pad = pSrc.pad; } // FUNCTION: SHH 0x111643d0
	void Set(float pX, float pY, float pZ, float pW) { x = pX; y = pY; z = pZ; pad = pW; }
	void SetW(float w) { pad = w; }
	float GetW() const { return pad; }
	static float FloatMin(const float x, const float y);
	static float FloatMax(const float x, const float y);
	static TRndClothMeshVector Min(const TRndClothMeshVector& a, const TRndClothMeshVector& b);
	static TRndClothMeshVector Max(const TRndClothMeshVector& a, const TRndClothMeshVector& b);
};

struct TRndClothMeshExternalTaperedCapsule
{
	TRndClothMeshVector m_previousPosition0;
	TRndClothMeshVector m_currentPosition0;
	TRndClothMeshVector m_finalPosition0;
	TRndClothMeshVector m_previousPosition1;
	TRndClothMeshVector m_currentPosition1;
	TRndClothMeshVector m_finalPosition1;
	float m_radius0;
	float m_radius1;
};

struct TRndClothMeshSkinnedBinding
{
	TRndClothMeshVector m_bindPosePosition;
	TRndClothMeshVector m_previousPosition;
	TRndClothMeshVector m_currentPosition;
	TRndClothMeshVector m_finalPosition;
	float m_skinningWeights[4];
	unsigned int m_skinningIndices[4];
	unsigned int m_originalPositionIndex;
	bool m_enabled;
	unsigned int m_updateFlag;
	bool m_enabledBuffered;
};

struct TRndClothMeshTaperedCapsule
{
	float m_center0X;
	float m_center0Y;
	float m_center0Z;
	float m_radius0;
	float m_center1X;
	float m_center1Y;
	float m_center1Z;
	float m_radius1;
};

struct TRndClothMeshSphere
{
	float m_centerX;
	float m_centerY;
	float m_centerZ;
	float m_radius;
};

struct TRndClothMeshCapsule
{
	float m_center0X;
	float m_center0Y;
	float m_center0Z;
	float m_radius;
	float m_center1X;
	float m_center1Y;
	float m_center1Z;
	unsigned int m_unusedPad;
};

struct TRndClothMeshConstraint
{
	float m_distance;
	float m_bias0;
	float m_bias1;
	unsigned short m_index0;
	unsigned short m_index1;
};

struct TRndClothMeshRenderVertexUV
{
	float m_s;
	float m_t;
	unsigned int m_unusedPad0;
	unsigned int m_unusedPad1;
};

struct TRndClothMeshRenderTriangle
{
	unsigned int m_indices[3];
	unsigned int m_unusedPad0;
};

struct TRndClothMeshCollisionTriangle
{
	unsigned int m_indices[3];
	unsigned int m_unusedPad0;
};


inline float TRndClothMeshVector::FloatMin(const float x, const float y)
{
	if (x < y)
		return x;
	else
		return y;
}

inline float TRndClothMeshVector::FloatMax(const float x, const float y)
{
	if (x > y)
		return x;
	else
		return y;
}

inline TRndClothMeshVector TRndClothMeshVector::Min(const TRndClothMeshVector& a, const TRndClothMeshVector& b)
{
	TRndClothMeshVector result;
	result.x = FloatMin(a.x, b.x);
	result.y = FloatMin(a.y, b.y);
	result.z = FloatMin(a.z, b.z);
	return result;
}

inline TRndClothMeshVector TRndClothMeshVector::Max(const TRndClothMeshVector& a, const TRndClothMeshVector& b)
{
	TRndClothMeshVector result;
	result.x = FloatMax(a.x, b.x);
	result.y = FloatMax(a.y, b.y);
	result.z = FloatMax(a.z, b.z);
	return result;
}

#endif
