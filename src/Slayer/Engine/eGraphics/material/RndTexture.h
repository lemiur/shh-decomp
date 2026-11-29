// RndTexture.h -- a texture. Partial: only the functions this tree calls so far. The class has a virtual
// destructor and platform-specific members; nothing here may depend on its layout.
#ifndef RNDTEXTURE_H
#define RNDTEXTURE_H

#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndTexture
{
	static TResource<TRndTexture> CreateFromAsset(const char* assetName); // rndtexture.cpp:319
	void SetAutoplay(bool bAuto);
	void SetFrame(unsigned int frame);
};

#endif
