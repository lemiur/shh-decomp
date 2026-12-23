#ifndef RNDMATERIAL_DUALNORMALMAP_H
#define RNDMATERIAL_DUALNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Material that averages two normal maps, the second one on its own UV set, for example to add fine detail.
struct TRndMaterial_DualNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DualNormalMap();
	virtual ~TRndMaterial_DualNormalMap();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMap1Scale;
	float m_normalMap2Scale;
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








// Returns the version of the dual normal map material class, 1.
inline unsigned int TRndMaterial_DualNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x11087ba0

#endif
