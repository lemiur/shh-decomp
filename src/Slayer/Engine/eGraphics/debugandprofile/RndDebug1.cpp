#include "RenderAPI.h"
#include "RndDebug.h"
#include "../Helpers/Rnd3DPrim.h"
#include "../../../Standard/StdMathBound.h"
#include "../Scene/RndPortal.h"
#include "StdDynArray.hpp"
#include "Scene/RndLight.hpp"
#include "../Scene/RndSector.h"
#include "scene/RndConvexHull.h"
#include "Geometry/RndImm.h"
#include "RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "Scene/RndScene.h"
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

// Writes a light's name and color values at its position, in the color that marks its kind of light.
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

// Draws the outline of a portal, visible through walls.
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


// Fills the convex hulls of a sector with a faint color: red for indoor and green for outdoor sectors, darker
// for each further hull. Other sector types are not drawn.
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

// Draws the hull's vertices as blended triangles in the 3D debug list.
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

// Draws a bounding sphere as a wireframe.
void TRndDebug::DrawBoundSphere(const TBoundSphere& sphere, const TRGBA& debugCol) // FUNCTION: SHH 0x11028c10
{
	TMatrix4 tm(true);
	tm.rl = sphere.GetCenter();
	TRnd3DPrim::Sphere(tm, sphere.GetRadius(), debugCol, 8, 8, true, false, -1);
}



// Draws a bounding box as a wireframe.
void TRndDebug::DrawBoundBox(const TBoundBox& box, const TRGBA& debugCol) // FUNCTION: SHH 0x11028cd0
{
	TRnd3DPrim::Box(0, box, debugCol, true, false, -1);
}


// Draws the reach of an omni or spot vertex light; other light types are ignored.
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
// Returns the cross product of two vectors.
static inline TVector CrossLookAtAxes(const TVector& lhs, const TVector& rhs)
{
	return lhs % rhs;
}
// Builds a matrix at vPos whose z axis is vDir. For a nearly vertical direction, world z serves as up.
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

// Draws two cones for a spot light: the inner angle in the light's color and the outer one at half brightness.
// The angles are passed on in radians, not degrees, so the cones come out much too narrow.
void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight) // FUNCTION: SHH 0x11028f30
{
	const TRndColor& rgbLight = pRndVertexLight->GetColor();
	TRGBA rgbaInner(1.0f, rgbLight.r, rgbLight.g, rgbLight.b);
	TRGBA rgbaOuter(1.0f, static_cast<float>(rgbLight.r * 0.5), static_cast<float>(rgbLight.g * 0.5), static_cast<float>(rgbLight.b * 0.5));
	DrawSpotVertexLight(pRndVertexLight, pRndVertexLight->m_innerAngle, rgbaInner);
	DrawSpotVertexLight(pRndVertexLight, const_cast<TRndVertexLight*>(pRndVertexLight)->GetOuter(), rgbaOuter);
}
// Draws a wireframe cone for a spot light, with a full opening angle of fAngle degrees and a rounded end.
void TRndDebug::DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight, float fAngle, const TRGBA& rgbaColor) // FUNCTION: SHH 0x11029050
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
// Draws three circles, one per axis plane, that show the reach of an omni light in the light's own color.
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

// Draws the 12 edges of a frustum box, given as 8 corners, in orange and visible through walls.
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















// Draws the color legends for the debug render modes that are switched on, such as overdraw, light complexity,
// portals and light frustums. Only one of the polygon coloring modes is explained at a time; notes about
// disabled passes follow below it.
void TRndDebug::DrawDebugKeys() // FUNCTION: SHH 0x1102c150
{

	TRndFont::PushFont(0);

	unsigned int currentY = 0;


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWZPREPASS))
	{
		TRndFont::DrawASCIIString(1000.0f, 32.0f, "Z Pre Pass Polygons", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);


		static TColor complexityColor[2] = {
			TColor(200, 0, 255, 0),

			TColor(200, 255, 0, 0)
		};

		static char* complexityDescription[2] = { "Valid", "Invalid" };



		for (unsigned int y = 0; y < 2; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, y * 16.0f + 48.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, y * 16.0f + 48.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);
		}

		currentY = 3;
	}
	else if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWOVERDRAW))
	{
		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEZPREPASS))
			TRndFont::DrawASCIIString(1000.0f, 32.0f, "Polygon Overdraw", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);
		else
			TRndFont::DrawASCIIString(1000.0f, 32.0f, "Polygon Overdraw (no z-pre-pass)", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);


		static TColor complexityColor[2] = {
			TColor(200, 0, 255, 0),

			TColor(200, 255, 0, 0)
		};

		static char* complexityDescription[2] = { "Opaques", "Transparencies" };



		for (unsigned int y = 0; y < 2; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, y * 16.0f + 48.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, y * 16.0f + 48.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);
		}

		currentY = 3;
	}
	else if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY) || TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPERPIXELCOMPLEXITY))
	{
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY))
			TRndFont::DrawASCIIString(1000.0f, 32.0f, "Projector Light Complexity", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPERPIXELCOMPLEXITY))
			TRndFont::DrawASCIIString(1000.0f, 32.0f, "Per-Pixel Light Complexity", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);



		static TColor complexityColor[7] = {
			TColor(200, 255, 255, 255),
			TColor(200, 0, 255, 0),
			TColor(200, 255, 255, 0),
			TColor(200, 0, 0, 255),
			TColor(200, 255, 0, 255),
			TColor(200, 255, 0, 0),

			TColor(200, 0, 0, 0)
		};

		static char* complexityDescription[7] = {
			"No lights",
			"1 light - ok",
			"2 lights - ok",
			"3 lights - not good",
			"4 lights - getting worse",
			"5 lights - really bad!",
			">5 lights - catastrophic!!!" };

		for (unsigned int y = 0; y < 7; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, y * 16.0f + 48.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, y * 16.0f + 48.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);
		}

		currentY = 8;
	}
	else if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWCULLDIRECTION))
	{
		TRndFont::DrawASCIIString(1000.0f, 32.0f, "Polygon Cull Mode", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);


		static TColor complexityColor[2] = {
			TColor(200, 0, 255, 0),

			TColor(200, 255, 0, 0)
		};

		static char* complexityDescription[2] = { "Enabled", "Disabled" };



		for (unsigned int y = 0; y < 2; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, y * 16.0f + 48.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, y * 16.0f + 48.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);
		}

		currentY = 3;
	}


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEOPAQUES))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Transparent Polygons Only", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;
	}

	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLETRANSPARENCIES))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Opaque Polygons Only", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;
	}


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_SUNLIGHT_SHADER))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Sunlight Disabled", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;
	}

	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_PROJECTOR_SHADER))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Projectors Disabled", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;
	}

	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_PERPIXEL_SHADER))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Per Pixels Disabled", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;
	}


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_PORTALS))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Portal Key", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;


		static TColor complexityColor[5] = {
			TColor(200, 0, 0, 255),
			TColor(200, 255, 255, 0),
			TColor(200, 0, 255, 255),
			TColor(200, 128, 128, 0),

			TColor(200, 0, 128, 128)
		};

		static char* complexityDescription[5] = {
			"Skybox",
			"Indoor",
			"Outdoor",
			"Indoor Impostor",
			"Outdoor Impostor" };

		for (unsigned int y = 0; y < 5; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, currentY * 16.0f + 32.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, currentY * 16.0f + 32.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);

			currentY++;
		}
	}


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_LIGHTFRUSTUMS))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Light Key", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;


		static TColor complexityColor[7] = {
			TColor(200, 0, 255, 0),
			TColor(200, 255, 255, 0),
			TColor(200, 255, 128, 25),
			TColor(200, 0, 128, 0),
			TColor(200, 0, 0, 255),
			TColor(200, 0, 128, 255),

			TColor(200, 255, 0, 255)
		};

		static char* complexityDescription[7] = {
			"Static Projector/Spot",
			"Dynamic Projector/Spot",
			"Sunlight",
			"Non Shadow-Casting Projector",
			"Character Omni",
			"Character Spot",
			"Omni" };

		for (unsigned int y = 0; y < 7; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, currentY * 16.0f + 32.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, currentY * 16.0f + 32.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);

			currentY++;
		}
	}


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SECTORBOUNDS))
	{
		TRndFont::DrawASCIIString(1000.0f, currentY * 16.0f + 32.0f, "Sector Bounds", TColor(200, 255, 255, 255), 0.5f, 0.5f, -1, -1);

		currentY++;


		static TColor complexityColor[2] = {
			TColor(200, 255, 32, 32),

			TColor(200, 32, 255, 32)
		};

		static char* complexityDescription[2] = { "Indoor", "Outdoor" };



		for (unsigned int y = 0; y < 2; ++y)
		{
			TRnd2DPrim::Rectangle(TRectangle(1000.0f, currentY * 16.0f + 32.0f, 64.0f, 16.0f), true, complexityColor[y], true, 0.0f, false, -1);
			TRndFont::DrawASCIIString(1076.0f, currentY * 16.0f + 32.0f, complexityDescription[y], TColor(200, 200, 200, 200), 0.5f, 0.5f, -1, -1);

			currentY++;
		}
	}

	TRndFont::PopFont();
}
