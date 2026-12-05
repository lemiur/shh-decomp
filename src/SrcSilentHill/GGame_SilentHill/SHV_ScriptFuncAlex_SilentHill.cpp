#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_CamComInvestigation.h"
#include "StdRTTI.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_TFlashlight.h"

#include "SHV_IAlex.h"
#include "../../SrcCore/GCore/GObjects/GO.h"





























void char_script_Alex::InitCharacterSpecific() // FUNCTION: SHH 0x10de5990
{
	m_pAlex = rtti_cast<IAlex>(m_owner);
}


// STUB: SHH 0x10de59c0 ?IsSwarmInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.
















// STUB: SHH 0x10de5af0 ?IsAsphyxiaInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.





















// STUB: SHH 0x10de5be0 ?IsSepulcherInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















// STUB: SHH 0x10de5cd0 ?IsBloodBossInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















// STUB: SHH 0x10de5dc0 ?IsAmnionInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















int char_script_Alex::GetAlexCostumeIndex() // FUNCTION: SHH 0x10de5eb0
{
	return IStandard->base.pIF->pStaticParams->costumeIndex;
}



void char_script_Alex::Flashlight_Suspend() // FUNCTION: SHH 0x10de5ed0 // Pending comparison with the retail body.
{
	FV.IsSuspended = true;
}

void char_script_Alex::Flashlight_Release() // FUNCTION: SHH 0x10de5ef0 // Pending comparison with the retail body.
{
	FV.IsSuspended = false;
}

// STUB: SHH 0x10de5f10 ?Flashlight_Init@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.



























































bool char_script_Alex::Flashlight_IsOn() // FUNCTION: SHH 0x10de6140 // Pending comparison with the retail body.
{
	return TFlashlight::m_bOn;
}


void char_script_Alex::Flashlight_Snap() // FUNCTION: SHH 0x10de6150
{
	m_pAlex->m_LightFlashlight.SnapInterpToTarget();
}
void char_script_Alex::Flashlight_SetSourceAndTargetToDefault() // FUNCTION: SHH 0x10de6250
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetSourceTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, m_FlashlightDefaults.sourceOffset);
	m_pAlex->m_LightFlashlight.SetTargetTrackCharRelativeWithCamPitch(m_pAlex, TGO::GetCamera(), m_FlashlightDefaults.targetOffset);

	m_pAlex->m_LightFlashlight.SetTargetModeNormal();
}

void char_script_Alex::Flashlight_SetTargetToPrecision() // FUNCTION: SHH 0x10de62f0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetTargetTrackCharRelativeWithCamPitch(m_pAlex, TGO::GetCamera(), m_FlashlightDefaults.precisionTargetOffset);
}

void char_script_Alex::Flashlight_SetTargetPrecision() // FUNCTION: SHH 0x10de6340
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetTargetTrackObject(TGO::GetCamera(), m_FlashlightDefaults.precisionTargetOffset);
	m_pAlex->m_LightFlashlight.SetTargetModePrecision();
}


void char_script_Alex::Flashlight_SetTargetToLookAt() // FUNCTION: SHH 0x10de63a0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);

	m_pAlex->m_LightFlashlight.SetTargetTrackObject(TGO::GetCamera(), TVector(0.0f, 0.0f, 500.0f));
}

// STUB: SHH 0x10de6410 ?Flashlight_EnableParticleFogHighlighting@char_script_Alex@@UAEX_NM@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
void char_script_Alex::Flashlight_Log(char* message) // FUNCTION: SHH 0x10de6490 // Verify emission of the out-of-line logging helper.
{
	TErrorString error(message);
	Log(error);
}
void char_script_Alex::Flashlight_Enable(bool bEnable) // FUNCTION: SHH 0x10de64f0
{
	if (bEnable != TFlashlight::m_bOn)
	{
		if (bEnable) m_pAlex->m_LightFlashlight.TurnOn();
		else m_pAlex->m_LightFlashlight.TurnOff();
	}
}



void char_script_Alex::Flashlight_SetColor(float rRed, float rGreen, float rBlue) // FUNCTION: SHH 0x10de6560
{
	TRGB newColor(rRed, rGreen, rBlue);

	TFlashlightProperties* pProps = m_pAlex->m_LightFlashlight.GetProperties();
	if (pProps)
	{
		pProps->m_rgbColor = newColor;
		m_pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
	TFlashlightOmniProperties* pOmni = m_pAlex->m_LightFlashlight.GetOmniProperties();
	if (pOmni)
	{
		pOmni->m_color = newColor;
		m_pAlex->m_LightFlashlight.UpdateOmniProperties();
	}
}

void char_script_Alex::Flashlight_SetFOV(float rNewFOV) // FUNCTION: SHH 0x10de6620
{
	TFlashlightProperties* pProperties = m_pAlex->m_LightFlashlight.GetProperties();
	if (pProperties) {
		pProperties->m_fFOV = rNewFOV;
		m_pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
}

void char_script_Alex::Flashlight_EnableFlicker(bool bEnable) // FUNCTION: SHH 0x10de6670
{
	TFlashlightProperties* pProperties = m_pAlex->m_LightFlashlight.GetProperties();
	if (pProperties) {
		pProperties->m_bRandomFlicker = bEnable;
		m_pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
}

void char_script_Alex::Flashlight_EnableDebug(bool bEnable) // FUNCTION: SHH 0x10de66c0
{
	m_pAlex->m_LightFlashlight.SetDebugEnabled(bEnable);
}

void char_script_Alex::Flashlight_SetLightTargetLocation(TVector& pos) // FUNCTION: SHH 0x10de66f0
{
	m_pAlex->m_LightFlashlight.SetTargetTrackWorldPos(pos);
}

void char_script_Alex::Flashlight_SetLightOriginMatrix(TMatrix4& mat) // FUNCTION: SHH 0x10de6720
{
	m_pAlex->m_LightFlashlight.SetSourceTrackWorldMtx(mat);
}
void char_script_Alex::Flashlight_LockRelativeToChar() // FUNCTION: SHH 0x10de6750
{
	m_pAlex->m_LightFlashlight.SetSourceTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, m_FlashlightDefaults.sourceOffset);
	m_pAlex->m_LightFlashlight.m_TargetMtx.ConvertToCharacterJointRelative(m_pAlex, m_pAlex->m_LightFlashlight.m_SourceMtx.GetJoint());
}

void char_script_Alex::Flashlight_UnlockRelativeToChar() // FUNCTION: SHH 0x10de67d0
{
	Flashlight_SetSourceAndTargetToDefault();
}


void char_script_Alex::Flashlight_TargetLockRelativeToEnemyJoint_Interp(int CharID, int nJointID) // FUNCTION: SHH 0x10de67f0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(CharID, false));
	if (pChar)
	{

		m_pAlex->m_LightFlashlight.SetTargetTrackCharacterJoint(pChar, nJointID, TVector(0.0f, 0.0f, 0.0f));
	}
}

void char_script_Alex::Flashlight_TargetLockRelativeToEnemyJoint_NoInterp(int CharID, int nJointID) // FUNCTION: SHH 0x10de6890
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(false);
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(CharID, false));
	if (pChar)
	{

		m_pAlex->m_LightFlashlight.SetTargetTrackCharacterJoint(pChar, nJointID, TVector(0.0f, 0.0f, 0.0f));
	}
}


void char_script_Alex::Flashlight_LockoutCinematicOverride(bool bLockout) // FUNCTION: SHH 0x10de6930
{
	m_pAlex->m_LightFlashlight.LockoutCinematicOverride(bLockout);
}

void char_script_Alex::Inventory_Restore() // FUNCTION: SHH 0x10de6960
{
	m_pAlex->RestoreInventroy();
}

void char_script_Alex::InventoryItem_Restore(const TString& sWeaponName) // FUNCTION: SHH 0x10de6980
{
	m_pAlex->RestoreInventoryItem(sWeaponName);
}







































// STUB: SHH 0x10de69a0 ?InvestigationCamera_SetFOV@char_script_Alex@@QAEXMM@Z // Retail body remains to be reconstructed.

























void char_script_Alex::PreCacheSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10de6a60
{
	m_pAlex->PreCacheSecondaryModel(modelName);
}

void char_script_Alex::LoadSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10de6a80
{
	m_pAlex->LoadSecondaryModel(modelName);
}

void char_script_Alex::SwapForSecondaryModel() // FUNCTION: SHH 0x10de6aa0
{
	m_pAlex->SwapForSecondaryModel();
}
bool char_script_Alex::IsUsingSecondaryModel() // FUNCTION: SHH 0x10de6ac0
{
	return m_pAlex->IsUsingSecondaryModel();
}


void char_script_Alex::PreCacheTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10de6af0
{
	m_pAlex->PreCacheTertiaryModel(modelName);
}

void char_script_Alex::LoadTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10de6b10
{
	m_pAlex->LoadTertiaryModel(modelName);
}

void char_script_Alex::SwapForTertiaryModel() // FUNCTION: SHH 0x10de6b30
{
	m_pAlex->SwapForTertiaryModel();
}
bool char_script_Alex::IsUsingTertiaryModel() // FUNCTION: SHH 0x10de6b50
{
	return m_pAlex->IsUsingTertiaryModel();
}

// FUNCTION: SHH 0x10de70f0 ??$rtti_cast@UTCamComInvestigation@@@@YAPAUTCamComInvestigation@@PAUTRTTI@@@Z
template TCamComInvestigation* rtti_cast<TCamComInvestigation>(TRTTI*);


// STUB: SHH 0x10de6170 ?Flashlight_SetTargetBoneFacing@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6b80 ?IsRadioVisible@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6bd0 ?IsFlashLightVisible@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6c20 ?SetPlayerDied@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
