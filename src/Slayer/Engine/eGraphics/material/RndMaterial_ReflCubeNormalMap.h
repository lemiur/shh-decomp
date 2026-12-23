#ifndef RNDMATERIAL_REFLCUBENORMALMAP_H
#define RNDMATERIAL_REFLCUBENORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// A normal-mapped surface that also reflects its surroundings from a cube map.
struct TRndMaterial_ReflCubeNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_ReflCubeNormalMap();
	virtual ~TRndMaterial_ReflCubeNormalMap();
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








// Returns 2, the version number of this material class. Version 2 added the dynamic cube map setting.
inline unsigned int TRndMaterial_ReflCubeNormalMap::GetVersion() { return 2; } // FUNCTION: SHH 0x110c9ff0

#endif
