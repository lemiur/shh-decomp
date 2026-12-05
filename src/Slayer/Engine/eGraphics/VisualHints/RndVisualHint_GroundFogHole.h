#ifndef RNDVISUALHINT_GROUNDFOGHOLE_H
#define RNDVISUALHINT_GROUNDFOGHOLE_H

#include "RndVisualHint.h"

struct TRndVisualHint_GroundFogHole : public TRndVisualHint
{
	float x;
	float y;
	float size;
	float rotation;
	float heightFieldDepthScale;
	void Init(float, float, float, float, float);
	TRndVisualHint_GroundFogHole(TRndVisualHint_GroundFogHole* in);
	TRndVisualHint_GroundFogHole(float, float, float, float, float);
	virtual ~TRndVisualHint_GroundFogHole();
	static void* operator new(unsigned int size);
	static void operator delete(void* ptr);
	virtual TRndVisualHint* Duplicate();
};

#endif
