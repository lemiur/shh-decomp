#include "RenderAPI.h"
#include "Rnd2DPrim.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdAssert.h"
#include "Scene/RndScene.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdMathTrig.h"
#include "../../../Standard/StdMathVector.h"
static int s_defaultRenderList = -1;
static bool s_bIgnoreZBuffer;
#define Int(value) static_cast<int>(value)
#include "Geometry/RndImm.h"
#include "RndPrimitives.h"
#include "../ViewportFX/RndVFXHeatHaze.h"
#include "Scene/RndDecalInterface.h"












namespace TRnd2DPrim
{
static inline void SetLine(const TVector2& p0, const TVector2& p1, float Width, TColor color, float depth) // FUNCTION: SHH 0x10fd4000 static TRnd2DPrim::SetLine
{
	TVector2 tmp; tmp = p1 - p0;
	TVector2 vW(tmp.y, -tmp.x);
	vW.Normalize();
	tmp = vW * (-Width / 2.0);
	tmp += p0;
	TRndImmStreamAPI* pVtx = TRndImm::GetCurrentStream();

	pVtx->SetColor(color);
	pVtx->SetPosition(tmp.x, tmp.y, depth);
	pVtx->Next();

	tmp = vW * (Width / 2.0);
	tmp += p0;
	pVtx->SetColor(color);
	pVtx->SetPosition(tmp.x, tmp.y, depth);
	pVtx->Next();

	tmp = vW * (-Width / 2.0);
	tmp += p1;
	pVtx->SetColor(color);
	pVtx->SetPosition(tmp.x, tmp.y, depth);
	pVtx->Next();

	tmp = vW * (Width / 2.0);
	tmp += p1;
	pVtx->SetColor(color);
	pVtx->SetPosition(tmp.x, tmp.y, depth);
	pVtx->Next();
}
}















// Chooses the render list that 2D shapes go to when the caller passes -1. The list must be one of the active
// scene lists.
void TRnd2DPrim::SetDefaultRenderList(const int listID) // FUNCTION: SHH 0x10fd3760
{
	ASSERTMSG((listID > -1) && (listID < Int(TRndScene::GetNumActiveLists())), TString("Invalid render list!"));
	s_defaultRenderList = listID;

}
// When true, 2D shapes ignore the depth buffer even if the caller did not ask; textured ones are unaffected.
void TRnd2DPrim::SetIgnoreZBuffer(bool bIgnoreZBuffer) // FUNCTION: SHH 0x10fd3840
{
	s_bIgnoreZBuffer = bIgnoreZBuffer;
}
// Returns the SetIgnoreZBuffer() switch: if true, all 2D shapes but textured ones ignore the depth buffer.
bool TRnd2DPrim::GetIgnoreZBuffer() // FUNCTION: SHH 0x10fd3850
{
	return s_bIgnoreZBuffer;
}

// Fills the whole virtual canvas with one colour. Without fAlphaBlend the colour is made opaque.
void TRnd2DPrim::FullScreenRectangle(TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead, int renderList) // FUNCTION: SHH 0x10fd3860 // The rectangle temporary is evaluated in a different order at the draw call.
{
	float w = 0.0f;
	float h = 0.0f;
	TRndDeviceManager::GetCanvasResolution(w, h, 0);
	Rectangle(TRectangle(0.0f, 0.0f, w, h), true, color, fAlphaBlend, depth, ignoreDepthRead, renderList);
}

// Draws a filled rectangle or its one-pixel outline in virtual canvas units; opaque without fAlphaBlend.
void TRnd2DPrim::Rectangle(const TRectangle& rect, bool bFill, TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead, int renderList) // FUNCTION: SHH 0x10fd3910
{
	if (!fAlphaBlend)
		color.a = 255;

	unsigned int nMaterialType = 6;
	if (ignoreDepthRead || s_bIgnoreZBuffer)
		nMaterialType |= 1;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, color.a < 255 ? RND_FINALBLEND_ALPHA : RND_FINALBLEND_REPLACE, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	if (bFill)
	{
		TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 1, 4, RND2DCOORD_VIRTUAL, 1);
		if (pVtx)
		{
			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y + rect.height, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y + rect.height, depth);
			pVtx->Next();

			TRndImm::End();
		}
	}
	else
	{
		TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 2, 8, RND2DCOORD_VIRTUAL, 1);
		if (pVtx)
		{
			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y + rect.height, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y + rect.height, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y + rect.height, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y + rect.height, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x + rect.width, rect.y, depth);
			pVtx->Next();

			pVtx->SetColor(color);
			pVtx->SetPosition(rect.x, rect.y, depth);
			pVtx->Next();

			TRndImm::End();
		}
	}
}

// Draws a textured quad in virtual canvas units with the material that the caller has already set.
void TRnd2DPrim::RectangleTextured(const TRndRectanglePrim& aVertexInfo, const TColor& color, int renderList, float depth) // FUNCTION: SHH 0x10fd3d60
{
	unsigned int stripOrder[4] = { 0, 3, 1, 2 };
	if (renderList == -1)
		renderList = s_defaultRenderList;
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 1, 4, RND2DCOORD_VIRTUAL, 3);
	if (pVtx)
	{
		for (unsigned int i = 0; i < 4; ++i)
		{
			pVtx->SetPosition(aVertexInfo.m_dSSVertex[stripOrder[i]].x, aVertexInfo.m_dSSVertex[stripOrder[i]].y, depth);
			pVtx->SetColor(color);
			pVtx->SetUV(aVertexInfo.m_dUV[stripOrder[i]].x, aVertexInfo.m_dUV[stripOrder[i]].y);
			pVtx->Next();
		}
		TRndImm::End();
	}
}


// Returns the part of the virtual canvas that every television shows. For text the margin is 7.5% on all sides;
// for other content it is 7.5% left and right but only 3.5% top and bottom.
void TRnd2DPrim::GetSafeRect(TRectangle& safeRect, bool isText) // FUNCTION: SHH 0x10fd3e50
{
	float w, h;
	TRndDeviceManager::GetCanvasResolution(w, h, 0);
	if (isText)
	{
		safeRect.x = w * 0.075f;
		safeRect.y = h * 0.075f;
		safeRect.width = w * 0.85f;
		safeRect.height = h * 0.85f;
	}
	else
	{
		safeRect.x = w * 0.075f;
		safeRect.y = h * 0.035f;
		safeRect.width = w * 0.85f;
		safeRect.height = h * 0.93f;
	}
}










// Draws a line as a flat quad that is Width units wide, in the chosen 2D coordinate system.
void TRnd2DPrim::Line(const TVector2& p0, const TVector2& p1, float Width, TColor color, float depth, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys) // FUNCTION: SHH 0x10fd3f40
{
	unsigned int nMaterialType = 6;
	if (ignoreDepthRead || s_bIgnoreZBuffer)
	{
		nMaterialType |= 1;
	}

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, color.a < 255 ? RND_FINALBLEND_ALPHA : RND_FINALBLEND_REPLACE, RND_ALPHATEST_GREATER, 2.0f);


	if (renderList == -1)
		renderList = s_defaultRenderList;
	if (TRndImm::Begin(renderList, 1, 4, CoordSys, 1))
	{
		SetLine(p0, p1, Width, color, depth);
		TRndImm::End();
	}
}


// Draws several lines from an array of points. The vertex types join each point to the next, the line types
// take the points in pairs, and the loop types also join the last point to the first. All segments share one
// triangle strip, so separate lines come out joined as well.
void TRnd2DPrim::LineList(TArray<TVector2>& dPoint, eHelperPrimType type, const TColor& color, float depth, float Width, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys) // FUNCTION: SHH 0x10fd4420
{
	if (dPoint.Length() < 2)
		return;

	unsigned int nMaterialType = 6;
	if (ignoreDepthRead || s_bIgnoreZBuffer)
		nMaterialType |= 1;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, color.a < 255 ? RND_FINALBLEND_ALPHA : RND_FINALBLEND_REPLACE, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	ASSERTMSG(((type >= 0) && (type < CONTEXTPRIM_MAX)), "unknown primitive type");

	bool bVerts = (type == CONTEXTPRIM_VERTLIST) || (type == CONTEXTPRIM_VERTLOOP);
	bool bLoop = (type == CONTEXTPRIM_LINELOOP) || (type == CONTEXTPRIM_VERTLOOP);

	ASSERTMSG(bVerts || !(dPoint.Length() & 1), "Vert count for line lists need to be divisible by 2");

	unsigned int numPoints = bVerts ? (dPoint.Length() - 1) : dPoint.Length();
	unsigned int nInc = bVerts ? 1 : 2;
	unsigned int extraPoint = bLoop ? 2 : 0;
	unsigned int totalPoints = ((bVerts ? numPoints * 2 : numPoints) + extraPoint) * 2;

	if (TRndImm::Begin(renderList, 1, totalPoints, CoordSys, 1))
	{
		for (unsigned int i = 0; i < numPoints; i += nInc)
		{
			TVector2& p0 = dPoint[i];
			TVector2& p1 = dPoint[i + 1];
			SetLine(p0, p1, Width, color, depth);
		}
		if (bLoop)
		{
			SetLine(dPoint[dPoint.Length() - 1], dPoint[0], Width, color, depth);
		}
		TRndImm::End();
	}
}
// Draws the outline of an ellipse; width and height are its radii. Uses lineSegsTimes4 * 4 points.
void TRnd2DPrim::Ellipse(const TVector2& center, float width, float height, int lineSegsTimes4, const TRGBA& color, float depth, bool ignoreZBuffer, int renderList, eRndCoordSystem CoordSys) // FUNCTION: SHH 0x10fd47b0
{
	TArray<TVector2> points;
	points.SetLength(lineSegsTimes4 * 4, TVector2());

	for (int count = 0; count < lineSegsTimes4 * 4; ++count)
	{
		float dSin, dCos;
		MSinCos(float(float(count) / (float(lineSegsTimes4) * 4.0) * double(2.0f * 3.1415927f)), &dSin, &dCos);
		points[count].Set(center.x + dCos * width, center.y + dSin * height);
	}

	LineList(points, CONTEXTPRIM_LINELOOP, TColor(color), depth, 1.0f, ignoreZBuffer, renderList, CoordSys);










}
// Draws the outline of a circle from lineSegsTimes4 * 4 points.
void TRnd2DPrim::Circle(const TVector2& center, float radius, int lineSegsTimes4, const TRGBA& color, float depth, bool ignoreZBuffer, int renderList, eRndCoordSystem CoordSys) // FUNCTION: SHH 0x10fd4930
{
	Ellipse(center, radius, radius, lineSegsTimes4, color, depth, ignoreZBuffer, renderList, CoordSys);
}

// Fills a convex polygon as a fan of triangles around its first point.
void TRnd2DPrim::Polygon(TArray<TVector2>& dPoint, const TColor& color, float depth, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys) // FUNCTION: SHH 0x10fd4970
{
	if (dPoint.Length() < 2)
		return;

	unsigned int nMaterialType = 6;
	if (ignoreDepthRead || s_bIgnoreZBuffer)
		nMaterialType |= 1;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, color.a < 255 ? RND_FINALBLEND_ALPHA : RND_FINALBLEND_REPLACE, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	unsigned int NumVerts = (dPoint.Length() - 2) * 3;
	TVector2& v0 = dPoint[0];
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, NumVerts, CoordSys, 1);
	if (pVtx)
	{
		unsigned int NumTris = dPoint.Length() - 2;
		for (unsigned int c = 1; c <= NumTris; ++c)
		{
			TVector2& v1 = dPoint[c];
			TVector2& v2 = dPoint[c + 1];
			pVtx->SetPosition(v0.x, v0.y, depth); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v1.x, v1.y, depth); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v2.x, v2.y, depth); pVtx->SetColor(color); pVtx->Next();
		}
		TRndImm::End();
	}
}
