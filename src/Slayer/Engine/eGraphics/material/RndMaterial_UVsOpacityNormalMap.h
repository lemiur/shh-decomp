#ifndef RNDMATERIAL_UVSOPACITYNORMALMAP_H
#define RNDMATERIAL_UVSOPACITYNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// A normal-mapped surface whose diffuse, specular and normal map each have their own UV coordinates.
struct TRndMaterial_UVsOpacityNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_UVsOpacityNormalMap();
	virtual ~TRndMaterial_UVsOpacityNormalMap();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_specularPower;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};








// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_UVsOpacityNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x110dc2b0

#endif
