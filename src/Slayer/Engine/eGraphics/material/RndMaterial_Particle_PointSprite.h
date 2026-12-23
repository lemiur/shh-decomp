#ifndef RNDMATERIAL_PARTICLE_POINTSPRITE_H
#define RNDMATERIAL_PARTICLE_POINTSPRITE_H

#include "Material/RndMaterial.h"
#include "RndMaterial_Particle.h"
// Material for particles drawn as single points that the graphics card expands into textured squares.
struct TRndMaterial_Particle_PointSprite : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, unsigned int& pixLightingMode, unsigned int& vtxLightingMode);
public:
	TRndParticleShaderCase m_shaderMode;
	TRndMaterial_Particle_PointSprite();
	virtual ~TRndMaterial_Particle_PointSprite();
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	void SetShaders(unsigned int bIsLit);
	virtual unsigned int GetVersion();
};












// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_Particle_PointSprite::GetVersion() { return 1; } // FUNCTION: SHH 0x110c7700

#endif
