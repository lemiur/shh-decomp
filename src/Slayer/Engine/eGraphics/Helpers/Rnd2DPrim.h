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

#endif
