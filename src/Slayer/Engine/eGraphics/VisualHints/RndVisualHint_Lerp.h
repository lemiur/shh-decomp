#ifndef RNDVISUALHINT_LERP_H
#define RNDVISUALHINT_LERP_H
#include "VisualHints/RndVisualHint.h"
#include "System/RndMemory.h"
#include "Geometry/rndRenderable.h"
struct TRndVisualHint_Lerp : public TRndVisualHint
{
RND_PRIVATE:
	float m_percentile;
	void Init(float percentile)
	{
		m_type = RND_VISUALHINT_LERP;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_percentile = percentile;
	}
public:
	TRndVisualHint_Lerp(const float percentile) { Init(percentile); }
	TRndVisualHint_Lerp(TRndVisualHint_Lerp* in) { Init(in->m_percentile); }
	virtual ~TRndVisualHint_Lerp() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
RND_PROTECTED:
	virtual TRndVisualHint* Duplicate() // FUNCTION: SHH 0x102acba0
	{
		TRndVisualHint_Lerp* pHint = new TRndVisualHint_Lerp(this);
		return pHint;
	}
};
// For one frame, sets the blend of all lerp materials of the object, or of pMaterial only if it is given.
inline void TRndRenderable::VisualHint_Lerp(const float percentile, const TResource<TRndMaterial>& pMaterial) // FUNCTION: SHH 0x102acad0
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_Lerp(percentile));
}

#endif
