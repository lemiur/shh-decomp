// FXParticleCollisionSim.cpp -- particle collision properties and simulation

#include "FXParticleCollisionSim.h"
#include "StdArchive.h"












// TFXParticleCollisionSim::TFXParticleCollisionSim
TFXParticleCollisionSim::TFXParticleCollisionSim() // FUNCTION: SHH 0x11025d60
{
	m_nAngle = EPCA_MIRROR;
	m_fReboundEnergy = 0.0f;
	m_nSampleRate = 1;
	m_fAdditionalLife = 0.0f;
	m_nVersion = 1;
	m_aPhysicsObject = 1;
}
// TFXParticleCollisionSim::~TFXParticleCollisionSim
TFXParticleCollisionSim::~TFXParticleCollisionSim() // FUNCTION: SHH 0x11025dd0
{
}
// TFXParticleCollisionSim::GetCollisionAngle
EFXPCollisionAngle TFXParticleCollisionSim::GetCollisionAngle() // FUNCTION: SHH 0x11025df0
{
	return static_cast<EFXPCollisionAngle>(m_nAngle);
}
// TFXParticleCollisionSim::SetCollisionProps leaves m_nSampleRate as stored.
void TFXParticleCollisionSim::SetCollisionProps(EFXPCollisionAngle aCollisionAngle, int nSampleRate, float fRebound, int aPhysObj) // FUNCTION: SHH 0x11025e10
{
	m_nAngle = aCollisionAngle;
	m_fReboundEnergy = fRebound;
	m_aPhysicsObject = aPhysObj;
}
// TFXParticleCollisionSim::BindCollisionProps leaves aPhysObj untouched.
void TFXParticleCollisionSim::BindCollisionProps(int& nCollisionAngle, float& fRebound, int& nSampleRate, int& aPhysObj) // FUNCTION: SHH 0x11025e40
{
	nCollisionAngle = m_nAngle;
	fRebound = m_fReboundEnergy;
	nSampleRate = m_nSampleRate;
}

// STUB: SHH 0x11025e70 // bool TFXParticleCollisionSim::Simulate(TParticle* pParticle) // The particle layout, collision query and vector response are unresolved.
















































































// TFXParticleCollisionSim::Serialize
void TFXParticleCollisionSim::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x110264c0
{
	aArchive << m_nVersion;
	aArchive << m_nAngle;
	aArchive << m_nSampleRate;
	aArchive << m_fReboundEnergy;
	aArchive << m_fAdditionalLife;
	aArchive << m_fFriction;
	aArchive << m_aPhysicsObject;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11026940 ??_GTFXParticleCollisionSim@@UAEPAXI@Z

// STUB: SHH 0x11026980 ??XTVectorP@@QAEAAU0@M@Z // The TVectorP scale helper and its emitting collision path are unresolved.
