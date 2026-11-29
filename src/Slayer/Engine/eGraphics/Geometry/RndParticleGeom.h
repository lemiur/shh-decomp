#ifndef RNDPARTICLEGEOM_H
#define RNDPARTICLEGEOM_H

#include "RndIMM.h"
#include "RndParticleInstAttr.h"
#include "../RndColor.h"
#include "../../../Standard/StdDynArray.h"

struct TRndParticleGeom : public TRndImmGeometry
{
private:
	unsigned short m_FrameCount;
	unsigned char m_FrameCountAcross;
	unsigned char m_FrameCountDown;
	float m_fadeMult;
	float m_brightness;
	float m_refractionScale;
	TVector m_spinOffset;
	TResource<TRndTexture> m_pTexture;
	TResource<TRndTexture> m_pNormalMap;
	TResource<TRndTexture> m_pDensityMap;
public:
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_specularPower;
	bool m_bAffectedByLights;
	bool m_bLocalLightIsSunlight;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_sortBias;
	unsigned char m_sortingGroup;
	TRndParticleInstanceAttributes m_instanceAttributes;
	TRndParticleGeom(bool bIsLit, bool bAllocFromPool);
	virtual ~TRndParticleGeom();
	static void operator delete(void* p);
	static void operator delete(void*, const char*, int);
	static void operator delete[](void*);
	static void operator delete[](void*, const char*, int);
	virtual void SynchronizeForMultiThreading();
	static void Init(unsigned int particleBudget);
	static void ShutDown();
	static void OnMapUnload();
	static TRndParticleGeom* Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool);
	virtual void MarkForDeletion();
	void SetFrameCount(unsigned int FrameCount);
	unsigned int GetFrameCount();
	void SetFrameCountAcross(unsigned int FrameCountAcross);
	unsigned int GetFrameCountAcross();
	void SetFrameCountDown(unsigned int FrameCountDown);
	unsigned int GetFrameCountDown();
	void SetFadeMult(float fadeMult);
	float GetFadeMult() const;
	void SetTexture(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetTexture();
	void SetNormalMap(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetNormalMap();
	void SetDensityMap(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetDensityMap();
	void SetBrightness(const float brightness);
	float GetBrightness();
	void SetRefractionScale(const float scale);
	float GetRefractionScale();
	void SetParticleCount(const unsigned int num);
	unsigned int GetParticleCount();
	void SetSpinOffset(const TVector& offset);
	TVector& GetSpinOffset();
	void* LockRawData(const unsigned int);
	void UnlockRawData();
	void SetDiffuseMultiplier(const TRndColor& col);
	void SetSpecularMultiplier(const TRndColor& col);
	void SetNormalMapScale(const float);
	void SetParallaxScale(const float);
	void SetSpecularPower(const float pwr);
};

struct TRndParticleGroup : public TRndDynamicRenderable
{
	virtual void Render();
	virtual void PrepareRender();
	virtual ~TRndParticleGroup();
	TArray<TRndParticleGeom *> m_particle[1];
	virtual void SynchronizeForMultiThreading();
	TRndParticleGroup();
	void SetLength(unsigned int length);
	unsigned int GetNumParticles();
	void Clear();
	virtual void MarkForDeletion();
	void AddToRenderList(const int renderList);
	void AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList);
};

inline void TRndParticleGeom::operator delete(void* p) // STUB: SHH 0x1105b700 // Emission depends on the deleting destructor and the PC pool deallocator.
{
	Mem_Free(p);
}

#endif
