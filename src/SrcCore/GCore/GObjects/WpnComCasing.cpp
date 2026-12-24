#include "RenderAPI.h"
#include "WpnComCasing.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../../GMesh/GMAttachment.h"
#include "GO.h"
#include "ICharacter.h"
#include "IShellCasingManager.h"
#include "VariableOperationNames.h"










// Starts with default speed, spin and physics values. Instant ejection is off, so no casings appear until the
// weapon's XML turns it on.
TWeaponComponentCasing::TWeaponComponentCasing() : m_ejectInstantly(false), m_speedMin(1.0f), m_speedMax(10.0f), m_cylRadius(0.25f), m_cylHeight(1.0f), m_spinMin(0.0f), m_spinMax(2.0f), m_stopTime(25.0f), m_deathTime(60.0f), m_mass(6.5f), m_friction(0.6f), m_angularDamping(0.75f), m_linearDamping(0.75f), m_minVelForSfx(70.0f), m_restitution(0.4f) // FUNCTION: SHH 0x1045b520
{
}
// Precaches the casing model named by the "ModelName" attribute; case does not matter in attribute names.
void TWeaponComponentCasing::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045b690
{
	TString modelName;
	f.XML_Attr("modelName", modelName);
	IStandard->base.pIF->pRes->PreCache(modelName, RESOURCETYPE_MODEL, 0);
}
// Reads or writes the casing's model, eject point, launch speed and spin, physics values and landing sound.
void TWeaponComponentCasing::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045b720
{
	f.XML_Attr("EjectInstantly", m_ejectInstantly);
	f.XML_Attr("ModelName", m_modelName);
	f.XML_Attr("AttachmentName", m_attachmentName);
	f.XML_Attr("SpeedMin", m_speedMin);
	f.XML_Attr("SpeedMax", m_speedMax);
	f.XML_Attr("SpinMin", m_spinMin);
	f.XML_Attr("SpinMax", m_spinMax);
	f.XML_Attr("CylRadius", m_cylRadius);
	f.XML_Attr("CylHeight", m_cylHeight);
	f.XML_Attr("StopTime", m_stopTime);
	f.XML_Attr("DeathTime", m_deathTime);
	f.XML_Attr("Mass", m_mass);
	f.XML_Attr("Friction", m_friction);
	f.XML_Attr("AngularDamping", m_angularDamping);
	f.XML_Attr("LinearDamping", m_linearDamping);
	f.XML_Attr("SfxName", m_sfxName);
	f.XML_Attr("MinVelForSfx", m_minVelForSfx);
	f.XML_Attr("Restitution", m_restitution);
}
// Loads the casing model and warns if it is missing or not specified. Always returns true.
bool TWeaponComponentCasing::Init(IWeapon* owner) // FUNCTION: SHH 0x1045b8a0
{
	TWeaponComponentBase::Init(owner);
	if (m_modelName.Length())
	{
		IStandard->base.pIF->Res()->GetResource(m_pModel, m_modelName, RESOURCETYPE_MODEL);
		IStandard->base.pIF->Res()->Lock(m_pModel.m_pResBase, 0);
		if (!m_pModel.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("Couldn't load shell casing model: %s", *m_modelName));
		}
	}
	else
	{
		Warning(WARNING_Scripting, TString("Didn't specify a shell casing model.  Kinda missed the point there."));
	}
	return true;
}

// Throws a casing out of the weapon when it shoots, if instant ejection is on. The casing also gets the
// shooter's velocity. Returns false for all other actions.
bool TWeaponComponentCasing::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045bb50
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_SHOOT:
		if (m_ejectInstantly)
		{
			const TGMAttachment* pAttachment = GetOwner()->Attachment_Get(TIDString(m_attachmentName), false);
			TMatrix4 mtx;
			if (!pAttachment)
			{
				Warning(WARNING_Scripting, TString("Can't find shell casing ejection attachment point \"%s\" on weapon, using muzzle.", *m_attachmentName));
				pAttachment = GetOwner()->Attachment_Get(TIDString("ATT_FXGunMuzzle"), false);
				mtx = pAttachment->GetWorld();
				mtx.rl.y += 5.0;
			}
			else
			{
				mtx = pAttachment->GetWorld();
			}
			// NOTE: The original fetches GetWorld() again into mtx before computing velocity.
			mtx = pAttachment->GetWorld();

			float speed = TGO::RandInRange(m_speedMin, m_speedMax);
			TMatrix3 weaponWorldMatrix(*GetOwner()->Mtx_GetWorld().Get_Matrix3());
			TVector linVel(0.5f, 0.8f, 0.0f);
			linVel.Normalize();
			linVel = weaponWorldMatrix * linVel;
			linVel.Normalize();
			linVel *= speed;

			TVector currentVel(0.0f, 0.0f, 0.0f);
			if (GetOwner() && GetOwner()->GetAttackOwningCharacter())
			{
				currentVel = GetOwner()->GetAttackOwningCharacter()->GetInstantanousVelocity();
			}
			linVel = linVel + currentVel;

			TVector angVel(
				TGO::RandInRange(m_spinMin, m_spinMax),
				TGO::RandInRange(m_spinMin, m_spinMax),
				TGO::RandInRange(m_spinMin, m_spinMax));

			if (m_pModel.IsPtrValid() && IShellCasingManager::GetSingleton())
			{
				static_cast<IShellCasingManager*>(IShellCasingManager::GetSingleton())->CreateShellCasing(
					m_pModel, pAttachment->GetWorld(), linVel, angVel,
					m_cylRadius, m_cylHeight, m_stopTime, m_deathTime,
					m_mass, m_friction, m_angularDamping, m_linearDamping,
					m_sfxName, m_minVelForSfx, m_restitution);
			}
		}
		return true;
	default:
		return false;
	}
}




// Does nothing and returns false, so IWeapon::EndAction() reports a failure for every weapon that has this
// component.
bool TWeaponComponentCasing::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1045c440
{
	return false;
}
// Does nothing; the shell casing manager looks after the casings.
void TWeaponComponentCasing::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045c450
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1045cac0 ??_ETWeaponComponentCasing@@UAEPAXI@Z
// FUNCTION: SHH 0x1045cb00 ??1TWeaponComponentCasing@@UAE@XZ
// FUNCTION: SHH 0x1045c9a0 ?XML_GetInstName@TWeaponComponentCasing@@UBEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045c9c0 ?GetTypeInfo@TWeaponComponentCasing@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045c9f0 ?IsTypeOf@TWeaponComponentCasing@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045ca70 ?GetParentTypeInfo@TWeaponComponentCasing@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045caa0 ?GetTypeName@TWeaponComponentCasing@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
