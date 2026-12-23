#ifndef FXPARTICLECOLLISIONSIM_H
#define FXPARTICLECOLLISIONSIM_H
#include <exception>
#include "FXParticleSim.h"

enum EFXPCollisionAngle
{
	EPCA_NONE = 0,
	EPCA_RETURN = 1,
	EPCA_MIRROR = 2,
	EPCA_SLIDE = 3,
	EPCA_NORMAL = 4,
	EPCA_ANORMAL = 5
};

struct TFXParticleCollisionSim : public TFXParticleSim
{
	static float sm_fCollisionDistanceScale;
	RTTI_DECLARE_NO_ID(TFXParticleCollisionSim, TFXParticleSim) // FUNCTION: SHH 0x11026790 // FUNCTION: SHH 0x110267c0 // FUNCTION: SHH 0x110268e0 // FUNCTION: SHH 0x11026910
private:
	int m_nVersion;
public:
	int m_nAngle;
	int m_nSampleRate;
	float m_fReboundEnergy;
	float m_fAdditionalLife;
	float m_fFriction;
	int m_aPhysicsObject;
	TFXParticleCollisionSim();

	virtual ~TFXParticleCollisionSim();
	virtual void SetCollisionProps(EFXPCollisionAngle aCollisionAngle, int nSampleRate, float fRebound, int aPhysObj);
	virtual void BindCollisionProps(int& nCollisionAngle, float& fRebound, int& nSampleRate, int& aPhysObj);
	virtual EFXPCollisionAngle GetCollisionAngle();
	virtual bool Simulate(TParticle* pParticle);
	virtual int GetClassID() { return 0; } // FUNCTION: SHH 0x11026930
	virtual void Serialize(TArchive& aArchive);



};

#endif
