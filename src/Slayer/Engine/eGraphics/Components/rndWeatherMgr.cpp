#include "RenderAPI.h"
#include "rndWeatherMgr.h"
#include "../../../Standard/StdMathMatrix.h"
#include "Scene/RndCamera.hpp"
#include "../particles/RndSimpleParticle.h"


// GLOBAL: SHH 0x11e8a998
TRndWeatherManager* g_pRndWeatherMgr;

















// Sets the default weather strength: at least 0.1, changing every 3 to 9 seconds. The maximum is not set here;
// it only gets a value with SetIntensity().
void TRndWeathrIntensityMgr::Init() // FUNCTION: SHH 0x1117d520
{
	m_intensityMin = 0.1f;
	m_changeTimeMin = 3.0f;
	m_changeTimeMax = 9.0f;
	m_timer = 0.0f;
	m_changeTime = 1.0f;
	m_intensityStart = 0.0f;
	m_intensityEnd = 0.0f;
	m_intensity = (m_intensityMin + 1.0) / 2.0;
	m_intensityScalar = 1.0f;
}




// Lets the weather get stronger and weaker over time, and returns its current strength. Each cycle starts at
// the minimum and moves to a random strength, so the strength drops suddenly when a new cycle begins.
float TRndWeathrIntensityMgr::Tick(const float elapseTime) // FUNCTION: SHH 0x1117d5d0
{
	m_timer -= elapseTime;
	if (m_timer < 0.0)
	{
		m_changeTime = TRndWeatherManager::RandInRange(m_changeTimeMin, m_changeTimeMax);
		m_timer = m_changeTime;
		m_intensityStart = m_intensityMin;
		m_intensityEnd = TRndWeatherManager::RandInRange(m_intensityMin, m_intensityMax);
		if (m_changeTime == 0.0)
		{
			m_changeTime = 1.0f;
		}
	}
	float t = m_timer / m_changeTime;
	m_intensity = m_intensityStart * t + m_intensityEnd * (1.0f - t);
	if (m_intensity > 1.0)
	{
		m_intensity = 1.0f;
	}
	if (m_intensity < 0.0)
	{
		m_intensity = 0.0f;
	}
	return m_intensity * m_intensityScalar;
}






// Clears the global pointer to the weather manager. The rain, snow and fog release themselves.
TRndWeatherManager::~TRndWeatherManager() // FUNCTION: SHH 0x1117d750
{
	g_pRndWeatherMgr = 0;
}





// Starts disabled and without wind, and makes itself the global weather manager.
TRndWeatherManager::TRndWeatherManager() // FUNCTION: SHH 0x1117d7f0
	: m_enable(false), m_elapsedTime(0.0f), m_intensity(1.0f),
	  m_vWind(0.0f, 0.0f, 0.0f), m_vWindSmooth(0.0f, 0.0f, 0.0f)
{
	g_pRndWeatherMgr = this;
}

// Sets up rain and snow and registers for updates and drawing. False if that was already done.
bool TRndWeatherManager::Init() // FUNCTION: SHH 0x1117d960
{
	if (m_enable)
	{
		return false;
	}
	m_RainMgr.Init();
	m_SnowMgr.Init();
	m_intensityMgr.Init();
	m_fog[0].Initialise();
	m_Stats.Reset();
	m_enable = true;
	TRndComponentManager::Register(this, 1);
	return true;
}


// Loads nothing: the fog, the only part it asks, has no resources to load. Returns false once Init() has run,
// otherwise true.
bool TRndWeatherManager::PreCache() // FUNCTION: SHH 0x1117da00
{
	if (m_enable)
	{
		return false;
	}
	m_fog[0].PreCache();
	return true;
}


// Switches off the particle fog, the rain and the snow. Always returns true.
bool TRndWeatherManager::ShutDown() // FUNCTION: SHH 0x1117da30
{
	m_particleFog.Enable(false);
	for (unsigned int i = 0; i < 3; ++i)
	{
		Enable(i, false, false, true);
	}
	return true;
}







// Tells rain, snow and particle fog to give up their geometry for the level that is being unloaded.
void TRndWeatherManager::OnMapUnload() // FUNCTION: SHH 0x1117dab0
{
	m_RainMgr.OnMapUnload();
	m_SnowMgr.OnMapUnload();
	m_particleFog.OnMapUnload();
}




// Lets rain, snow and particle fog create their geometry for the new level.
void TRndWeatherManager::OnMapLoad() // FUNCTION: SHH 0x1117db00
{
	m_RainMgr.OnMapLoad();
	m_SnowMgr.OnMapLoad();
	m_particleFog.OnMapLoad();
}

// Always returns true: every place counts as outdoors, even inside buildings.
bool TRndWeatherManager::AffectedByWeather(const TVector& pos) // FUNCTION: SHH 0x1117db50
{
	return true;
}

// Updates the weather's strength, the wind, rain and snow, and statistics nothing reads. Leaves the fog alone.
bool TRndWeatherManager::Tick(const float elapseTime, TRndCamera* camera) // FUNCTION: SHH 0x1117db60
{
	if (!camera)
		return false;

	TMatrix4 cameraMatrix = camera->GetMatrix();
	m_elapsedTime = elapseTime;
	m_Stats.Reset();

	if (!m_enable)
		return false;

	m_intensity = m_intensityMgr.Tick(elapseTime);
	m_windMgr.Tick(elapseTime);
	m_RainMgr.Tick(cameraMatrix, elapseTime);
	m_fog[0].Tick(cameraMatrix, elapseTime, false);
	m_particleFog.Tick(cameraMatrix, elapseTime, false);
	m_SnowMgr.Tick(cameraMatrix, elapseTime);

	m_vWind = m_windMgr.m_vWind * m_intensity;
	m_vWindSmooth = m_windMgr.m_vWindSmooth * m_intensity;

	TSimpleParticleSystem::UpdateParticles(elapseTime);

	if (m_RainMgr.IsEnabled())
		m_Stats.m_type = 1;
	else if (m_SnowMgr.IsEnabled())
		m_Stats.m_type = 2;
	else
		m_Stats.m_type = 0;

	m_Stats.m_Intensity = m_intensity;
	m_Stats.m_IsIndoor = !AffectedByWeather(cameraMatrix.rl);

	return true;
}






// Draws the weather particles. Returns false if the weather is disabled or there is no camera. The test for
// having something to draw never fails, because the particle fog always says yes.
bool TRndWeatherManager::Render(TRndCamera* camera) // FUNCTION: SHH 0x1117de00
{
	if (!m_enable)
		return false;
	if (!camera)
		return false;

	TMatrix4 cameraMatrix = camera->GetMatrix();

	bool renderEnable = m_RainMgr.Render();
	renderEnable |= m_SnowMgr.Render();
	renderEnable |= m_particleFog.Render();
	if (!renderEnable)
		return false;

	TSimpleParticleSystem::RenderParticles(camera);
	return true;
}


// Shows a splash where rain hits a surface, but only if the surface faces the wind. nrm is the surface normal.
void TRndWeatherManager::SetSplashPoint(const TVector& pos, const TVector& nrm) // FUNCTION: SHH 0x1117deb0
{
	const TVector wind(m_vWind);
	const float fDot = nrm ^ wind;
	if (fDot < 0.0)
	{
		m_RainMgr.GetRainSplashManager().AddSplash(pos);
	}
}





// Does nothing: the weather keeps no separate copy of its state for a render thread.
void TRndWeatherManager::SynchronizeForMultithreading() // FUNCTION: SHH 0x1117df40
{



}




// Sets the image of the snowflakes.
void TRndWeatherManager::SetSnowTextures(TResource<TRndTexture> texture) // FUNCTION: SHH 0x1117df50
{
	m_SnowMgr.SetSnowTexture(texture);
}
// Sets the images for the raindrops (color and surface normals) and for the splashes.
void TRndWeatherManager::SetRainTextures(TResource<TRndTexture> diffuse, TResource<TRndTexture> normal, TResource<TRndTexture> splash) // FUNCTION: SHH 0x1117df70
{
	m_RainMgr.SetTextures(diffuse, normal, splash);
}
// Does nothing: the texture name is ignored.
void TRndWeatherManager::SetFogTexture(const char* textureRootName) // FUNCTION: SHH 0x1117dfa0
{

}
















// FUNCTION: SHH 0x1117e2f0 ??1TRndWthrWind@@QAE@XZ
// FUNCTION: SHH 0x1117e300 ?OnMapUnload@TRndComponent@@UAEXXZ
// FUNCTION: SHH 0x1117e310 ?OnMapLoad@TRndComponent@@UAEXXZ
