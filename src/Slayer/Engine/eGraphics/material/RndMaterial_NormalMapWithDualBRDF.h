#ifndef RNDMATERIAL_NORMALMAPWITHDUALBRDF_H
#define RNDMATERIAL_NORMALMAPWITHDUALBRDF_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// A normal-mapped surface that blends two BRDF texture pairs per pixel, as painted in a blend map.
struct TRndMaterial_NormalMapWithDualBRDF : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_NormalMapWithDualBRDF();
	virtual ~TRndMaterial_NormalMapWithDualBRDF();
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
inline unsigned int TRndMaterial_NormalMapWithDualBRDF::GetVersion() { return 1; } // FUNCTION: SHH 0x110c1e30

#endif
