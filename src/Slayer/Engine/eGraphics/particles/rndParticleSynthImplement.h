#ifndef RNDPARTICLESYNTHIMPLEMENT_H
#define RNDPARTICLESYNTHIMPLEMENT_H

#include "RndParticleInterface.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "StdHash.h"
#include "StdDynArray.h"

struct TRndParticleGroup;
struct TRndParticleInstanceAttributes;

struct TParticleSynthSlayerInterface : public TParticleSynthInterface
{
	enum
	{
		e_ParticleMaterialAdd = 0,
		e_ParticleMaterialAlpha = 1,
		e_ParticleMaterialAddIgnoreZ = 2,
		e_ParticleMaterialAlphaIgnoreZ = 3,
		e_ParticleMaterialMax = 4
	};
private:
	TMatrix4* m_pMatrixSeries;
	int m_nMatrixSeries;
	int m_nParticles;
	TResource<TRndTexture> m_pWhiteTexture;
	THash<TResource_Base *> m_hCachedTemplates;
	TResource_Base* ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault); // rndparticlesynthimplement.cpp:108
	static TRndParticleGroup* s_particleGroup;
	static const TRndParticleInstanceAttributes* s_pInstanceAttributes;
public:
	TParticleSynthSlayerInterface(); // rndparticlesynthimplement.cpp:38
	virtual ~TParticleSynthSlayerInterface(); // override, rndparticlesynthimplement.cpp:55
	static bool s_shouldApplyNoSectoringHint;
	virtual int Render(const TParticle* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe, bool linear); // override, rndparticlesynthimplement.cpp:143
	virtual int Render(const TParticlePage* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe); // override, rndparticlesynthimplement.cpp:388
	virtual int Render(TVector& center, float radius, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList); // override, rndparticlesynthimplement.cpp:400
	virtual void RenderEmitterGeometry(int nEmitterShape, unsigned int flgFlags, const TVector& vDimensions, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject);
	virtual void SetMatrixSeries(TMatrix4* pMatrices, int nMatrices); // override, rndparticlesynthimplement.cpp:61
	virtual TResource<TRndTexture> Texture_Precache(const char* pszTextureName, bool bUseDefault); // override, rndparticlesynthimplement.cpp:554
	virtual void Texture_Uncache(const char* pszTextureName);
	void Texture_Uncache(TResource<TRndTexture>& hTexture); // rndparticlesynthimplement.cpp:561
	virtual void Texture_Lock();
	virtual void Texture_Unlock();
	virtual int Texture_FrameCount(TResource<TRndTexture>& hndTexture); // override, rndparticlesynthimplement.cpp:573
	virtual void Texture_GetSize(TResource<TRndTexture>& hndTexture, int& nWidth, int& nHeight); // override, rndparticlesynthimplement.cpp:585
	virtual TResource<TFXGroupTemplate> Group_Lock(const char* pszGroupName); // override, rndparticlesynthimplement.cpp:89
	virtual bool Group_IsLocked(const char* pszGroupName); // override, rndparticlesynthimplement.cpp:96
	virtual TResource<TFXTemplate> Template_Lock(const char* pszTemplateName, TFXType aTemplateType); // override, rndparticlesynthimplement.cpp:69
	virtual void GetLensFlareTextures(TArray<char const *>& dOutput);
	virtual TLensFlare* LensFlare_Lock(const char* pszLensFlareName);
	virtual TResource<TRndModel> AllocMeshModelInst(const TString& strFilename); // override, rndparticlesynthimplement.cpp:605
	virtual void FreeMeshModelInst(TResource<TRndModel>& pRndModel); // override, rndparticlesynthimplement.cpp:640
	virtual bool GetMeshVector(TResource<TRndModel>& pRndModel, const TMatrix4& tmObject, TVector& vPosition, TVector& vNormal); // override, rndparticlesynthimplement.cpp:652
	virtual int QueryMeshCount(TResource<TRndModel>& pRndModel) const; // override, rndparticlesynthimplement.cpp:675
	virtual const char* QueryMeshName(TResource<TRndModel>& pRndModel, int idx) const; // override, rndparticlesynthimplement.cpp:688
	virtual int QueryBlendShapeCount(TResource<TRndModel>& pRndModel) const; // override, rndparticlesynthimplement.cpp:701
	virtual const char* QueryBlendShapeName(TResource<TRndModel>& pRndModel, int idx) const; // override, rndparticlesynthimplement.cpp:718
	static void SetParticleGroup(TRndParticleGroup* group);
	static TRndParticleGroup* GetParticleGroup();
	static void SetInstanceAttributes(const TRndParticleInstanceAttributes* pAttributes);
};

inline void TParticleSynthSlayerInterface::RenderEmitterGeometry(int, unsigned int, const TVector&, const TMatrix4&, const TMatrix4&) // FUNCTION: SHH 0x10fe8b90
{
}

inline void TParticleSynthSlayerInterface::Texture_Uncache(const char*) // FUNCTION: SHH 0x10fe8ba0
{
}

inline void TParticleSynthSlayerInterface::Texture_Lock() // FUNCTION: SHH 0x10fe8bb0
{
}

inline void TParticleSynthSlayerInterface::Texture_Unlock() // FUNCTION: SHH 0x10fe8bc0
{
}

inline void TParticleSynthSlayerInterface::GetLensFlareTextures(TArray<const char*>& dOutput) // FUNCTION: SHH 0x10fe8bd0
{
	dOutput.Clear();
}

inline TLensFlare* TParticleSynthSlayerInterface::LensFlare_Lock(const char*) // FUNCTION: SHH 0x10fe8bf0
{
	return 0;
}

inline void TParticleSynthSlayerInterface::SetParticleGroup(TRndParticleGroup* group)
{
	s_particleGroup = group;
}

inline TRndParticleGroup* TParticleSynthSlayerInterface::GetParticleGroup()
{
	return s_particleGroup;
}

inline void TParticleSynthSlayerInterface::SetInstanceAttributes(const TRndParticleInstanceAttributes* pAttributes)
{
	s_pInstanceAttributes = pAttributes;
}

#endif
