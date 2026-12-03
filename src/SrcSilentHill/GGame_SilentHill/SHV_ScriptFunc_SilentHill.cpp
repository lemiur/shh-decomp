#include "IObject.h"
#include "../GScript_SilentHill/SHV_BaseCharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "SHV_CamComGrapple.h"
#include "StdRTTI.h"
#include "SHV_CamComAlignedMelee.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacter.h"
struct TSortProspectsStalkStateSHV
{
	TSortProspectsStalkStateSHV(ICharacter* pMe) : pMe(pMe) {}
	float Score(TGTargetProspect& pTarg);
	bool operator()(TGTargetProspect& target1, TGTargetProspect& target2)
	{
		return target1.score < target2.score;
	}

	ICharacter* pMe;
};

#include "SHV_DialogueTreeSystem.h"
#include "SHV_SHELL_OnScreenText.h"




























































































// STUB: SHH 0x10de4110 ?Score@TSortProspectsStalkStateSHV@@QAEMAAUTGTargetProspect@@@Z // Retail body remains to be reconstructed.











































scripting::TScriptCharacter* char_script_BaseCharacter::GetScriptCharacter(int id) // FUNCTION: SHH 0x10dd9d30 // Pending comparison with the retail body.
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (pCharacter)
		return pCharacter->m_script;
	return 0;

}


// STUB: SHH 0x10dd9d70 ?List_GetNearCharacters@char_script_BaseCharacter@@QAEXAAU?$TArray@PAUTScriptCharacter@scripting@@@@M@Z // Template emission or compiler-generated body remains to be verified.









void char_script_BaseCharacter::EnableNormalGravity(bool bStickToGravity) // FUNCTION: SHH 0x10dd9e80 // Pending comparison with the retail body.
{
	const float gravityScale = Phys_GetGravityScale();
	if (gravityScale <= 0.0)
	{
		Phys_ScaleMyGravity(1.0f);
	}
}



void char_script_BaseCharacter::EnableInvertedGravity(bool bStickToGravity) // FUNCTION: SHH 0x10dd9ec0 // Pending comparison with the retail body.
{
	const float gravityScale = Phys_GetGravityScale();
	if (gravityScale >= 0.0)
	{
		Phys_ScaleMyGravity(-1.0f);
	}
}



// STUB: SHH 0x10dd9f00 ?GetFlashlightDirection@char_script_BaseCharacter@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x10dd9f70 ?SetFrontHitAngle@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x10dda040 ?SetBackHitAngle@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x10dda110 ?StartWeaponArmed@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x10dda150 ?GetCharacterClass@char_script_BaseCharacter@@QAEHH@Z // Retail body remains to be reconstructed.


























// STUB: SHH 0x10dda220 ?SetOldMeleeWeaponCollisionFlag@char_script_BaseCharacter@@QAEX_N@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x10dda240 ?Inventory_CanPickup@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.



































// STUB: SHH 0x10dda3d0 ?Inventory_ShowCantPickupMessage@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.








bool char_script_BaseCharacter::Inventory_ViewPickup(int entityID, bool bPauseGame) // FUNCTION: SHH 0x10dda5d0 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_Activate(entityID, bPauseGame);
	return true;
}

bool char_script_BaseCharacter::Inventory_IsViewingPickup() // FUNCTION: SHH 0x10dda600 // Pending comparison with the retail body.
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_IsActive();
}

// STUB: SHH 0x10dda620 ?Inventory_Load@char_script_BaseCharacter@@QAEXPBD@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x10dda680 ?Inventory_IsObjectWaitingForDeletion@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10dda6c0 ?Item_IsRangedInHand@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x10dda780 ?Item_IsMeleeInHand@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x10dda840 ?Item_IsWeaponInHand@char_script_BaseCharacter@@QAE_NHH@Z // Retail body remains to be reconstructed.




































bool char_script_BaseCharacter::IsFirstFrame() // FUNCTION: SHH 0x10ddb1c0
{
	if (TGO::GetTotalElapsedGameTime() < 0.25f)
		return true;
	return false;
}








// STUB: SHH 0x10ddb1f0 ?GetAIClassName@char_script_BaseCharacter@@QAEPBDXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x10ddb230 ?AI_GetAttributesSHV@char_script_BaseCharacter@@QAEAAUTAIAttributesSHV@@XZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddb290 ?AI_IsInFormation@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.

















// STUB: SHH 0x10ddb2f0 ?AI_IsAwareOfLight@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x10ddb3a0 ?AI_IsInFlashlight@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.





















// STUB: SHH 0x10ddb480 ?AI_RestoreDefaultAttributes@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.















// STUB: SHH 0x10ddb500 ?AI_RestoreDefaultAwarenessRadii@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.
















// STUB: SHH 0x10ddb5a0 ?AI_ElleIsFollowingAlex@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x10ddb620 ?AI_ElleGetDistanceToAlexSq@char_script_BaseCharacter@@QAEMXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10ddb6a0 ?Needler_TargetIsAimingAtMyFleshSack@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.



















// STUB: SHH 0x10ddb710 ?Needler_SnapToCeiling@char_script_BaseCharacter@@QAE_NM@Z // Retail body remains to be reconstructed.























// STUB: SHH 0x10ddb840 ?Needler_StartOnCeiling@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.










// STUB: SHH 0x10ddb880 ?Order_WeaponIsNone@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.










// STUB: SHH 0x10ddb8d0 ?Order_WeaponIsPipe@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x10ddb920 ?Order_WeaponIsRifle@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.










// STUB: SHH 0x10ddb970 ?Order_SetWeapon@char_script_BaseCharacter@@QAEXPBD@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x10ddb9b0 ?Sepulcher_AlertMeatSacks@char_script_BaseCharacter@@QAEXMHM@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x10ddbb70 ?Sepulcher_QueueGlassAttack@char_script_BaseCharacter@@QAE_NPAUTSequence@scripting@@HH@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x10ddbbb0 ?Sepulcher_UnqueueGlassAttack@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x10ddbbe0 ?Sepulcher_SpawnGlassAttack@char_script_BaseCharacter@@QAE_NABUTVector@@MH@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x10ddbc30 ?Sepulcher_DestroyAllBreakables@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x10ddbd40 ?Sepulcher_PwnMeatSacks@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x10ddbe90 ?Sepulcher_Kill@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x10ddbef0 ?Feral_GetRetreatDir@char_script_BaseCharacter@@QAEABUTVector@@XZ // Retail body remains to be reconstructed.








// STUB: SHH 0x10ddbf30 ?Feral_IsRetreatEnabled@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x10ddbf70 ?Feral_SetRetreatEnabled@char_script_BaseCharacter@@QAEX_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddbfb0 ?Siam_CanRetreat@char_script_BaseCharacter@@QAE_NM@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x10ddc050 ?Siam_GetRetreatDir@char_script_BaseCharacter@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddc170 ?GetCharacterStance@char_script_BaseCharacter@@QAEHPAUICharacter@@@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x10ddc1e0 ?GetCharacterStanceTowardAlex@char_script_BaseCharacter@@QAEHPAUICharacter@@@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddc230 ?GetCharacterStanceTowardAlex@char_script_BaseCharacter@@QAEHH@Z // Retail body remains to be reconstructed.









int char_script_BaseCharacter::GetHomingTarget() // FUNCTION: SHH 0x10ddc290 // Verify the homing target lookup and health check.
{
	int idTarget = m_owner->pScriptData->m_pTargetHomer->GetHomingTarget();

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(idTarget, false));

	if (pTarget)
	{
		if (pTarget->m_health.current <= 0.0)
			return 0;
	}


	return idTarget;
}


int char_script_BaseCharacter::GetCurrentDifficulty() // FUNCTION: SHH 0x10ddc300 // Pending comparison with the retail body.
{
	return IStandard->base.pIF->pDynamicParams->nDifficultyLevel;
}

// STUB: SHH 0x10ddc320 ?SetMotionBlurNudge@char_script_BaseCharacter@@QAEXMMMH@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x10ddc430 ?SetTint@char_script_BaseCharacter@@QAEXHMABUTRGBA@@0_N@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddc4c0 ?Inventory_GetWeaponAimAnim@char_script_BaseCharacter@@QAEPBDXZ // Retail body remains to be reconstructed.
















// STUB: SHH 0x10ddc6b0 ?Inventory_GetPrimaryWeaponCarrySequence@char_script_BaseCharacter@@QAEPAUTSequence@scripting@@XZ // Retail body remains to be reconstructed.



















int char_script_BaseCharacter::Get_PlayerID() // FUNCTION: SHH 0x10ddc810
{
	return TGO::GetPlayer()->GetID();
}





bool char_script_BaseCharacter::Dialogue_IsActive() // FUNCTION: SHH 0x10ddc840 // Verify the inlined manager accessor.
{
	IDialogueTreeManager* pManager = IDialogueTreeManager::Instance();

	if (pManager)
		return pManager->IsDialogueTreeActive();
	return false;
}


void char_script_BaseCharacter::Dialogue_Interrupt(int interruptID) // FUNCTION: SHH 0x10ddc870 // Pending comparison with the retail body.
{

}




// STUB: SHH 0x10ddc880 ?Target_StalkState_FindProspects@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.
































// STUB: SHH 0x10ddc9f0 ?Target_StalkState_FindCharacterProspects@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.





























// STUB: SHH 0x10ddcab0 ?Weapon_FireReady@char_script_BaseCharacter@@UAE_NHH@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x10ddcb80 ?Weapon_HasAmmo@char_script_BaseCharacter@@UAE_NXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x10ddcc00 ?Weapon_WillHitFriendly@char_script_BaseCharacter@@UAE_NMM@Z // Retail body remains to be reconstructed.






















// STUB: SHH 0x10ddcf40 ?Weapon_GetFirstHitType@char_script_BaseCharacter@@UAEHABUTVector@@0M@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x10ddd0b0 ?Weapon_GetFirstHitTypeAccurate@char_script_BaseCharacter@@UAEHABUTVector@@0M@Z // Retail body remains to be reconstructed.
























// STUB: SHH 0x10ddd350 ?Weapon_GetFirstHitCharacter@char_script_BaseCharacter@@UAEHABUTVector@@0M@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x10ddd4c0 ?Weapon_RangedGetTargetType@char_script_BaseCharacter@@UAEH_N@Z // Retail body remains to be reconstructed.










































// STUB: SHH 0x10ddd9d0 ?Weapon_GetCharacterUnderCursor@char_script_BaseCharacter@@UAEHH@Z // Retail body remains to be reconstructed.






















































bool char_script_BaseCharacter::IsTargetingReticleEnabled() // FUNCTION: SHH 0x10ddded0 // Pending comparison with the retail body.
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_IsActive();




}
































void char_script_BaseCharacter::AddWeaponRise(float rise, float decayTime) // FUNCTION: SHH 0x10dddef0
{
}







void char_script_BaseCharacter::SetReticuleColor(const TRGBA& color) // FUNCTION: SHH 0x10dddf00 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_SetColor(color);





}

void char_script_BaseCharacter::Reticule_Enable() // FUNCTION: SHH 0x10dddf30 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_Enable();
}

void char_script_BaseCharacter::Reticule_Disable() // FUNCTION: SHH 0x10dddf50 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_Disable();
}


// STUB: SHH 0x10dddf70 ?GetTargetLocUnderFlashlight@char_script_BaseCharacter@@QAE_NPAUTVector@@@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10dddfa0 ?SetAccuracy@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x10dde050 ?SetInaccuracy@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x10dde180 ?EnableHeadTracking@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x10dde1b0 ?DisableHeadTracking@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.
















// STUB: SHH 0x10dde1e0 ?GetWeaponTargetBodyFollow@char_script_BaseCharacter@@QAEABUTVector@@XZ // Retail body remains to be reconstructed.





// STUB: SHH 0x10dde200 ?GetWeaponTargetHeadFollow@char_script_BaseCharacter@@QAEABUTVector@@XZ // Retail body remains to be reconstructed.







void char_script_BaseCharacter::SetWeaponTarget(const TVector& target) // FUNCTION: SHH 0x10dde220 // Pending comparison with the retail body.
{
	ICharacter* pCharacter = m_owner;
	pCharacter->m_weaponTarget = target;

}


// STUB: SHH 0x10dde260 ?TwoHandWeaponIK_Enable@char_script_BaseCharacter@@QAEX_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10dde290 ?TwoHandWeaponIK_IsEnabled@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x10dde2b0 ?SetWeaponTargetStraightAhead@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x10dde350 ?Strafe_SetTranslation@char_script_BaseCharacter@@QAEXABUTVector@@@Z // Retail body remains to be reconstructed.







const TVector& char_script_BaseCharacter::Camera_LookDirection() // FUNCTION: SHH 0x10dde390
{
	return TGO::GetCamera()->Mtx_GetWorld().rz;
}

const TVector& char_script_BaseCharacter::Camera_Position() // FUNCTION: SHH 0x10dde3b0
{
	return TGO::GetCamera()->Mtx_GetPosition();
}




// STUB: SHH 0x10dde3d0 ?SetScreenFilter@char_script_BaseCharacter@@QAEXUTRGBA@@HHH@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x10dde450 ?SetScreenFilter_off@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x10dde470 ?SnapBodyAndHeadToTarget@char_script_BaseCharacter@@QAEXABUTVector@@@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x10dde4d0 ?HeadTrackingAdditionalRotation@char_script_BaseCharacter@@QAEXMMM@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x10dde560 ?StartRagdoll@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.


















// STUB: SHH 0x10dde600 ?StopRagdoll@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x10dde6a0 ?SetRagdollBlendPercent@char_script_BaseCharacter@@QAEXMM@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x10dde740 ?GetRagdollBlendPercent@char_script_BaseCharacter@@QAEMXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10dde7e0 ?IsRagdolling@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x10dde880 ?InitDeathPoseLibrary@char_script_BaseCharacter@@QAE_NHPBDHHH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10dde920 ?UseDeathPoseLibrary@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10dde9c0 ?SetStartRagdollDeathFrame@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddea60 ?SetNumberOfFramesToSample@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddeb00 ?ApplyLinearImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@H@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddeba0 ?ApplyLinearImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@ABUTIDString@@@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddec40 ?ApplyAngularImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@H@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddece0 ?ApplyAngularImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@ABUTIDString@@@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10dded80 ?ApplyModelSpaceLinearImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@H@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddee20 ?ApplyModelSpaceLinearImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@ABUTIDString@@@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddeec0 ?ApplyModelSpaceAngularImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@H@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddef60 ?ApplyModelSpaceAngularImpulseToRagdollBone@char_script_BaseCharacter@@QAEXABUTVector@@ABUTIDString@@@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddf000 ?GetRagdollBoneIndex@char_script_BaseCharacter@@QAEHABUTIDString@@@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x10ddf0b0 ?SetRagdollOnDeathAngularVelocityScale@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddf150 ?SetRagdollOnDeathLinearVelocityScale@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10ddf1f0 ?SetRagdollFriction@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddf290 ?SetRagdollBoneFriction@char_script_BaseCharacter@@QAEXMH@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddf330 ?SetRagdollBoneFriction@char_script_BaseCharacter@@QAEXMABUTIDString@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddf3d0 ?SetRagdollBoneMass@char_script_BaseCharacter@@QAEXMH@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddf470 ?SetRagdollBoneMass@char_script_BaseCharacter@@QAEXMABUTIDString@@@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x10ddf510 ?GrappleCam_AddBehavior@char_script_BaseCharacter@@QAEXMW4TINTERPTYPE@@HIHHABUTIDString@@ABUTVector@@M@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddf5a0 ?GrappleCam_AddBehavior@char_script_BaseCharacter@@QAEXMW4TINTERPTYPE@@HIHHABUTIDString@@ABUTVector@@MHH12M@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddf650 ?GrappleCam_AddTranslateBehavior@char_script_BaseCharacter@@QAEXMMMHW4TINTERPTYPE@@HI@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddf6f0 ?GrappleCam_AddTranslateToBehavior@char_script_BaseCharacter@@QAEXABUTAttachmentInfo@@HW4TINTERPTYPE@@HI@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddf7c0 ?GrappleCam_AddFocusToBehavior@char_script_BaseCharacter@@QAEXABUTAttachmentInfo@@MHW4TINTERPTYPE@@HI@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddf8a0 ?GrappleCam_AddTranslateToFocusToBehavior@char_script_BaseCharacter@@QAEXABUTAttachmentInfo@@0MHW4TINTERPTYPE@@HI@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddf9d0 ?GrappleCam_AddRotateBehavior@char_script_BaseCharacter@@QAEXMMMHW4TINTERPTYPE@@HI@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10ddfa90 ?GrappleCam_ExecuteBestBehavior@char_script_BaseCharacter@@QAEX_N0@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x10ddfaf0 ?GrappleCam_Trigger@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddfb30 ?GrappleCam_UnTrigger@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x10ddfb70 ?GrappleCam_ClearBehaviors@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10ddfbb0 ?IsCameraBlendingActive@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x10ddfbe0 ?IsCameraInputLocked@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x10ddfc10 ?AlignedMeleeCam_Move@char_script_BaseCharacter@@QAEXABUTVector@@M@Z // Retail body remains to be reconstructed.











void char_script_BaseCharacter::Hud_TriggerStrugglePrompt(int buttonType) // FUNCTION: SHH 0x10ddfc60 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_Activate(buttonType);
}

void char_script_BaseCharacter::Hud_UntriggerStrugglePrompt() // FUNCTION: SHH 0x10ddfc90 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_Deactivate();
}

void char_script_BaseCharacter::Hud_TriggerTextMessage(TIDString textTag, float timeToDisplay) // FUNCTION: SHH 0x10ddfcb0 // Verify the queued message arguments and string lifetimes.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(textTag, TIDStringLiteral("White"), timeToDisplay, TML_Bottom, _UI::Justify_Center_Left_Aligned, false);
}

void char_script_BaseCharacter::Hud_UntriggerTextMessage(TIDString message) // FUNCTION: SHH 0x10ddfd70 // Verify parameter copy and destruction.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(message);
}

void char_script_BaseCharacter::Hud_TriggerDeathScreen() // FUNCTION: SHH 0x10ddfde0 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_TriggerScreen();
}

void char_script_BaseCharacter::Hud_UntriggerDeathScreen() // FUNCTION: SHH 0x10ddfe00 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_UnTriggerScreen();
}

void char_script_BaseCharacter::Hud_DisableCombatWheel(bool bDisable) // FUNCTION: SHH 0x10ddfe20 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(bDisable);
}

void char_script_BaseCharacter::Hud_DisableInventoryWheel(bool bDisable) // FUNCTION: SHH 0x10ddfe50 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(bDisable);
}

// STUB: SHH 0x10ddfe80 ?Hud_IncreaseMaxHealth@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10ddff60 ?IncreaseMaxHealthPickedUp@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10de0040 ?IncreasePicturePickups@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












void char_script_BaseCharacter::Hud_ActivateHealthBar(float time) // FUNCTION: SHH 0x10de0120 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HealthBar_Activate(time);
}

void char_script_BaseCharacter::Hud_DeactivateHealthBar() // FUNCTION: SHH 0x10de0150 // Pending comparison with the retail body.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HealthBar_Deactivate();
}

void char_script_BaseCharacter::Hud_ActivateFlashlightBar() // FUNCTION: SHH 0x10de0170
{
}

















bool char_script_BaseCharacter::Hud_IsStrugglePromptActive() // FUNCTION: SHH 0x10de0230 // Pending comparison with the retail body.
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_IsActive();
}

bool char_script_BaseCharacter::Hud_IsCombatWheelActive() // FUNCTION: SHH 0x10de0250 // Pending comparison with the retail body.
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsActive();
}

bool char_script_BaseCharacter::Hud_IsCombatWheelDisabled() // FUNCTION: SHH 0x10de0270 // Pending comparison with the retail body.
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsDisabled();
}

bool char_script_BaseCharacter::Hud_IsPrecisionCameraVerticallyInverted() // FUNCTION: SHH 0x10de0290 // Awaiting comparison of the global parameter lookup.
{
	return IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert;
}

// STUB: SHH 0x10de02b0 ?Hud_IsPlayerInTextMessage@char_script_BaseCharacter@@QAE_NXZ // Requires the inline ISilentHillTextMessageBound::GetCurrentBound accessor.




// STUB: SHH 0x10de02d0 ?ConsoleAddVariable@char_script_BaseCharacter@@QAE_NQBDPAH0@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x10de0330 ?Swarm_AreAttachmentPointsAvailable@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10de0360 ?Swarm_IsAnyAttachmentPointOccupied@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0390 ?Swarm_IsAnyAttachmentPointClaimed@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de03c0 ?Swarm_GetNextAvailableAttachment@char_script_BaseCharacter@@QAEHH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de03f0 ?Swarm_GetNextOccupiedAttachment@char_script_BaseCharacter@@QAEHH@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x10de0420 ?Swarm_StartFlyingToAttachment@char_script_BaseCharacter@@QAE_NHM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0460 ?Swarm_StartFlyingToCharacter@char_script_BaseCharacter@@QAEXHABUTVector@@M@Z // Retail body remains to be reconstructed.





























// STUB: SHH 0x10de0540 ?Swarm_HowMuchFlightIsComplete@char_script_BaseCharacter@@QAEMXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0570 ?Swarm_GetDistanceSqFromPlayer@char_script_BaseCharacter@@QAEMXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de05a0 ?Swarm_SetFlightSpeed@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de05d0 ?Swarm_MakeFacingBlendTargetTheAttachment@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0600 ?Swarm_MakeFacingBlendTargetTheGround@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0630 ?Swarm_SetFacingBlendTarget@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0660 ?Swarm_AttachToAttachmentPoint@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.






























// STUB: SHH 0x10de0730 ?Swarm_SetStartTangentOffset@char_script_BaseCharacter@@QAEXMMMM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0790 ?Swarm_SetEndTangentOffset@char_script_BaseCharacter@@QAEXMMMM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de07f0 ?Swarm_SetStartOffset@char_script_BaseCharacter@@QAEXMMMM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10de08b0 ?Swarm_DetachBugOnAttachment@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x10de0930 ?Swarm_AmIAttached@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x10de0970 ?Swarm_ClaimOrUnClaimBone@char_script_BaseCharacter@@QAEX_NHH@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x10de0a00 ?Swarm_DetachMyself@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10de0a30 ?Swarm_CanSeeAttachmentPoint@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0a60 ?Swarm_GetDetachSequence@char_script_BaseCharacter@@QAEPBDH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0a90 ?Swarm_GetAttachSequence@char_script_BaseCharacter@@QAEFH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0ac0 ?Swarm_WhatAmIAttachedTo@char_script_BaseCharacter@@QAEHXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0af0 ?Swarm_GetBugOnAttachment@char_script_BaseCharacter@@QAEHH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0b20 ?Swarm_IsBugOnAttachment@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0b50 ?Swarm_IsCharacterAttached@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x10de0b80 ?Swarm_HurtPlayer@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x10de0bd0 ?InvestigationTransitionRequested@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.



















// STUB: SHH 0x10de0c30 ?InvestigationGetSequenceIdx@char_script_BaseCharacter@@QAEHXZ // Retail body remains to be reconstructed.























































// STUB: SHH 0x10de0ca0 ?InvestigationInvitationActive@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0cf0 ?InvestigationNotActive@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0d40 ?InvestigationInterrupted@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0d80 ?InvestigationAction@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10de0dc0 ?InvestigationAction2@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10de0e00 ?InvestigationBack@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.












// STUB: SHH 0x10de0e40 ?InvestigationInput@char_script_BaseCharacter@@QAEXII@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x10de0eb0 ?InvestigationGrabInitiated@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0f00 ?InvestigationGrabDone@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0f50 ?InvestigationSwipeInitiated@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de0fa0 ?InvestigationOverTargetObject@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x10de1030 ?Investigation_PerformAction@char_script_BaseCharacter@@QAEX_N@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x10de1080 ?SendMessageToInvestigation@char_script_BaseCharacter@@QAEXHPAUTScriptMessage@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10de10e0 ?Investigation_SetActionDelay@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10de1130 ?Investigation_SetExitDelay@char_script_BaseCharacter@@QAEXM@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x10de1180 ?Investigation_GhostAllPlaceItems@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.













// STUB: SHH 0x10de11c0 ?GetRotationAnimAmountComplete@char_script_BaseCharacter@@QAEMM@Z // Retail body remains to be reconstructed.














































// STUB: SHH 0x10de14a0 ?EnableFootLeveling@char_script_BaseCharacter@@QAEX_N@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x10de1540 ?BloodBoss_TriggerCine@char_script_BaseCharacter@@QAEXH@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x10de1600 ?Asphyxia_TriggerCine@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x10de1660 ?Amnion_TriggerCine@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x10de16d0 ?Swarm_IsTargetSequenceAppropriateForReaction@char_script_BaseCharacter@@QAE_NH@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x10de1740 ?SetAchievement@char_script_BaseCharacter@@QAEXI@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x10de1780 ?SetRichPresence@char_script_BaseCharacter@@QAEXII@Z // Retail body remains to be reconstructed.















































































































































































































































































































































// FUNCTION: SHH 0x10de4fd0 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
























// FUNCTION: SHH 0x10de5480 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.











// FUNCTION: SHH 0x10de5200 ??$_Median@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
















// FUNCTION: SHH 0x10de4570 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.


























































// FUNCTION: SHH 0x10de43e0 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.

struct TRTTI;

namespace scripting { struct TScriptCharacter; }

// FUNCTION: SHH 0x10de3840 ?Add@?$TArray@PAUTScriptCharacter@scripting@@@@QAEHABQAUTScriptCharacter@scripting@@@Z
// FUNCTION: SHH 0x10de3e80 ?Expand@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x10de3f20 ?MoveToNewBuffer@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXXZ

template int TArray<scripting::TScriptCharacter*>::Add(scripting::TScriptCharacter* const&);
template void TArray<scripting::TScriptCharacter*>::Expand(int);
template void TArray<scripting::TScriptCharacter*>::MoveToNewBuffer();

// FUNCTION: SHH 0x10de3bd0 ??$rtti_cast@UTCamComGrapple@@@@YAPAUTCamComGrapple@@PAUTRTTI@@@Z
template TCamComGrapple* rtti_cast<TCamComGrapple>(TRTTI*);
// FUNCTION: SHH 0x10de3c40 ??$rtti_cast@UTCamComAlignedMelee@@@@YAPAUTCamComAlignedMelee@@PAUTRTTI@@@Z
template TCamComAlignedMelee* rtti_cast<TCamComAlignedMelee>(TRTTI*);


void char_script_BaseCharacter::Hud_DeactivateFlashlightBar() // FUNCTION: SHH 0x10de0180 // Pending comparison with the retail body.
{
}
void char_script_BaseCharacter::Hud_UpdateFlashlightPercentage(float percent) // FUNCTION: SHH 0x10de0190 // Pending comparison with the retail body.
{
}
void char_script_BaseCharacter::Hud_SetLoadingScreenTip(const char* loadingScreenTip) // FUNCTION: SHH 0x10de01a0 // Pending comparison with the retail body.
{
	IStandard->base.pIF->pStaticParams->strLoadingScreenTip = TString(loadingScreenTip);
}
void char_script_BaseCharacter::Hud_TurnOffAmmoCountInstantly() // FUNCTION: SHH 0x10de0210 // Verify the PC-only HUD wrapper.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->AmmoCount_TurnOffInstantly();
}
// STUB: SHH 0x10de04a0 ?Swarm_StopFlying@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.
// STUB: SHH 0x10de04d0 ?Swarm_RegisterAttachment@char_script_BaseCharacter@@QAEXPBDMF0@Z // Retail body remains to be reconstructed.
// STUB: SHH 0x10de0510 ?Swarm_AllAttachmentsRegistered@char_script_BaseCharacter@@QAEXXZ // Retail body remains to be reconstructed.
// STUB: SHH 0x10de0700 ?Swarm_MidairCollision@char_script_BaseCharacter@@QAE_NXZ // Retail body remains to be reconstructed.
// STUB: SHH 0x10de0850 ?Swarm_SetEndOffset@char_script_BaseCharacter@@QAEXMMMM@Z // Retail body remains to be reconstructed.
// STUB: SHH 0x10de3660 ?VisualHint_MotionBlurNudge@TRndRenderable@@QAEXABUTVector@@ABU?$TResource@UTRndMaterial@@@@@Z // The motion-blur hint class and renderer base vtable need recovery.
// STUB: SHH 0x10de3740 ?Duplicate@TRndVisualHint_MotionBlurNudge@@MAEPAU1@XZ // The renderer base constructor, destructor and protected vtable entries need recovery.
// STUB: SHH 0x10de3810 ??_ETRndVisualHint_MotionBlurNudge@@UAEPAXI@Z // The deleting destructor depends on the renderer base constructor and destructor declarations.
// STUB: SHH 0x10de39a0 ??$rtti_cast@UIElle@@@@YAPAUIElle@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3a10 ??$rtti_cast@UINeedler@@@@YAPAUINeedler@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3a80 ??$rtti_cast@UIOrder@@@@YAPAUIOrder@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3af0 ??$rtti_cast@UISepulcher@@@@YAPAUISepulcher@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3b60 ??$rtti_cast@UTWeaponComponentAmmo@@@@YAPAUTWeaponComponentAmmo@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3cb0 ??$rtti_cast@UIBloodBoss@@@@YAPAUIBloodBoss@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// STUB: SHH 0x10de3d20 ??$rtti_cast@UIAmnion@@@@YAPAUIAmnion@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
// FUNCTION: SHH 0x10de3d90 ?At@?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@QAEAAUTRule_WeaponLayerRule@TCharScript_Navigation@@H@Z // Verify the weapon-layer array instance.
template TCharScript_Navigation::TRule_WeaponLayerRule& TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::At(int);
// STUB: SHH 0x10de3fd0 ??$SortProspects@UTSortProspectsStalkStateSHV@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsStalkStateSHV@@@Z // Verify the comparator and VC8 sort expansion.
template void TTargetFinder::SortProspects<TSortProspectsStalkStateSHV>(TArray<TGTargetProspect>&, TSortProspectsStalkStateSHV&);
// FUNCTION: SHH 0x10de4ed0 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
// FUNCTION: SHH 0x10de5340 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
// FUNCTION: SHH 0x10de56f0 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
// FUNCTION: SHH 0x10de5890 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified.
