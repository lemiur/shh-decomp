#ifndef RNDVISUALHINT_TINT_H
#define RNDVISUALHINT_TINT_H

#include "RndVisualHint.h"
#include "../RndColor.h"

struct TRGBA;
struct TRGB;

// A per-renderable colour tint: multiplied into the final colour, or into the ambient term.
struct TRndVisualHint_Tint : public TRndVisualHint
{
	TRndColor m_colTint;
	TRndColor m_colAdd;
	bool m_bApplyAsAmbient;
	void Init(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient);
	TRndVisualHint_Tint(const float opacity, const TRGB& colTint, const TRGB& colAdd, const bool bApplyAsAmbient);
	TRndVisualHint_Tint(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient);
	TRndVisualHint_Tint();
	virtual ~TRndVisualHint_Tint();
	static void* operator new(unsigned int size);
	static void operator delete(void* ptr);
};

#endif
