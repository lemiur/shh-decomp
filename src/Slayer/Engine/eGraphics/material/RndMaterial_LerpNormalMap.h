#ifndef RNDMATERIAL_LERPNORMALMAP_H
#define RNDMATERIAL_LERPNORMALMAP_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Two normal-mapped layers that are blended evenly over the whole object, by an amount from a lerp hint.
struct TRndMaterial_LerpNormalMap : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_LerpNormalMap();
	virtual ~TRndMaterial_LerpNormalMap();
	TRndColor m_diffuseMultiplier[2];
	TRndColor m_specularMultiplier[2];
	float m_normalMapScale[2];
	float m_parallaxScale[2];
	float m_specularPower[2];
	float m_initialLerp;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};








// Returns the version of the lerped normal map material class, 1.
inline unsigned int TRndMaterial_LerpNormalMap::GetVersion() { return 1; } // FUNCTION: SHH 0x110b2380

#endif
