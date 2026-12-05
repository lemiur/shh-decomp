#ifndef RNDWEATHERSNOW_H
#define RNDWEATHERSNOW_H

#include "rndWeatherParticles.h"
#include "../particles/RndSimpleParticle.h"

struct TMatrix4;
struct TVectorP;
struct TSimpleParticleMaterial;
struct TRndCamera;
struct TSnowParticle : public TSimpleParticle
{
	void PreCache(const TSnowParticle*) const;
	static TMatrix4* s_particleGrid;
	static TVectorP s_lastGridPos;
	TVector m_vVelocity; // check alignment
	static void RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera);
};

struct TSnowParticleSystem : public TSimpleParticleSystem
{
	virtual void Update(const float elapsedTime);
	virtual void Reset();
	TSnowParticleSystem(const unsigned short availableParticles);
	virtual ~TSnowParticleSystem() {}
	static signed char s_perlinTable[64][64][2];
	static void CreateFilterKernel(float* kernel, const int kernelSize, const float sigma);
};

struct TSimpleParticleMaterial;
struct TRndMaterial;
struct TRndTexture;
struct TMatrix4;
// template instance TResource<TRndMaterial>: size 0x4; members +0x000 TResource_Base* m_pResBase
// template instance TResource<TRndTexture>: size 0x4; members +0x000 TResource_Base* m_pResBase
struct TRndWeatherSnow : public TRndWeatherParticleSys
{
private:
	float GetSnowSize() const;
	float GetSnowGravity() const;
	float GetSnowDensity() const;
protected:
	TSimpleParticleMaterial* m_pParticleMaterial;
	TResource<TRndMaterial> m_pMaterial;
	TResource<TRndTexture> m_texHandle;
	TResource<TRndMaterial> m_rainSplashMaterial;
	const TMatrix4* m_vCameraMatrix;
	bool m_enable;
	float m_numToLaunch;
	bool m_force;
	float m_snowSizeMin;
	float m_snowSizeMax;
	float m_snowLifeSpanMin;
	float m_snowLifeSpanMax;
	float m_snowGravityMin;
	float m_snowGravityMax;
	float m_snowDensityMin;
	float m_snowDensityMax;
public:
	void SetSnowSize(float snowSizeMin, float snowSizeMax) { m_snowSizeMin = snowSizeMin; m_snowSizeMax = snowSizeMax; }
	void SetSnowLifeSpan(float snowLifeSpanMin, float snowLifeSpanMax) { m_snowLifeSpanMin = snowLifeSpanMin; m_snowLifeSpanMax = snowLifeSpanMax; }
	void SetSnowGravity(float snowGravityMin, float snowGravityMax) { m_snowGravityMin = snowGravityMin; m_snowGravityMax = snowGravityMax; }
	void SetSnowDensity(float snowDensityMin, float snowDensityMax) { m_snowDensityMin = snowDensityMin; m_snowDensityMax = snowDensityMax; }
	void SetSnowTexture(TResource<TRndTexture>& texture);
	TRndWeatherSnow();
	~TRndWeatherSnow();
	bool Init();
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime);
	bool Render();
	void Enable(bool enable) { m_enable = enable; }
	void TurnOff();
	void SetForce(bool force) { m_force = force; }
	bool IsEnabled() { return m_enable; }
	void Release();
	virtual void OnMapUnload();
	virtual void OnMapLoad();
};

#endif
