#ifndef RNDMATERIAL_DISPLACEDNORMALMAP_H
#define RNDMATERIAL_DISPLACEDNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// How a displaced material is drawn when its blend amount is at the start or at the end.
enum TRndLerpTransparencyType
{
	RND_LERPTRANSPARENCY_OPAQUE = 0,
	RND_LERPTRANSPARENCY_OPAQUEWITHALPHATEST = 1,
	RND_LERPTRANSPARENCY_PARTIALLYTRANSPARENT = 2,
	RND_LERPTRANSPARENCY_INVISIBLE = 3,
	RND_LERPTRANSPARENCY_NUMTYPES = 4,
	RND_LERPTRANSPARENCY_INVALID = 5,
};

struct TRndVisualHint;
// Normal-mapped material whose texture coordinates are moved by an animated displacement map.
struct TRndMaterial_DisplacedNormalMap : public TRndMaterial
{
private:
	void ProcessLerpVisualHint(TRndVisualHint* pHint, int& frameNumber, float& percentile);
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
	void ProcessVisualHintsShadowPass(TRndRenderable* pRenderable);
public:
	TRndMaterial_DisplacedNormalMap();
	virtual ~TRndMaterial_DisplacedNormalMap();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_specularPower;
	float m_ambientOcclusionRange;
	TRndLerpTransparencyType m_startTransparency;
	TRndLerpTransparencyType m_endTransparency;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual bool PreProcessVisualHints(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};
// Returns the version of the displaced material class; 2 added the transparency modes.
inline unsigned int TRndMaterial_DisplacedNormalMap::GetVersion() { return 2; } // FUNCTION: SHH 0x11084210

#endif
