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


void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS) // STUB: SHH 0x10c93030 // 3818/3818 (exact frame 0xD8, EH funclet, PC asserts 34/159); only +4AE castDir^delt swap left. Matches 100% with TVector(float,float,float) { Set(_x,_y,_z); } in StdMathVector.h (blocked by Matrix4LookAt 0x10082b70 + Geom_PolyArea 0x10c92540/0x10c92770).
{
	ASSERT(dVector.Length()>= 3);

	dHullVecIndex.Clear();
	int i;
	TVector castDir, previous;
	TPlane testPlane;
	float nx = plane.n.x;
	float ny = plane.n.y;
	float nz = plane.n.z;
	if (plane.n.x < 0.0f) nx = -plane.n.x;
	if (plane.n.y < 0.0f) ny = -plane.n.y;
	if (plane.n.z < 0.0f) nz = -plane.n.z;




	float minValue = 1.0e38f;
	{
		int minIdx = -1;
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
	}
	TArray<int> dSearch;
	for (i = 0; i < dVector.Length(); ++i)
	{
		TVector vertex = dVector[i];
		int j;
		for (j = 0; j < i; ++j)
		{
			if (vertex == dVector[j])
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
			float dot = castDir ^ delt;



			bool bReplace = false;
			if (dot > bestDot - EPS && dot < bestDot + EPS)
			{
				if (dSearch[i] == dHullVecIndex[0])
					bReplace = true;
				else if (maxIdx != -1 && dSearch[maxIdx] == dHullVecIndex[0])
					bReplace = false;
				else if (length > bestDistance)
					bReplace = true;
			}
			else if (dot > bestDot)
			{
				bReplace = true;
			}
			if (bReplace)
			{
				bestDot = dot;
				maxIdx = i;
				maxDelt = delt;
				bestDistance = length;
			}
		}

		if (maxIdx == -1)
		{
			LogInput(dHullVecIndex, dVector, plane, EPS);
			Log(TString("*** State: (Search %d)", dSearch.Length()));
			for (int j = 0; j < dSearch.Length(); ++j) Log(TString("\tSearch %d", dSearch[j]));
			Log(TString("*** Hull so far: (cond=%d)", cond));
			for (int j = 0; j < dHullVecIndex.Length(); ++j) Log(TString("\t%d", dHullVecIndex[j]));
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
		testPlane.Compute(dVector[dHullVecIndex[0]], dVector[dHullVecIndex[1]], dVector[dHullVecIndex[2]], 0.0f);
		if ((TVector(testPlane.n) ^ TVector(plane.n)) < 0.0f)
		{
			int half = dHullVecIndex.Length() >> 1;
			for (int j = 0; j < half; ++j)
			{
				int saved = dHullVecIndex[j];
				dHullVecIndex[j] = dHullVecIndex[dHullVecIndex.Length() - 1 - j];
				dHullVecIndex[dHullVecIndex.Length() - 1 - j] = saved;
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

TPlane Geom_GetBestPlane(const TArray<TVector>& dVector, const TArray<int>& dIndex) // STUB: SHH 0x10c929d0 // 668/668 (97.9%, +133 conversion swap inside Compute). Matches 100% with TVector(float,float,float) { Set(_x,_y,_z); } in StdMathVector.h (blocked by Matrix4LookAt 0x10082b70 + Geom_PolyArea 0x10c92540/0x10c92770).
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
		plane.Compute(dVector[dIndex[i]], dVector[dIndex[i1]], dVector[dIndex[i2]], 0.0f);
		++i;
	} while (i < dIndex.Length() && plane.n.LengthSquared() == 0.0f);
	return plane;






















}
TPlane Geom_GetBestPlane(const TArray<TVector>& dVector) // STUB: SHH 0x10c92d20 // 622/622 (98.7%, +10D conversion swap inside Compute). Matches 100% with TVector(float,float,float) { Set(_x,_y,_z); } in StdMathVector.h (blocked by Matrix4LookAt 0x10082b70 + Geom_PolyArea 0x10c92540/0x10c92770).
{
	TPlane plane;

	if (dVector.Length() < 3)
	{
		return TPlane(TVector(0.0f, 0.0f, 0.0f), 0.0f);
	}
	int i = 0;
	do
	{
		int len = dVector.Length();
		int i1 = i + 1;
		if (i1 >= len)
			i1 -= len;
		int i2 = i + 2;
		if (i2 >= len)
			i2 -= len;
		plane.Compute(dVector[i], dVector[i1], dVector[i2], 0.0f);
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

int Geom_LineAndPointDistance(const TVector& ps, const TVector& pe, const TVector& point, float& distance, TVector& minDistPointOnLine) // STUB: SHH 0x10c91ab0 // 1409/1405 (28.9%); absent from X360 _d/_f & PS3. Proved any local Normal() emits jmp=1 + mulsd inv,x (0x10133340 calls Normalize()), whereas in-place v1.Normalize() + (pe-ps)+projected + length<proj.Length() + 2x v1.Length() matches 296/346 insns byte-for-byte (1372/1405, sub esp,0x30, ucomiss@+0x88, jnp+0x4c, exact xmm0..7; X360 z1 hits 133/135 & exact lines 308/310/314/315/323/324; 2nd Length() after dot also matches 009b/00a1 order & movss+cvtps2pd divsd). Remaining 33B wall: length-before-v2 keeps ucomiss@+0x88 but CSE-spills all 3 pe-ps comps (-12B) vs retail keeping only pe.x-ps.x and rematerializing y/z (+45B, 4 reloads on PC & X360:323); v2-before-length triggers y/z remat on both but shifts ucomiss to +0x109; tested TVectorP, two pe-ps vars, -=/+=, const/top decls, header ops, /Ox/O1/Oi/Oy-/Gy/fp:fast. Next: find authentic C++ giving in-place Normalize() + 2x Length() + ucomiss@+0x88 + x-only CSE (y/z remat), or check VC8 RTM c2 CSE.
{
	TVector direction = pe - ps;
	TVector projected = direction.Normal() * ((point - ps) ^ direction) / direction.Length();
	TVector extended = direction + projected;

	if (projected.Length() > direction.Length())
	{
		distance = (pe - point).Length();
		minDistPointOnLine = pe;
		return 1;
	}
	if (extended.Length() < direction.Length())
	{
		distance = (ps - point).Length();
		minDistPointOnLine = ps;
		return -1;
	}
	distance = (ps + projected - point).Length();
	minDistPointOnLine = ps + projected;
	return 0;





































}



// FUNCTION: SHH 0x10c91aa0
// FUNCTION: SHH 0x10c92190
// FUNCTION: SHH 0x10c921a0
