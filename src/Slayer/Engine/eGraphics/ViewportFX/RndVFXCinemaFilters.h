#ifndef RNDVFXCINEMAFILTERS_H
#define RNDVFXCINEMAFILTERS_H

#include "RndVFXManager.h"
#include "../RndColor.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndTexture;
// template instance TResource<TRndTexture>: size 0x4; members +0x000 TResource_Base* m_pResBase
struct TRndVFXCinemaFilters : public TRndVFX
{
protected:
	virtual void PreRenderUpdateState();
private:
	bool m_enableTint;
	TRndColor m_tintColor; // check alignment
	float m_tintAmount;
	bool m_enableBrightness;
	float m_brightness;
	float m_contrast;
	bool m_enableToneMap;
	float m_toneMappingDarkThreshold;
	float m_toneMappingBrightThreshold;
	float m_toneMappingDarkThresholdClamp;
	float m_toneMappingBrightThresholdClamp;
	float m_toneMappingDampeningFactor;
	bool m_enableBloom;
	unsigned int m_bloomBand1ID;
	float m_bloomBand1Intensity;
	unsigned int m_bloomBand2ID;
	float m_bloomBand2Intensity;
	float m_bloomLuminanceThreshold;
	bool m_enableDepthOfField;
	float m_DOFNearPlane;
	float m_DOFFarPlane;
	bool m_enableGrain;
	char m_pFilmGrainNoiseTextureName[256];
	TResource<TRndTexture> m_pFilmGrainNoiseTexture;
	float m_grainIntensity;
	float m_grainWidthScale;
	float m_grainHeightScale;
	float m_grainTimer;
	float m_grainFrameTime;
	unsigned int m_filmGrainPass;
	void ApplyMotionBlur();
	void SetMasterActve();
public:
	static void PreAllocateTextures();
	void CalculateBloomTexturesAndCombine();
	void CalculateAverageLuminanceTexture();
	TRndVFXCinemaFilters();
	virtual ~TRndVFXCinemaFilters() {}
	static void Init();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void Render();
	virtual void Release();
	void SetActiveTint(bool bEnable);
	void SetTintColor(float r, float g, float b);
	void SetTintAmount(float amount);
	void SetActiveBrightness(bool bEnable);
	void SetBrightness(float brightness);
	void SetContrast(float contrast);
	void SetActiveToneMap(bool bEnable);
	void SetToneMappingDarkThreshold(float dark, float clamp);
	void SetToneMappingBrightThreshold(float bright, float clamp);
	void SetToneMappingDampening(float dampeningFactor);
	void SetActiveBloom(bool bEnable);
	void SetBloomBand1(unsigned int id, float intensity);
	void SetBloomBand2(unsigned int id, float intensity);
	void SetBloomLuminanceThreshold(float luminanceThreshold);
	void SetActiveDepthOfField(bool bEnable);
	void SetDOFNearFarPlane(float nearPlane, float farPlane);
	void SetActiveGrain(bool bEnable);
	void SetFilmGrainParams(TResource<TRndTexture>& noiseTexture, float intensity, float xScale, float yScale, float frameRate);
};

inline void TRndVFXCinemaFilters::SetActiveBrightness(bool bEnable)
{
	m_enableBrightness = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetBrightness(float brightness)
{
	m_brightness = brightness;
}

inline void TRndVFXCinemaFilters::SetContrast(float contrast)
{
	m_contrast = contrast;
}

inline void TRndVFXCinemaFilters::SetMasterActve() // FUNCTION: SHH 0x10363760
{
	SetActive(m_enableTint || m_enableBrightness || m_enableToneMap || m_enableBloom || m_enableDepthOfField || m_enableGrain);
}

inline void TRndVFXCinemaFilters::SetActiveDepthOfField(bool bEnable)
{
	m_enableDepthOfField = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetDOFNearFarPlane(float nearPlane, float farPlane)
{
	m_DOFNearPlane = nearPlane;
	m_DOFFarPlane = farPlane;
}

inline void TRndVFXCinemaFilters::SetActiveGrain(bool bEnable)
{
	m_enableGrain = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetActiveTint(bool bEnable)
{
	m_enableTint = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetTintAmount(float amount)
{
	m_tintAmount = amount;
}

inline void TRndVFXCinemaFilters::SetTintColor(float r, float g, float b)
{
	m_tintColor.r = r;
	m_tintColor.g = g;
	m_tintColor.b = b;
}

inline void TRndVFXCinemaFilters::SetActiveToneMap(bool bEnable)
{
	m_enableToneMap = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetToneMappingDarkThreshold(float dark, float clamp)
{
	m_toneMappingDarkThreshold = dark;
	m_toneMappingDarkThresholdClamp = clamp;
}

inline void TRndVFXCinemaFilters::SetToneMappingBrightThreshold(float bright, float clamp)
{
	m_toneMappingBrightThreshold = bright;
	m_toneMappingBrightThresholdClamp = clamp;
}

inline void TRndVFXCinemaFilters::SetToneMappingDampening(float dampeningFactor)
{
	m_toneMappingDampeningFactor = dampeningFactor;
}

inline void TRndVFXCinemaFilters::SetActiveBloom(bool bEnable)
{
	m_enableBloom = bEnable;
	SetMasterActve();
}

inline void TRndVFXCinemaFilters::SetBloomBand1(unsigned int id, float intensity)
{
	m_bloomBand1ID = id;
	m_bloomBand1Intensity = intensity;
}

inline void TRndVFXCinemaFilters::SetBloomBand2(unsigned int id, float intensity)
{
	m_bloomBand2ID = id;
	m_bloomBand2Intensity = intensity;
}

inline void TRndVFXCinemaFilters::SetBloomLuminanceThreshold(float luminanceThreshold)
{
	m_bloomLuminanceThreshold = luminanceThreshold;
}

#endif
