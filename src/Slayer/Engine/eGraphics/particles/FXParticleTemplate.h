#ifndef FXPARTICLETEMPLATE_H
#define FXPARTICLETEMPLATE_H

#include "FXTemplate.h"
#include "FXModAttribute.h"
#include "FXParticleEmitterObject.h"
#include "StdColor.h"
#include "StdSimple.h"
#include "RndParticle.h"
#include "StdGlobalResource.h"

struct TArchive;
struct TFXParticleCommonParams
{
	void Serialize(TArchive& aArchive);
	unsigned int m_OrientMode;
	float m_SystemLifespan;
	int m_PrecalcTicks;
	TFXParticleCommonParams();
};
// Defaults to camera-facing particles, a system life of 5 seconds and no precalculated ticks.
inline TFXParticleCommonParams::TFXParticleCommonParams()
{
	m_OrientMode = 0;
	m_SystemLifespan = 5.0f;
	m_PrecalcTicks = 0;
}
// Settings that a particle receives once, when it is emitted.
struct TFXParticleCreationParams
{
	void GetOptionsList(TOptionsList&);
	TFXParticleCreationParams();
	~TFXParticleCreationParams();
	void Serialize(TArchive& aArchive);
	TFXModAttribute m_ParticleLifespan;
	TFXModAttribute m_Velocity;
	TFXModAttribute m_SpinIncPos;
	TFXModAttribute m_ColorStart;
	TFXModVectorAttribute m_Direction;
	int m_ColorTableCount;
	TColor m_ColorTable[8];
	TFXModAttribute m_Intensity;
};

template <class T> struct TArray;
struct TString;
struct TFXParticleLivingParams
{
	void GetOptionsList(TOptionsList&);
	TFXParticleLivingParams();
	~TFXParticleLivingParams();
	void Serialize(TArchive& aArchive);
	TFXModAttribute m_Alpha;
	TFXModAttribute m_Size;
	TFXModAttribute m_AspectRatio;
	TFXModAttribute m_SpinRate;
	TFXModAttribute m_Velocity;
	TFXModAttribute m_Weight;
	TFXModAttribute m_TextureFrame;
	TVector m_SpinOffset;
	unsigned int m_Flags;
	TColor m_EndColor;
	bool m_bUseEndColor;
	unsigned int m_BlendMode;
	float m_normalMapScale;
	float m_specularPower;
	float m_parallaxScale;
	TRGB m_diffuseTint;
	TRGB m_specularTint;
	float m_refractionScale;
	static TArray<TString> m_strBlendModes;
};
// Counters and times for ticking, rendering and emitting one template, with smoothed averages.
struct TFXParticleTemplateProfile
{
	short m_framesInactive;
	short m_nTickCall;
	short m_nRenderCall;
	short m_nTickParticle;
	short m_nRenderParticle;
	short m_nEmitParticle;
	float m_nMillisecondTick;
	float m_nMillisecondRender;
	float m_nMillisecondEmit;
	float m_avgTickCall;
	float m_avgRenderCall;
	float m_avgTickParticle;
	float m_avgRenderParticle;
	float m_avgEmitParticle;
	float m_avgMillisecondTick;
	float m_avgMillisecondRender;
	float m_avgMillisecondEmit;
	TFXParticleTemplateProfile();
	void TrackFrame(bool applyData);
	void BeginTick();
	void EndTick(int nParticle);
	void BeginRender();
	void EndRender(int nParticle);
	void BeginEmit();
	void EndEmit(int nParticle);
	static void TrackAll(bool applyData);
};
struct TTypeInfoPrim;
struct TFXParticleSim;
struct TRndTexture;
struct TFileName;
struct TArchiveReadFile;
template <class T> struct TArray;
struct TFileDependency;
struct TFXParticleTemplate : public TFXTemplate
{
	RTTI_DECLARE_NO_ID(TFXParticleTemplate, TFXTemplate) // FUNCTION: SHH 0x1101bde0 // FUNCTION: SHH 0x1101be10 // FUNCTION: SHH 0x1101be90 // FUNCTION: SHH 0x1101bec0
	virtual void GetOptionsList(TOptionsList&);
	virtual void GetTemplateOptions(TOptionsList&);
	virtual void GetEmitterOptions(TOptionsList&);
	virtual void GetParticleOptions(TOptionsList&);
	void SwapVelocity();
	void ResetTextureWidth();
	static TFXParticleTemplate* s_pGlobalList;
	static TFXParticleTemplate* s_pTempPtr;
	TFXParticleTemplate* m_pNext;
	TFXParticleTemplate* m_pPrev;
	TFXParticleTemplateProfile m_profile;
	TFXParticleTemplate();
	virtual ~TFXParticleTemplate();
	TString m_Description;
	TFXParticleCommonParams m_CommonParams;
	TFXParticleEmitterObject m_Emitter;
	TFXParticleCreationParams m_CreationParams;
	TFXParticleLivingParams m_ParticleParams;
	TFXParticleSim* m_Simulation;
	TString m_TextureName;
	TString m_normalMapName;
	TString m_heightMapName;
	int m_TextureFrameWidth;
	int m_TextureFrameHeight;
	TResource<TRndTexture> m_hndTexture;
	TResource<TRndTexture> m_hndNormalTexture;
	TResource<TRndTexture> m_hndHeightTexture;
	bool m_bEnableLightBlooming;
	unsigned int m_miscRenderFlags;
	bool AddSimulation(TFXParticleSim* pNewSim);
	bool DeleteSimulation(TFXParticleSim* pDeleteSim);
	int SimulationCount();
	void operator=(const TFXParticleTemplate& CopyFrom);
	virtual TFXType GetType() const { return FXPARTICLE; } // FUNCTION: SHH 0x1101bee0
	virtual const char* GetName() const { return *m_Description; } // FUNCTION: SHH 0x1101bf00
	virtual void SetName(const char* pszName) { m_Description.Set("%s", pszName); } // FUNCTION: SHH 0x1101bf20
	virtual bool IsNamed(const char* pszNameToCheck) const { return StrICmp(*m_Description, pszNameToCheck) == 0; } // FUNCTION: SHH 0x1101bf50
	virtual bool PreCache();
	TResource<TRndTexture>& GetTexture() { return m_hndTexture; }
	TResource<TRndTexture>& GetNormalMap() { return m_hndNormalTexture; }
	TResource<TRndTexture>& GetHeightMap() { return m_hndHeightTexture; }
	virtual void Serialize(TArchive& aArchive);
	static void* ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData);
	static void ResourceFree(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	TFXParticleEmitterObject GetEmitter();
	static void Setup();
	static TArray<TString> m_strOrientMode;
};
// A particle in a fixed shared pool, linked to the next one by its index.
struct TFXParticleBasic : public TParticle
{
	virtual TFXParticleBasic* Next();
	virtual TFXParticleBasic* GetPoolPointer() const;
	static TFXParticleBasic* s_pFixedParticlePool;
	static int s_nFixedParticleCount;
};
// Returns the next particle in the chain, or null when the index is past the end of the pool.
inline TFXParticleBasic* TFXParticleBasic::Next() // FUNCTION: SHH 0x1021c640
{
	if (indexNext > s_nFixedParticleCount - 1)
		return 0;
	return &s_pFixedParticlePool[indexNext];
}
// Returns the start of the shared particle pool.
inline TFXParticleBasic* TFXParticleBasic::GetPoolPointer() const // FUNCTION: SHH 0x1021c680
{
	return s_pFixedParticlePool;
}


#endif
