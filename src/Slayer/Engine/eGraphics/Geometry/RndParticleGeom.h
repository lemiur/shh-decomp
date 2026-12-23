#ifndef RNDPARTICLEGEOM_H
#define RNDPARTICLEGEOM_H

#include "Geometry/RndImm.h"
#include "RndParticleInstAttr.h"
#include "../RndColor.h"
#include "../../../Standard/StdDynArray.h"
// A batch of particles drawn as instanced quads, with its textures, tints and flipbook frame layout.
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
	virtual ~TRndParticleGeom() {}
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
	void SetBrightness(const float brightness) { m_brightness = brightness; }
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

// The particle synth copies its render attributes into the geometry through these (X360 rndparticlegeom.h:71-111).
inline void TRndParticleGeom::SetFrameCount(unsigned int FrameCount) { m_FrameCount = static_cast<unsigned short>(FrameCount); }
inline void TRndParticleGeom::SetFrameCountAcross(unsigned int FrameCountAcross) { m_FrameCountAcross = static_cast<unsigned char>(FrameCountAcross); }
inline void TRndParticleGeom::SetFrameCountDown(unsigned int FrameCountDown) { m_FrameCountDown = static_cast<unsigned char>(FrameCountDown); }
inline void TRndParticleGeom::SetFadeMult(float fadeMult) { m_fadeMult = fadeMult; }
inline void TRndParticleGeom::SetTexture(TResource<TRndTexture>& pTex) { m_pTexture = pTex; }
inline void TRndParticleGeom::SetNormalMap(TResource<TRndTexture>& pTex) { m_pNormalMap = pTex; }
inline void TRndParticleGeom::SetDensityMap(TResource<TRndTexture>& pTex) { m_pDensityMap = pTex; }
inline void TRndParticleGeom::SetRefractionScale(const float scale) { m_refractionScale = scale; }
inline void TRndParticleGeom::SetSpinOffset(const TVector& offset) { m_spinOffset = offset; }
inline void TRndParticleGeom::SetDiffuseMultiplier(const TRndColor& col) { m_diffuseMultiplier = col; }
inline void TRndParticleGeom::SetSpecularMultiplier(const TRndColor& col) { m_specularMultiplier = col; }
inline void TRndParticleGeom::SetSpecularPower(const float pwr) { m_specularPower = pwr; }
inline unsigned int TRndParticleGeom::GetFrameCountAcross() { return m_FrameCountAcross; }
inline unsigned int TRndParticleGeom::GetFrameCountDown() { return m_FrameCountDown; }
inline float TRndParticleGeom::GetFadeMult() const { return (m_fadeMult); }
inline float TRndParticleGeom::GetBrightness() { return m_brightness; }
inline float TRndParticleGeom::GetRefractionScale() { return m_refractionScale; }
inline TResource<TRndTexture>& TRndParticleGeom::GetTexture() { return m_pTexture; }
inline TResource<TRndTexture>& TRndParticleGeom::GetNormalMap() { return m_pNormalMap; }
inline TResource<TRndTexture>& TRndParticleGeom::GetDensityMap() { return m_pDensityMap; }
inline TVector& TRndParticleGeom::GetSpinOffset() { return m_spinOffset; }
// Draws nothing itself: it groups the particle geometry of one effect so that it is sorted as a unit.
struct TRndParticleGroup : public TRndDynamicRenderable
{
	virtual void Render();
	virtual void PrepareRender();
	virtual ~TRndParticleGroup();
	TArray<TRndParticleGeom *> m_particle[1];
	virtual void SynchronizeForMultiThreading();
	TRndParticleGroup();
	void SetLength(unsigned int length);
	unsigned int GetNumParticles() { return m_particle[0].Length(); }
	void Clear();
	virtual void MarkForDeletion();
	void AddToRenderList(const int renderList);
	void AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList);
};
// Sets the group up as a particle renderable: never frustum culled, sectored or lit by the radiance grid.
inline TRndParticleGroup::TRndParticleGroup() // FUNCTION: SHH 0x10ff6e20
{
	m_type = RND_RENDERABLE_PARTICLEGROUP;
	ClearCalcRadianceAndLightingFlag();
	SetDisableRadianceGridFlag();
	DisableFrustumCulling();
	DisableSectorable();
	SetAsParticle();
}
// Draws nothing; the geometry in the group is rendered individually.
inline void TRndParticleGroup::Render() {} // FUNCTION: SHH 0x10ff6f40
inline void TRndParticleGroup::PrepareRender() {} // FUNCTION: SHH 0x10ff6f50
inline TRndParticleGroup::~TRndParticleGroup() {}
// Reserves room for the given number of particle geometries.
inline void TRndParticleGroup::SetLength(unsigned int length) // FUNCTION: SHH 0x10ff7000
{
	for (int i = 0; i < static_cast<int>(sizeof(m_particle) / sizeof(m_particle[0])); ++i)
		m_particle[i].SetAllocLength(length);
}
// Returns the memory to the engine heap.
inline void TRndParticleGeom::operator delete(void* p) // FUNCTION: SHH 0x1105b700
{
	Mem_Free(p);
}

#endif
