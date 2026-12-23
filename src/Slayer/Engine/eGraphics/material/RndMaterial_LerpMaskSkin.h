#ifndef RNDMATERIAL_LERPMASKSKIN_H
#define RNDMATERIAL_LERPMASKSKIN_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Skin that light shines through: two layers blended by a mask, bruised where it is just above one half.
struct TRndMaterial_LerpMaskSkin : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
	void ProcessVisualHintsShadowPass(TRndRenderable* pRenderable);
public:
	TRndMaterial_LerpMaskSkin();
	virtual ~TRndMaterial_LerpMaskSkin();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[2];
	float m_normalMapScale[2];
	float m_parallaxScale[2];
	TRndColor m_textureReadMask;
	bool m_textureReadMaskWasHinted;
	TRndColor m_bruiseColor;
	float m_specularPower[2];
	TRndColor m_subsurfaceColor[2];
	float m_subsurfaceWidth[2];
	float m_rimPower[2];
	float m_rimMagnitude[2];
	float m_subsurfacePowers[2];
	TRndColor m_transmissionColor[2];
	TRndColor m_rimColor[2];
	float m_shadowBiasFade[2];
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	static const int MaskTextureIndex = 8;
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};











// Returns the version of the skin material class; 2 added the rim colors and 3 the shadow bias and fade.
inline unsigned int TRndMaterial_LerpMaskSkin::GetVersion() { return 3; } // FUNCTION: SHH 0x110ae8b0

#endif
