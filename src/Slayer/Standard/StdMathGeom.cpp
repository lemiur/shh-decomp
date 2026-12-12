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

void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS) // STUB: SHH 0x10c93030 // PC asserts 34/159 vs 36/130. Direct component reads and reference or indexed duplicate scans leave the frame off. Check reuse of minIdx and vecIdx (X360 r both +0x54).
{
	ASSERT(dVector.Length()>= 3);
	dHullVecIndex.Clear();
	int i;
	float minValue = 1.0e38f;
	int minIdx = -1;
	TVector castDir, previous;
	float nx = MAbs(plane.n.x);
	float ny = MAbs(plane.n.y);
	float nz = MAbs(plane.n.z);
	const TVector* pVertex;
	if (nx > ny && nx > nz)
	{
		for (i = 0, pVertex = dVector.Data(); i < dVector.Length(); ++i, ++pVertex)
		{
			if ((*pVertex)[1] < minValue)
			{
				minValue = (*pVertex)[1];
				minIdx = i;
			}
		}
		castDir = TVector(0.0f, 0.0f, 1.0f);
	}
	else if (ny > nz)
	{
		for (i = 0, pVertex = dVector.Data(); i < dVector.Length(); ++i, ++pVertex)
		{
			if ((*pVertex)[2] < minValue)
			{
				minValue = (*pVertex)[2];
				minIdx = i;
			}
		}
		castDir = TVector(1.0f, 0.0f, 0.0f);
	}
	else
	{
		for (i = 0, pVertex = dVector.Data(); i < dVector.Length(); ++i, ++pVertex)
		{
			if ((*pVertex)[0] < minValue)
			{
				minValue = (*pVertex)[0];
				minIdx = i;
			}
		}
		castDir = TVector(0.0f, 1.0f, 0.0f);
	}
	dHullVecIndex.Add(minIdx);
	previous = dVector[minIdx];
	TArray<int> dSearch;
	for (i = 0; i < dVector.Length(); ++i)
	{
		TVector vertex = dVector[i];
		int j;
		for (j = 0; j < i; ++j)
		{
			const TVector& existing = dVector[j];
			if (vertex == existing)
				break;
		}
		if (j == i)
			dSearch.Add(i);
	}
	bool started = false;
	for (;;)
	{
		int maxIdx = -1;
		float bestDot = -2.0f;
		float bestDistance = 0.0f;
		TVector maxDelt;
		int cond = 0;
		for (i = 0; i < dSearch.Length(); ++i)
		{
			TVector delt = dVector[dSearch[i]] - previous;
			float length = delt.Normalize();
			if (length == 0.0f) { cond = 1; continue; }
			float dot = delt ^ castDir;
			if (dot > bestDot - EPS && dot < bestDot + EPS)
			{
				if (dSearch[i] != dHullVecIndex[0] &&
					((maxIdx != -1 && dSearch[maxIdx] == dHullVecIndex[0]) || !(length > bestDistance)))
					continue;
			}
			else if (!(dot > bestDot)) continue;
			bestDot = dot; bestDistance = length;
			maxIdx = i; maxDelt = delt;
		}
		if (maxIdx == -1)
		{
			LogInput(dHullVecIndex, dVector, plane, EPS);
			Log(TString("*** State: (Search %d)", dSearch.Length()));
			for (i = 0; i < dSearch.Length(); ++i) Log(TString("\tSearch %d", dSearch[i]));
			Log(TString("*** Hull so far: (cond=%d)", cond));
			for (i = 0; i < dHullVecIndex.Length(); ++i) Log(TString("\t%d", dHullVecIndex[i]));
		}
		ASSERT(maxIdx != -1); // R36: A failed search still falls through to the index lookup.
		if (started && dSearch[maxIdx] == dHullVecIndex[0])
			break;

		int vecIdx = dSearch[maxIdx];
		dHullVecIndex.Add(vecIdx);
		dSearch.Remove(maxIdx);
		previous = dVector[vecIdx];
		castDir = maxDelt;
		started = true;
	}

	if (dHullVecIndex.Length() >= 3)
	{
		TPlane testPlane(dVector[dHullVecIndex[0]], dVector[dHullVecIndex[1]], dVector[dHullVecIndex[2]]);
		if ((testPlane.n ^ plane.n) < 0.0f)
		{
			int half = dHullVecIndex.Length() >> 1;
			for (i = 0; i < half; ++i)
			{
				int saved = dHullVecIndex[i];
				dHullVecIndex[i] = dHullVecIndex[dHullVecIndex.Length() - 1 - i];
				dHullVecIndex[dHullVecIndex.Length() - 1 - i] = saved;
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

TPlane Geom_GetBestPlane(const TArray<TVector>& dVector, const TArray<int>& dIndex) // STUB: SHH 0x10c929d0 // Inlining all three lookups into Compute retains the +133 conversion order (668/668). A plane temporary changes the tail. Check the d1/d2 construction inside Compute.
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
TPlane Geom_GetBestPlane(const TArray<TVector>& dVector) // STUB: SHH 0x10c92d20 // TPlane(dVector[i], dVector[i1], dVector[i2]) removes the +AB swap (622/622, 96.5%). Trace the shared +10D conversion order in Compute before changing both overloads.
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

int Geom_LineAndPointDistance(const TVector& ps, const TVector& pe, const TVector& point, float& distance, TVector& minDistPointOnLine) // STUB: SHH 0x10c91ab0 // Using point directly gives 1403/1405 but still frame 40 vs 30. Dividing dot before scaling gives 1364. Trace the projection and endpoint lengths against X360 r lines 314-324.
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
