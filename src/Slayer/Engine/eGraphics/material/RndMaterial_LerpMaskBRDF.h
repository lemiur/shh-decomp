#ifndef RNDMATERIAL_LERPMASKBRDF_H
#define RNDMATERIAL_LERPMASKBRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Two layers without normal maps, each with its own BRDF lookup textures, blended by one channel of a mask.
struct TRndMaterial_LerpMaskBRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_LerpMaskBRDF();
	virtual ~TRndMaterial_LerpMaskBRDF();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[2];
	float m_parallaxScale[2];
	TRndColor m_textureReadMask;
	bool m_textureReadMaskWasHinted;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};








// Returns class version 1, although LoadFromArchive() also reads the mask channel of newer files.
inline unsigned int TRndMaterial_LerpMaskBRDF::GetVersion() { return 1; } // FUNCTION: SHH 0x110a2320

#endif
