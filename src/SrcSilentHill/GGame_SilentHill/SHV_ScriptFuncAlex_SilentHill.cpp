#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_CamComInvestigation.h"
#include "StdRtti.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_TFlashlight.h"
#include "SHV_IAlex.h"
#include "SHV_IType.h"
#include "SHV_ISepulcher.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "AI.h"
#include "../../SrcCore/GCore/GObjects/TargetFinder.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"



















// Stores the owner as an IAlex, which the flashlight, inventory and model functions of this script work on.
void char_script_Alex::InitCharacterSpecific() // FUNCTION: SHH 0x10de5990
{
	m_pAlex = rtti_cast<IAlex>(m_owner);
}
// Returns true if a living Swarm that Alex's AI counts as an enemy is less than 260 units away from him.
bool char_script_Alex::IsSwarmInTargetList() // FUNCTION: SHH 0x10de59c0
{
	const TArray<unsigned int>& dChar = m_owner->GetAI()->GetWorkingMemory()->GetCachedEnemies(m_owner->GetAI());

	for (int i = 0; i < dChar.Length(); ++i)
	{
		IObject* pTarget = TGO::GetObject(dChar[i], false);

		if (pTarget && pTarget->IsTypeOf(ISwarm::GetRTTI()))
		{
			TVector diff = pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
			if (diff.LengthSquared() < 67600.0)
				return true;
		}
	}

	return false;
}
// Returns true if Asphyxia is among the targets that Alex's target finder has found.
bool char_script_Alex::IsAsphyxiaInTargetList() // FUNCTION: SHH 0x10de5af0
{
	int numProspects = m_scriptData->m_pTargetFinder->NumProspects(0);

	for (int i = 0; i < numProspects; ++i)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, i);

		if (pProspect)
		{
			IObject* pTarget = TGO::GetObject(pProspect->id, false);

			if (pTarget && pTarget->IsTypeOf(IAsphyxia::GetRTTI()))
			{
				return true;
			}
		}
	}

	return false;
}
// Returns true if Sepulcher is among the targets that Alex's target finder has found.
bool char_script_Alex::IsSepulcherInTargetList() // FUNCTION: SHH 0x10de5be0
{
	int numProspects = m_scriptData->m_pTargetFinder->NumProspects(0);

	for (int i = 0; i < numProspects; ++i)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, i);

		if (pProspect)
		{
			IObject* pTarget = TGO::GetObject(pProspect->id, false);

			if (pTarget && pTarget->IsTypeOf(ISepulcher::GetRTTI()))
			{
				return true;
			}
		}
	}

	return false;
}
// Returns true if the Blood Boss is among the targets that Alex's target finder has found.
bool char_script_Alex::IsBloodBossInTargetList() // FUNCTION: SHH 0x10de5cd0
{
	int numProspects = m_scriptData->m_pTargetFinder->NumProspects(0);

	for (int i = 0; i < numProspects; ++i)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, i);

		if (pProspect)
		{
			IObject* pTarget = TGO::GetObject(pProspect->id, false);

			if (pTarget && pTarget->IsTypeOf(IBloodBoss::GetRTTI()))
			{
				return true;
			}
		}
	}

	return false;
}
// Returns true if Amnion is among the targets that Alex's target finder has found.
bool char_script_Alex::IsAmnionInTargetList() // FUNCTION: SHH 0x10de5dc0
{
	int numProspects = m_scriptData->m_pTargetFinder->NumProspects(0);

	for (int i = 0; i < numProspects; ++i)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, i);

		if (pProspect)
		{
			IObject* pTarget = TGO::GetObject(pProspect->id, false);

			if (pTarget && pTarget->IsTypeOf(IAmnion::GetRTTI()))
			{
				return true;
			}
		}
	}

	return false;
}
// Returns the number of the costume chosen for Alex in the startup parameters.
int char_script_Alex::GetAlexCostumeIndex() // FUNCTION: SHH 0x10de5eb0
{
	return IStandard->base.pIF->pStaticParams->costumeIndex;
}


// Marks the flashlight as suspended. Nothing reads the mark, so this has no effect.
void char_script_Alex::Flashlight_Suspend() // FUNCTION: SHH 0x10de5ed0
{
	FV.IsSuspended = true;
}
// Clears the "suspended" mark set by Flashlight_Suspend, which has no effect either.
void char_script_Alex::Flashlight_Release() // FUNCTION: SHH 0x10de5ef0
{
	FV.IsSuspended = false;
}
// Sets up the default aim of the flashlight: from its joint on Alex to a point 480 units ahead of him.
void char_script_Alex::Flashlight_Init() // FUNCTION: SHH 0x10de5f10
{
	float fFarDistance = 480.0f;


	m_pAlex->m_LightFlashlight.m_SourceMtx.SetCharacter(0);



	TVector FarGoodVec(204.0f, 108.0f, 1680.0f);
	float fFarDistRatioToGood = fFarDistance / 1680.0;






	m_FlashlightDefaults.sourceJointName.Set("bind_flashlight");
	m_FlashlightDefaults.sourceOffset.Set(-1.9f, -2.924965f, 0.0f);

	m_FlashlightDefaults.targetOffset.Set(FarGoodVec * fFarDistRatioToGood);
	m_FlashlightDefaults.targetCameraOffset.Set(0.0f, 0.0f, fFarDistance);


	m_FlashlightDefaults.precisionTargetOffset.Set(42.0f, 0.0f, fFarDistance);
	m_FlashlightDefaults.fDistToTarget = m_FlashlightDefaults.targetOffset.Length();



























	m_pAlex->m_LightFlashlight.SetSourceTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, m_FlashlightDefaults.sourceOffset);
	m_pAlex->m_LightFlashlight.SetTargetTrackCharRelativeWithCamPitch(m_pAlex, TGO::GetCamera(), m_FlashlightDefaults.targetOffset);

	m_pAlex->m_LightFlashlight.SetTargetModeNormal();

}
// Returns true while the flashlight is switched on.
bool char_script_Alex::Flashlight_IsOn() // FUNCTION: SHH 0x10de6140
{
	return TFlashlight::m_bOn;
}

// Ends the flashlight's current swing at once by moving the light to its new target.
void char_script_Alex::Flashlight_Snap() // FUNCTION: SHH 0x10de6150
{
	m_pAlex->m_LightFlashlight.SnapInterpToTarget();
}
// Lets the light swing until it points along the flashlight itself, so that it follows the animation.
void char_script_Alex::Flashlight_SetTargetBoneFacing() // FUNCTION: SHH 0x10de6170
{
	m_pAlex->m_LightFlashlight.m_TargetMtx.ConvertToCharacterJointRelative(m_pAlex, m_pAlex->m_LightFlashlight.m_SourceMtx.GetJoint());
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	TVector offset = m_FlashlightDefaults.sourceOffset;
	offset.y = -24.0f;
	m_pAlex->m_LightFlashlight.SetTargetTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, offset);
}
// Attaches the light to its joint on Alex again and swings it back to the normal target ahead of him.
void char_script_Alex::Flashlight_SetSourceAndTargetToDefault() // FUNCTION: SHH 0x10de6250
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetSourceTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, m_FlashlightDefaults.sourceOffset);
	m_pAlex->m_LightFlashlight.SetTargetTrackCharRelativeWithCamPitch(m_pAlex, TGO::GetCamera(), m_FlashlightDefaults.targetOffset);

	m_pAlex->m_LightFlashlight.SetTargetModeNormal();
}
// Swings the light to the aiming target relative to Alex, without switching to the precision mode.
void char_script_Alex::Flashlight_SetTargetToPrecision() // FUNCTION: SHH 0x10de62f0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetTargetTrackCharRelativeWithCamPitch(m_pAlex, TGO::GetCamera(), m_FlashlightDefaults.precisionTargetOffset);
}
// Swings the light to a point ahead of the camera, for aiming a gun. The precision mode it sets is never read.
void char_script_Alex::Flashlight_SetTargetPrecision() // FUNCTION: SHH 0x10de6340
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	m_pAlex->m_LightFlashlight.SetTargetTrackObject(TGO::GetCamera(), m_FlashlightDefaults.precisionTargetOffset);
	m_pAlex->m_LightFlashlight.SetTargetModePrecision();
}

// Swings the light to a point 500 units straight ahead of the camera.
void char_script_Alex::Flashlight_SetTargetToLookAt() // FUNCTION: SHH 0x10de63a0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);

	m_pAlex->m_LightFlashlight.SetTargetTrackObject(TGO::GetCamera(), TVector(0.0f, 0.0f, 500.0f));
}




// Turns the glow of the flashlight in the particle fog on or off, over the given time.
void char_script_Alex::Flashlight_EnableParticleFogHighlighting(bool enabled, float interpTime) // FUNCTION: SHH 0x10de6410
{
	ASSERT(m_pAlex);
	m_pAlex->m_LightFlashlight.EnableParticleFogHighlighting(enabled, interpTime);
}

// Writes a message to the log.
void char_script_Alex::Flashlight_Log(char* message) // FUNCTION: SHH 0x10de6490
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

// Gives the flashlight's beam, the glow where it lands and the light on particles a new colour, as red, green
// and blue. 1, 1, 1 is white.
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
// Changes the opening angle of the flashlight's beam.
void char_script_Alex::Flashlight_SetFOV(float rNewFOV) // FUNCTION: SHH 0x10de6620
{
	TFlashlightProperties* pProperties = m_pAlex->m_LightFlashlight.GetProperties();
	if (pProperties) {
		pProperties->m_fFOV = rNewFOV;
		m_pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
}
// Turns a random flicker on or off. It only dims the glow where the beam lands, not the beam itself.
void char_script_Alex::Flashlight_EnableFlicker(bool bEnable) // FUNCTION: SHH 0x10de6670
{
	TFlashlightProperties* pProperties = m_pAlex->m_LightFlashlight.GetProperties();
	if (pProperties) {
		pProperties->m_bRandomFlicker = bEnable;
		m_pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
}
// Turns the debug lines for the flashlight's origin and target on or off.
void char_script_Alex::Flashlight_EnableDebug(bool bEnable) // FUNCTION: SHH 0x10de66c0
{
	m_pAlex->m_LightFlashlight.SetDebugEnabled(bEnable);
}
// Points the flashlight at a fixed position in the world.
void char_script_Alex::Flashlight_SetLightTargetLocation(TVector& pos) // FUNCTION: SHH 0x10de66f0
{
	m_pAlex->m_LightFlashlight.SetTargetTrackWorldPos(pos);
}
// Places the origin of the light at a fixed point in the world, not on Alex. The beam still aims at its target.
void char_script_Alex::Flashlight_SetLightOriginMatrix(TMatrix4& mat) // FUNCTION: SHH 0x10de6720
{
	m_pAlex->m_LightFlashlight.SetSourceTrackWorldMtx(mat);
}
void char_script_Alex::Flashlight_LockRelativeToChar() // FUNCTION: SHH 0x10de6750
{
	m_pAlex->m_LightFlashlight.SetSourceTrackCharacterJoint(m_pAlex, m_FlashlightDefaults.sourceJointName, m_FlashlightDefaults.sourceOffset);
	m_pAlex->m_LightFlashlight.m_TargetMtx.ConvertToCharacterJointRelative(m_pAlex, m_pAlex->m_LightFlashlight.m_SourceMtx.GetJoint());
}
// Undoes Flashlight_LockRelativeToChar by going back to the default origin and target.
void char_script_Alex::Flashlight_UnlockRelativeToChar() // FUNCTION: SHH 0x10de67d0
{
	Flashlight_SetSourceAndTargetToDefault();
}

// Swings the light to a joint of the given character and keeps it there. Does nothing for an unknown ID.
void char_script_Alex::Flashlight_TargetLockRelativeToEnemyJoint_Interp(int CharID, int nJointID) // FUNCTION: SHH 0x10de67f0
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(true);
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(CharID, false));
	if (pChar)
	{

		m_pAlex->m_LightFlashlight.SetTargetTrackCharacterJoint(pChar, nJointID, TVector(0.0f, 0.0f, 0.0f));
	}
}
// Points the light at a joint of the given character at once, without a swing, and keeps it there.
void char_script_Alex::Flashlight_TargetLockRelativeToEnemyJoint_NoInterp(int CharID, int nJointID) // FUNCTION: SHH 0x10de6890
{
	m_pAlex->m_LightFlashlight.SetInterpTargetMode(false);
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(CharID, false));
	if (pChar)
	{

		m_pAlex->m_LightFlashlight.SetTargetTrackCharacterJoint(pChar, nJointID, TVector(0.0f, 0.0f, 0.0f));
	}
}

// Meant to keep cutscenes from taking over the flashlight. The flag is never read, so it has no effect.
void char_script_Alex::Flashlight_LockoutCinematicOverride(bool bLockout) // FUNCTION: SHH 0x10de6930
{
	m_pAlex->m_LightFlashlight.LockoutCinematicOverride(bLockout);
}
// Gives Alex back the weapons he should have in M06_SGTown3 or M14_Lair. Does nothing in other levels.
void char_script_Alex::Inventory_Restore() // FUNCTION: SHH 0x10de6960
{
	m_pAlex->RestoreInventroy();
}
// Gives Alex the named weapon if he does not have it. Knows eight weapons and ignores any other name.
void char_script_Alex::InventoryItem_Restore(const TString& sWeaponName) // FUNCTION: SHH 0x10de6980
{
	m_pAlex->RestoreInventoryItem(sWeaponName);
}










































// Sets the field of view that the investigation camera moves to. The filter ratio is not used.
void char_script_Alex::InvestigationCamera_SetFOV(float fov, float filterRatio) // FUNCTION: SHH 0x10de69a0
{
	ICameraControl* pCamCtl = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TCamComInvestigation* pCCI = rtti_cast<TCamComInvestigation>(pCamCtl->FindComponent(0x24));

	ASSERT(pCamCtl != NULL);
	ASSERT(pCCI != NULL);

	pCCI->SetFOV(fov, filterRatio);
}
















// Loads the files of Alex's secondary model ahead of time, to avoid a delay later.
void char_script_Alex::PreCacheSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10de6a60
{
	m_pAlex->PreCacheSecondaryModel(modelName);
}
// Creates Alex's secondary model from this file, once only. It never shows, as the swap uses the tertiary one.
void char_script_Alex::LoadSecondaryModel(const char* modelName) // FUNCTION: SHH 0x10de6a80
{
	m_pAlex->LoadSecondaryModel(modelName);
}
// Meant to put on the secondary model, but the swap it calls uses the tertiary model by mistake.
void char_script_Alex::SwapForSecondaryModel() // FUNCTION: SHH 0x10de6aa0
{
	m_pAlex->SwapForSecondaryModel();
}
bool char_script_Alex::IsUsingSecondaryModel() // FUNCTION: SHH 0x10de6ac0
{
	return m_pAlex->IsUsingSecondaryModel();
}

// Loads the files of Alex's tertiary model ahead of time, to avoid a delay later.
void char_script_Alex::PreCacheTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10de6af0
{
	m_pAlex->PreCacheTertiaryModel(modelName);
}
// Creates Alex's tertiary model from this file. It is not shown until the swap, and can be set only once.
void char_script_Alex::LoadTertiaryModel(const char* modelName) // FUNCTION: SHH 0x10de6b10
{
	m_pAlex->LoadTertiaryModel(modelName);
}
// Replaces Alex's visible model by the tertiary one, and resets his wounds.
void char_script_Alex::SwapForTertiaryModel() // FUNCTION: SHH 0x10de6b30
{
	m_pAlex->SwapForTertiaryModel();
}
bool char_script_Alex::IsUsingTertiaryModel() // FUNCTION: SHH 0x10de6b50
{
	return m_pAlex->IsUsingTertiaryModel();
}
// Returns true if Alex has the radio on his model. The flag only changes when progress is saved or loaded.
bool char_script_Alex::IsRadioVisible() // FUNCTION: SHH 0x10de6b80
{
	return m_pAlex->unk2379 || m_pAlex->unk237A;
}
// Returns true if Alex has the flashlight on his model. The flag only changes when progress is saved or loaded.
bool char_script_Alex::IsFlashLightVisible() // FUNCTION: SHH 0x10de6bd0
{
	return m_pAlex->unk2379 || m_pAlex->unk237B;
}
// Notes that the player died, so the next level start gives him at least 50 (normal) or 25 (hard) health.
void char_script_Alex::SetPlayerDied() // FUNCTION: SHH 0x10de6c20
{
	m_pAlex->unk237C = true;
}

// FUNCTION: SHH 0x10de70f0 ??$rtti_cast@UTCamComInvestigation@@@@YAPAUTCamComInvestigation@@PAUTRTTI@@@Z

