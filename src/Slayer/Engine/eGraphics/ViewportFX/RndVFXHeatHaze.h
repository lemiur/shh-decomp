#ifndef RNDVFXHEATHAZE_H
#define RNDVFXHEATHAZE_H

#include "RndVFXManager.h"
#include "../RndAccess.h"
struct TRndVFXHeatHaze : public TRndVFX
{
protected:
	virtual void PreRenderUpdateState();
public:
	TRndVFXHeatHaze();
	virtual ~TRndVFXHeatHaze();
	static void PreCacheResources();
	void Initialize();
	void AnimatePerlinParameters(float elapsedTime);
	virtual void Release();
	virtual void Render();
	void SetDistanceFalloffExponent(float distanceFalloffExponent);
	void SetPixelDistortionRange(float pixelDistortionRange);
	void SetSpeedMultiplier(float speedMultiplier);
	void SetPerinUVScale(float perlinUVScale);
	void SetSkyboxBlendFactor(float skyboxBlendFactor);
	static void LoadShaders();
	static void UnloadShaders();
RND_PRIVATE:
	static const int HEATHAZE_NUMBEROFPERLINOCTAVES = 4;
	float m_TurbulanceSpeed[4];
	float m_TurbulencePhase[4];
	float m_Turbulance[4][2];
	float m_distanceFalloffExponent;
	float m_pixelDistortionRange;
	float m_speedMultiplier;
	float m_OctaveBlendWeightBases[4];
	float m_OctaveBlendWeights[4];
	float m_PerlinUVScale;
	float m_skyboxBlendFactor;
};

inline void TRndVFXHeatHaze::SetDistanceFalloffExponent(float distanceFalloffExponent)
{
	m_distanceFalloffExponent = distanceFalloffExponent;
}

inline void TRndVFXHeatHaze::SetPixelDistortionRange(float pixelDistortionRange)
{
	m_pixelDistortionRange = pixelDistortionRange;
}

inline void TRndVFXHeatHaze::SetSpeedMultiplier(float speedMultiplier)
{
	m_speedMultiplier = speedMultiplier;
}

inline void TRndVFXHeatHaze::SetPerinUVScale(float perlinUVScale)
{
	m_PerlinUVScale = perlinUVScale;
}

inline void TRndVFXHeatHaze::SetSkyboxBlendFactor(float skyboxBlendFactor)
{
	m_skyboxBlendFactor = skyboxBlendFactor;
}

#endif
