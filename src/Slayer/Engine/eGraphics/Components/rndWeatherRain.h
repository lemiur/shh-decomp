#ifndef RNDWEATHERRAIN_H
#define RNDWEATHERRAIN_H

#include "rndWeatherParticles.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdHash.h"

struct TSimpleParticleMaterial;
struct TRndMaterial;
struct TRndTexture;
struct TMatrix4;
struct TRndModel;
struct TVector;
// template instance TResource<TRndMaterial>: size 0x4; members +0x000 TResource_Base* m_pResBase
// template instance TResource<TRndTexture>: size 0x4; members +0x000 TResource_Base* m_pResBase
// template instance THash<TRndModel *>: size 0x1C; members +0x000 void*(*m_pfnAllocate)(int), +0x004 void (*m_pfnDeallocate)(void*, int), +0x008 THash<TRndModel *>::THashNode** ppNode, +0x00C unsigned int divisor, +0x010 int nCount, +0x014 bool m_bPoolPersistentNodes, +0x018 THash<TRndModel *>::THashNode* m_pFreeNodes
struct TRndRainSplash : public TRndWeatherParticleSys
{
protected:
	TSimpleParticleMaterial* m_pParticleMaterial;
	TResource<TRndMaterial> m_pMaterial;
	TResource<TRndTexture> m_texHandle;
	TResource<TRndMaterial> m_rainSplashMaterial;
	const TMatrix4* m_vCameraMatrix;
	float m_rainSplashOpacity;
	float m_rainSplashSizeStart;
	float m_rainSplashLifeSpanMin;
	float m_rainSplashLifeSpanMax;
	float m_rainSplashSizeEndMin;
	float m_rainSplashSizeEndMax;
	float m_rainSplashSpawningCharacterBias;
	THash<TRndModel *> m_rainSplashBiasModels;
private:
	float GetRandomLifetime() const;
	bool ShouldWeSpawn() const;
	bool GetModelBiasedSpawnPoint(float& dx, float& dz);
public:
	void SetRainSplashOpacity(float rainSplashOpacity) { m_rainSplashOpacity = rainSplashOpacity; }
	void SetRainSplashSizeStart(float rainSplashSizeStart) { m_rainSplashSizeStart = rainSplashSizeStart; }
	void SetRainSplashSizeEndRange(float rainSplashSizeEndMin, float rainSplashSizeEndMax) { m_rainSplashSizeEndMin = rainSplashSizeEndMin; m_rainSplashSizeEndMax = rainSplashSizeEndMax; }
	void SetRainSplashLifeSpanRange(float rainSplashLifeSpanMin, float rainSplashLifeSpanMax) { m_rainSplashLifeSpanMin = rainSplashLifeSpanMin; m_rainSplashLifeSpanMax = rainSplashLifeSpanMax; }
	void SetRainSplashSpawningCharacterBias(float rainSplashSpawningCharacterBias) { m_rainSplashSpawningCharacterBias = rainSplashSpawningCharacterBias; }
	void SetTexture(TResource<TRndTexture>& texture);
	TRndRainSplash();
	~TRndRainSplash();
	bool Init();
	void Release();
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime);
	void TurnOff();
	void AddSplash(const TVector& pos);
	void AddRainSplashBiasModel(TRndModel* pModel);
	void RemoveRainSplashBiasModel(TRndModel* pModel);
	virtual void OnMapUnload();
	virtual void OnMapLoad();
};

struct TSimpleParticleMaterial;
struct TRndMaterial;
struct TRndTexture;
struct TMatrix4;
struct TVector;
// template instance TResource<TRndMaterial>: size 0x4; members +0x000 TResource_Base* m_pResBase
// template instance TResource<TRndTexture>: size 0x4; members +0x000 TResource_Base* m_pResBase
struct TRndWeatherRain : public TRndWeatherParticleSys
{
protected:
	TSimpleParticleMaterial* m_pParticleMaterial;
	TResource<TRndMaterial> m_pMaterial;
	float m_speed;
	float m_rate;
	float m_accumulatedTime;
	float m_fovMultiplier;
	float m_depthMultiplier;
	TRGB m_colorHead;
	float m_alphaHead;
	TRGB m_colorTail;
	float m_alphaTail;
	TResource<TRndTexture> m_rainDropDiffuseTexture;
	TResource<TRndTexture> m_rainDropNormalTexture;
	TResource<TRndMaterial> m_rainMaterial;
	float m_numToLaunch;
	TRndRainSplash m_splash; // check alignment (holds TWthrVolume)
	bool m_enable;
	bool m_force;
public:
	TRndWeatherRain();
	~TRndWeatherRain();
	bool Init();
	void Release();
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime);
	bool Render();
	void Enable(bool enable) { m_enable = enable; }
	void TurnOff();
	void SetForce(bool force) { m_force = force; }
	bool IsEnabled() { return m_enable; }
	void AddSplash(const TVector& pos);
	TRndRainSplash& GetRainSplashManager();
	void SetTextures(TResource<TRndTexture>& diffuse, TResource<TRndTexture>& normal, TResource<TRndTexture>& splash);
	virtual void OnMapUnload();
	virtual void OnMapLoad();
};

inline TRndRainSplash& TRndWeatherRain::GetRainSplashManager()
{
	return m_splash;
}

#endif
