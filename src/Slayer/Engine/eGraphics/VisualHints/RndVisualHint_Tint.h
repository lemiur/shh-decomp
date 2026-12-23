#ifndef RNDVISUALHINT_TINT_H
#define RNDVISUALHINT_TINT_H

#include "VisualHints/RndVisualHint.h"
#include "../RndColor.h"
#include "System/RndMemory.h"
#include "../../../Standard/StdColor.h"

struct TRGBA;
struct TRGB;

// A per-renderable colour tint: multiplied into the final colour, or into the ambient term.
struct TRndVisualHint_Tint : public TRndVisualHint
{
RND_PRIVATE:
	TRndColor m_colTint;
	TRndColor m_colAdd;
	bool m_bApplyAsAmbient;
	void Init(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient)
	{
		m_type = RND_VISUALHINT_TINT;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_colTint = TRndColorConvert(colTint);
		m_colTint.a *= opacity;
		m_colAdd = TRndColorConvert(colAdd);
		m_colAdd.a *= opacity;
		m_bApplyAsAmbient = bApplyAsAmbient;
	}
public:
	TRndVisualHint_Tint(const float opacity, const TRGB& colTint, const TRGB& colAdd, const bool bApplyAsAmbient) { Init(opacity, TRGBA(1.0f, colTint.r, colTint.g, colTint.b), TRGBA(0.0f, colAdd.r, colAdd.g, colAdd.b), bApplyAsAmbient); }
	TRndVisualHint_Tint(const float opacity, const TRGBA& colTint, const TRGBA& colAdd, const bool bApplyAsAmbient) { Init(opacity, colTint, colAdd, bApplyAsAmbient); }
	TRndVisualHint_Tint();
	virtual ~TRndVisualHint_Tint() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
};

#endif
