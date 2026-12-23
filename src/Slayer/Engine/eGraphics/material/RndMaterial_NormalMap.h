#ifndef RNDMATERIAL_NORMALMAP_H
#define RNDMATERIAL_NORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// The standard lit surface: a diffuse, a specular and a normal map with an adjustable specular power.
struct TRndMaterial_NormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_NormalMap();
	virtual ~TRndMaterial_NormalMap();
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
inline unsigned int TRndMaterial_NormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x110bbbf0

#endif
