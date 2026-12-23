// FXParticleCollisionSim.cpp -- particle collision properties and simulation
#include "RenderAPI.h"
#include "FXParticleCollisionSim.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdCollision.h"
#include "RndParticle.h"

float TFXParticleCollisionSim::sm_fCollisionDistanceScale = 1.0f;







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
// Returns whether the particle has collision enabled. The world query is off, so no particle ever bounces.
bool TFXParticleCollisionSim::Simulate(TParticle* pParticle) // FUNCTION: SHH 0x11025e70
{
	bool bSuccess = true;

	ASSERT(pParticle);

	if (!(pParticle->flags & 0x10))
	{
		return false;
	}

	TCollision aCollision;
	TVector vNewPt = pParticle->wsPt + pParticle->wsVel * m_fElapsedTime;

	if (0) // Original disables the world collision query here while keeping the response switch.
	{
		pParticle->wsPt = aCollision.contactPoint + aCollision.normal * sm_fCollisionDistanceScale;
		pParticle->normal.Set(aCollision.normal);
		pParticle->wsLifetime += m_fAdditionalLife;

		switch (m_nAngle)
		{
		case EPCA_NONE:
			pParticle->wsVel = aCollision.normal;
			break;
		case EPCA_RETURN:
			{
				float fVel = pParticle->wsVel.Normalize();
				fVel *= m_fReboundEnergy;
				pParticle->wsVel.x = -pParticle->wsVel.x;
				pParticle->wsVel.y = -pParticle->wsVel.y;
				pParticle->wsVel.z = -pParticle->wsVel.z;
				pParticle->wsVel *= fVel;
			}
			break;
		case EPCA_MIRROR:
			{
				float fVel = pParticle->wsVel.Normalize();
				fVel *= m_fReboundEnergy;
				pParticle->wsVel = pParticle->wsVel - TVectorP(aCollision.normal * ((pParticle->wsVel ^ TVectorP(aCollision.normal)) * 2.0f));
				pParticle->wsVel *= fVel;
			}
			break;
		case EPCA_SLIDE:
			break;
		case EPCA_NORMAL:
			{
				float fVel = pParticle->wsVel.Length();
				pParticle->wsVel = aCollision.normal * fVel;
			}
			break;
		case EPCA_ANORMAL:
			{
				float fVel = pParticle->wsVel.Length();
				pParticle->wsVel = aCollision.normal * fVel;
				pParticle->wsVel.x = -pParticle->wsVel.x;
				pParticle->wsVel.y = -pParticle->wsVel.y;
				pParticle->wsVel.z = -pParticle->wsVel.z;
			}
			break;
		}

		pParticle->flags |= 0x20;
		if (m_fReboundEnergy == 0.0)
		{
			pParticle->flags |= 0x09;
			pParticle->flags &= ~0x10;
			pParticle->wsVel = aCollision.normal;
		}
		pParticle->wsLifetimeRcp = (float)(1.0 / pParticle->wsLifetime);
	}

	return bSuccess;
}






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
