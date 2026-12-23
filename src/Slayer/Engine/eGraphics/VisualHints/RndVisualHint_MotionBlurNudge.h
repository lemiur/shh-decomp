#ifndef RNDVISUALHINT_MOTIONBLURNUDGE_H
#define RNDVISUALHINT_MOTIONBLURNUDGE_H

#include "VisualHints/RndVisualHint.h"
#include "System/RndMemory.h"
#include "Geometry/rndRenderable.h"
#include "../../../Standard/StdMathVector.h"
// Temporary hint with an extra motion blur offset; no material reads it, so it has no effect.
struct TRndVisualHint_MotionBlurNudge : public TRndVisualHint
{
RND_PRIVATE:
	TVector m_nudge;
	void Init(const TVector& nudge)
	{
		m_type = RND_VISUALHINT_MOTIONBLURNUDGE;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_nudge = nudge;
	}
public:
	TRndVisualHint_MotionBlurNudge(const TVector& nudge) { Init(nudge); }
	TRndVisualHint_MotionBlurNudge(TRndVisualHint_MotionBlurNudge* in) { Init(in->m_nudge); }
	virtual ~TRndVisualHint_MotionBlurNudge() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {}
RND_PROTECTED:
	virtual TRndVisualHint_MotionBlurNudge* Duplicate() // FUNCTION: SHH 0x10de3740
	{
		TRndVisualHint_MotionBlurNudge* pHint = new TRndVisualHint_MotionBlurNudge(this);
		return pHint;
	}
};
// Adds a motion blur offset to the material for one frame; it has no effect, as no material reads the hint.
inline void TRndRenderable::VisualHint_MotionBlurNudge(const TVector& nudge, const TResource<TRndMaterial>& pMaterial) // FUNCTION: SHH 0x10de3660
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_MotionBlurNudge(nudge));
}

#endif
