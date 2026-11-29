#ifndef RND2DPRIM_H
#define RND2DPRIM_H

#include "../../../Standard/StdColor.h"

struct TRectangle;

// Partial: only the functions this tree calls so far.
namespace TRnd2DPrim
{
	void FullScreenRectangle(TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead, int renderList);
	void Rectangle(const TRectangle& rect, bool bFill, TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead, int renderList); // rnd2dprim.cpp:108
}

enum eHelperPrimType
{
	CONTEXTPRIM_LINELIST = 0,
	CONTEXTPRIM_LINELOOP = 1,
	CONTEXTPRIM_VERTLIST = 2,
	CONTEXTPRIM_VERTLOOP = 3,
	CONTEXTPRIM_MAX = 4,
};

enum eRndCoordSystem
{
	RND3DCOORD = 0,
	RND2DCOORD_HOMOGENOUS = 0,
	RND2DCOORD_VIRTUAL = 1,
	RND2DCOORD_ABSOLUTE = 2,
	RND2DCOORD_NUMSYSTEMS = 3,
};
struct TRGBA;
struct TRndRectanglePrim;
struct TVector2;
template <class T> struct TArray;

namespace TRnd2DPrim
{
	void SetDefaultRenderList(int listID);
	void SetIgnoreZBuffer(bool bIgnoreZBuffer);
	bool GetIgnoreZBuffer();
	void RectangleTextured(const TRndRectanglePrim& aVertexInfo, const TColor& color, int renderList, float depth);
	void GetSafeRect(TRectangle& safeRect, bool isText);
	void Line(const TVector2& p0, const TVector2& p1, float Width, TColor color, float depth, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys);
	void LineList(TArray<TVector2>& dPoint, eHelperPrimType type, const TColor& color, float depth, float Width, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys);
	void Ellipse(const TVector2& center, float width, float height, int lineSegsTimes4, const TRGBA& color, float depth, bool ignoreZBuffer, int renderList, eRndCoordSystem CoordSys);
	void Circle(const TVector2& center, float radius, int lineSegsTimes4, const TRGBA& color, float depth, bool ignoreZBuffer, int renderList, eRndCoordSystem CoordSys);
	void Polygon(TArray<TVector2>& dPoint, const TColor& color, float depth, bool ignoreDepthRead, int renderList, eRndCoordSystem CoordSys);
}

#endif
