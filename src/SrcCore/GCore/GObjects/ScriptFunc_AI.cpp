#include "ICharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "../../GScriptCore/ScriptCharacter.h"
#include "GameCharState.h"
#include "StdSequenceOptimizers.hpp"
#include "../AITools.h"

































const TMatrix4& scripting::TScriptCharacter::AI_GetCharMtx(int* pOptionalID) // FUNCTION: SHH 0x1059c140
{
	ICharacter* pCharacter = pOptionalID ? TAITools::FastCharacterCast(*pOptionalID) : m_owner;
	if (pCharacter)
		return pCharacter->Mtx_GetWorld();
	return TMatrix4::IDENTITY;
}


// STUB: SHH 0x1059c190 ?AI_IsMovementOverriden@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x1059c1e0 ?AI_NotifySound@TScriptCharacter@scripting@@QAEXHM_NPAHPAUTVector@@0@Z // Retail body remains to be reconstructed.







































int scripting::TScriptCharacter::AI_ExecuteInterpretedScript(const char* szScript) // FUNCTION: SHH 0x1059c3b0
{
	return 0;
}






// STUB: SHH 0x1059c3c0 ?AI_AllowAttackMovement@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.
































// STUB: SHH 0x1059c500 ?AI_GetBestKnownEnemy@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059c570 ?AI_GetSquad@scripting@@YAPAUTAISquad@@PAUTScriptCharacter@1@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x1059c5d0 ?AI_GetNumSquadMembers@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x1059c610 ?AI_GetSquadPartnerID@TScriptCharacter@scripting@@QAEXHAAH@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x1059c680 ?AI_IsSquadLeader@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x1059c6d0 ?AI_GetSquadLeaderInfo@TScriptCharacter@scripting@@QAE_NPAH0@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x1059c740 ?AI_GetTargetAimPosition@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.



































// STUB: SHH 0x1059c8f0 ?AI_AddSquadConfidence@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






















// STUB: SHH 0x1059c9b0 ?AI_MultSquadConfidence@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






















// STUB: SHH 0x1059ca70 ?AI_OfferDialog@TScriptCharacter@scripting@@QAEXPAD@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x1059caa0 ?AI_HasPartner@TScriptCharacter@scripting@@QAE_NMPAH@Z // Retail body remains to be reconstructed.
































// STUB: SHH 0x1059cc50 ?AI_GetDestinationHintFacing@TScriptCharacter@scripting@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.




























// STUB: SHH 0x1059cd30 ?AI_Log@TScriptCharacter@scripting@@QAEXABUTString@@@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x1059cdb0 ?AI_IsRunningToCover@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.

















// STUB: SHH 0x1059ce20 ?AI_GetCurrentActionID@TScriptCharacter@scripting@@QAEHH@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x1059cea0 ?AI_GetCurrentGoalID@TScriptCharacter@scripting@@QAEHH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x1059cf30 ?AI_GetAggressionLevelIndex@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x1059cf70 ?AI_GetAggressionLevel@TScriptCharacter@scripting@@QAEABUTIDString@@XZ // Retail body remains to be reconstructed.













// STUB: SHH 0x1059d030 ?SetCharOpenLevel@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x1059d050 ?AI_ShouldAttack@TScriptCharacter@scripting@@QAE_NH_N@Z // Retail body remains to be reconstructed.

























// STUB: SHH 0x1059d0f0 ?AI_GetObjectIDByName@TScriptCharacter@scripting@@QAEHABUTIDString@@@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x1059d130 ?AI_TriggerHint@TScriptCharacter@scripting@@QAEXHH@Z // Retail body remains to be reconstructed.





























void scripting::TScriptCharacter::AI_TriggerBestHint(int id1, int id2, const TVector& vAvoidPos, int* pOptionalCharacter) // FUNCTION: SHH 0x1059d1a0
{
	int ids[] = { id1, id2 };
	AI_TriggerBestHint(ids, 2, vAvoidPos, pOptionalCharacter);
}



// STUB: SHH 0x1059d1e0 ?AI_TriggerBestHint@TScriptCharacter@scripting@@QAEXPAHHABUTVector@@0@Z // Retail body remains to be reconstructed.







































// STUB: SHH 0x1059d340 ?AI_HintTasksComplete@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.













float scripting::TScriptCharacter::AI_GetElapsed() // FUNCTION: SHH 0x1059d390
{
	return TAITools::GetLastDelta();
}

// STUB: SHH 0x1059d3a0 ?AI_EnRouteToCover@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059d400 ?AI_GetCurrentHint@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.










// STUB: SHH 0x1059d450 ?AI_GetCurrentHintType@TScriptCharacter@scripting@@QAE?AW4EAIHintType@@XZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059d4a0 ?AI_GetDestinationHint@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.













bool scripting::TScriptCharacter::AI_AtHint() // FUNCTION: SHH 0x1059d4f0
{
	return AI_GetCurrentHint() != 0;
}

// STUB: SHH 0x1059d510 ?AI_DisableDefaultAnim@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x1059d540 ?AI_NotifyDisengageHint@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.


















// STUB: SHH 0x1059d620 ?AI_GetFacingDirWorld@TScriptCharacter@scripting@@QAE_NAAUTVector@@PAM@Z // Retail body remains to be reconstructed.


































// STUB: SHH 0x1059d7e0 ?AI_GetMovementDirection@TScriptCharacter@scripting@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.













bool scripting::TScriptCharacter::AI_GetNavMessage(const TVector& position, const TVector& destination, float& urgency) // FUNCTION: SHH 0x1059d8e0
{
	return false;
}

// STUB: SHH 0x1059d8f0 ?AI_NotifyActionComplete@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x1059d990 ?AI_GetBrain@TScriptCharacter@scripting@@QAEAAUTAIBrain@@XZ // Retail body remains to be reconstructed.







// STUB: SHH 0x1059dad0 ?AI_GetAttributes@TScriptCharacter@scripting@@QAEAAUTAIAttributes@@XZ // Retail body remains to be reconstructed.







// STUB: SHH 0x1059dc10 ?AI_GetEvents@TScriptCharacter@scripting@@QAEAAUTAIEvents@@XZ // Retail body remains to be reconstructed.







// STUB: SHH 0x1059dd80 ?AI_DirWorldToCharRel@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x1059dea0 ?AI_DirCharRelToWorld@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x1059df80 ?AI_PressMovementWorld@TScriptCharacter@scripting@@QAEXABUTVector@@M_N@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x1059e040 ?AI_PressMovementLocal@TScriptCharacter@scripting@@QAEXABUTVector@@M_N@Z // Retail body remains to be reconstructed.




























// STUB: SHH 0x1059e1e0 ?AI_PressRightStickWorld@TScriptCharacter@scripting@@QAEXABUTVector@@M_N@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x1059e2a0 ?AI_PressRightStickLocal@TScriptCharacter@scripting@@QAEXABUTVector@@M_N@Z // Retail body remains to be reconstructed.
























// STUB: SHH 0x1059e3d0 ?AI_GetInterestPointType@TScriptCharacter@scripting@@QAEABUTIDString@@XZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x1059e4a0 ?AI_GetCharClass@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x1059e4e0 ?AI_GetTargetCharClass@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x1059e540 ?AI_GetFacingToTarget@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e5f0 ?AI_GetFacingToAimPosition@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e690 ?AI_GetPositionOfObjectByID@TScriptCharacter@scripting@@QAE_NHAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e710 ?AI_GetFacingToObjectByID@TScriptCharacter@scripting@@QAEXHAAUTVector@@@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x1059e8e0 ?AI_GetPositionOfTarget@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x1059e980 ?AI_GetAngleToTarget@TScriptCharacter@scripting@@QAEXAAM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x1059e9f0 ?AI_GetAngleToFacing@TScriptCharacter@scripting@@QAEMABUTVector@@@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x1059eab0 ?AI_GetAngleBetweenFacings@TScriptCharacter@scripting@@QAEMABUTVector@@0@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x1059eb70 ?AI_SafeToShoot@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x1059eba0 ?AI_DisallowFightOwnership@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x1059ec00 ?AI_ResetGuardVars@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x1059ec40 ?AI_GetCoverInfo@TScriptCharacter@scripting@@QAE_NAAUTAICoverWallInfo@@@Z // Retail body remains to be reconstructed.
































































// STUB: SHH 0x1059f0a0 ?AI_IsSuppressed@TScriptCharacter@scripting@@QAE_NM@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x1059f180 ?AI_IsPausedAtHint@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.














// STUB: SHH 0x1059f1e0 ?AI_GetNumEnemiesInRange@TScriptCharacter@scripting@@QAEHM@Z // Retail body remains to be reconstructed.

























// STUB: SHH 0x1059f310 ?AI_StraightPathExistsTo@TScriptCharacter@scripting@@QAE_NABUTVector@@PBU3@@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x1059f360 ?AI_CanMoveInDirectionCharRel@TScriptCharacter@scripting@@QAE_NABUTVector@@M@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x1059f400 ?AI_CanMoveInDirectionWorld@TScriptCharacter@scripting@@QAE_NABUTVector@@M@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x1059f470 ?AI_GetTurnSpeedRange@TScriptCharacter@scripting@@QAEXAAM0@Z // Retail body remains to be reconstructed.
























bool scripting::TScriptCharacter::AI_Controlled() // FUNCTION: SHH 0x1059f590
{
	return m_owner->IsAIControlled();
}

// STUB: SHH 0x1059f5b0 ?AI_Declare_Branch@TScriptCharacter@scripting@@QAEXPAUTSequence@2@M@Z // Retail body remains to be reconstructed.




void scripting::TScriptCharacter::AI_Enable(bool bEnabled) // FUNCTION: SHH 0x1059f620
{
	m_owner->EnableAI(bEnabled);
}

bool scripting::TScriptCharacter::AI_IsGloballyDisabled() // FUNCTION: SHH 0x1059f640
{
	return TGO::AIDisabled();
}

// STUB: SHH 0x1059f650 ?AI_IsDisabled@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059f6a0 ?AI_Counter_Valid@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x1059f6f0 ?AI_Counter_Offer@TScriptCharacter@scripting@@QAEXPBD_NM@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x1059f740 ?AI_Counter_Offer_Group@TScriptCharacter@scripting@@QAEXPBD_NM1HM@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x1059f7a0 ?AI_Counter_Rule@TScriptCharacter@scripting@@QAEXPBDFM@Z // Retail body remains to be reconstructed.












void scripting::TScriptCharacter::AI_Offer_Dodge(const char* key, int index, bool bActivate) // FUNCTION: SHH 0x1059f8a0
{
	m_owner->OfferDodgeToTarget(key, bActivate, index);
}





// STUB: SHH 0x1059f8d0 ?AI_Accept_Dodge@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.









// STUB: SHH 0x1059f910 ?AI_IsDodgeActive@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059f970 ?AI_InvalidateFightOwner@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x1059fa40 ?AI_ForceFightOwner@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x1059fb30 ?AI_SetCanBeATarget@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x1059fb50 ?AI_CanIBeATarget@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x1059fb70 ?AI_FriendlyInWayOfTarget@TScriptCharacter@scripting@@QAE_NHM@Z // Retail body remains to be reconstructed.


struct TAIBranch;
struct IPartnerManager;

// STUB: SHH 0x105a0cf0 ?Add_Confidence@TAIBrain@@QAEXM@Z // Retail body remains to be reconstructed.
// STUB: SHH 0x105a0dc0 ?Mult_Confidence@TAIBrain@@QAEXM@Z // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105a0e90 ??1TAICounterRule@@QAE@XZ
// FUNCTION: SHH 0x105a0eb0 ?Add@?$TArray@UTAICounterRule@@@@QAEHABUTAICounterRule@@@Z
template int TArray<TAICounterRule>::Add(TAICounterRule const&);
// FUNCTION: SHH 0x105a10d0 ?Add@?$TArray@PAUTAIBranch@@@@QAEHABQAUTAIBranch@@@Z
template int TArray<TAIBranch*>::Add(TAIBranch* const&);
// FUNCTION: SHH 0x105a1230 ?At@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBEABU?$IInstancePtr@UICharacter@@@@H@Z
template IInstancePtr<ICharacter> const& TArray<IInstancePtr<ICharacter> >::At(int)const ;
// FUNCTION: SHH 0x105a1320 ?Expand@?$TArray@UTAICounterRule@@@@AAEXH@Z
template void TArray<TAICounterRule>::Expand(int);
// FUNCTION: SHH 0x105a13c0 ?MoveToNewBuffer@?$TArray@UTAICounterRule@@@@AAEXXZ
template void TArray<TAICounterRule>::MoveToNewBuffer();
// FUNCTION: SHH 0x105a1440 ?At@?$TArray@UTSequenceMapping@scripting@@@@QBEABUTSequenceMapping@scripting@@H@Z
template scripting::TSequenceMapping const& TArray<scripting::TSequenceMapping>::At(int)const ;
// FUNCTION: SHH 0x105a1530 ?Expand@?$TArray@PAUTAIBranch@@@@AAEXH@Z
template void TArray<TAIBranch*>::Expand(int);
// FUNCTION: SHH 0x105a15d0 ?MoveToNewBuffer@?$TArray@PAUTAIBranch@@@@AAEXXZ
template void TArray<TAIBranch*>::MoveToNewBuffer();
// FUNCTION: SHH 0x105a1680 ?At@?$TArray@PAUIPartnerManager@@@@QBEABQAUIPartnerManager@@H@Z
template IPartnerManager* const& TArray<IPartnerManager*>::At(int)const ;
// FUNCTION: SHH 0x105a1770 ?SetAllocLength@?$TArray@UTAICounterRule@@@@QAEXH@Z
template void TArray<TAICounterRule>::SetAllocLength(int);
// FUNCTION: SHH 0x105a18e0 ?Allocate@?$TArray@UTAICounterRule@@@@CAPAUTAICounterRule@@H@Z
template TAICounterRule* TArray<TAICounterRule>::Allocate(int);
// FUNCTION: SHH 0x105a1930 ??$UninitializedCopy@PAUTAICounterRule@@PAU1@@opt@@YAXPAUTAICounterRule@@00@Z
// FUNCTION: SHH 0x105a1a10 ?SetAllocLength@?$TArray@PAUTAIBranch@@@@QAEXH@Z
template void TArray<TAIBranch*>::SetAllocLength(int);
// FUNCTION: SHH 0x105a1bc0 ?Allocate@?$TArray@PAUTAIBranch@@@@CAPAPAUTAIBranch@@H@Z
template TAIBranch** TArray<TAIBranch*>::Allocate(int);
// FUNCTION: SHH 0x105a1c10 ?Erase@?$TArray@UTAICounterRule@@@@QAEXPAUTAICounterRule@@0@Z
template void TArray<TAICounterRule>::Erase(TAICounterRule*, TAICounterRule*);
// FUNCTION: SHH 0x105a1d10 ??$Destroy@PAUTAICounterRule@@@opt@@YAXPAUTAICounterRule@@0@Z
template void opt::Destroy<TAICounterRule*>(TAICounterRule*, TAICounterRule*);
// FUNCTION: SHH 0x105a1d70 ?Erase@?$TArray@PAUTAIBranch@@@@QAEXPAPAUTAIBranch@@0@Z
template void TArray<TAIBranch*>::Erase(TAIBranch**, TAIBranch**);
// FUNCTION: SHH 0x105a1e50 ??$MoveOpt@PAUTAICounterRule@@PAU1@@detail@opt@@YAXPAUTAICounterRule@@00U?$IsPODTag@$0A@@01@@Z
