#ifndef RNDWEATHERFOG_H
#define RNDWEATHERFOG_H

#include "../RndColor.h"
#include "../../../Standard/StdMathVector.h"

struct TMatrix4;
struct TRndCamera;
struct TRndTexture;
struct TRndWeatherFog
{
	TRndWeatherFog();
	~TRndWeatherFog();
	void Initialise();
	void Release();
	void PreCache();
	static void LoadShaders();
	static void UnloadShaders();
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime, const bool bPausedRender);
	bool GetEnabled() const;
	void SetEnabled(bool enabled);
	struct Settings
	{
		Settings();
		float m_TurbulanceSpeed[4];
		float m_TurbulanceMagnitude[4];
		TRndColor m_Color; // check alignment
		TVector m_WorldSpaceScrollSpeed; // check alignment
		float m_DepthNear;
		float m_DepthNearRange;
		float m_DepthNearMaxDensity;
		float m_DepthFar;
		float m_DepthFarRange;
		float m_DepthFarMinDensity;
		float m_Power;
		float m_Fade;
		float m_BlurAmount;
		float m_EdgeDepthThreshold;
		TVector m_WorldToUVWScale; // check alignment
		float m_OctaveBlendWeightBases[4];
		float m_OctaveBlendWeightMagnitudes[4];
		float m_OctaveBlendWeightsSpeed;
		float m_HeightLowerBound;
		float m_HeightLowerDensity;
		float m_HeightUpperBound;
		float m_HeightUpperDensity;
	};
	void ReplaceSettings(const TRndWeatherFog::Settings& newSettings);
public:
	bool Render(TRndCamera* camera);
	void RenderFogToRenderTarget(TRndCamera* camera);
	void RenderFogToFrameBuffer(TRndCamera* camera, bool bFullResolutionFog);
	void SetupShaderConstants(TRndTexture* pRenderTarget);
private:
	bool m_Enabled;
	TRndWeatherFog::Settings m_CurrentSettings; // check alignment
	TRndTexture* m_VolumeTexture;
	float m_TurbulencePhase[4];
	TVector m_WorldSpaceScroll; // check alignment
	float m_Turbulance[4][4];
	float m_OctaveBlendWeights[4];
	float m_OctaveBlendWeightsPhase;
};

inline bool TRndWeatherFog::GetEnabled() const
{
	return m_Enabled;
}


inline void TRndWeatherFog::SetEnabled(bool enabled)
{
	m_Enabled = enabled;
}

inline void TRndWeatherFog::ReplaceSettings(const TRndWeatherFog::Settings& newSettings)
{
	m_CurrentSettings = newSettings;
}
#endif
