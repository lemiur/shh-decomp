#ifndef RNDMATERIAL_DYNAMICWATER_H
#define RNDMATERIAL_DYNAMICWATER_H

#include "Material/RndMaterial.h"
#include "../RndColor.h"
// Water surface that is moved by a simulation texture and shows ripples, refraction and reflections.
struct TRndMaterial_DynamicWater : public TRndMaterial
{
	static const int DampeningTextureSlotIndex;
	static const int SimulationPixelTextureSlotIndex;
	static const int SimulationVertexTextureSlotIndex;
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndMaterial_DynamicWater();
	virtual ~TRndMaterial_DynamicWater();
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_specularPower;
	float m_vertexDisplacement;
	float m_vertexDisplacementScale;
	float m_refractionDisplacement;
	TRndColor m_FoamColor;
	float m_FoamMagnitude;
	float m_FoamScale[2];
	float m_NormalScale[2];
	float m_Normal2Scale[2];
	float m_FoamScrollSpeed[2];
	float m_NormalScrollSpeed[2];
	float m_Normal2ScrollSpeed[2];
	float m_FoamAttenuationMinMax[2];
	float m_NormalAttenuationMinMax[2];
	float m_FoamDisplacement;
	float m_NormalDisplacement;
	float m_ContrastPower;
	float m_ContrastScale;
	float m_ReflectionFresnelPower;
	float m_PlanarReflectionBlurPower;
	float m_PlanarReflectionBlurScale;
	float m_PlanarReflectionDisplacementScale;
	bool m_UsePlanarReflection;
	TResource<TRndTexture> m_DefaultSimTexture;
	TResource<TRndTexture> m_DefaultReflectionTexture;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
};





















// Returns the version of the water material class; 5 added the second ripple map.
inline unsigned int TRndMaterial_DynamicWater::GetVersion() { return 5; } // FUNCTION: SHH 0x11098ce0

#endif
