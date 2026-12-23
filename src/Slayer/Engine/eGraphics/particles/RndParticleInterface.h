#ifndef RNDPARTICLEINTERFACE_H
#define RNDPARTICLEINTERFACE_H

#include "FXTemplate.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdSimple.h"

template <class T> struct TResource;
struct TRndTexture;
struct TMatrix4;
struct TParticle;
struct TParticleRenderAttributes;
struct IInstance;
struct TParticlePage;
struct TVector;
struct TFXGroupTemplate;
struct TFXTemplate;
template <class T> struct TArray;
struct TLensFlare;
struct TString;
struct TRndModel;
struct TParticleSynthInterface
{
	// vfptr /* +0x000 */, 25-slot vtable
	static TParticleSynthInterface* GetInterface();
	static void SetInterface(TParticleSynthInterface* pInterface);
	virtual ~TParticleSynthInterface();
	virtual TResource<TRndTexture> Texture_Precache(const char*, bool) = 0;
	virtual void Texture_Uncache(const char*) = 0;
	virtual void Texture_Lock() = 0;
	virtual void Texture_Unlock() = 0;
	virtual int Texture_FrameCount(TResource<TRndTexture>&) = 0;
	virtual void Texture_GetSize(TResource<TRndTexture>&, int&, int&) = 0;
	virtual void SetMatrixSeries(TMatrix4* pMatrices, int nMatrices);
	virtual int Render(const TParticle*, TParticleRenderAttributes&, IInstance*, const TMatrix4&, const TMatrix4&, unsigned short, bool, bool) = 0;
	virtual int Render(const TParticlePage*, TParticleRenderAttributes&, IInstance*, const TMatrix4&, const TMatrix4&, unsigned short, bool) = 0;
	virtual int Render(TVector&, float, TParticleRenderAttributes&, IInstance*, const TMatrix4&, const TMatrix4&, unsigned short) = 0;
	virtual TResource<TFXGroupTemplate> Group_Lock(const char*) = 0;
	virtual bool Group_IsLocked(const char*) = 0;
	virtual TResource<TFXTemplate> Template_Lock(const char*, TFXType) = 0;
	virtual bool Template_Exists(const char* pszTemplateName);
	virtual void RenderEmitterGeometry(int, unsigned int, const TVector&, const TMatrix4&, const TMatrix4&) = 0;
	virtual void GetLensFlareTextures(TArray<char const *>&) = 0;
	virtual TLensFlare* LensFlare_Lock(const char*) = 0;
	virtual TResource<TRndModel> AllocMeshModelInst(const TString&) = 0;
	virtual void FreeMeshModelInst(TResource<TRndModel>&) = 0;
	virtual bool GetMeshVector(TResource<TRndModel>&, const TMatrix4&, TVector&, TVector&) = 0;
	virtual int QueryMeshCount(TResource<TRndModel>&) const = 0;
	virtual const char* QueryMeshName(TResource<TRndModel>&, int) const = 0;
	virtual int QueryBlendShapeCount(TResource<TRndModel>&) const = 0;
	virtual const char* QueryBlendShapeName(TResource<TRndModel>&, int) const = 0;
	static const char* GetTypeName(TFXType anFXType);
};
// Returns the particle interface that is registered with the engine.
inline TParticleSynthInterface* TParticleSynthInterface::GetInterface()
{
	return IStandard->base.pIF->pParticleSynth;
}
// Registers the particle interface that the engine uses from now on.
inline void TParticleSynthInterface::SetInterface(TParticleSynthInterface* pInterface)
{
	IStandard->base.pIF->pParticleSynth = pInterface;
}
// Nothing to release. The engine's pointer to the interface is not cleared.
inline TParticleSynthInterface::~TParticleSynthInterface() // FUNCTION: SHH 0x10fe8b00
{
}
// Does nothing by default; an interface that can draw several copies overrides it.
inline void TParticleSynthInterface::SetMatrixSeries(TMatrix4*, int) // FUNCTION: SHH 0x10fe8b20
{
}
// Always returns false, whether the template exists or not.
inline bool TParticleSynthInterface::Template_Exists(const char*) // FUNCTION: SHH 0x10fe8b30
{
	return false;
}
// Returns the name of an effect type as text, or null for an unknown type.
inline const char* TParticleSynthInterface::GetTypeName(TFXType anFXType) // FUNCTION: SHH 0x10ff7060 // The original caller that emits the inline particle type lookup is unrecovered.
{
	switch (anFXType)
	{
	case FXNONE: return "FXNONE";
	case FXPARTICLE: return "FXPARTICLE";
	case FXMESH: return "FXMESH";
	case FXSTRIP: return "FXSTRIP";
	default: return 0;
	}
}

#endif
