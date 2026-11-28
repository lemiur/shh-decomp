#ifndef RND2DPRIM_H
#define RND2DPRIM_H

#include "../../../Standard/StdColor.h"

// Partial: only the functions this tree calls so far.
namespace TRnd2DPrim
{
	void FullScreenRectangle(TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead, int renderList);
}

#endif
