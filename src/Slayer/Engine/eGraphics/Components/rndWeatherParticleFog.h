#ifndef RNDWEATHERPARTICLEFOG_H
#define RNDWEATHERPARTICLEFOG_H

#include "rndWeatherParticles.h"

struct TRndWeatherParticleFog : public TRndWeatherParticleSys
{
private:
	static bool m_enable;
	float m_intensity;

public:
	TRndWeatherParticleFog();
	~TRndWeatherParticleFog();
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime, bool bPausedRender);
	bool Render();
	void Reset(unsigned char a);
	void Release();
	virtual void OnMapUnload();
	void Enable(bool enable);
};

inline void TRndWeatherParticleFog::Enable(bool enable)
{
	bool oldEnable = m_enable;
	m_enable = enable;
	m_intensity = 0.0f;
	if (enable && !oldEnable)
	{
		Reset(0);
	}
}

#endif
