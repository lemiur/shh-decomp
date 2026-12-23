#ifndef RNDMATERIAL_NORMALMAPWITHBRDF_H
#define RNDMATERIAL_NORMALMAPWITHBRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// A normal-mapped surface that looks up its diffuse and specular light response in two BRDF textures.
struct TRndMaterial_NormalMapWithBRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_NormalMapWithBRDF();
	virtual ~TRndMaterial_NormalMapWithBRDF();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMapScale;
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








// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_NormalMapWithBRDF::GetVersion() { return 1; } // FUNCTION: SHH 0x110bec30

#endif
