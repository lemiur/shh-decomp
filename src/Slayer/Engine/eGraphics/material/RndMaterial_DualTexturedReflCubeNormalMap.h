#ifndef RNDMATERIAL_DUALTEXTUREDREFLCUBENORMALMAP_H
#define RNDMATERIAL_DUALTEXTUREDREFLCUBENORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"

struct TRndMaterial_DualTexturedReflCubeNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DualTexturedReflCubeNormalMap();
	virtual ~TRndMaterial_DualTexturedReflCubeNormalMap();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	TRndColor m_cubeMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_specularPower;
	bool m_bUseDynamicCubemaps;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};









inline unsigned int TRndMaterial_DualTexturedReflCubeNormalMap::GetVersion() { return 2; } // FUNCTION: SHH 0x11094470

#endif
