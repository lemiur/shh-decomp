// flags: /Oi
#include "Rnd3DPrim.h"
#include "../Scene/RndScene.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdMathTrig.h"
#include "../../../Standard/StdDynArray.h"
#include "../Geometry/RndIMM.h"
static int s_defaultRenderList;
static bool s_bIgnoreZBuffer;

#define Int(value) static_cast<int>(value)

namespace TRnd3DPrim
{
	inline void SphereCoord(float radius, float theta, float phi, TVector& coord);
	static float LerpFloat(float a, float b, float amount);
	static void SwapFloat(float& a, float& b);
}



void TRnd3DPrim::SetDefaultRenderList(const int listID) // FUNCTION: SHH 0x10fd5030
{
	ASSERTMSG((listID > -1) && (listID < Int(TRndScene::GetNumActiveLists())), TString("Invalid render list!"));

	s_defaultRenderList = listID;
}

int TRnd3DPrim::GetDefaultRenderList() // FUNCTION: SHH 0x10fd5110
{
	return s_defaultRenderList;
}

void TRnd3DPrim::SetIgnoreZBuffer(bool bIgnoreZBuffer) // FUNCTION: SHH 0x10fd5120
{
	s_bIgnoreZBuffer = bIgnoreZBuffer;
}

bool TRnd3DPrim::GetIgnoreZBuffer() // FUNCTION: SHH 0x10fd5130
{
	return s_bIgnoreZBuffer;
}





void TRnd3DPrim::SphereCoord(float radius, float theta, float phi, TVector& coord) // STUB: SHH 0x10fdc3e0 // The unfinished sphere renderer does not yet emit the spherical coordinate helper.
{
	float r = radius * sinf(theta);
	coord.x = r * cosf(phi);
	coord.z = r * sinf(phi);
	coord.y = radius * cosf(theta);


}


void TRnd3DPrim::Sphere(const TMatrix4& matrix, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd5140 // Sphere tessellation still needs the indexed strip and wireframe paths.
{








































































}


void TRnd3DPrim::Sphere(float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd59e0
{
	Sphere(TMatrix4::IDENTITY, radius, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}

void TRnd3DPrim::Sphere(const TVector& position, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd5a20
{
	TMatrix4 mtx(true);
	mtx.rl = position;
	Sphere(mtx, radius, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}



float TRnd3DPrim::LerpFloat(float a, float b, float amount) // static: not in the PC map
{
	return a + (b - a) * amount;

}

void TRnd3DPrim::SwapFloat(float& a, float& b) // static: not in the PC map
{
	float t = a;
	a = b;
	b = t;
}

void TRnd3DPrim::Capsule(const TVector& position0, const TVector& position1, float radius0, float radius1, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd5a90 // Capsule tessellation still needs the endcaps, axis basis and stream submission.
{


















































































































































































}


void TRnd3DPrim::Box(const TMatrix4* pMtx, const TBoundBox& bound, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd6ed0 // Box rendering still needs the corner generation and edge/face submission paths.
{




























































































































}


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


void TRnd3DPrim::Cone(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd78f0 // Cone rendering still needs the base and side vertex submission paths.
{























































}


void TRnd3DPrim::Cone(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd7fa0
{
	Cone(TMatrix4::IDENTITY, radius, height, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}



void TRnd3DPrim::Cylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd7fe0 // Cylinder rendering still needs the cap and side vertex submission paths.
{



















































































}


void TRnd3DPrim::Cylinder(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8960
{
	Cylinder(TMatrix4::IDENTITY, radius, height, color, nCross, nRadial, wireframe, ignoreZbuffer, renderList);
}


void TRnd3DPrim::Tube(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd89a0 // Tube rendering still needs its view-aligned basis and strip submission.
{












































}

void TRnd3DPrim::Tube(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8dc0
{
	Tube(TMatrix4::IDENTITY, p1, p2, thickness, color, ignoreZbuffer, renderList);
}


void TRnd3DPrim::Line(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8df0
{
	Tube(matrix, p1, p2, thickness, color, ignoreZbuffer, renderList);
}


void TRnd3DPrim::Line(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8e20
{
	Tube(TMatrix4::IDENTITY, p1, p2, thickness, color, ignoreZbuffer, renderList);
}


void TRnd3DPrim::RealLine(const TMatrix4& matrix, const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd8e50 // The material and two-vertex submission are recovered, but inline helper and temporary generation still differs.
{

	enum { IgnoreDepthTest = 1, DisableDepthWrite = 2, LineList = 2, PositionAndColor = 1 };
	unsigned int materialType = 0;
	if (ignoreZbuffer || s_bIgnoreZBuffer)
	{
		materialType |= IgnoreDepthTest | DisableDepthWrite;
	}
	TRndImm::SetMaterial(TResource<TRndTexture>::Null, materialType,
		color.a >= 1.0 ? RND_FINALBLEND_REPLACE : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	if (renderList == -1)
	{
		renderList = s_defaultRenderList;
	}
	TRndImmStreamAPI* pStream = TRndImm::Begin(renderList, LineList, 2, RND3DCOORD, PositionAndColor);
	if (pStream)
	{
		TRndImm::SetWorldMtx(&matrix);
		pStream->SetPosition(p1.x, p1.y, p1.z);
		pStream->SetColor(color);
		pStream->Next();
		pStream->SetPosition(p2.x, p2.y, p2.z);
		pStream->SetColor(color);
		pStream->Next();
		TRndImm::End();
	}



}


void TRnd3DPrim::RealLine(const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd8f80
{
	RealLine(TMatrix4::IDENTITY, p1, p2, color, ignoreZbuffer, renderList);
}


void TRnd3DPrim::List(const TMatrix4& matrix, TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZbuffer, int renderList) // STUB: SHH 0x10fd8fb0 // The list draw still needs topology-dependent batching and vertex submission.
{









































































}


void TRnd3DPrim::List(TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZbuffer, int renderList) // FUNCTION: SHH 0x10fd94c0
{
	List(TMatrix4::IDENTITY, dPoint, type, color, width, ignoreZbuffer, renderList);
}


void TRnd3DPrim::Matrix(const TMatrix4& mat, float lineLen, float thickness) // STUB: SHH 0x10fd94f0 // Matrix debug draw still needs the axis geometry and immediate-mode draw path.
{






}


void TRnd3DPrim::CoordinateSystem(const TMatrix4& csToRender, const TVector& lengths, const TVector& negLengths, float width, bool ignoreZbuffer, const TRGBA& colorX, const TRGBA& colorY, const TRGBA& colorZ, int renderList) // STUB: SHH 0x10fd9a20 // The recovered axis draws use a different vector and TArray construction sequence.
{
	TArray<TVector> dPoint;
	dPoint.SetLength(2, TVector(0.0f, 0.0f, 0.0f));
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

void TRnd3DPrim::Polygon(const TMatrix4& matrix, TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull) // STUB: SHH 0x10fd9d00 // Polygon drawing still needs the triangle fan stream and cull flags.
{



































}

void TRnd3DPrim::Polygon(TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull) // FUNCTION: SHH 0x10fd9ef0
{
	Polygon(TMatrix4::IDENTITY, dPoint, color, ignoreZbuffer, renderList, backfaceCull);
}


void TRnd3DPrim::QuadTextured(const TRndQuadPrim& aRndQuad, const TRGBA& color, int renderList) // STUB: SHH 0x10fd9f20 // The quad and local vertex helper are recovered, but stream expansion and frame size still differ.
{
	struct TInline
	{
		static void SetPolyPoint(TRndImmStreamAPI* pStream, const TRndQuadPrim& aRndQuad, const TRGBA& color, int index) // STUB: SHH 0x10fd9fc0 // The quad and local vertex helper are recovered, but stream expansion and frame size still differ.
		{
			const TVector& vertex = aRndQuad.m_dVertex[index];
			pStream->SetPosition(vertex.x, vertex.y, vertex.z);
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
void TRnd3DPrim::Arrow(const TMatrix4& matrix, float length, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList, const TVector& normal) // STUB: SHH 0x10fda040 // Arrow drawing still needs the shaft and arrowhead basis and vertex submission.
{



























}

// STUB: SHH 0x10fdc370 ?SetDebugVisualHintWireFrame@TRndImm@@SAX_N@Z // The inline wireframe helper needs the original RndIMM.hpp assertion site and emitted caller.
