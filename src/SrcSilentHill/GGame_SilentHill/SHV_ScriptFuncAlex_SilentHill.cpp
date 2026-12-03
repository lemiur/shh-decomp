#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "SHV_CamComInvestigation.h"
#include "StdRTTI.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_TFlashlight.h"































// STUB: SHH 0x10de5990 ?InitCharacterSpecific@char_script_Alex@@UAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.






// STUB: SHH 0x10de59c0 ?IsSwarmInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.
















// STUB: SHH 0x10de5af0 ?IsAsphyxiaInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.





















// STUB: SHH 0x10de5be0 ?IsSepulcherInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















// STUB: SHH 0x10de5cd0 ?IsBloodBossInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















// STUB: SHH 0x10de5dc0 ?IsAmnionInTargetList@char_script_Alex@@QAE_NXZ // Retail body remains to be reconstructed.






















int char_script_Alex::GetAlexCostumeIndex() // STUB: SHH 0x10de5eb0 // The PC TStaticParams layout places costumeIndex at 0x70 instead of 0x60.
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

// STUB: SHH 0x10de6150 ?Flashlight_Snap@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6250 ?Flashlight_SetSourceAndTargetToDefault@char_script_Alex@@UAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.








// STUB: SHH 0x10de62f0 ?Flashlight_SetTargetToPrecision@char_script_Alex@@UAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.





// STUB: SHH 0x10de6340 ?Flashlight_SetTargetPrecision@char_script_Alex@@UAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.







// STUB: SHH 0x10de63a0 ?Flashlight_SetTargetToLookAt@char_script_Alex@@UAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.






// STUB: SHH 0x10de6410 ?Flashlight_EnableParticleFogHighlighting@char_script_Alex@@UAEX_NM@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
void char_script_Alex::Flashlight_Log(char* message) // FUNCTION: SHH 0x10de6490 // Verify emission of the out-of-line logging helper.
{
	TErrorString error(message);
	Log(error);
}
// STUB: SHH 0x10de64f0 ?Flashlight_Enable@char_script_Alex@@QAEX_N@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.










// STUB: SHH 0x10de6560 ?Flashlight_SetColor@char_script_Alex@@QAEXMMM@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
















// STUB: SHH 0x10de6620 ?Flashlight_SetFOV@char_script_Alex@@QAEXM@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.








// STUB: SHH 0x10de6670 ?Flashlight_EnableFlicker@char_script_Alex@@QAEX_N@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.








// STUB: SHH 0x10de66c0 ?Flashlight_EnableDebug@char_script_Alex@@QAEX_N@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de66f0 ?Flashlight_SetLightTargetLocation@char_script_Alex@@QAEXAAUTVector@@@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6720 ?Flashlight_SetLightOriginMatrix@char_script_Alex@@QAEXAAUTMatrix4@@@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6750 ?Flashlight_LockRelativeToChar@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.





void char_script_Alex::Flashlight_UnlockRelativeToChar() // FUNCTION: SHH 0x10de67d0
{
	Flashlight_SetSourceAndTargetToDefault();
}


// STUB: SHH 0x10de67f0 ?Flashlight_TargetLockRelativeToEnemyJoint_Interp@char_script_Alex@@QAEXHH@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.










// STUB: SHH 0x10de6890 ?Flashlight_TargetLockRelativeToEnemyJoint_NoInterp@char_script_Alex@@QAEXHH@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.










// STUB: SHH 0x10de6930 ?Flashlight_LockoutCinematicOverride@char_script_Alex@@QAEX_N@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6960 ?Inventory_Restore@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6980 ?InventoryItem_Restore@char_script_Alex@@QAEXABUTString@@@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.











































// STUB: SHH 0x10de69a0 ?InvestigationCamera_SetFOV@char_script_Alex@@QAEXMM@Z // Retail body remains to be reconstructed.
























// STUB: SHH 0x10de6a60 ?PreCacheSecondaryModel@char_script_Alex@@QAEXPBD@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6a80 ?LoadSecondaryModel@char_script_Alex@@QAEXPBD@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6aa0 ?SwapForSecondaryModel@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6ac0 ?IsUsingSecondaryModel@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6af0 ?PreCacheTertiaryModel@char_script_Alex@@QAEXPBD@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6b10 ?LoadTertiaryModel@char_script_Alex@@QAEXPBD@Z // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6b30 ?SwapForTertiaryModel@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.




// STUB: SHH 0x10de6b50 ?IsUsingTertiaryModel@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.


struct TRTTI;

// FUNCTION: SHH 0x10de70f0 ??$rtti_cast@UTCamComInvestigation@@@@YAPAUTCamComInvestigation@@PAUTRTTI@@@Z
template TCamComInvestigation* rtti_cast<TCamComInvestigation>(TRTTI*);


// STUB: SHH 0x10de6170 ?Flashlight_SetTargetBoneFacing@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6b80 ?IsRadioVisible@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6bd0 ?IsFlashLightVisible@char_script_Alex@@QAE_NXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
// STUB: SHH 0x10de6c20 ?SetPlayerDied@char_script_Alex@@QAEXXZ // Requires the complete IAlex and ICharacterSilentHill types, including the lane-owned TAI base.
