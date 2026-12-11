#include "RndDebug.h"
#include "../Helpers/Rnd3DPrim.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathBound.h"
#include "../Scene/RndPortal.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../Scene/RndLight.hpp"
#include "../Scene/RndSector.h"
#include "../Scene/RndConvexHull.h"
#include "../Geometry/RndIMM.h"
#include "../Geometry/RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "../Scene/RndScene.h"
#include "../../../Standard/StdMathTrig.h"
#include "../Helpers/RndFont.h"
#include <stdio.h>
void TRndDebug::DrawLightFrustum(TRndLight* pLight, const TRGBA& debugCol) // FUNCTION: SHH 0x11027da0
{
	if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
	{
		TRndProjectorLight* pProjector = static_cast<TRndProjectorLight*>(pLight);
		TVector* frustumBox = pProjector->GetFrustumBox();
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

		if (pLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH))
			TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, TRGBA(1.0f, 1.0f, 0.5f, 0.1f), 0.5f, false, -1);
		else if (pLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC))
			TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, debugCol, 0.5f, false, -1);
		else
			TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, TRGBA(1.0f, 0.0f, 0.5f, 0.0f), 0.5f, false, -1);
	}
	else
	{
		TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
		const TRndColor& lightCol = pPixelLight->GetColor();
		bool bIsCharacterOnly = ((pPixelLight->m_flags & RND_LIGHT_FLAG_AFFECTSCHARACTERS) == RND_LIGHT_FLAG_AFFECTSCHARACTERS) ? 1 : 0;
		TRGBA colSpot;
		TRGBA colOmni;
		if (bIsCharacterOnly)
		{
			colOmni = TRGBA(1.0f, 0.0f, 0.0f, 1.0f);
			colSpot = TRGBA(1.0f, 0.0f, 0.5f, 1.0f);
		}
		else
		{
			colOmni = TRGBA(1.0f, 1.0f, 0.0f, 1.0f);
			colSpot = TRGBA(1.0f, lightCol.r, lightCol.g, lightCol.b);
		}
		if (pPixelLight->m_type == RND_LIGHT_OMNI)
			DrawBoundSphere(pPixelLight->GetFrustumHull(false).m_bound, colOmni);
		if (pPixelLight->m_type == RND_LIGHT_SPOT)
		{
			TRGBA rgbaInner(1.0f, colSpot.r, colSpot.g, colSpot.b);
			TRGBA rgbaOuter(1.0f, colSpot.r * 0.5, colSpot.g * 0.5, colSpot.b * 0.5);
			DrawSpotVertexLight(reinterpret_cast<const TRndVertexLight*>(pPixelLight), pPixelLight->m_innerAngle * double(float(180.0 / 3.14159265358979323846)), rgbaInner);
			DrawSpotVertexLight(reinterpret_cast<const TRndVertexLight*>(pPixelLight), pPixelLight->GetFOV() * double(float(180.0 / 3.14159265358979323846)), rgbaOuter);
		}
	}
















}


void TRndDebug::DrawLightName(TRndCamera* pCamera, TRndLight* pLight, const TRGBA& debugCol) // FUNCTION: SHH 0x11028450
{
	const TRndColor& lightCol = pLight->GetColor();
	TVector position;
	TRGBA col;

	if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
	{
		TRndProjectorLight* pProjector = static_cast<TRndProjectorLight*>(pLight);
		if (pLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH))
			col = TRGBA(0.7f, 1.0f, 0.5f, 0.1f);
		else if (pLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC))
			col = TRGBA(0.7f, debugCol.r, debugCol.g, debugCol.b);
		else
			col = TRGBA(0.7f, 0.0f, 0.5f, 0.0f);

		position = pProjector->GetMatrix().rl + pProjector->GetMatrix().rz * pProjector->GetNearClip();
	}
	else
	{
		TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
		TRGBA colOmni;
		TRGBA colSpot;
		const bool bIsCharacterOnly = ((pPixelLight->m_flags & RND_LIGHT_FLAG_AFFECTSCHARACTERS) == RND_LIGHT_FLAG_AFFECTSCHARACTERS) ? 1 : 0;
		if (bIsCharacterOnly)
		{
			colOmni = TRGBA(0.7f, 0.0f, 0.0f, 1.0f);
			colSpot = TRGBA(0.7f, 0.0f, 0.5f, 1.0f);
		}
		else
		{
			colOmni = TRGBA(0.7f, 1.0f, 0.0f, 1.0f);
			colSpot = TRGBA(0.7f, 0.5f, 0.5f, 0.5f);
		}
		if (pPixelLight->m_type == RND_LIGHT_OMNI)
			col = colOmni;
		else
			col = colSpot;

		position = pPixelLight->GetPosition();
	}

	char lightColorDetails[32];
	const char* pLightDetails[2] = { pLight->m_pName, lightColorDetails };
	sprintf(lightColorDetails, "( %2.2f, %2.2f, %2.2f )", lightCol.r, lightCol.g, lightCol.b);
	TRndFont::DebugText3D(pCamera, 2, pLightDetails, position, col);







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


void TRndDebug::DrawConvexHull(TRndConvexHull* pRndConvexHull, const TRGBA& debugCol) // FUNCTION: SHH 0x11028b40
{
	TRndImm::SetMaterial(TResource<TRndTexture>::Null, 2, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	TRndImmStreamAPI* pStream = TRndImm::Begin(TRndScene::Get3DDebugList(), 0, pRndConvexHull->m_numVertices, RND3DCOORD, 1);
	if (pStream)
	{
		for (int i = 0; i < pRndConvexHull->m_numVertices; ++i)
		{
			pStream->SetPosition(pRndConvexHull->m_pVertices[i]);
			pStream->SetColor(debugCol);
			pStream->Next();
		}
		TRndImm::End();
	}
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

static inline TVector CrossLookAtAxes(const TVector& lhs, const TVector& rhs)
{
	return lhs % rhs;
}

void TRndDebug::GetLookAtMatrix(const TVector& vPos, const TVector& vDir, TMatrix4& tmDst) // FUNCTION: SHH 0x11028d30
{
	TVector vY;
	if (MAbs(vDir.y) >= 0.99999f)
	{
		vY.Set(0.0f, 0.0f, 1.0f);
	}
	else
	{
		vY.Set(0.0f, 1.0f, 0.0f);
	}
	TVector vX;
	vX = CrossLookAtAxes(vY, vDir);
	vX.Normalize();
	vY = CrossLookAtAxes(vDir, vX);
	tmDst = TMatrix4(vX, vY, vDir, vPos);
}

#include "../../../Standard/StdMathTransform.h"



void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight) // FUNCTION: SHH 0x11028f30
{
	const TRndColor& rgbLight = pRndVertexLight->GetColor();
	TRGBA rgbaInner(1.0f, rgbLight.r, rgbLight.g, rgbLight.b);
	TRGBA rgbaOuter(1.0f, static_cast<float>(rgbLight.r * 0.5), static_cast<float>(rgbLight.g * 0.5), static_cast<float>(rgbLight.b * 0.5));
	DrawSpotVertexLight(pRndVertexLight, pRndVertexLight->m_innerAngle, rgbaInner);
	DrawSpotVertexLight(pRndVertexLight, const_cast<TRndVertexLight*>(pRndVertexLight)->GetOuter(), rgbaOuter);
}

void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight, float fAngle, const TRGBA& rgbaColor) // STUB: SHH 0x11029050 // Code-exact once MathMin/MathMax are the X360 single-return ternaries (stdmathinclude.h 42-44, 53-55); the tree's if/else form changes MathRange<int,float,float> on line 359.
{
	float fRange = pRndVertexLight->GetFarClip();
	TVector m_vCirclePosList[32];
	float fAngle2 = (2.0f * 3.1415927f) / 32.0f;

	for (int ii = 0; ii < 32; ii++)
	{
		m_vCirclePosList[ii].x = MCos(fAngle2 * ii);
		m_vCirclePosList[ii].y = MSin(fAngle2 * ii);
		m_vCirclePosList[ii].z = 0.0f;
	}

	fAngle = fAngle * 0.017453292f;
	fRange = fRange * powf(1.0f, 1.0f / 3.0f);

	TVector vCenter(0.0f, 0.0f, 0.0f);
	TVector vRotate(0.0f, -1.0f, 0.0f);

	TTransform tt;

	tt.ApplyRotateNormal(TVector(0.0f, 0.0f, -1.0f), vRotate);

	TMatrix4 tmLocalToWorld;

	GetLookAtMatrix(const_cast<TRndVertexLight*>(pRndVertexLight)->GetPosition(), const_cast<TRndVertexLight*>(pRndVertexLight)->GetDirection(), tmLocalToWorld);
	tt.ApplyMatrix(tmLocalToWorld);

	TArray<TVector> dPoint;
	float fHalfAngle = fAngle * 0.5f;
	float fY = MCos(fHalfAngle);
	float fX = MSin(fHalfAngle);
	TVector vPos1 = tt.Transform(vCenter);
	TVector vPos2 = tt.Transform((TVector(fX, -fY, 0.0f) - vCenter) * fRange + vCenter);

	dPoint.Add(vPos1);
	dPoint.Add(vPos2);

	vPos2 = tt.Transform((TVector(-fX, -fY, 0.0f) - vCenter) * fRange + vCenter);

	dPoint.Add(vPos1);
	dPoint.Add(vPos2);

	vPos2 = tt.Transform((TVector(0.0f, -fY, fX) - vCenter) * fRange + vCenter);

	dPoint.Add(vPos1);
	dPoint.Add(vPos2);

	vPos2 = tt.Transform((TVector(0.0f, -fY, -fX) - vCenter) * fRange + vCenter);

	dPoint.Add(vPos1);
	dPoint.Add(vPos2);

	for (int ii = 0, nTotal = 32; ii < nTotal; ii++)
	{
		int nNext = MathWrap(ii + 1, 32);
		TVector& vMul1 = m_vCirclePosList[ii];
		TVector& vMul2 = m_vCirclePosList[nNext];

		vPos1 = tt.Transform((TVector(fX * vMul1.x, -fY, fX * vMul1.y) - vCenter) * fRange + vCenter);
		vPos2 = tt.Transform((TVector(fX * vMul2.x, -fY, fX * vMul2.y) - vCenter) * fRange + vCenter);

		dPoint.Add(vPos1);
		dPoint.Add(vPos2);
	}

	for (int ii = 0, nTotal = MathRange(5, fAngle / 3.1415927f * 32, 32.0f); ii < nTotal; ii++)
	{
		float fArc1 = fAngle * ii / nTotal - fHalfAngle;
		float fArc2 = fAngle * (ii + 1) / nTotal - fHalfAngle;
		float fX1 = MCos(fArc1);
		float fY1 = MSin(fArc1);
		float fX2 = MCos(fArc2);
		float fY2 = MSin(fArc2);

		vPos1 = tt.Transform((TVector(fY1, -fX1, 0.0f) - vCenter) * fRange + vCenter);
		vPos2 = tt.Transform((TVector(fY2, -fX2, 0.0f) - vCenter) * fRange + vCenter);

		dPoint.Add(vPos1);
		dPoint.Add(vPos2);

		vPos1 = tt.Transform((TVector(0.0f, -fX1, fY1) - vCenter) * fRange + vCenter);
		vPos2 = tt.Transform((TVector(0.0f, -fX2, fY2) - vCenter) * fRange + vCenter);

		dPoint.Add(vPos1);
		dPoint.Add(vPos2);
	}

	TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, rgbaColor, 1.0f, false, -1);
}

void TRndDebug::DrawOmniVertexLight(const TRndVertexLight* pRndVertexLight) // FUNCTION: SHH 0x1102afb0
{
	TArray<TVector> dPoint;
	const TVector& vPosition = const_cast<TRndVertexLight*>(pRndVertexLight)->GetPosition();
	float fRadius = pRndVertexLight->GetFarClip();


	dPoint.Add(TVector(fRadius, 0.0f, 0.0f) + vPosition);




	float fTwoPi = 6.2831855f;


	float fStep = fTwoPi / 32.0;


	for (float fAngle = 0.0f; fAngle < fTwoPi; fAngle += fStep)
	{


		dPoint.Add(TVector(MCos(fAngle) * fRadius, 0.0f, MSin(fAngle) * fRadius) + vPosition);


		dPoint.Add(TVector(MCos(fAngle) * fRadius, 0.0f, MSin(fAngle) * fRadius) + vPosition);
	}
	dPoint.Add(TVector(fRadius, 0.0f, 0.0f) + vPosition);


	dPoint.Add(TVector(fRadius, 0.0f, 0.0f) + vPosition);


	for (float fAngle = 0.0f; fAngle < fTwoPi; fAngle += fStep)
	{


		dPoint.Add(TVector(MCos(fAngle) * fRadius, MSin(fAngle) * fRadius, 0.0f) + vPosition);


		dPoint.Add(TVector(MCos(fAngle) * fRadius, MSin(fAngle) * fRadius, 0.0f) + vPosition);
	}
	dPoint.Add(TVector(fRadius, 0.0f, 0.0f) + vPosition);


	dPoint.Add(TVector(0.0f, fRadius, 0.0f) + vPosition);


	for (float fAngle = 0.0f; fAngle < fTwoPi; fAngle += fStep)
	{

		dPoint.Add(TVector(0.0f, MCos(fAngle) * fRadius, MSin(fAngle) * fRadius) + vPosition);
		dPoint.Add(TVector(0.0f, MCos(fAngle) * fRadius, MSin(fAngle) * fRadius) + vPosition);
	}
	dPoint.Add(TVector(0.0f, fRadius, 0.0f) + vPosition);
	const TRndColor& color = pRndVertexLight->m_color[0];
	TRGBA rgbaColor(1.0f, color.r, color.g, color.b);
	TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELIST, rgbaColor, 1.0f, false, -1);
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
