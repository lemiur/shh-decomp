#ifndef RNDMATERIAL_TRIPLETEXTUREDNORMALMAP_H
#define RNDMATERIAL_TRIPLETEXTUREDNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// A normal-mapped surface with three diffuse textures, each laid over the one before by its own alpha.
struct TRndMaterial_TripleTexturedNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_TripleTexturedNormalMap();
	virtual ~TRndMaterial_TripleTexturedNormalMap();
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
inline unsigned int TRndMaterial_TripleTexturedNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x110d9260

#endif
