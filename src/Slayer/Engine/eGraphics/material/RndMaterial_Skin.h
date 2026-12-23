#ifndef RNDMATERIAL_SKIN_H
#define RNDMATERIAL_SKIN_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Skin: a normal-mapped surface with light around its edges and light that shines through from behind.
struct TRndMaterial_Skin : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_Skin();
	virtual ~TRndMaterial_Skin();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_specularPower;
	float m_rimLightingWidth;
	float m_rimLightingWraparound;
	TRndColor m_rimLightingMultiplier;
	float m_subsurfaceLightingWidth;
	TRndColor m_subsurfaceLightingMultiplier;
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
inline unsigned int TRndMaterial_Skin::GetVersion() { return 1; } // FUNCTION: SHH 0x110d3210

#endif
