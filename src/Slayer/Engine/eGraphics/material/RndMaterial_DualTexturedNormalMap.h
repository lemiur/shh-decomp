#ifndef RNDMATERIAL_DUALTEXTUREDNORMALMAP_H
#define RNDMATERIAL_DUALTEXTUREDNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Normal-mapped material with a second diffuse texture that covers the first one according to its alpha.
struct TRndMaterial_DualTexturedNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DualTexturedNormalMap();
	virtual ~TRndMaterial_DualTexturedNormalMap();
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








// Returns the version of the dual-textured material class, 1.
inline unsigned int TRndMaterial_DualTexturedNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x1108e140

#endif
