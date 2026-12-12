// flags: /O2 /Ob2
#include "StdMathGeom.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "./PC/StdMathVector_pc.hpp"












void LogInput(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS) // FUNCTION: SHH 0x10c921b0
{
	Log(TString("*** Plane (%7.4f, %7.4f, %7.4f), %9.4f", plane.n.x, plane.n.y, plane.n.z, plane.d));

	Log(TString("*** Vectors (%d)", dHullVecIndex.Length()));
	for (int i = 0; i < dHullVecIndex.Length(); ++i)
	{
		TVector v = dVector[dHullVecIndex[i]];

		Log(TString("\t%2d (%7.3f, %7.3f, %7.3f) (%8.5f)", dHullVecIndex[i], v.x, v.y, v.z, plane * v));

	}

}

void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS) // STUB: SHH 0x10c93030 // Both diagnostic loops restored, 3274/3818. Recover the test plane and search termination after the maxIdx assertion (PC line 159).
{
	ASSERT(dVector.Length()>= 3);

	dHullVecIndex.Clear();
	float minValue = 1.0e38f;
	int minIdx = -1;
	TVector castDir;
	float nx = plane.n.x < 0.0f ? -plane.n.x : plane.n.x;
	float ny = plane.n.y < 0.0f ? -plane.n.y : plane.n.y;
	float nz = plane.n.z < 0.0f ? -plane.n.z : plane.n.z;
	const TVector* vertices = dVector.Data();
	if (nx > ny && nx > nz)
	{
		for (int i = 0; i < dVector.Length(); ++i)
		{
			if (vertices[i][1] < minValue)
			{
				minValue = vertices[i][1];
				minIdx = i;
			}
		}
		castDir.Set(0.0f, 0.0f, 1.0f);
	}
	else if (ny > nz)
	{
		for (int i = 0; i < dVector.Length(); ++i)
		{
			if (vertices[i][2] < minValue)
			{
				minValue = vertices[i][2];
				minIdx = i;
			}
		}
		castDir.Set(1.0f, 0.0f, 0.0f);
	}
	else
	{
		for (int i = 0; i < dVector.Length(); ++i)
		{
			if (vertices[i][0] < minValue)
			{
				minValue = vertices[i][0];
				minIdx = i;
			}
		}
		castDir.Set(0.0f, 1.0f, 0.0f);
	}

	dHullVecIndex.Add(minIdx);
	TVector previous(dVector[minIdx]);
	TArray<int> dSearch;
	for (int i = 0; i < dVector.Length(); ++i)
	{
		const TVector& vertex = dVector[i];
		int j;
		for (j = 0; j < dSearch.Length(); ++j)
		{
			const TVector& existing = dVector[dSearch[j]];
			if (existing.x == vertex.x && existing.y == vertex.y && existing.z == vertex.z)
				break;
		}
		if (j == dSearch.Length())
			dSearch.Add(i);
	}

	const TVector normal(plane.n);
	while (!dSearch.IsEmpty())
	{
		int maxIdx = -1;
		float bestDot = -2.0f;
		float bestDistance = 0.0f;
		TVector maxDelt;
		for (int i = 0; i < dSearch.Length(); ++i)
		{
			TVector delt = dVector[dSearch[i]] - previous;
			float length = delt.Length();
			if (length == 0.0f) continue;
			delt *= 1.0f / length;
			float dot = delt ^ castDir;
			if (((castDir % delt) ^ normal) < -EPS) dot = -2.0f - dot;
			if (dot > bestDot || (dot == bestDot && length > bestDistance))
			{
				bestDot = dot;
				bestDistance = length;
				maxIdx = i;
				maxDelt = delt;
			}
		}
		if (maxIdx == -1)
		{
			LogInput(dHullVecIndex, dVector, plane, EPS);
			Log(TString("*** State: (Search %d)", dSearch.Length()));
			for (int i = 0; i < dSearch.Length(); ++i) Log(TString("\tSearch %d", dSearch[i]));
			Log(TString("*** Hull so far: (cond=%d)", dHullVecIndex.Length()));
			for (int i = 0; i < dHullVecIndex.Length(); ++i) Log(TString("\t%d", dHullVecIndex[i]));
			ASSERT(maxIdx != -1);
			break;
		}

		int vecIdx = dSearch[maxIdx];
		if (vecIdx == minIdx)
			break;
		dHullVecIndex.Add(vecIdx);
		previous = dVector[vecIdx];
		castDir = maxDelt;
		dSearch.Remove(maxIdx);
	}

	if (dHullVecIndex.Length() >= 3)
	{
		const TVector& a = dVector[dHullVecIndex[0]];
		const TVector& b = dVector[dHullVecIndex[1]];
		const TVector& c = dVector[dHullVecIndex[2]];
		TVector cross = (b - a) % (c - b);
		if ((cross ^ normal) < 0.0f)
		{
			int half = dHullVecIndex.Length() / 2;
			for (int i = 0; i < half; ++i)
			{
				int end = dHullVecIndex.Length() - 1 - i;
				int saved = dHullVecIndex[i];
				dHullVecIndex[i] = dHullVecIndex[end];
				dHullVecIndex[end] = saved;
			}
		}
	}























































































































































}
void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TArray<int>& dSourceIndex, const TPlane& plane, float EPS) // FUNCTION: SHH 0x10c942e0
{

	TArray<TVector> dMinVector;
	int* pRemap = new int[dSourceIndex.Length()];
	for (int i = 0; i < dSourceIndex.Length(); ++i)
	{
		dMinVector.Add(dVector[dSourceIndex[i]]);
		pRemap[i] = dSourceIndex[i];
	}
	Geom_ConvexHull(dHullVecIndex, dMinVector, plane, EPS);
	for (int i = 0; i < dHullVecIndex.Length(); ++i)
		dHullVecIndex[i] = pRemap[dHullVecIndex[i]];
	// RULE-EXCEPTION: R36, the retail implementation leaves the remap allocation outstanding.










}
float Geom_PolyArea(const TArray<TVector>& dVector) // FUNCTION: SHH 0x10c92540
{
	float fArea = 0.0f;
	
	const TVector& vFirst = dVector[0];
	const TVector* pPrev = &dVector[1];
	int nRemaining = dVector.Length() - 2;
	for (; nRemaining; --nRemaining)
	{
		const TVector& vPrev = pPrev[0];
		const TVector& vNext = pPrev[1];
		TVector v1, v2, vNormal;
		v1 = vPrev - vFirst;
		v2 = vPrev - vNext;
		vNormal = v1 % v2;
		fArea += vNormal.Length();
		++pPrev;
	}
	return fArea * 0.5f;


















}
float Geom_PolyArea(const TArray<TVector>& dVector, const TArray<int>& dIndex) // FUNCTION: SHH 0x10c92770
{
	float fArea = 0.0f;
	const TVector& vFirst = dVector[dIndex[0]];
	const int* pIndex = &dIndex[1];
	const TVector* pData = &dVector[0];
	int nRemaining = dIndex.Length() - 2;
	for (; nRemaining; --nRemaining)
	{
		const TVector& vPrev = pData[pIndex[0]];
		const TVector& vNext = pData[pIndex[1]];
		TVector v1, v2, vNormal;
		v1 = vPrev - vFirst;
		v2 = vPrev - vNext;
		vNormal = v1 % v2;
		fArea += vNormal.Length();
		++pIndex;
	}
	return fArea * 0.5f;





















}

TPlane Geom_GetBestPlane(const TArray<TVector>& dVector, const TArray<int>& dIndex) // STUB: SHH 0x10c929d0 // Wrapped indices give 192/192 instructions. Check the inlined plane cross product at the xmm6/xmm7 conversion swap.
{
	TPlane plane;

	if (dIndex.Length() < 3)
	{
		return TPlane(TVector(0.0f, 0.0f, 0.0f), 0.0f);
	}
	int i = 0;
	do
	{
		int i1 = i + 1;
		if (i1 >= dIndex.Length())
			i1 -= dIndex.Length();
		int i2 = i + 2;
		if (i2 >= dIndex.Length())
			i2 -= dIndex.Length();
		const TVector& v2 = dVector[dIndex[i2]];
		const TVector& v1 = dVector[dIndex[i1]];
		const TVector& v0 = dVector[dIndex[i]];
		plane.Compute(v0, v1, v2, 0.0f);
		++i;
	} while (i < dIndex.Length() && plane.n.LengthSquared() == 0.0f);
	return plane;



















}
TPlane Geom_GetBestPlane(const TArray<TVector>& dVector) // STUB: SHH 0x10c92d20 // Wrapped indices give 176/176 instructions. Trace the first cvtps2pd through the two edge temporaries in Compute.
{
	TPlane plane;

	if (dVector.Length() < 3)
	{
		return TPlane(TVector(0.0f, 0.0f, 0.0f), 0.0f);
	}
	int i = 0;
	do
	{
		int i1 = i + 1;
		if (i1 >= dVector.Length())
			i1 -= dVector.Length();
		int i2 = i + 2;
		if (i2 >= dVector.Length())
			i2 -= dVector.Length();
		const TVector& v2 = dVector[i2];
		const TVector& v1 = dVector[i1];
		const TVector& v0 = dVector[i];
		plane.Compute(v0, v1, v2, 0.0f);
		++i;
	} while (i < dVector.Length() && plane.n.LengthSquared() == 0.0f);
	return plane;



















}

float Geom_TriangleArea(const TVector& a, const TVector& b, const TVector& c) // FUNCTION: SHH 0x10c919b0
{
	return a.x * b.y * c.z - a.x * b.z * c.y
	     - b.x * a.y * c.z + b.z * a.y * c.x
	     + b.x * a.z * c.y - a.z * b.y * c.x;
}

int Geom_LineAndPointDistance(const TVector& ps, const TVector& pe, const TVector& point, float& distance, TVector& minDistPointOnLine) // STUB: SHH 0x10c91ab0 // Projection and endpoint tests give 1409/1405, frame 40 vs 30. Check reuse of the point copy and projected vector.
{

	TVector direction = pe - ps;
	float length = direction.Length();
	TVector p(point);
	TVector delta = p - ps;
	float dot = delta ^ direction;
	TVector projected = direction.Normal() * dot / length;
	TVector extended = direction + projected;

	if (projected.Length() > length)
	{
		distance = (pe - p).Length();
		minDistPointOnLine = pe;
		return 1;
	}
	if (extended.Length() < length)
	{
		distance = (ps - p).Length();
		minDistPointOnLine = ps;
		return -1;
	}
	distance = (ps + projected - p).Length();
	minDistPointOnLine = ps + projected;
	return 0;
































}



// FUNCTION: SHH 0x10c91aa0
// FUNCTION: SHH 0x10c92190
// FUNCTION: SHH 0x10c921a0
