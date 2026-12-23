#ifndef RNDMATERIAL_LERPMASKNORMALMAP_H
#define RNDMATERIAL_LERPMASKNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"

struct TRndVisualHint;
// Two normal-mapped layers blended by a mask; a lerp hint makes the second layer spread over the first.
struct TRndMaterial_LerpMaskNormalMap : public TRndMaterial
{
private:
	void ProcessLerpVisualHint(TRndVisualHint* pHint, float* lerpValues);
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
	void ProcessVisualHintsShadowPass(TRndRenderable* pRenderable);
public:
	TRndMaterial_LerpMaskNormalMap();
	virtual ~TRndMaterial_LerpMaskNormalMap();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[2];
	float m_normalMapScale[2];
	float m_parallaxScale[2];
	float m_specularPower[2];
	float m_lerpThresholdMinRange[2];
	float m_range;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	static const int MaskTextureIndex = 6;
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
	void SetLerpThreshold(float min, float range);
};














// Returns the version of the masked normal map material class, 1.
inline unsigned int TRndMaterial_LerpMaskNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x110a5d30

#endif
