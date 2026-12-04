// FXParticleEmitterObject.cpp -- particle emission from geometric volumes


#include "FXParticleEmitterObject.h"
#include "StdArchive.h"
#include "StdRandom.h"
#include "TOptionsList.h"
// These constants are used in the cylinder face weights and shell angle.
#define FX_PI 3.14159274f
#define FX_TWO_PI (2.0f * FX_PI)

#include "TOption.h"













































































































// TFXParticleEmitterObject::TFXParticleEmitterObject
TFXParticleEmitterObject::TFXParticleEmitterObject() // FUNCTION: SHH 0x10fec7d0
{
	m_Width.SetMinimum(0.0f);
	m_Width.SetMaximum(30.0f);
	m_Height.SetMinimum(0.0f);
	m_Height.SetMaximum(30.0f);
	m_Depth.SetMinimum(0.0f);
	m_Depth.SetMaximum(30.0f);
	m_Dims = TVector(1.0f, 1.0f, 1.0f);
	m_iObjectType = eoSphere;
	m_liveUntilUntrigger = 0;
	m_Types = tecGeometry;
}
TFXParticleEmitterObject::~TFXParticleEmitterObject() // FUNCTION: SHH 0x10fec950
{

}
// TFXParticleEmitterObject::Copy
void TFXParticleEmitterObject::Copy(TFXParticleEmitter* pSrcEmitter) // FUNCTION: SHH 0x10fec970
{
	TFXParticleEmitter::Copy(pSrcEmitter);
	if (pSrcEmitter->GetClassType() == tecGeometry)
	{
		TFXParticleEmitterObject* pSrcObject = static_cast<TFXParticleEmitterObject*>(pSrcEmitter);
		m_iObjectType = pSrcObject->m_iObjectType;
		m_Width = pSrcObject->m_Width;
		m_Height = pSrcObject->m_Height;
		m_Depth = pSrcObject->m_Depth;
	}
}


// STUB: SHH 0x10feca00 // void TFXParticleEmitterObject::GenerateBox() // The box face selection and bounds branches are unresolved.























































































// TFXParticleEmitterObject::GenerateSphere
void TFXParticleEmitterObject::GenerateSphere() // FUNCTION: SHH 0x10fecf70
{
	TVector aPoint = TRandom::RandNormal();
	GetPoint() = aPoint;
	if (!(m_Flags & EMIT_SHELL))
		GetPoint() *= TRandom::Rand(1.0f);

	if ((m_Flags & EMIT_TOP) || (m_Flags & EMIT_BOTTOM))
	{
		GetPoint() = GetPoint() * m_Dims;
		if (!(m_Flags & EMIT_TOP) && GetPoint().y > 0.0f)
			GetPoint().y = 0.0f - GetPoint().y;
		if (!(m_Flags & EMIT_BOTTOM) && GetPoint().y < 0.0f)
			GetPoint().y = 0.0f - GetPoint().y;
	}
	else
		GetPoint().Zero();

	if (m_Flags & EMIT_ALONG_NORMAL)
	{
		TFXParticleEmitter::GetVector() = GetPoint();
		TFXParticleEmitter::GetVector().Normalize();
		if (m_Flags & EMIT_NORMAL_INWARD)
			TFXParticleEmitter::GetVector() *= -1.0f;
	}
	else
		TFXParticleEmitter::GetVector() = TRandom::RandNormal();
}
























// TFXParticleEmitterObject::GeneratePlane
void TFXParticleEmitterObject::GeneratePlane() // FUNCTION: SHH 0x10fed180
{
	GetPoint().x = TRandom::RandInRange(-m_Dims.x, m_Dims.x);
	GetPoint().y = 0.0f;
	GetPoint().z = TRandom::RandInRange(-m_Dims.z, m_Dims.z);
	if (m_Flags & EMIT_ALONG_NORMAL)
	{
		TFXParticleEmitter::GetVector().Set(0.0f, 1.0f, 0.0f);
		if (m_Flags & EMIT_NORMAL_INWARD)
			TFXParticleEmitter::GetVector().y *= -1.0f;
	}
	else
		TFXParticleEmitter::GetVector() = TRandom::RandNormal();
}






// TFXParticleEmitterObject::CylinderShellEmission
void TFXParticleEmitterObject::CylinderShellEmission(TVector& vPoint, TVector& vDirection, float fRandom) // FUNCTION: SHH 0x10fed2b0
{
	vPoint.y = m_Dims.y * (1.0f - fRandom) + (-m_Dims.y) * fRandom;
	float fAngle = TRandom::Rand(FX_TWO_PI);
	vPoint.x = cosf(fAngle);
	vPoint.z = sinf(fAngle);

	vDirection.x = vPoint.x;
	vDirection.y = 0.0f;
	vDirection.z = vPoint.z;

	switch (m_iObjectType)
	{
		case eoCylinder:
			vPoint.x *= m_Dims.x;
			vPoint.z *= m_Dims.z;
			break;
		case eoCone:
			vPoint.x *= m_Dims.x * fRandom;
			vPoint.z *= m_Dims.z * fRandom;
			break;
	}
}





// TFXParticleEmitterObject::DiskEmission
void TFXParticleEmitterObject::DiskEmission(TVector& vPoint, TVector& vDirection) // FUNCTION: SHH 0x10fed430
{
	TVector2 vcPnt = TRandom::RandInUnitCircle();
	GetPoint().x = vcPnt.x * m_Dims.x;
	GetPoint().z = vcPnt.y * m_Dims.z;
	GetPoint().y = m_Dims.y;
	TFXParticleEmitter::GetVector().Set(0.0f, 1.0f, 0.0f);
}




// TFXParticleEmitterObject::GenerateCylinder
void TFXParticleEmitterObject::GenerateCylinder() // FUNCTION: SHH 0x10fed4d0
{
	float fTotal = 0.0f;
	float fTop = 0.0f;
	float fBottom = 0.0f;
	float fShell = 0.0f;

	if ((m_Flags & EMIT_TOP) && m_iObjectType != eoCone)
		fTotal = fTop = FX_PI;
	if (m_Flags & EMIT_BOTTOM)
		fTotal = fBottom = fTotal + FX_PI;
	if (m_Flags & EMIT_SHELL)
		fTotal = fShell = fTotal + m_Dims.y * FX_TWO_PI;

	float fRandom = TRandom::Rand(fTotal);
	if (fRandom < fTop)
	{
		DiskEmission(GetPoint(), TFXParticleEmitter::GetVector());
	}
	else if (fRandom < fBottom)
	{
		DiskEmission(GetPoint(), TFXParticleEmitter::GetVector());
		GetPoint().y *= -1.0f;
		TFXParticleEmitter::GetVector().y *= -1.0f;
	}
	else
		CylinderShellEmission(GetPoint(), TFXParticleEmitter::GetVector(), TRandom::Rand(1.0f));

	if (!(m_Flags & EMIT_ALONG_NORMAL))
		TFXParticleEmitter::GetVector() = TRandom::RandNormal();

	if (m_Flags & EMIT_NORMAL_INWARD)
		TFXParticleEmitter::GetVector() *= -1.0f;
}




















// TFXParticleEmitterObject::GetVector
bool TFXParticleEmitterObject::GetVector(TVector& aPosition, TVector& aVector) // STUB: SHH 0x10fed6f0 // The aligned vector temporary differs from retail.
{
	bool bResult = true;
	switch (m_iObjectType)
	{
		case eoRectangle:
			GenerateBox();
			break;
		case eoPlane:
			GeneratePlane();
			break;
		case eoSphere:
			GenerateSphere();
			break;
		case eoCylinder:
			GenerateCylinder();
			break;
		case eoCone:
			GenerateCylinder();
			break;
		default:
			bResult = false;
			break;
	}
	aPosition = GetPoint();
	aVector = TFXParticleEmitter::GetVector();
	return bResult;
}





// TFXParticleEmitterObject::UpdateEmitter
void TFXParticleEmitterObject::UpdateEmitter() // STUB: SHH 0x10fed7d0 // The inlined modulator results use different temporary slots.
{
	if (m_nEmissionCap == 0 && m_liveUntilUntrigger)
		m_nEmissionCap = 1;
	m_Dims.x = m_Width.Result();
	m_Dims.y = m_Height.Result();
	m_Dims.z = m_Depth.Result();
	m_fTempVelocity = m_fVelocity.Result();





}
// TFXParticleEmitterObject::Serialize
void TFXParticleEmitterObject::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10fed930
{
	if (m_nEmissionCap == 0 && m_liveUntilUntrigger)
		m_liveUntilUntrigger = 0;
	TFXParticleEmitter::Serialize(aArchive);
	aArchive << m_iObjectType;
	m_Width.Serialize(aArchive);
	m_Height.Serialize(aArchive);
	m_Depth.Serialize(aArchive);
	if (m_nEmissionCap == 0 && m_liveUntilUntrigger)
		m_liveUntilUntrigger = 0;

















}

// STUB: SHH 0x10feb800 (no PDB evidence: ?GetOptionsList@TFXParticleEmitterObject@@UAEXAAUTOptionsList@@@Z) // The PC options-list construction API is unresolved.

// STUB: SHH 0x10febe70 (no PDB evidence: ?GetEmitterOptionsList@TFXParticleEmitterObject@@QAEXAAUTOptionsList@@@Z) // The emitter options-list entries and defaults are unresolved.

// STUB: SHH 0x10fec540 (no PDB evidence: ?GetFlagOptionsList@TFXParticleEmitterObject@@QAEXAAUTOptionsList@@@Z) // The options-list flags and entry layout are unresolved.

void TFXParticleEmitterObject::GetVelocityOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10fec710
{
	aOptionsList.Opt_AddMod("Velocity", m_fVelocity, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("This is the speed at which a particle is emitted.  Once emitted, the velocity of an individual particle cannot be changed.  Seeing this means that Directly Control Velocity is disabled.");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10fee270 ??_GTFXParticleEmitterObject@@UAEPAXI@Z
