#ifndef RNDMATERIAL_GROUNDFOG_H
#define RNDMATERIAL_GROUNDFOG_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Fog surface that gets denser with the depth of the scene behind it and can have one hole cut into it.
struct TRndMaterial_GroundFog : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_GroundFog();
	virtual ~TRndMaterial_GroundFog();
	TRndColor m_diffuseMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_maxViewDistance;
	float m_maxFogAlpha;
	float m_edgeSofteningThreshold;
	float m_x;
	float m_y;
	float m_size;
	float m_rotation;
	float m_heightFieldDepthScale;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};






// Returns the version of the ground fog material class, 1.
inline unsigned int TRndMaterial_GroundFog::GetVersion() { return 1; } // FUNCTION: SHH 0x1109cc20

#endif
