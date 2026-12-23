// FXParticleEmitterObject.cpp -- particle emission from geometric volumes


#include "FXParticleEmitterObject.h"
#include "StdArchive.h"
#include "StdRandom.h"
#include "TOptionsList.h"
// These constants are used in the cylinder face weights and shell angle.
#define FX_PI 3.14159274f
#define FX_TWO_PI (2.0f * FX_PI)

#include "TOption.h"

TArray<TString> TFXParticleEmitterObject::m_strEmitterTypes;
TArray<TString> TFXParticleEmitterObject::m_strLiveUntilUntriggerTypes;
// Exposes all emitter settings to the editor in one list, without help texts.
void TFXParticleEmitterObject::GetOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10feb800
{
	if (!m_strEmitterTypes.Length())
	{
		m_strEmitterTypes.Add("Sphere");
		m_strEmitterTypes.Add("Plane");
		m_strEmitterTypes.Add("Box");
		m_strEmitterTypes.Add("Cylinder");
		m_strEmitterTypes.Add("Cone");
	}
	if (!m_strLiveUntilUntriggerTypes.Length())
	{
		m_strLiveUntilUntriggerTypes.Add("Off");
		m_strLiveUntilUntriggerTypes.Add("Mirror");
		m_strLiveUntilUntriggerTypes.Add("Repeat");
		m_strLiveUntilUntriggerTypes.Add("Constant");
	}
	aOptionsList.Opt_AddInteger("Creation Maximum", m_nEmissionCap, 0, 0x7fffffff, 0);
	aOptionsList.Opt_AddIntDropList("Live Until Untrigger", m_liveUntilUntrigger, m_strLiveUntilUntriggerTypes, 0);
	aOptionsList.Opt_AddMod("Emission Rate", m_fEmissionRate, -1e38f, 1e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIntDropList("Emitter Shape", reinterpret_cast<int&>(m_iObjectType), m_strEmitterTypes, 0);
	aOptionsList.Opt_AddGroupPush("Emitter Size", 0);
	aOptionsList.Opt_AddMod("Width", m_Width, -1e38f, 1e38f, "%0.2f", 0);
	aOptionsList.Opt_AddMod("Height", m_Height, -1e38f, 1e38f, "%0.2f", 0);
	aOptionsList.Opt_AddMod("Depth", m_Depth, -1e38f, 1e38f, "%0.2f", 0);
	aOptionsList.Opt_AddGroupPop("Emitter Size", 0);
	aOptionsList.Opt_AddFlagBit("Cap - Top", m_Flags, EMIT_TOP, 0);
	aOptionsList.Opt_AddFlagBit("Cap - Bottom", m_Flags, EMIT_BOTTOM, 0);
	aOptionsList.Opt_AddFlagBit("Normal - Direction", m_Flags, EMIT_ALONG_NORMAL, 0);
	aOptionsList.Opt_AddFlagBit("Normal - Flip", m_Flags, EMIT_NORMAL_INWARD, 0);
	aOptionsList.Opt_AddFlagBit("Surface", m_Flags, EMIT_SHELL, 0);
	aOptionsList.Opt_AddMod("Initial Velocity", m_fVelocity, -1e38f, 1e38f, "%0.2f", 0);
}
// Exposes the emission limit, rate, shape and size to the editor, with help texts.
void TFXParticleEmitterObject::GetEmitterOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10febe70
{
	if (!m_strEmitterTypes.Length())
	{
		m_strEmitterTypes.Add("Sphere");
		m_strEmitterTypes.Add("Plane");
		m_strEmitterTypes.Add("Box");
		m_strEmitterTypes.Add("Cylinder");
		m_strEmitterTypes.Add("Cone");
	}
	if (!m_strLiveUntilUntriggerTypes.Length())
	{
		m_strLiveUntilUntriggerTypes.Add("Off");
		m_strLiveUntilUntriggerTypes.Add("Mirror");
		m_strLiveUntilUntriggerTypes.Add("Repeat");
		m_strLiveUntilUntriggerTypes.Add("Constant");
	}
	aOptionsList.Opt_AddInteger("Creation Maximum", m_nEmissionCap, 0, 0x7fffffff, 0)->SetHelpText("The maximum number of total particles to emit.  Once this maximum is reached, the particle system is deactivated.  0 = Unlimited.");
	aOptionsList.Opt_AddIntDropList("Live Until Untrigger", m_liveUntilUntrigger, m_strLiveUntilUntriggerTypes, 0)->SetHelpText("This influences the alpha of particles.  Usually you want it off.");
	aOptionsList.Opt_AddMod("Emission Rate", m_fEmissionRate, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("The total number of particles to emit every second.");
	aOptionsList.Opt_AddIntDropList("Emitter Shape", reinterpret_cast<int&>(m_iObjectType), m_strEmitterTypes, 0)->SetHelpText("The shape of the volume from which particles can be emitted.");
	aOptionsList.Opt_AddGroupPush("Emitter Size", 0)->SetHelpText("The size of the emitting volume.");
	aOptionsList.Opt_AddMod("Width", m_Width, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("The width of the emitting volume (X-Axis)");
	aOptionsList.Opt_AddMod("Height", m_Height, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("The height of the emitting volume (Y-Axis)");
	aOptionsList.Opt_AddMod("Depth", m_Depth, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("The depth of the emitting volume (Z-Axis)");
	aOptionsList.Opt_AddGroupPop("Emitter Size", 0);
}
// Exposes the switches for top, bottom, surface-only and normal-direction emission, with help texts.
void TFXParticleEmitterObject::GetFlagOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10fec540
{
	aOptionsList.Opt_AddFlagBit("Cap - Top", m_Flags, EMIT_TOP, 0)->SetHelpText("When enabled, the top half of the emitting volume will emit particles (shape-permitting).");
	aOptionsList.Opt_AddFlagBit("Cap - Bottom", m_Flags, EMIT_BOTTOM, 0)->SetHelpText("When enabled, the bottom half of the emitting volume will emit particles (shape-permitting).");
	aOptionsList.Opt_AddFlagBit("Normal - Direction", m_Flags, EMIT_ALONG_NORMAL, 0)->SetHelpText("When enabled, the initial vector of a particle is determined by the normal of the location it was spawned from in the emitter.");
	aOptionsList.Opt_AddFlagBit("Normal - Flip", m_Flags, EMIT_NORMAL_INWARD, 0)->SetHelpText("When enabled, all particle starting directions are reversed.  This effectively causes particles to move in towards the emitter.");
	aOptionsList.Opt_AddFlagBit("Surface", m_Flags, EMIT_SHELL, 0)->SetHelpText("When enabled, particles will only spawn on the surface of the emitting volume.");
}
// Exposes only the initial particle speed, with its help text.
void TFXParticleEmitterObject::GetVelocityOptionsList(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10fec710
{
	aOptionsList.Opt_AddMod("Velocity", m_fVelocity, -1e38f, 1e38f, "%0.2f", 0)->SetHelpText("This is the speed at which a particle is emitted.  Once emitted, the velocity of an individual particle cannot be changed.  Seeing this means that Directly Control Velocity is disabled.");
}

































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

// Picks a random point and direction for a box. In surface mode the two caps give points on the +Z side.
void TFXParticleEmitterObject::GenerateBox() // FUNCTION: SHH 0x10feca00
{
	GetPoint() = TVector(0.0f, 0.0f, 0.0f);
	TFXParticleEmitter::GetVector() = TRandom::RandNormal();
	if (m_Flags & EMIT_SHELL)
	{
		int nSides = 4;
		if (m_Flags & EMIT_TOP)
			nSides++;
		if (m_Flags & EMIT_BOTTOM)
			nSides++;
		int iSide = TRandom::RandInt(nSides);
		GetPoint().x = TRandom::RandInRange(-m_Dims.x, m_Dims.x);
		GetPoint().y = TRandom::RandInRange(-m_Dims.y, m_Dims.y);
		GetPoint().z = m_Dims.z;
		if (m_Flags & EMIT_ALONG_NORMAL)
		{
			TFXParticleEmitter::GetVector().Set(0.0f, 0.0f, 1.0f);
			if (m_Flags & EMIT_NORMAL_INWARD)
				TFXParticleEmitter::GetVector().z *= -1.0;
		}
		else
			TFXParticleEmitter::GetVector() = TRandom::RandNormal();

		switch (iSide)
		{
			case 1:
				GetPoint().z *= -1.0;
				TFXParticleEmitter::GetVector().z *= -1.0;
				break;
			case 2:
				GetPoint().Set(GetPoint().z, GetPoint().y, GetPoint().x);
				TFXParticleEmitter::GetVector().Set(TFXParticleEmitter::GetVector().z, TFXParticleEmitter::GetVector().y, TFXParticleEmitter::GetVector().x);
				break;
			case 3:
				GetPoint().Set(-GetPoint().z, GetPoint().y, GetPoint().x);
				TFXParticleEmitter::GetVector().Set(-TFXParticleEmitter::GetVector().z, TFXParticleEmitter::GetVector().y, TFXParticleEmitter::GetVector().x);
				break;
		}
	}
	else
	{
		GetPoint().x = TRandom::RandInRange(-m_Dims.x, m_Dims.x);
		GetPoint().y = TRandom::RandInRange(-m_Dims.y, m_Dims.y);
		GetPoint().z = TRandom::RandInRange(-m_Dims.z, m_Dims.z);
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
}























































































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
bool TFXParticleEmitterObject::GetVector(TVector& aPosition, TVector& aVector) // FUNCTION: SHH 0x10fed6f0
{
	bool bSuccess = true;
	TVector rVector; // Unused local recorded in X360 PDB (r1+0x60); forces 16-byte stack alignment.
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
			bSuccess = false;
			break;
	}
	aPosition = GetPoint();
	aVector = TFXParticleEmitter::GetVector();
	return bSuccess;
}





// TFXParticleEmitterObject::UpdateEmitter
void TFXParticleEmitterObject::UpdateEmitter() // FUNCTION: SHH 0x10fed7d0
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














































































// Compiler-generated in this object:
// FUNCTION: SHH 0x10fee270 ??_GTFXParticleEmitterObject@@UAEPAXI@Z
