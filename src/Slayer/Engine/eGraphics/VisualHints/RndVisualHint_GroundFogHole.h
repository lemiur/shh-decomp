#ifndef RNDVISUALHINT_GROUNDFOGHOLE_H
#define RNDVISUALHINT_GROUNDFOGHOLE_H
#include "VisualHints/RndVisualHint.h"
#include "System/RndMemory.h"
#include "Geometry/rndRenderable.h"
struct TRndVisualHint_GroundFogHole : public TRndVisualHint
{
RND_PRIVATE:
	float x;
	float y;
	float size;
	float rotation;
	float heightFieldDepthScale;
public:
	void Init(float inX, float inY, float inSize, float inRotation, float inHeightFieldDepthScale)
	{
		m_type = RND_VISUALHINT_GROUND_FOG_HOLE;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		x = inX;
		y = inY;
		size = inSize;
		rotation = inRotation;
		heightFieldDepthScale = inHeightFieldDepthScale;
	}
	TRndVisualHint_GroundFogHole(TRndVisualHint_GroundFogHole* in) { Init(in->x, in->y, in->size, in->rotation, in->heightFieldDepthScale); } // FUNCTION: SHH 0x1029e810
	TRndVisualHint_GroundFogHole(float inX, float inY, float inSize, float inRotation, float inHeightFieldDepthScale) { Init(inX, inY, inSize, inRotation, inHeightFieldDepthScale); }
	virtual ~TRndVisualHint_GroundFogHole() {}
	static void* operator new(unsigned int size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void* ptr) {} // FUNCTION: SHH 0x1029e920
RND_PROTECTED:
	virtual TRndVisualHint* Duplicate() // FUNCTION: SHH 0x1029e770
	{
		TRndVisualHint_GroundFogHole* pHint = new TRndVisualHint_GroundFogHole(this);
		return pHint;
	}
};
// Opens a hole in the ground fog at world x and z (passed as y); it stays until the next call replaces it.
inline void TRndRenderable::VisualHint_GroundFogHole(float x, float y, float size, float rotation, float heightFieldDepthScale, const TResource<TRndMaterial>& pMaterial) // FUNCTION: SHH 0x1029e660
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_GroundFogHole(x, y, size, rotation, heightFieldDepthScale));
}

#endif
