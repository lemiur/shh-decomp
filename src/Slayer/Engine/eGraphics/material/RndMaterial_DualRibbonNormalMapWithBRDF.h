#ifndef RNDMATERIAL_DUALRIBBONNORMALMAPWITHBRDF_H
#define RNDMATERIAL_DUALRIBBONNORMALMAPWITHBRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Two BRDF-lit, normal-mapped layers that blend into each other across a strip, plus two ribbon textures.
struct TRndMaterial_DualRibbonNormalMapWithBRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DualRibbonNormalMapWithBRDF();
	virtual ~TRndMaterial_DualRibbonNormalMapWithBRDF();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[1];
	float m_normalMapScale[2];
	float m_parallaxScale[1];
	float m_texLerpScales[1];
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};








// Returns the version of the dual ribbon material class, 1.
inline unsigned int TRndMaterial_DualRibbonNormalMapWithBRDF::GetVersion() { return 1; } // FUNCTION: SHH 0x1108b0f0

#endif
