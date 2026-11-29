#ifndef RNDWEATHERRAINDROP_H
#define RNDWEATHERRAINDROP_H

#include "../particles/RndSimpleParticle.h"

struct TMatrix4;
struct TVectorP;
struct TSimpleParticleMaterial;
struct TRndCamera;
struct TRainParticles : public TSimpleParticle
{
	void PreCache(const TRainParticles*) const;
	static TMatrix4* s_particleGrid;
	static TVectorP s_lastGridPos;
	static void RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera);
};

struct TRainParticleSystem : public TSimpleParticleSystem
{
	virtual void Update(const float elapsedTime);
	virtual void Reset();
	TRainParticleSystem(const unsigned short availableParticles);
	virtual ~TRainParticleSystem() {}
	float m_speed;
};

#endif
