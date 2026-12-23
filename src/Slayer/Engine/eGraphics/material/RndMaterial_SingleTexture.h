#ifndef RNDMATERIAL_SINGLETEXTURE_H
#define RNDMATERIAL_SINGLETEXTURE_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// The simplest lit surface: one tinted texture with baked or ambient light and no dynamic lights.
struct TRndMaterial_SingleTexture : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_SingleTexture();
	virtual ~TRndMaterial_SingleTexture();
	TRndColor m_diffuseMultiplier;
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
inline unsigned int TRndMaterial_SingleTexture::GetVersion() { return 1; } // FUNCTION: SHH 0x110cff50

#endif
