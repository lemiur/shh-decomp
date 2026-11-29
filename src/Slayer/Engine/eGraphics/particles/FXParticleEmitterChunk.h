#ifndef FXPARTICLEEMITTERCHUNK_H
#define FXPARTICLEEMITTERCHUNK_H

#include "FXParticleEmitterObject.h"

struct TFXParticleEmitterChunk : public TFXParticleEmitterObject
{
private:
	TArray<TMatrix4 *>* m_pdEmissionArray;
	int m_nIndex;
public:
	TFXParticleEmitterChunk(TArray<TMatrix4 *>* pdEmissionArray);

	virtual ~TFXParticleEmitterChunk() {}
	virtual bool GetVector(TVector& aPosition, TVector& aVector);
	virtual void UpdateEmitter();
	virtual TVector* GetDims();




};

#endif
