#ifndef RNDSIMPLEPARTICLE_H
#define RNDSIMPLEPARTICLE_H

#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../Standard/StdMathVector.h"
#include "../../../Standard/StdColor.h"

struct TRndCamera;
struct TRndMaterial;
struct TRndTexture;
struct TRndImmGeometry;
struct TSimpleParticle;
struct TPointSprite
{
	TVectorP m_vPosition;
	unsigned int m_vFrame : 8;
	unsigned int m_vSize : 24;
	TColor m_vColor;
	unsigned short m_vRotation;
	unsigned short m_vAspect;
};

struct TSimpleParticle : public TPointSprite
{
	float m_vLifeLeft;
	TSimpleParticle* m_vNext;
};
struct TSimpleParticleMaterial;

struct TPointSpriteParticle : public TSimpleParticle
{
	static void RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera);
};

struct TVelocitySpriteParticle : public TSimpleParticle
{
	TVectorP m_vVelocity;
	float m_pad;
	static void RenderParticles(TSimpleParticleMaterial* pMaterial, TRndCamera* camera);
};

struct TSimpleParticleSystem
{
	friend struct TSimpleParticleMaterial;

	static void UpdateParticles(const float elapsedTime);
	static void RenderParticles(TRndCamera* camera);
	TSimpleParticleMaterial* RegisterMaterial(TResource<TRndMaterial>& pMaterial, TRndImmGeometry* pGeometry, unsigned int renderList);
	void ShutDown();
	virtual void Update(const float) = 0;
	virtual void Reset() = 0;
	int GetNumParticlesUsed();
public:
	static TSimpleParticleMaterial* s_pMaterialList;
	static TSimpleParticleSystem* s_pSystems;
	TSimpleParticleMaterial* m_pMaterials;
	unsigned int m_numParticlesAllocated;
	TSimpleParticle* m_vFreeHead;
	TSimpleParticle* m_pParticles;
	char* m_pParticlesBase;
	TSimpleParticleSystem* m_pNext;
	void (*SystemRenderFunc)(TSimpleParticleMaterial*, TRndCamera*);
	TSimpleParticleSystem();

	virtual ~TSimpleParticleSystem();



};

struct TSimpleParticleMaterial
{
	friend struct TSplashParticle; friend struct TRainParticles; friend struct TSnowParticle;
	friend struct TPointSpriteParticle; friend struct TVelocitySpriteParticle;
	friend struct TRndRainSplash; friend struct TRndWeatherSnow; friend struct TRndWeatherRain;
	friend struct TSimpleParticleSystem; friend struct TRndWeatherRain; friend struct TSplashParticleSystem; friend struct TRainParticleSystem; friend struct TSnowParticleSystem;
protected:
	TResource<TRndMaterial> m_pMaterial;
	TResource<TRndTexture> m_pTexture;
	int m_vParticlesUsed;
	unsigned int m_renderList;
	TRndImmGeometry* m_pRenderable;
	TSimpleParticle** m_ppUsedHead;
	TSimpleParticle* m_pUsedHead;
	void (*RenderFunc)(TSimpleParticleMaterial*, TRndCamera*);
	TSimpleParticleSystem* m_pSystem;
	bool m_bEnabled;
	TSimpleParticleMaterial* m_pNext;
	TSimpleParticleMaterial* m_pNextInSystem;
	void Init(const TResource<TRndMaterial>& pMaterial, const TResource<TRndTexture>& pTexture, TRndImmGeometry* pGeometry, TSimpleParticleSystem* pSystem)
	{
		m_pMaterial = pMaterial;
		m_pTexture = pTexture;
		m_pRenderable = pGeometry;
		m_renderList = 0;
		m_pUsedHead = 0;
		m_ppUsedHead = &m_pUsedHead;
		m_vParticlesUsed = 0;
		m_pNext = 0;
		m_pNextInSystem = 0;
		m_pSystem = pSystem;
		m_bEnabled = false;
		RenderFunc = 0;
	}
public:
	TSimpleParticleMaterial(TResource<TRndMaterial>& pMaterial, TResource<TRndTexture>& pTexture, TRndImmGeometry* pGeometry, unsigned int renderList, TSimpleParticleSystem* pSystem) // FUNCTION: SHH 0x10feaa10
	{
		Init(pMaterial, pTexture, pGeometry, pSystem);
		m_pNextInSystem = pSystem->m_pMaterials;
		pSystem->m_pMaterials = this;
		RenderFunc = pSystem->SystemRenderFunc;
		m_renderList = renderList;
	}
	~TSimpleParticleMaterial();
	TSimpleParticle* SpawnNewParticle();
	void Enable(const bool isActive);
	void Reset();
	int GetNumParticlesUsed() { return m_vParticlesUsed; }
	void SetRenderable(TRndImmGeometry* pRenderable);
	TRndImmGeometry* GetRenderable() { return m_pRenderable; }
	void SetTexture(const TResource<TRndTexture>& pTexture) { m_pTexture = pTexture; }
};

inline void TSimpleParticleMaterial::Reset()
{
	m_pUsedHead = 0;
	m_ppUsedHead = &m_pUsedHead;
	m_vParticlesUsed = 0;
}

inline void TSimpleParticleMaterial::Enable(const bool isActive)
{
	m_bEnabled = isActive;
}

#endif
