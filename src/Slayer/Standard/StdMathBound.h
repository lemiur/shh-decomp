#ifndef STDMATHBOUND_H
#define STDMATHBOUND_H

#include "StdMathVector.h"

struct TPlane;

struct TBoundBox
{
	TVectorP m_vMin;
	TVectorP m_vMax;

	void GeneratePlanes(TPlane* pDst) const;
	float ClosestDistanceToPoint(const TVector& vPoint) const;
};

#endif
