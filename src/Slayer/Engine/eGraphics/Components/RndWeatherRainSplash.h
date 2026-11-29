#ifndef RNDWEATHERRAINSPLASH_H
#define RNDWEATHERRAINSPLASH_H

#include "rndWeatherRain.h"
#include "../particles/RndSimpleParticle.h"

struct TSplashParticle : public TSimpleParticle
{
	void PreCache(const TSplashParticle*) const;
	float m_vRecipTotalLife;
	float m_vSizeStart;
	float m_vSizeEnd;
	TColor m_vColorStart;
	TColor m_vColorEnd;
	static void RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera);
};

struct TSplashParticleSystem : public TSimpleParticleSystem
{
	virtual void Update(const float elapsedTime);
	virtual void Reset();
	TSplashParticleSystem(unsigned short availableParticles);
	virtual ~TSplashParticleSystem() {}
};

#endif
