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
	void SetParticleCount(const unsigned int num) { GetStream(IMMSTREAM_CONTROL).SetElementCount(num); } // rndparticlegeom.h:98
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

inline TRndParticleGroup::TRndParticleGroup() // STUB: SHH 0x10ff6e20 // The particle group's base initialization and constructor code generation still differ.
{
	// The constructor sets the particle group's render state on thread zero.
	enum { DEPTH_WRITE = 0x10, BLENDED = 0x20, CULLABLE = 0x80,
		SHADOW_RECEIVER = 0x1000000, PARTICLE_FLAGS = 0x40000000,
		LIGHTING_FLAGS = 0x83c000 };
	m_type = RND_RENDERABLE_PARTICLEGROUP;
	RemoveStateFlag(DEPTH_WRITE, 0);
	AddStateFlag(BLENDED, 0);
	RemoveStateFlag(CULLABLE, 0);
	RemoveStateFlag(SHADOW_RECEIVER, 0);
	AddAndRemoveStateFlag(PARTICLE_FLAGS, LIGHTING_FLAGS, 0);
}

inline void TRndParticleGroup::Render() {} // FUNCTION: SHH 0x10ff6f40
inline void TRndParticleGroup::PrepareRender() {} // FUNCTION: SHH 0x10ff6f50
inline TRndParticleGroup::~TRndParticleGroup() {}

inline void TRndParticleGroup::SetLength(unsigned int length) // FUNCTION: SHH 0x10ff7000
{
	for (int i = 0; i < static_cast<int>(sizeof(m_particle) / sizeof(m_particle[0])); ++i)
		m_particle[i].SetAllocLength(length);
}

inline void TRndParticleGeom::operator delete(void* p) // STUB: SHH 0x1105b700 // Emission depends on the deleting destructor and the PC pool deallocator.
{
	Mem_Free(p);
}

#endif
