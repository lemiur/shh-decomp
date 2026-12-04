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
	float Tick(float elapseTime);
};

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
	TRndWeatherFog& GetFogManager() { return m_fog[0]; }
	TRndWeatherParticleFog& GetParticleFogManager() { return m_particleFog; }
	void EnableParticleFog(bool enable) { m_particleFog.Enable(enable); }
	void SetFogTexture(const char* textureRootName);
	void Enable(unsigned int type, bool enable, bool fog_on, bool force);
	static float RandInRange(float min, float max);
	static TVector2 RandInUnitCircle();
};

extern TRndWeatherManager* g_pRndWeatherMgr;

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

#endif
