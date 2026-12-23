#ifndef RNDMATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE_H
#define RNDMATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Normal-mapped material whose second diffuse texture is masked by its own alpha and by a blend texture.
struct TRndMaterial_DualTexturedNormalMapWithBlendTexture : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DualTexturedNormalMapWithBlendTexture();
	virtual ~TRndMaterial_DualTexturedNormalMapWithBlendTexture();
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








// Returns the version of the blend texture material class, 1.
inline unsigned int TRndMaterial_DualTexturedNormalMapWithBlendTexture::GetVersion() { return 1; } // FUNCTION: SHH 0x11091230

#endif
