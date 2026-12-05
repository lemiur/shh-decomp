#ifndef RNDWEATHERPARTICLES_H
#define RNDWEATHERPARTICLES_H

#include "../../../Standard/StdMathVector.h"

struct TWthrVolume
{
	float m_radius;
	float m_ceiling;
	float m_floor;
	float m_height;
	TVector m_vPosLo; // check alignment
	TVector m_vPosHi; // check alignment
	TWthrVolume();
};

struct TRndVisualHintP_WeatherData;
struct TMatrix4;
struct TRndWeatherParticleSys
{
protected:
	int m_numParticles;
	TWthrVolume m_weatherVolume; // check alignment
	bool m_bBlockableByGeometry;
	TRndVisualHintP_WeatherData* m_pOcclusionHint;
public:
	TRndWeatherParticleSys();
	~TRndWeatherParticleSys();
	void InitVolume();
	bool UpdateVolume(const TMatrix4& cameraMatrix, float elapsedTime);
	void SetBlockableByGeometryState(bool bBlockableState) { m_bBlockableByGeometry = bBlockableState; }
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x11182a70
	virtual void OnMapLoad() {}
};

#endif
