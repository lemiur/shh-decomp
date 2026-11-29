// FXParticleEmitter.cpp -- base particle emitter

#include "FXParticleEmitter.h"
#include "StdArchive.h"

// GLOBAL: SHH 0x11dfc850
TVector TFXParticleEmitter::s_Point;
// GLOBAL: SHH 0x11dfc860
TVector TFXParticleEmitter::s_DirVector;












// TFXParticleEmitter::TFXParticleEmitter
TFXParticleEmitter::TFXParticleEmitter() // STUB: SHH 0x10feab10 // The inline constructor initializers produce a different frame size.
{
	m_nEmissionCap = 0;
	m_fEmissionRate.SetAttribute(5.0f, 0.0f);
	m_Flags = EMIT_TOP | EMIT_BOTTOM | EMIT_ALONG_NORMAL;
	m_Types = tecBase;
	m_liveUntilUntrigger = 0;
	m_EmissionMultipier = 1;
	m_tmParent.Identity();
}
// TFXParticleEmitter::~TFXParticleEmitter
TFXParticleEmitter::~TFXParticleEmitter() // FUNCTION: SHH 0x10feabe0
{

}
// TFXParticleEmitter::Copy
void TFXParticleEmitter::Copy(TFXParticleEmitter* pSrcEmitter) // FUNCTION: SHH 0x10feac00
{
	if (pSrcEmitter)
	{
		m_nEmissionCap = pSrcEmitter->GetEmitCap();
		m_liveUntilUntrigger = pSrcEmitter->GetLiveUntilUntrigger();
		m_fVelocity = pSrcEmitter->GetVelocity();
		m_fEmissionRate = pSrcEmitter->GetEmissionRate();
		// The emitter scratch vectors are shared by all instances.
		GetPoint() = pSrcEmitter->GetPoint();
		GetVector() = pSrcEmitter->GetVector();
		m_Flags = pSrcEmitter->m_Flags;
	}

}
// TFXParticleEmitter::Serialize
void TFXParticleEmitter::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10feacd0
{
	aArchive << m_nEmissionCap;
	if (aArchive.version >= 0xB0025)
		aArchive << m_liveUntilUntrigger;
	else
		m_liveUntilUntrigger = 0;
	m_fVelocity.Serialize(aArchive);
	m_fEmissionRate.Serialize(aArchive);
	if (aArchive.IsReading())
	{
		unsigned int flags;
		aArchive << flags;
		m_Flags = flags;
	}
	else
	{
		unsigned int flags = m_Flags;
		aArchive << flags;
	}







}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10feaec0 ??_ETFXParticleEmitter@@UAEPAXI@Z
// FUNCTION: SHH 0x10feaf00 ??4TFXModAttribute@@QAEAAU0@ABU0@@Z
