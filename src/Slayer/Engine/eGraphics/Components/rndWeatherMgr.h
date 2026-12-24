#ifndef RNDWEATHERMGR_H
#define RNDWEATHERMGR_H

#include "../../../Standard/StdMathVector.h"
#include <stdlib.h>
#include "rndComponent.h"
#include "rndWeatherWind.h"
#include "rndWeatherRain.h"
#include "rndWeatherSnow.h"
#include "rndWeatherParticleFog.h"
#include "rndWeatherFog.h"
// Varies the strength of the weather over time between a minimum and a maximum.
struct TRndWeathrIntensityMgr
{
private:
	float m_timer;
	float m_changeTime;
	float m_intensityStart;
	float m_intensityEnd;
	float m_intensity;
	float m_intensityMin;
	float m_intensityMax;
	float m_changeTimeMin;
	float m_changeTimeMax;
	float m_intensityScalar;

public:
	void Init();
	void SetIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensity);
	float Tick(float elapseTime);
};
// Strength and type of the weather (0 for none, 1 for rain, 2 for snow). It is kept but nothing reads it.
struct TRndWeatherStats
{
	float m_Intensity;
	bool m_IsIndoor;
	unsigned int m_type;

	void Reset()
	{
		m_Intensity = 0.0f;
		m_IsIndoor = false;
		m_type = 0;
	}
};
struct TRndWeatherManager : public TRndComponent
{
	private:
	bool m_enable;
	unsigned int m_flags;
	TRndWeathrIntensityMgr m_intensityMgr;
	TRndWthrWind m_windMgr;
	TRndWeatherRain m_RainMgr;
	TRndWeatherSnow m_SnowMgr;
	TRndWeatherParticleFog m_particleFog;
	float m_elapsedTime;
	float m_intensity;
	TVector m_vWind;
	TVector m_vWindSmooth;
	TRndWeatherStats m_Stats;
	TRndWeatherFog m_fog[2];

public:
	TRndWeatherManager();
	~TRndWeatherManager();
	virtual bool Init();
	bool PreCache();
	virtual bool ShutDown();
	virtual void OnMapUnload();
	virtual void OnMapLoad();
	bool AffectedByWeather(const TVector& pos);
	virtual bool Tick(const float elapseTime, TRndCamera* camera);
	virtual bool Render(TRndCamera* camera);
	void SetSplashPoint(const TVector& pos, const TVector& nrm);
	void SynchronizeForMultithreading();
	void SetSnowTextures(TResource<TRndTexture> texture);
	void SetRainTextures(TResource<TRndTexture> diffuse, TResource<TRndTexture> normal, TResource<TRndTexture> splash);
	TRndWeatherSnow& GetSnowManager() { return m_SnowMgr; }
	TRndWeatherFog& GetFogManager() { return m_fog[0]; }
	TRndWeatherParticleFog& GetParticleFogManager() { return m_particleFog; }
	float GetIntensity() const { return m_intensity; }
	const TVector& GetWind() const { return m_vWind; }
	void SetIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensity) { m_intensityMgr.SetIntensity(intensityMin, changeTimeMin, changeTimeMax, intensity); }
	void SetFogIntensity(float fogIntensity) {}
	void SetWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond) { m_windMgr.SetWind(windDirInDegrees, windMagnitude, windChangeMinInSecond, windChangeMaxInSecond); }
	void SetRainSplashOpacity(float rainSplashOpacity) { m_RainMgr.GetRainSplashManager().SetRainSplashOpacity(rainSplashOpacity); }
	void SetRainSplashSizeStart(float rainSplashSizeStart) { m_RainMgr.GetRainSplashManager().SetRainSplashSizeStart(rainSplashSizeStart); }
	void SetRainSplashSizeEndRange(float rainSplashSizeEndMin, float rainSplashSizeEndMax) { m_RainMgr.GetRainSplashManager().SetRainSplashSizeEndRange(rainSplashSizeEndMin, rainSplashSizeEndMax); }
	void SetRainSplashLifeSpanRange(float rainSplashLifeSpanMin, float rainSplashLifeSpanMax) { m_RainMgr.GetRainSplashManager().SetRainSplashLifeSpanRange(rainSplashLifeSpanMin, rainSplashLifeSpanMax); }
	void SetRainSplashSpawningCharacterBias(float rainSplashSpawningCharacterBias) { m_RainMgr.GetRainSplashManager().SetRainSplashSpawningCharacterBias(rainSplashSpawningCharacterBias); }
	void SetBlockableByGeometryState(bool bBlockableState) { m_RainMgr.SetBlockableByGeometryState(bBlockableState); m_RainMgr.GetRainSplashManager().SetBlockableByGeometryState(bBlockableState); m_SnowMgr.SetBlockableByGeometryState(bBlockableState); }
	void EnableParticleFog(bool enable) { m_particleFog.Enable(enable); }
	void SetFogTexture(const char* textureRootName);
	void Enable(unsigned int type, bool enable, bool fog_on, bool force);
	static float RandInRange(float min, float max);
	static TVector2 RandInUnitCircle();
};

extern TRndWeatherManager* g_pRndWeatherMgr;
// Returns a random number between two limits, which may be given in either order.
inline float TRndWeatherManager::RandInRange(float min, float max) // FUNCTION: SHH 0x1117e250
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
// Returns a random point in a circle of radius 1. Tries again until a point lies inside.
inline TVector2 TRndWeatherManager::RandInUnitCircle() // FUNCTION: SHH 0x1118ba00
{
	TVector2 ret;
	for (;;)
	{
		const float verticalNoise = float(rand() & RAND_MAX) * double(2.0f / RAND_MAX) - 1.0;
		{
			const float x = float(float(rand() & RAND_MAX) * double(2.0f / RAND_MAX) - 1.0) * 2.0 - 1.0;
			ret.x = x;
		}
		ret.y = verticalNoise * 2.0 - 1.0;
		if (ret.LengthSquared() <= 1.0)
			return ret;
	}
}
// Sets the weather's strength range (up to 1) and change time (1 to 120 s). Tick() applies the maximum twice.
inline void TRndWeathrIntensityMgr::SetIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensity) // FUNCTION: SHH 0x10809b80
{
	m_intensityScalar = intensity;
	if (m_intensityScalar > 1.0)
		m_intensityScalar = 1.0f;

	m_intensityMin = intensityMin;
	if (m_intensityMin > 1.0)
		m_intensityMin = 1.0f;

	m_intensityMax = intensity;

	m_changeTimeMin = (changeTimeMin <= changeTimeMax) ? changeTimeMin : changeTimeMax;
	if (m_changeTimeMin < 1.0)
		m_changeTimeMin = 1.0f;
	if (m_changeTimeMin > 120.0)
		m_changeTimeMin = 120.0f;

	m_changeTimeMax = (changeTimeMin <= changeTimeMax) ? changeTimeMax : changeTimeMin;
	if (m_changeTimeMax < 1.0)
		m_changeTimeMax = 1.0f;
	if (m_changeTimeMax > 120.0)
		m_changeTimeMax = 120.0f;
}
// Switches rain (type 1) or snow (2) on in place of the other, or off. Without force, the last drops fall.
inline void TRndWeatherManager::Enable(unsigned int type, bool enable, bool fog_on, bool force) // FUNCTION: SHH 0x10809a20
{
	if (type < 3)
	{
		if (force || enable)
		{
			switch (type)
			{
			case 1:
				m_RainMgr.SetForce(force);
				m_RainMgr.Enable(enable);
				if (enable)
				{
					m_SnowMgr.TurnOff();
					m_SnowMgr.Enable(false);
				}
				else
				{
					m_RainMgr.TurnOff();
				}
				break;
			case 2:
				m_SnowMgr.SetForce(force);
				m_SnowMgr.Enable(enable);
				if (enable)
				{
					m_RainMgr.TurnOff();
					m_RainMgr.Enable(false);
				}
				else
				{
					m_SnowMgr.TurnOff();
				}
				break;
			}
		}
		else
		{
			switch (type)
			{
			case 1:
				m_RainMgr.SetForce(force);
				break;
			case 2:
				m_SnowMgr.SetForce(force);
				break;
			}
		}
		m_fog[0].SetEnabled(fog_on);
	}
}

#endif
