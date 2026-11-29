#ifndef RNDVFXHEATHAZE_H
#define RNDVFXHEATHAZE_H

#include "RndVFXManager.h"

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
private:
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

#endif
