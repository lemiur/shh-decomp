#include "RndDebug.h"
#include "../Helpers/Rnd3DPrim.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathBound.h"
#include "../Scene/RndPortal.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../Scene/RndLight.hpp"
#include "../Scene/RndSector.h"
#include "../Scene/RndConvexHull.h"



void TRndDebug::DrawLightFrustum(TRndLight* pLight, const TRGBA& debugCol) // STUB: SHH 0x11027da0 // The light frustum helpers and renderer state are incomplete.
{


















































































}


void TRndDebug::DrawLightName(TRndCamera* pCamera, TRndLight* pLight, const TRGBA& debugCol) // STUB: SHH 0x11028450 // The camera projection and light-name display calls are incomplete.
{


















































}


void TRndDebug::DrawPortal(TRndPortal* pRndPortal, const TRGBA& debugCol) // FUNCTION: SHH 0x110289a0
{
	TArray<TVector> dPoint;
	for (int i = 0; i < pRndPortal->m_numVertices - 1; ++i)
	{
		dPoint.Add(pRndPortal->m_pVertices[i]);
		dPoint.Add(pRndPortal->m_pVertices[i + 1]);
	}
	TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELOOP, debugCol, 1.0f, true, -1);
}




void TRndDebug::DrawSectorBoxes(TRndSector* pSector) // FUNCTION: SHH 0x11028a60
{
	bool bIgnore = false;
	unsigned char red, green, blue;
	switch (pSector->m_type)
	{
	case RND_SECTOR_INDOOR:
		red = 0xFF;
		green = 0x20;
		blue = 0x20;
		break;
	case RND_SECTOR_OUTDOOR:
		red = 0x20;
		green = 0xFF;
		blue = 0x20;
		break;
	default:
		bIgnore = true;
		break;
	}
	if (!bIgnore)
	{
		for (unsigned int i = 0; i < pSector->m_numSectorHulls; i++)
		{
			TRndConvexHull* pHull = &pSector->m_pSectorHulls[i];
			red >>= i;
			green >>= i;
			blue >>= i;
			DrawConvexHull(pHull, TRGBA(TColor(0x20, red, green, blue)));
		}
	}




}


void TRndDebug::DrawConvexHull(TRndConvexHull* pRndConvexHull, const TRGBA& debugCol) // STUB: SHH 0x11028b40 // The convex-hull edge traversal needs the PC hull layout.
{















}


void TRndDebug::DrawBoundSphere(const TBoundSphere& sphere, const TRGBA& debugCol) // FUNCTION: SHH 0x11028c10
{
	TMatrix4 tm(true);
	tm.rl = sphere.GetCenter();
	TRnd3DPrim::Sphere(tm, sphere.GetRadius(), debugCol, 8, 8, true, false, -1);
}




void TRndDebug::DrawBoundBox(const TBoundBox& box, const TRGBA& debugCol) // FUNCTION: SHH 0x11028cd0
{
	TRnd3DPrim::Box(0, box, debugCol, true, false, -1);
}



void TRndDebug::DrawVertexLight(const TRndVertexLight* pRndVertexLight) // FUNCTION: SHH 0x11028cf0
{
	switch (pRndVertexLight->m_type)
	{
	case RND_LIGHT_OMNI:
	    DrawOmniVertexLight(pRndVertexLight);
	    break;
	case RND_LIGHT_SPOT:
	    DrawSpotVertexLight(pRndVertexLight);
	    break;
	}
}





void TRndDebug::GetLookAtMatrix(const TVector& vPos, const TVector& vDir, TMatrix4& tmDst) // STUB: SHH 0x11028d30 // The vector normalization and matrix setup differ from retail.
{
	TVector vY;
	if ((vDir.y < 0.0 ? -vDir.y : vDir.y) >= 0.99999f)
	{
		vY.Set(0.0f, 0.0f, 1.0f);
	}
	else
	{
		vY.Set(0.0f, 1.0f, 0.0f);
	}
	TVector vX = vY % vDir;
	vX.Normalize();
	vY = vDir % vX;
	TMatrix4 tm;
	tm.rx = vX;
	tm.ry = vY;
	tm.rz = vDir;
	tm.rl = vPos;
	tmDst = tm;
}





void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight) // STUB: SHH 0x11028f30 // The spotlight overload needs the PC vertex-light type definition.
{






}

void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight, float fAngle, const TRGBA& rgbaColor) // STUB: SHH 0x11029050 // The spotlight cone geometry and PC vertex-light layout are incomplete.
{























































































}

void TRndDebug::DrawOmniVertexLight(const TRndVertexLight* pRndVertexLight) // STUB: SHH 0x1102afb0 // The omnidirectional light geometry and PC vertex-light layout are incomplete.
{
























































}


void TRndDebug::DrawDebugSweep(TVector* frustumBox) // FUNCTION: SHH 0x1102bf50
{
	TArray<TVector> dPoint;
	dPoint.Add(frustumBox[0]);
	dPoint.Add(frustumBox[1]);
	dPoint.Add(frustumBox[1]);
	dPoint.Add(frustumBox[2]);
	dPoint.Add(frustumBox[2]);
	dPoint.Add(frustumBox[3]);
	dPoint.Add(frustumBox[3]);
	dPoint.Add(frustumBox[0]);
	dPoint.Add(frustumBox[4]);
	dPoint.Add(frustumBox[5]);
	dPoint.Add(frustumBox[5]);
	dPoint.Add(frustumBox[6]);
	dPoint.Add(frustumBox[6]);
	dPoint.Add(frustumBox[7]);
	dPoint.Add(frustumBox[7]);
	dPoint.Add(frustumBox[4]);
	dPoint.Add(frustumBox[0]);
	dPoint.Add(frustumBox[4]);
	dPoint.Add(frustumBox[1]);
	dPoint.Add(frustumBox[5]);
	dPoint.Add(frustumBox[2]);
	dPoint.Add(frustumBox[6]);
	dPoint.Add(frustumBox[3]);
	dPoint.Add(frustumBox[7]);
	TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, TRGBA(1.0f, 1.0f, 0.5f, 0.0f), 0.5f, true, -1);
}


















void TRndDebug::DrawDebugKeys() // STUB: SHH 0x1102c150 // The original debug-key input calls and state are unresolved.
{




























































































































































































































































}
