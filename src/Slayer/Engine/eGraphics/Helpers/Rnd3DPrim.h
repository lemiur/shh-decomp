#ifndef RND3DPRIM_H
#define RND3DPRIM_H

#include "Rnd2DPrim.h"

struct TBoundBox;
struct TMatrix4;
struct TVector;

namespace TRnd3DPrim
{
	void List(TArray<TVector>& dPoint, eHelperPrimType type, const TRGBA& color, float width, bool ignoreZBuffer, int renderList);
	void Box(const TMatrix4* pMtx, const TBoundBox& bound, const TRGBA& color, bool wireframe, bool ignoreZBuffer, int renderList);
	void Sphere(const TMatrix4& mtx, float radius, const TRGBA& color, int xSegments, int ySegments, bool wireframe, bool ignoreZBuffer, int renderList);
}

#endif
