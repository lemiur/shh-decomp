#include "RenderAPI.h"
#include "Rnd3DPrim.h"
#include "Scene/RndScene.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdMathTrig.h"
#include "StdDynArray.hpp"
#include "Geometry/RndImm.h"
static int s_defaultRenderList = -1;
static bool s_bIgnoreZBuffer;

#define Int(value) static_cast<int>(value)

namespace TRnd3DPrim
{
	inline void SphereCoord(float radius, float theta, float phi, TVector& coord);
	static inline float LerpFloat(float a, float b, float amount);
	static inline void SwapFloat(float& a, float& b);
}

// Chooses the render list that 3D shapes go to when the caller passes -1. The list must be one of the active
// scene lists.
void TRnd3DPrim::SetDefaultRenderList(const int listID) // FUNCTION: SHH 0x10fd5030
{
	ASSERTMSG((listID > -1) && (listID < Int(TRndScene::GetNumActiveLists())), TString("Invalid render list!"));

	s_defaultRenderList = listID;
}
// Returns the render list used when the caller passes -1, or -1 if none has been chosen yet.
int TRnd3DPrim::GetDefaultRenderList() // FUNCTION: SHH 0x10fd5110
{
	return s_defaultRenderList;
}
// When true, 3D shapes ignore the depth buffer even if the caller did not ask; textured ones are unaffected.
void TRnd3DPrim::SetIgnoreZBuffer(bool bIgnoreZBuffer) // FUNCTION: SHH 0x10fd5120
{
	s_bIgnoreZBuffer = bIgnoreZBuffer;
}
// Returns the SetIgnoreZBuffer() switch: if true, all 3D shapes but textured ones ignore the depth buffer.
bool TRnd3DPrim::GetIgnoreZBuffer() // FUNCTION: SHH 0x10fd5130
{
	return s_bIgnoreZBuffer;
}



// Converts spherical coordinates to a point. theta is the angle down from the +Y axis and phi the angle around
// it, both in radians.
void TRnd3DPrim::SphereCoord(float radius, float theta, float phi, TVector& coord) // FUNCTION: SHH 0x10fdc3e0
{
	float r = radius * sinf(theta);
	coord.x = r * cosf(phi);
	coord.z = r * sinf(phi);
	coord.y = radius * cosf(theta);


}

// Draws a sphere from about nCross rings of nRadial segments, placed and scaled by the matrix.
void TRnd3DPrim::Sphere(const TMatrix4& matrix, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd5140
{
	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	int numVerts = nCross * nRadial * 6 + nRadial * 6;
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, numVerts, RND3DCOORD, 1);
	if (pVtx)
	{
		TRndImm::SetWorldMtx(&matrix);
		float theta = 0.0f;
		float phi = 0.0f;
		float d_theta = static_cast<float>(double(3.1415927f) / float(nCross + 1));
		float d_phi = static_cast<float>(double(2.0f * 3.1415927f) / float(nRadial));
		TVector v[4];

		for (unsigned int i = 1; i < static_cast<unsigned int>(nCross); ++i)
		{
			theta = static_cast<float>(i * static_cast<float>(double(3.1415927f) / (nCross + 1)));
			for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
			{
				phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
				SphereCoord(radius, theta, phi, v[0]);
				SphereCoord(radius, theta, phi + d_phi, v[1]);
				SphereCoord(radius, theta + d_theta, phi, v[2]);
				SphereCoord(radius, theta + d_theta, phi + d_phi, v[3]);

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			}
		}

		for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
		{
			phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
			SphereCoord(radius, d_theta, phi, v[1]);
			SphereCoord(radius, d_theta, phi - d_phi, v[2]);
			v[0].x = 0.0f; v[0].y = radius; v[0].z = 0.0f;
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();

			SphereCoord(radius, static_cast<float>(double(3.1415927f) - d_theta), phi, v[1]);
			SphereCoord(radius, static_cast<float>(double(3.1415927f) - d_theta), phi - d_phi, v[2]);
			v[0].x = 0.0f; v[0].y = -radius; v[0].z = 0.0f;
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
		}

		if (wireframe)
			TRndImm::SetDebugVisualHintWireFrame(true);
		TRndImm::End();
	}











}

// Draws a sphere centred on the world origin.
void TRnd3DPrim::Sphere(float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd59e0
{
	Sphere(TMatrix4::IDENTITY, radius, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}
// Draws a sphere centred on the given world position.
void TRnd3DPrim::Sphere(const TVector& position, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd5a20
{
	TMatrix4 mtx(true);
	mtx.rl = position;
	Sphere(mtx, radius, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}


// Blends linearly from a (amount 0) to b (amount 1).
float TRnd3DPrim::LerpFloat(float a, float b, float amount) // static: not in the PC map
{
	float inv = static_cast<float>(1.0 - amount);
	return a * inv + b * amount;
}
// Exchanges two floats.
void TRnd3DPrim::SwapFloat(float& a, float& b) // static: not in the PC map
{
	float t = a;
	a = b;
	b = t;
}
// Draws a capsule between two points, each end with its own radius, so that it can taper.
void TRnd3DPrim::Capsule(const TVector& position0, const TVector& position1, float radius0, float radius1, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd5a90
{
	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	int numVerts = nCross * nRadial * 6 + nCross * nRadial * 6 + nRadial * 6;
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, numVerts, RND3DCOORD, 1);
	if (pVtx)
	{
		TMatrix4 mat;
		mat.Identity();

		TVector lowerPoint;
		TVector higherPoint;
		if (position0.y < position1.y)
		{
			lowerPoint = position0;
			higherPoint = position1;
			SwapFloat(radius0, radius1);
		}
		else
		{
			lowerPoint = position1;
			higherPoint = position0;
		}

		TVector Dist = higherPoint - lowerPoint;
		TVector Up;
		Up.x = 0.0f;
		Up.y = 1.0f;
		Up.z = 0.0f;

		float capLength = Dist.Length();
		float halfLength = static_cast<float>(capLength / 2.0);
		TVector Y;
		Y = Dist;
		Y.Normalize();
		TVector Z;
		Z = Y % Up;
		Z.Normalize();
		TVector X;
		if (Z.Length() < 0.00001f)
		{
			X.x = 1.0f; X.y = 0.0f; X.z = 0.0f;
			Y.x = 0.0f; Y.y = 1.0f; Y.z = 0.0f;
			Z.x = 0.0f; Z.y = 0.0f; Z.z = 1.0f;
		}
		else
		{
			X = Z % Y;
			X.Normalize();
		}

		mat.rx = X;
		mat.ry = Y;
		mat.rz = Z;
		mat.rl = lowerPoint;

		TMatrix4 tmp;
		tmp.Identity();
		TVector offset;
		offset.x = 0.0f;
		offset.y = capLength;
		offset.z = 0.0f;
		tmp.rl = offset;
		tmp = tmp * mat;

		TRndImm::SetWorldMtx(&tmp);

		float halfPi = 1.5707964f;
		float theta = 0.0f;
		float phi = 0.0f;
		float d_theta = static_cast<float>(double(3.1415927f) / float(nCross + 1));
		float d_phi = static_cast<float>(double(2.0f * 3.1415927f) / float(nRadial));
		TVector v[4];

		unsigned int i = 0;
		for (i = 1; i < static_cast<unsigned int>(nCross); ++i)
		{
			theta = static_cast<float>(i * static_cast<float>(double(3.1415927f) / (nCross + 1)));
			for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
			{
				phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
				SphereCoord(radius0, theta, phi, v[0]);
				SphereCoord(radius0, theta, phi + d_phi, v[1]);
				SphereCoord(radius0, theta + d_theta, phi, v[2]);
				SphereCoord(radius0, theta + d_theta, phi + d_phi, v[3]);

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			}
			if (theta + d_theta >= halfPi)
				break;
		}

		theta = halfPi;
		for (unsigned int k = 0; k < static_cast<unsigned int>(nCross - 1); ++k)
		{
			float t0 = static_cast<float>(static_cast<double>(k) / nCross);
			float t1 = static_cast<float>(static_cast<double>(k + 1) / nCross);
			float r0 = LerpFloat(radius0, radius1, t0);
			float r1 = LerpFloat(radius0, radius1, t1);
			float y0 = capLength * t0;
			float y1 = capLength * t1;
			for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
			{
				phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
				SphereCoord(r0, theta, phi, v[0]);
				SphereCoord(r0, theta, phi + d_phi, v[1]);
				SphereCoord(r1, theta, phi, v[2]);
				SphereCoord(r1, theta, phi + d_phi, v[3]);

				v[0].y -= y0;
				v[1].y -= y0;
				v[2].y -= y1;
				v[3].y -= y1;

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			}
		}

		for (i -= 1; i < static_cast<unsigned int>(nCross); ++i)
		{
			theta = static_cast<float>(i * static_cast<float>(double(3.1415927f) / (nCross + 1)));
			for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
			{
				phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
				SphereCoord(radius1, theta, phi, v[0]);
				SphereCoord(radius1, theta, phi + d_phi, v[1]);
				SphereCoord(radius1, theta + d_theta, phi, v[2]);
				SphereCoord(radius1, theta + d_theta, phi + d_phi, v[3]);

				v[0].y -= capLength;
				v[1].y -= capLength;
				v[2].y -= capLength;
				v[3].y -= capLength;

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();

				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			}
		}

		if (wireframe)
			TRndImm::SetDebugVisualHintWireFrame(true);
		TRndImm::End();
	}











}

// Draws a solid or wireframe box, in world space when pMtx is null and in the matrix's space otherwise.
void TRnd3DPrim::Box(const TMatrix4* pMtx, const TBoundBox& bound, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd6ed0
{
	TVector boxCorner[8];
	TColor vtxColor;
	vtxColor.Set(color);

	boxCorner[0].Set(bound.m_vMin.x, bound.m_vMin.y, bound.m_vMin.z);
	boxCorner[1].Set(bound.m_vMax.x, bound.m_vMin.y, bound.m_vMin.z);
	boxCorner[2].Set(bound.m_vMin.x, bound.m_vMax.y, bound.m_vMin.z);
	boxCorner[3].Set(bound.m_vMax.x, bound.m_vMax.y, bound.m_vMin.z);
	boxCorner[4].Set(bound.m_vMin.x, bound.m_vMin.y, bound.m_vMax.z);
	boxCorner[5].Set(bound.m_vMax.x, bound.m_vMin.y, bound.m_vMax.z);
	boxCorner[6].Set(bound.m_vMin.x, bound.m_vMax.y, bound.m_vMax.z);
	boxCorner[7].Set(bound.m_vMax.x, bound.m_vMax.y, bound.m_vMax.z);

	unsigned int nMaterialType = 6;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 1;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	if (!wireframe)
	{
		TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0x41, 18, RND3DCOORD, 1);
		if (pVtx)
		{
			TRndImm::SetWorldMtx(pMtx);
			static unsigned char strip1[10] = { 0, 2, 1, 3, 5, 7, 4, 6, 0, 2 };
			for (int i = 0; i < 10; ++i)
			{
				pVtx->SetPosition(boxCorner[strip1[i]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
			}
			pVtx->BreakStrip();
			static unsigned char strip2[8] = { 0, 4, 1, 5, 2, 6, 3, 7 };
			for (int i = 0; i < 8; ++i)
			{
				pVtx->SetPosition(boxCorner[strip2[i]]);
				pVtx->SetColor(vtxColor);
				if (i != 4)
					pVtx->Next();
				else
					pVtx->NextAndBreakStrip();
			}
			TRndImm::End();
		}
	}
	else
	{
		TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 2, 32, RND3DCOORD, 1);
		if (pVtx)
		{
			TRndImm::SetWorldMtx(pMtx);
			static unsigned char wireIdx[18] = { 0, 4, 6, 2, 0, 1, 5, 7, 3, 1, 0, 1, 4, 5, 2, 3, 6, 7 };
			for (int i = 0; i < 4; ++i)
			{
				pVtx->SetPosition(boxCorner[wireIdx[i]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
				pVtx->SetPosition(boxCorner[wireIdx[i + 1]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
			}
			for (int i = 5; i < 9; ++i)
			{
				pVtx->SetPosition(boxCorner[wireIdx[i]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
				pVtx->SetPosition(boxCorner[wireIdx[i + 1]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
			}
			for (int i = 10; i < 18; i += 2)
			{
				pVtx->SetPosition(boxCorner[wireIdx[i]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
				pVtx->SetPosition(boxCorner[wireIdx[i + 1]]);
				pVtx->SetColor(vtxColor);
				pVtx->Next();
			}
			TRndImm::End();
		}
	}



































}

// Draws a box with the full side lengths dx, dy and dz, centred on the matrix.
void TRnd3DPrim::Box(const TMatrix4& matrix, float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd7750
{
	TBoundBox bound;
	dx *= 0.5f;
	dy *= 0.5f;
	dz *= 0.5f;
	bound.m_vMin.Set(-dx, -dy, -dz);
	bound.m_vMax.Set(dx, dy, dz);
	Box(&matrix, bound, color, wireframe, ignoreZbuffer, renderList);








}

// Draws a world-aligned box with the full side lengths dx, dy and dz, centred on the origin.
void TRnd3DPrim::Box(float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd7820
{
	TBoundBox bound;
	dx *= 0.5f;
	dy *= 0.5f;
	dz *= 0.5f;
	bound.m_vMin.Set(-dx, -dy, -dz);
	bound.m_vMax.Set(dx, dy, dz);
	Box(0, bound, color, wireframe, ignoreZbuffer, renderList);








}

// Draws a cone from its base at the matrix origin up to +Y. nCross must be above 0 but adds no detail.
void TRnd3DPrim::Cone(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd78f0
{
	if (nCross <= 0)
		return;

	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	int numVerts = nCross * nRadial * 6 + nRadial * 6;
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, numVerts, RND3DCOORD, 1);
	float r = radius;
	if (pVtx)
	{
		TRndImm::SetWorldMtx(&matrix);
		float phi = 0.0f;
		float d_phi = static_cast<float>(double(2.0f * 3.1415927f) / float(nRadial));
		TVector v[4];

		for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
		{
			phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
			v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 0.0f;
			v[1].x = static_cast<float>(double(radius) * cosf(phi));
			v[1].z = static_cast<float>(double(radius) * sinf(phi));
			v[1].y = 0.0f;
			v[2].x = static_cast<float>(double(radius) * cosf(phi + d_phi));
			v[2].z = static_cast<float>(double(radius) * sinf(phi + d_phi));
			v[2].y = 0.0f;
			v[3].Set(0.0f, height, 0.0f);

			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
		}

		if (wireframe)
			TRndImm::SetDebugVisualHintWireFrame(true);
		TRndImm::End();
	}


}

// Draws a cone that stands on the world origin and points along +Y.
void TRnd3DPrim::Cone(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd7fa0
{
	Cone(TMatrix4::IDENTITY, radius, height, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}

// Draws a closed cylinder that runs from the matrix origin along +Y, with its side split into nCross bands.
// Draws nothing if nCross is not positive.
void TRnd3DPrim::Cylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd7fe0
{
	if (nCross <= 0)
		return;

	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	int numVerts = nCross * nRadial * 6 + nRadial * 6;
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, numVerts, RND3DCOORD, 1);
	if (pVtx)
	{
		TRndImm::SetWorldMtx(&matrix);
		float phi = 0.0f;
		float d_phi = static_cast<float>(double(2.0f * 3.1415927f) / float(nRadial));
		TVector v[4];

		for (unsigned int i = 0; i < static_cast<unsigned int>(nCross); ++i)
		{
			for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
			{
				phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
				v[0].x = static_cast<float>(double(radius) * cosf(phi));
				v[0].z = static_cast<float>(double(radius) * sinf(phi));
				v[0].y = static_cast<float>(i * height / nCross);

				v[1].x = static_cast<float>(double(radius) * cosf(phi + d_phi));
				v[1].z = static_cast<float>(double(radius) * sinf(phi + d_phi));
				v[1].y = static_cast<float>(i * height / nCross);

				v[2].x = v[0].x;
				v[2].z = v[0].z;
				v[2].y = static_cast<float>((i + 1) * height / nCross);

				v[3].x = v[1].x;
				v[3].z = v[1].z;
				v[3].y = static_cast<float>((i + 1) * height / nCross);

				pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();

				pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[3]); pVtx->SetColor(color); pVtx->Next();
				pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			}
		}

		for (unsigned int j = 0; j < static_cast<unsigned int>(nRadial); ++j)
		{
			phi = static_cast<float>(j * 2.0 * double(3.1415927f) / nRadial);
			v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 0.0f;
			v[1].x = static_cast<float>(double(radius) * cosf(phi));
			v[1].z = static_cast<float>(double(radius) * sinf(phi));
			v[1].y = 0.0f;
			v[2].x = static_cast<float>(double(radius) * cosf(phi + d_phi));
			v[2].z = static_cast<float>(double(radius) * sinf(phi + d_phi));
			v[2].y = 0.0f;

			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();

			v[0].x = 0.0f; v[0].y = height; v[0].z = 0.0f;
			v[1].y = height;
			v[2].y = height;

			pVtx->SetPosition(v[0]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[1]); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v[2]); pVtx->SetColor(color); pVtx->Next();
		}

		if (wireframe)
			TRndImm::SetDebugVisualHintWireFrame(true);
		TRndImm::End();
	}


}

// Draws a cylinder that stands on the world origin and runs along +Y.
void TRnd3DPrim::Cylinder(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8960
{
	Cylinder(TMatrix4::IDENTITY, radius, height, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}

// Draws a thick line between two points as a three-sided solid cylinder; thickness is its radius.
void TRnd3DPrim::Tube(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd89a0
{
	TMatrix4 mat;
	mat.Identity();

	TVector lowerPoint;
	TVector higherPoint;
	if (p1.y < p2.y)
	{
		lowerPoint = p1;
		higherPoint = p2;
	}
	else
	{
		lowerPoint = p2;
		higherPoint = p1;
	}

	TVector Dist = higherPoint - lowerPoint;
	TVector Up;
	Up.x = 0.0f;
	Up.y = 1.0f;
	Up.z = 0.0f;
	TVector Y;
	Y = Dist;
	Y.Normalize();
	TVector Z;
	Z = Y % Up;
	Z.Normalize();
	TVector X;
	if (Z.Length() < 0.00001f)
	{
		X.x = 1.0f; X.y = 0.0f; X.z = 0.0f;
		Y.x = 0.0f; Y.y = 1.0f; Y.z = 0.0f;
		Z.x = 0.0f; Z.y = 0.0f; Z.z = 1.0f;
	}
	else
	{
		X = Z % Y;
		X.Normalize();
	}

	mat.rx = X;
	mat.ry = Y;
	mat.rz = Z;
	mat.rl = lowerPoint;

	TMatrix4 tmp;
	tmp = mat * matrix;
	Cylinder(tmp, thickness, Dist.Length(), color, 1, 3, false, ignoreZbuffer, renderList);
}
// Draws a thick line between two world positions; thickness is its radius.
void TRnd3DPrim::Tube(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8dc0
{
	Tube(TMatrix4::IDENTITY, p1, p2, thickness, color, ignoreZbuffer, renderList);
}

// Draws a thick line between two points in the matrix's space. The same as Tube.
void TRnd3DPrim::Line(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8df0
{
	Tube(matrix, p1, p2, thickness, color, ignoreZbuffer, renderList);
}

// Draws a thick line between two world positions. The same as Tube.
void TRnd3DPrim::Line(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8e20
{
	Tube(TMatrix4::IDENTITY, p1, p2, thickness, color, ignoreZbuffer, renderList);
}

// Draws a one-pixel line between two points in the matrix's space.
void TRnd3DPrim::RealLine(const TMatrix4& matrix, const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8e50
{

	enum { IgnoreDepthTest = 1, DisableDepthWrite = 2, LineList = 2, PositionAndColor = 1 };
	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
	{
		nMaterialType |= IgnoreDepthTest | DisableDepthWrite;
	}
	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	if (renderList == -1)
	{
		renderList = s_defaultRenderList;
	}
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, LineList, 2, RND3DCOORD, PositionAndColor);
	if (pVtx)
	{
		TRndImm::SetWorldMtx(&matrix);
		pVtx->SetPosition(p1);
		pVtx->SetColor(color);
		pVtx->Next();
		pVtx->SetPosition(p2);
		pVtx->SetColor(color);
		pVtx->Next();
		TRndImm::End();
	}



}

// Draws a one-pixel line between two world positions.
void TRnd3DPrim::RealLine(const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8f80
{
	RealLine(TMatrix4::IDENTITY, p1, p2, color, ignoreZbuffer, renderList);
}

// Draws lines from an array of points: tubes if width is above 1, one-pixel lines otherwise.
void TRnd3DPrim::List(const TMatrix4& matrix, TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8fb0
{
	if (dPoint.Length() <= 0)
		return;
	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;
	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, (color.a >= 1.0f) ? (TRndFinalBlendType)0 : (TRndFinalBlendType)1, (TRndAlphaTestType)2, 2.0f);
	if (renderList == -1)
		renderList = s_defaultRenderList;

	ASSERTMSG(((type >= 0) && (type < CONTEXTPRIM_MAX)), "unknown primitive type");

	bool bVerts = (type == CONTEXTPRIM_VERTLIST) || (type == CONTEXTPRIM_VERTLOOP);
	bool bLoop = (type == CONTEXTPRIM_LINELOOP) || (type == CONTEXTPRIM_VERTLOOP);

	ASSERTMSG(bVerts || !(dPoint.Length() & 1), "Vert count for line lists need to be divisible by 2");

	unsigned int numPoints = bVerts ? (dPoint.Length() - 1) : dPoint.Length();
	int nInc = bVerts ? 1 : 2;
	if (width > 1.0f)
	{
		for (unsigned int i = 0; i < numPoints; i += nInc)
		{
			Tube(matrix, dPoint[i], dPoint[i + 1], width, color, ignoreZbuffer, renderList);
		}
		if (bLoop)
		{
			Tube(matrix, dPoint[dPoint.Length() - 1], dPoint[0], width, color, ignoreZbuffer, renderList);
		}
	}
	else
	{
		unsigned int extraPoint = bLoop ? 2 : 0;
		unsigned int totalPoints = (bVerts ? (numPoints * 2) : numPoints) + extraPoint;
		TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 2, totalPoints, RND3DCOORD, 1);
		if (pVtx)
		{
			TRndImm::SetWorldMtx(&matrix);
			for (unsigned int i = 0; i < numPoints; i += nInc)
			{
				pVtx->SetPosition(dPoint[i]);
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(dPoint[i + 1]);
				pVtx->SetColor(color);
				pVtx->Next();
			}
			if (bLoop)
			{
				pVtx->SetPosition(dPoint[dPoint.Length() - 1]);
				pVtx->SetColor(color);
				pVtx->Next();
				pVtx->SetPosition(dPoint[0]);
				pVtx->SetColor(color);
				pVtx->Next();
			}
			TRndImm::End();
		}
	}
}

// Draws lines from an array of world positions: tubes if width is above 1, one-pixel lines otherwise.
void TRnd3DPrim::List(TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd94c0
{
	List(TMatrix4::IDENTITY, dPoint, type, color, width, ignoreZbuffer, renderList);
}

// Draws the axes of a matrix from its origin: X in red, Y in green and Z in blue, each lineLen long.
void TRnd3DPrim::Matrix(const TMatrix4& mat, float lineLen, float thickness) // FUNCTION: SHH 0x10fd94f0
{
	static TMatrix4 identity(true);

	Tube(identity, mat.rl, mat.rl + (mat.rx * lineLen), thickness, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
	Tube(identity, mat.rl, mat.rl + (mat.ry * lineLen), thickness, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
	Tube(identity, mat.rl, mat.rl + (mat.rz * lineLen), thickness, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
}

// Draws the three axes of a coordinate system, each with its own colour and its own length in both directions.
void TRnd3DPrim::CoordinateSystem(const TMatrix4& csToRender, const TVector& lengths, const TVector& negLengths, float width, bool ignoreZbuffer, const TRGBA& colorX, const TRGBA& colorY, const TRGBA& colorZ, int renderList) // FUNCTION: SHH 0x10fd9a20
{
	TArray<TVector> dPoint;
	dPoint.SetLength(2, TVector());
	dPoint.At(0).Set(-negLengths.x, 0.0f, 0.0f);
	dPoint.At(1).Set(lengths.x, 0.0f, 0.0f);
	List(csToRender, dPoint, CONTEXTPRIM_LINELIST, colorX, width, ignoreZbuffer, renderList);

	dPoint.At(0).Set(0.0f, -negLengths.y, 0.0f);
	dPoint.At(1).Set(0.0f, lengths.y, 0.0f);
	List(csToRender, dPoint, CONTEXTPRIM_LINELIST, colorY, width, ignoreZbuffer, renderList);

	dPoint.At(0).Set(0.0f, 0.0f, -negLengths.z);
	dPoint.At(1).Set(0.0f, 0.0f, lengths.z);
	List(csToRender, dPoint, CONTEXTPRIM_LINELIST, colorZ, width, ignoreZbuffer, renderList);




}
// Fills a convex polygon as a fan of triangles around its first point. backfaceCull is ignored.
void TRnd3DPrim::Polygon(const TMatrix4& matrix, TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull) // FUNCTION: SHH 0x10fd9d00
{
	if (dPoint.Length() < 3)
		return;

	unsigned int nMaterialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
		nMaterialType |= 3;

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, nMaterialType, (color.a >= 1.0f) ? (TRndFinalBlendType)0 : (TRndFinalBlendType)1, (TRndAlphaTestType)2, 2.0f);

	if (renderList == -1)
		renderList = s_defaultRenderList;

	unsigned int NumVerts = (dPoint.Length() - 2) * 3;
	TVector& v0 = dPoint[0];
	TRndImmStreamAPI* pVtx = TRndImm::Begin(renderList, 0, NumVerts, RND3DCOORD, 1);
	if (pVtx)
	{
		TRndImm::SetWorldMtx(&matrix);
		unsigned int NumTris = dPoint.Length() - 2;
		for (unsigned int c = 1; c <= NumTris; ++c)
		{
			TVector& v1 = dPoint[c];
			TVector& v2 = dPoint.At(c + 1);
			pVtx->SetPosition(v0); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v1); pVtx->SetColor(color); pVtx->Next();
			pVtx->SetPosition(v2); pVtx->SetColor(color); pVtx->Next();
		}
		TRndImm::End();
	}
}
// Fills a convex polygon given in world positions. backfaceCull is ignored.
void TRnd3DPrim::Polygon(TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull) // FUNCTION: SHH 0x10fd9ef0
{
	Polygon(TMatrix4::IDENTITY, dPoint, color, ignoreZbuffer, renderList, backfaceCull);
}

// Draws a textured quad in world space with the material that the caller has already set.
void TRnd3DPrim::QuadTextured(const TRndQuadPrim& aRndQuad, const TRGBA& color, int renderList) // FUNCTION: SHH 0x10fd9f20
{
	struct TInline
	{
		static void SetPolyPoint(TRndImmStreamAPI* pStream, const TRndQuadPrim& aRndQuad, const TRGBA& color, int index) // FUNCTION: SHH 0x10fd9fc0
		{
			pStream->SetPosition(aRndQuad.m_dVertex[index]);

			pStream->SetUV(aRndQuad.m_dUV[index].x, aRndQuad.m_dUV[index].y);
			pStream->SetColor(color);
			pStream->Next();
		}
	};

	if (renderList == -1)
	{
		renderList = s_defaultRenderList;
	}

	enum { TEXTURED_TRIANGLE_STRIP = 0x41, POSITION_COLOR_UV = 3 };
	TRndImmStreamAPI* pStream = TRndImm::Begin(renderList, TEXTURED_TRIANGLE_STRIP, 4, RND3DCOORD, POSITION_COLOR_UV);
	if (pStream)
	{
		TRndImm::SetWorldMtx(&TMatrix4::IDENTITY);

		TInline::SetPolyPoint(pStream, aRndQuad, color, 1);
		TInline::SetPolyPoint(pStream, aRndQuad, color, 0);
		TInline::SetPolyPoint(pStream, aRndQuad, color, 2);
		TInline::SetPolyPoint(pStream, aRndQuad, color, 3);

		TRndImm::End();
	}
}
void TRnd3DPrim::Arrow(const TMatrix4& matrix, float length, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList, const TVector& normal) // FUNCTION: SHH 0x10fda040
{
	TArray<TVector> points;
	points.SetLength(7, TVector());

	TVector h(TVector::UNITZ);

	TVector orthoHeading = h % normal;


	float threeQuartersLen = static_cast<float>(length * 0.75);
	float halfThickness = static_cast<float>(thickness / 2.0);







	points[0] = h * length;
	points[1] = h * threeQuartersLen + orthoHeading * thickness;
	points[2] = h * threeQuartersLen + orthoHeading * halfThickness;
	points[3] = orthoHeading * halfThickness;
	points[4] = -(orthoHeading * halfThickness);
	points[5] = h * threeQuartersLen - orthoHeading * halfThickness;
	points[6] = h * threeQuartersLen - orthoHeading * thickness;

	Polygon(matrix, points, color, ignoreZbuffer, renderList, false);

}

// FUNCTION: SHH 0x10fdc370 ?SetDebugVisualHintWireFrame@TRndImm@@SAX_N@Z
