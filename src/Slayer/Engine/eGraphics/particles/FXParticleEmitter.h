#ifndef FXPARTICLEEMITTER_H
#define FXPARTICLEEMITTER_H

#include "FXModAttribute.h"
#include "StdMathMatrix.h"

struct TOptionsList;

enum TEmitterClass
{
	tecBase = 0,
	tecGeometry = 1,
	tecMesh = 2,
	tecChunks = 3
};

enum
{
	EMIT_SHELL = 0x01,
	EMIT_TOP = 0x02,
	EMIT_BOTTOM = 0x04,
	EMIT_ALONG_NORMAL = 0x08,
	EMIT_NORMAL_INWARD = 0x10
};

struct TFXParticleEmitter
{

protected:
	TEmitterClass m_Types;
	unsigned int m_EmissionMultipier;
	int m_nEmissionCap;
	int m_liveUntilUntrigger;
	TFXModAttribute m_fVelocity;
	TFXModAttribute m_fEmissionRate;
	unsigned int m_Flags;
	TMatrix4 m_tmParent;
	static TVector s_Point;
	static TVector s_DirVector;
	static TVector& GetPoint() { return s_Point; }
	static TVector& GetVector() { return s_DirVector; }
public:
	virtual bool GetVector(TVector&, TVector&) = 0;
	TFXParticleEmitter();

	virtual ~TFXParticleEmitter();
	void Reset();
	void SetNumberToEmit(int);
	void SetVelocity(TFXModAttribute);
	void SetEmissionRate(TFXModAttribute);
	int GetEmitCap() { return m_nEmissionCap; }
	int GetLiveUntilUntrigger() { return m_liveUntilUntrigger; }
	TFXModAttribute& GetVelocity() { return m_fVelocity; }
	TFXModAttribute& GetEmissionRate() { return m_fEmissionRate; }
	void Enable(unsigned int);
	void Disable(unsigned int);
	bool IsEnabled(unsigned int);
	unsigned int GetFlags();
	virtual void Copy(TFXParticleEmitter* pSrcEmitter);
	void UpdateParentMatrix(const TMatrix4& ptmParentMatrix) { m_tmParent = ptmParentMatrix; } // fxparticleemitter.h:85
	virtual void UpdateEmitter() = 0;
	virtual TVector* GetDims() = 0;
	virtual void Serialize(TArchive& aArchive);
	virtual void GetOptionsList(TOptionsList&) = 0;
	int GetEmissionMultiplier() { return m_EmissionMultipier; }
	TEmitterClass GetClassType() { return m_Types; }



};

#endif
