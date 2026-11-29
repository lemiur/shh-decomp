#include "rndWeatherMgr.h"
#include "../../../Standard/StdMathMatrix.h"





// GLOBAL: SHH 0x11e8a998
TRndWeatherManager* g_pRndWeatherMgr;



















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






float TRndWeathrIntensityMgr::Tick(const float elapseTime) // STUB: SHH 0x1117d5d0 // The interpolation arithmetic and local layout still differ.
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
	m_intensity = m_intensityStart * static_cast<double>(t) + m_intensityEnd * (1.0 - t);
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







TRndWeatherManager::~TRndWeatherManager() // FUNCTION: SHH 0x1117d750
{
	g_pRndWeatherMgr = 0;
}






TRndWeatherManager::TRndWeatherManager() // STUB: SHH 0x1117d7f0 // The inherited inline component constructor writes different fields.
	: m_enable(false), m_elapsedTime(0.0f), m_intensity(1.0f),
	  m_vWind(0.0f, 0.0f, 0.0f), m_vWindSmooth(0.0f, 0.0f, 0.0f)
{
	g_pRndWeatherMgr = this;
}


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




bool TRndWeatherManager::PreCache() // FUNCTION: SHH 0x1117da00
{
	if (m_enable)
	{
		return false;
	}
	m_fog[0].PreCache();
	return true;
}



bool TRndWeatherManager::ShutDown() // FUNCTION: SHH 0x1117da30
{
	m_particleFog.Enable(false);
	for (unsigned int i = 0; i < 3; ++i)
	{
		Enable(i, false, false, true);
	}
	return true;
}








void TRndWeatherManager::OnMapUnload() // FUNCTION: SHH 0x1117dab0
{
	m_RainMgr.OnMapUnload();
	m_SnowMgr.OnMapUnload();
	m_particleFog.OnMapUnload();
}





void TRndWeatherManager::OnMapLoad() // FUNCTION: SHH 0x1117db00
{
	m_RainMgr.OnMapLoad();
	m_SnowMgr.OnMapLoad();
	m_particleFog.OnMapLoad();
}


bool TRndWeatherManager::AffectedByWeather(const TVector& pos) // FUNCTION: SHH 0x1117db50
{
	return true;
}


bool TRndWeatherManager::Tick(const float elapseTime, TRndCamera* camera) // STUB: SHH 0x1117db60 // The weather update needs the PC camera interface and the update branches.
{
	return false;
}









































bool TRndWeatherManager::Render(TRndCamera* camera) // STUB: SHH 0x1117de00 // The weather draw path needs the PC camera interface and effect dispatch.
{
	return false;
}


















void TRndWeatherManager::SetSplashPoint(const TVector& pos, const TVector& nrm) // FUNCTION: SHH 0x1117deb0
{
	const TVector wind(m_vWind);
	const float fDot = nrm ^ wind;
	if (fDot < 0.0)
	{
		m_RainMgr.GetRainSplashManager().AddSplash(pos);
	}
}






void TRndWeatherManager::SynchronizeForMultithreading() // FUNCTION: SHH 0x1117df40
{



}





void TRndWeatherManager::SetSnowTextures(TResource<TRndTexture> texture) // FUNCTION: SHH 0x1117df50
{
	m_SnowMgr.SetSnowTexture(texture);
}

void TRndWeatherManager::SetRainTextures(TResource<TRndTexture> diffuse, TResource<TRndTexture> normal, TResource<TRndTexture> splash) // FUNCTION: SHH 0x1117df70
{
	m_RainMgr.SetTextures(diffuse, normal, splash);
}

void TRndWeatherManager::SetFogTexture(const char* textureRootName) // FUNCTION: SHH 0x1117dfa0
{

}

float TRndWeatherManager::RandInRange(float min, float max) // FUNCTION: SHH 0x1117e250
{
	if (min == max)
	{
		return min;
	}
	if (min > max)
	{
		const float temp = min;
		min = max;
		max = temp;
	}
	return (rand() & RAND_MAX) * double(1.0f / RAND_MAX) * (max - min) + min;
}

// FUNCTION: SHH 0x1117e2f0 ??1TRndWthrWind@@QAE@XZ
// FUNCTION: SHH 0x1117e300 ?OnMapUnload@TRndComponent@@UAEXXZ
// FUNCTION: SHH 0x1117e310 ?OnMapLoad@TRndComponent@@UAEXXZ
