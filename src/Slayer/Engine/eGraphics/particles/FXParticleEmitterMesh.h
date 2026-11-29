#ifndef FXPARTICLEEMITTERMESH_H
#define FXPARTICLEEMITTERMESH_H

#include "FXParticleEmitter.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndModel;

struct TFXParticleEmitterMesh : public TFXParticleEmitter
{
private:
	bool m_bWarned;
protected:
	TResource<TRndModel> m_pMesh;
public:
	TFXParticleEmitterMesh();

	virtual bool GetVector(TVector& aPosition, TVector& aVector);
	virtual void UpdateEmitter() {} // FUNCTION: SHH 0x10feb7a0
	virtual TVector* GetDims();
	virtual void SetMesh(TResource<TRndModel>& pMeshInstance);
	virtual TResource<TRndModel>& GetMesh();
	virtual void GetOptionsList(TOptionsList&) {} // FUNCTION: SHH 0x10feb7b0




};

#endif
