#ifndef STDMATHBOUND_H
#define STDMATHBOUND_H

#include "StdMathVector.h"

struct TPlane;

struct TBoundBox
{
	TVectorP m_vMin;
	TVectorP m_vMax;

	void GeneratePlanes(TPlane* pDst) const;
	void AddPoint(const TVector& vPoint);
	void Reset();
	float ClosestDistanceToPoint(const TVector& vPoint) const;
};

inline void TBoundBox::Reset()
{
	m_vMin.Set(1.0e38f, 1.0e38f, 1.0e38f);
	m_vMax.Set(-1.0e38f, -1.0e38f, -1.0e38f);
}

struct TBoundSphere
{
	TVectorP m_center;
	float m_radius;

	TBoundSphere() : m_center(0.0f, 0.0f, 0.0f), m_radius(0.0f) {}
	TBoundSphere(const TVector& center, float radius) : m_center(center), m_radius(radius) {}
	TBoundSphere(const TBoundSphere& copy) : m_center(copy.m_center), m_radius(copy.m_radius) {}
	TBoundSphere& operator=(const TBoundSphere& copy)
	{
		if (this == &copy)
			return *this;
		m_center = copy.m_center;
		m_radius = copy.m_radius;
		return *this;
	}

	void ToBoundBox(TBoundBox& retVal) const;
	TVector GetCenter() const { return TVector(m_center); }
	float GetRadius() const { return m_radius; }
};

#endif
