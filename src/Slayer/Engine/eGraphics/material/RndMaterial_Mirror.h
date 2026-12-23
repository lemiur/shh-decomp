#ifndef RNDMATERIAL_MIRROR_H
#define RNDMATERIAL_MIRROR_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Shows a planar reflection that a normal map can distort; it takes no light of its own.
struct TRndMaterial_Mirror : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_Mirror();
	virtual ~TRndMaterial_Mirror();
	TRndColor m_diffuseMultiplier;
	float m_normalMapScale;
	float m_contrastPower;
	float m_contrastScale;
	float m_contrastFresnel;
	float m_blurScale;
	float m_blurFresnel;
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
inline unsigned int TRndMaterial_Mirror::GetVersion() { return 1; } // FUNCTION: SHH 0x110b8940

#endif
