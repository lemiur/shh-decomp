#include "RenderAPI.h"
#include "rndWeatherFog.h"
static const float s_fogTurbulanceMagnitude[] = { 200.0f, 200.0f, 200.0f, 200.0f };
static const float s_octaveBlendWeightBases[] = { 0.2f, 0.5f, 0.3f, 0.8f };
static const float s_octaveBlendWeightMagnitudes[] = { 0.1f, 0.1f, 0.1f, 0.1f };
// Retail reserves these; nothing uses them on PC. Names and types: Xbox 360 debug build.
static unsigned int gs_fogReferenceCount = 0;
static TRndTexture* gs_pFogRenderTarget = 0;
static TRndPShader* gs_pFullResolutionPixelShader = 0;
static TRndPShader* gs_pQtrResolutionFogPixelShader = 0;
static TRndPShader* gs_pApplyCompositePixelShader = 0;













































// Default settings of the fog: a pale, warm color that reaches full density far from the camera, drifts at 80
// units per second and gets thinner with height. They have no visible effect, because this type of fog is never
// drawn.
TRndWeatherFog::Settings::Settings() // FUNCTION: SHH 0x1117cf70
{
	m_Color = TRndColorConvert(0.9f, 0.85f, 0.75f, 1.0f);
	m_WorldSpaceScrollSpeed.Set(80.0f, 0.0f, 0.0f);
	m_DepthNear = 0.0f;
	m_DepthNearRange = 500.0f;
	m_DepthNearMaxDensity = 0.0f;
	m_DepthFar = 2500.0f;
	m_DepthFarRange = 500.0f;
	m_DepthFarMinDensity = 1.0f;
	m_Power = 1.9f;
	m_Fade = 1.0f;
	m_BlurAmount = 0.15f;
	m_EdgeDepthThreshold = 64.0f;
	m_WorldToUVWScale.Set(3000.0f, 3000.0f, 3000.0f);
	m_OctaveBlendWeightsSpeed = 0.05f;
	m_HeightLowerBound = 0.0f;
	m_HeightLowerDensity = 1.0f;
	m_HeightUpperBound = 150.0f;
	m_HeightUpperDensity = 0.6f;

	// The original keeps the initial magnitude scale after selecting the default table.
	float initialTurbulenceMagnitudeScale = 0.15f;
	static const float s_turbulanceSpeed[] = { 0.2f, -0.1f, 0.15f, -0.2f };
	for (unsigned int i = 0; i < 4; ++i)
	{
		m_TurbulanceSpeed[i] = s_turbulanceSpeed[i];
		m_TurbulanceMagnitude[i] = s_fogTurbulanceMagnitude[i];
	}
	for (unsigned int i = 0; i < 4; ++i)
	{
		m_OctaveBlendWeightBases[i] = s_octaveBlendWeightBases[i];
		m_OctaveBlendWeightMagnitudes[i] = s_octaveBlendWeightMagnitudes[i];
	}







































}









// Starts disabled, with no fog texture and all drift and turbulence at zero.
TRndWeatherFog::TRndWeatherFog() : m_Enabled(false) // FUNCTION: SHH 0x1117d220
{
	m_VolumeTexture = 0;
	m_WorldSpaceScroll.Zero();
	m_OctaveBlendWeightsPhase = 0.0f;
	for (unsigned int i = 0; i < 4; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
			m_Turbulance[i][j] = 0.0f;
	}
	for (unsigned int k = 0; k < 4; ++k)
	{
		m_OctaveBlendWeights[k] = 0.0f;
		m_TurbulencePhase[k] = 0.0f;
	}
}


// Has nothing to free, as Release() is empty.
TRndWeatherFog::~TRndWeatherFog() // FUNCTION: SHH 0x1117d340
{
	Release();
}







































// Does nothing: this type of fog is not drawn in this version, so it needs no setup.
void TRndWeatherFog::Initialise() // FUNCTION: SHH 0x1117d360
{




















}

// Does nothing: no fog shaders are loaded.
void TRndWeatherFog::LoadShaders() // FUNCTION: SHH 0x1117d370
{














}

// Does nothing, because LoadShaders() loads nothing.
void TRndWeatherFog::UnloadShaders() // FUNCTION: SHH 0x1117d380
{

















}

// Does nothing: there are no fog resources to load ahead of time.
void TRndWeatherFog::PreCache() // FUNCTION: SHH 0x1117d390
{









}

// Does nothing: the fog holds no resources.
void TRndWeatherFog::Release() // FUNCTION: SHH 0x1117d3a0
{


















}


// Always returns true without moving the fog.
bool TRndWeatherFog::Tick(const TMatrix4& cameraMatrix, float elapsedTime, const bool bPausedRender) // FUNCTION: SHH 0x1117d3b0
{
	return true;
































}


// Does nothing: there is no fog shader to pass settings to.
void TRndWeatherFog::SetupShaderConstants(TRndTexture* pRenderTarget) // FUNCTION: SHH 0x1117d3c0
{
















































































































}


// Draws nothing and always returns true.
bool TRndWeatherFog::Render(TRndCamera* camera) // FUNCTION: SHH 0x1117d3d0
{
	return true;



























}


// Does nothing: the fog is not drawn to a texture.
void TRndWeatherFog::RenderFogToRenderTarget(TRndCamera* camera) // FUNCTION: SHH 0x1117d3e0
{








































}


// Does nothing: the fog is not drawn over the picture.
void TRndWeatherFog::RenderFogToFrameBuffer(TRndCamera* camera, bool bFullResolutionFog) // FUNCTION: SHH 0x1117d3f0
{










































}
