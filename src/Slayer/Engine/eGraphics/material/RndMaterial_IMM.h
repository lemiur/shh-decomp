#ifndef RNDMATERIAL_IMM_H
#define RNDMATERIAL_IMM_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Unlit material for geometry that is built on the fly: vertex colors with an optional texture.
struct TRndMaterial_IMM : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_IMM();
	virtual ~TRndMaterial_IMM();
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








// Returns the version of the immediate-mode material class, 1.
inline unsigned int TRndMaterial_IMM::GetVersion() { return 1; } // FUNCTION: SHH 0x1109e9f0

extern unsigned int refCount;
extern TRndPShader* pPShaderTextured;
extern TRndPShader* pPShaderUntextured;

#endif
