#ifndef RNDMATERIAL_LERPMASKNORMALMAPWITHBRDF_H
#define RNDMATERIAL_LERPMASKNORMALMAPWITHBRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"

struct TRndMaterial_LerpMaskNormalMapWithBRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_LerpMaskNormalMapWithBRDF();
	virtual ~TRndMaterial_LerpMaskNormalMapWithBRDF();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[2];
	float m_normalMapScale[2];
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









inline unsigned int TRndMaterial_LerpMaskNormalMapWithBRDF::GetVersion() { return 2; } // FUNCTION: SHH 0x110a9a90

#endif
