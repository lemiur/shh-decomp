#ifndef RNDVISUALHINT_TINT_H
#define RNDVISUALHINT_TINT_H

#include "RndVisualHint.h"
#include "../RndColor.h"
#include "../system/RndMemory.h"
#include "../../../Standard/StdColor.h"

struct TRGBA;
struct TRGB;

// A per-renderable colour tint: multiplied into the final colour, or into the ambient term.
struct TRndVisualHint_Tint : public TRndVisualHint
{
	TRndColor m_colTint;
	TRndColor m_colAdd;
	bool m_bApplyAsAmbient;
	void Init(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient)
	{
		m_type = RND_VISUALHINT_TINT;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_colTint = TRndColorConvert(colTint.r, colTint.g, colTint.b, colTint.a);
		m_colTint.a *= opacity;
		m_colAdd = TRndColorConvert(colAdd.r, colAdd.g, colAdd.b, colAdd.a);
		m_colAdd.a *= opacity;
		m_bApplyAsAmbient = bApplyAsAmbient;
	}
	TRndVisualHint_Tint(const float opacity, const TRGB& colTint, const TRGB& colAdd, const bool bApplyAsAmbient);
	TRndVisualHint_Tint(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient) { Init(opacity, colTint, colAdd, bApplyAsAmbient); }
	TRndVisualHint_Tint();
	virtual ~TRndVisualHint_Tint() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
};

#endif
