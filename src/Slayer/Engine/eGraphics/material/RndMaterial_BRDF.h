#ifndef RNDMATERIAL_BRDF_H
#define RNDMATERIAL_BRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Material without a normal map whose diffuse and specular light come from two BRDF lookup textures.
struct TRndMaterial_BRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_BRDF();
	virtual ~TRndMaterial_BRDF();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_parallaxScale;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};








// Returns the version of the BRDF material class, 1.
inline unsigned int TRndMaterial_BRDF::GetVersion() { return 1; } // FUNCTION: SHH 0x1107ff20

#endif
