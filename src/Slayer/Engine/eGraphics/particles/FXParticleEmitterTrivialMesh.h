#ifndef FXPARTICLEEMITTERTRIVIALMESH_H
#define FXPARTICLEEMITTERTRIVIALMESH_H

#include "FXParticleEmitter.h"
#include "StdString.h"

struct TFXMeshInstance;

struct TFXParticleEmitterTrivialMesh : public TFXParticleEmitter
{
private:
	TString m_strMeshFilename;
	TFXMeshInstance* m_pFXMesh;
public:
	TFXParticleEmitterTrivialMesh(TFXMeshInstance* pFXMeshInst);

	virtual ~TFXParticleEmitterTrivialMesh();
	virtual bool GetVector(TVector& aPosition, TVector& aDirection);
	virtual void UpdateEmitter();
	virtual TVector* GetDims() { return 0; } // FUNCTION: SHH 0x10fee440
	virtual void SetMesh(TFXMeshInstance* pFXMeshInst);
	virtual void GetOptionsList(TOptionsList&) {} // FUNCTION: SHH 0x10fee450


};

#endif
