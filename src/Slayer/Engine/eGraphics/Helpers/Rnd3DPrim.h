#ifndef RND3DPRIM_H
#define RND3DPRIM_H

#include "Rnd2DPrim.h"
#include "../../../Standard/StdMathVector.h"

struct TBoundBox;
struct TRndQuadPrim
{
	TVector m_dVertex[4];
	TVector2 m_dUV[4];
};
struct TMatrix4;
struct TVector;

namespace TRnd3DPrim
{
	void SetDefaultRenderList(int listID);
	int GetDefaultRenderList();
	void SetIgnoreZBuffer(bool bIgnoreZBuffer);
	bool GetIgnoreZBuffer();
	void Sphere(float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Sphere(const TVector& position, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Capsule(const TVector& position0, const TVector& position1, float radius0, float radius1, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Box(const TMatrix4& matrix, float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList);
	void Box(float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer, int renderList);
	void Cone(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Cone(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Cylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Cylinder(float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, int renderList);
	void Tube(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void Tube(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void Line(const TMatrix4& matrix, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void Line(const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void RealLine(const TMatrix4& matrix, const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void RealLine(const TVector& p1, const TVector& p2, const TRGBA& color, bool ignoreZbuffer, int renderList);
	void List(const TMatrix4& matrix, TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZbuffer, int renderList);
	void Matrix(const TMatrix4& mat, float lineLen, float thickness);
	void CoordinateSystem(const TMatrix4& csToRender, const TVector& lengths, const TVector& negLengths, float width, bool ignoreZbuffer, const TRGBA& colorX, const TRGBA& colorY, const TRGBA& colorZ, int renderList);
	void Polygon(const TMatrix4& matrix, TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull);
	void Polygon(TArray<TVector>& dPoint, const TRGBA& color, bool ignoreZbuffer, int renderList, bool backfaceCull);
	void QuadTextured(const TRndQuadPrim& aVertexInfo, const TRGBA& color, int renderList);
	void Arrow(const TMatrix4& matrix, float length, float thickness, const TRGBA& color, bool ignoreZbuffer, int renderList, const TVector& normal);
	void List(TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZBuffer, int renderList);
	void Box(const TMatrix4* pMtx, const TBoundBox& bound, const TRGBA& color, bool wireframe, bool ignoreZBuffer, int renderList);
	void Sphere(const TMatrix4& mtx, float radius, const TRGBA& color, int xSegments, int ySegments, bool wireframe, bool ignoreZBuffer, int renderList);
}

#endif
