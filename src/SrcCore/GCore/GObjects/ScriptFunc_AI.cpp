#include "ICharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "../../GScriptCore/ScriptCharacter.h"
#include "GameCharState.h"
#include "StdSequenceOptimizers.hpp"
#include "../AITools.h"
#include "AI.h"
#include "../AIAttributes.h"
#include "../AIGoalBase.h"
#include "../AIActionBase.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "../AIAttackMgr.h"


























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






















void scripting::TScriptCharacter::AI_OfferDialog(char* szType) // FUNCTION: SHH 0x1059ca70
{
	m_owner->PlayDialogLine(szType, 0, false, false, 0);
}

// STUB: SHH 0x1059caa0 ?AI_HasPartner@TScriptCharacter@scripting@@QAE_NMPAH@Z // Retail body remains to be reconstructed.
































// STUB: SHH 0x1059cc50 ?AI_GetDestinationHintFacing@TScriptCharacter@scripting@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.




























// STUB: SHH 0x1059cd30 ?AI_Log@TScriptCharacter@scripting@@QAEXABUTString@@@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x1059cdb0 ?AI_IsRunningToCover@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.

















int scripting::TScriptCharacter::AI_GetCurrentActionID(int optionalID) // FUNCTION: SHH 0x1059ce20
{
	ICharacter* pOwner = m_owner;
	if (optionalID > 0)
		pOwner = TAITools::FastCharacterCast(optionalID);

	TAIGoalBase* pGoal = pOwner->GetAI()->GetBrain()->Get_CurrentGoal();
	if (pGoal && pGoal->GetCurrentAction())
		return pGoal->GetCurrentAction()->m_eActionType;
	return -1;
}




int scripting::TScriptCharacter::AI_GetCurrentGoalID(int optionalID) // FUNCTION: SHH 0x1059cea0
{
	ICharacter* pOwner = m_owner;
	if (optionalID > 0)
		pOwner = TAITools::FastCharacterCast(optionalID);

	if (pOwner->GetAI()->GetBrain()->Get_CurrentGoal())
		return pOwner->GetAI()->GetBrain()->Get_CurrentGoal()->GetGoalType();
	return -1;
}




int scripting::TScriptCharacter::AI_GetAggressionLevelIndex() // FUNCTION: SHH 0x1059cf30
{
	return m_owner->GetAI()->GetBrain()->Get_AggressionLevel();
}

// STUB: SHH 0x1059cf70 ?AI_GetAggressionLevel@TScriptCharacter@scripting@@QAEABUTIDString@@XZ // Retail body remains to be reconstructed.













void scripting::TScriptCharacter::SetCharOpenLevel(int openness) // FUNCTION: SHH 0x1059d030
{
	m_owner->m_openLevel = openness;
}

// STUB: SHH 0x1059d050 ?AI_ShouldAttack@TScriptCharacter@scripting@@QAE_NH_N@Z // Retail body remains to be reconstructed.

























int scripting::TScriptCharacter::AI_GetObjectIDByName(const TIDString& name) // FUNCTION: SHH 0x1059d0f0
{
	IObject* pObject = TGO::GetObjectByName(name);
	if (pObject)
	{
		return pObject->GetID();
	}
	return 0;
}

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











int scripting::TScriptCharacter::AI_GetCurrentHint() // FUNCTION: SHH 0x1059d400
{
	ICharacter* pCharacter = m_scriptData->pCharacter;
	IAIHint* pHint = pCharacter->GetAI()->GetCurrentHint(false);
	if (pHint)
		return pHint->GetID();
	return 0;
}



EAIHintType scripting::TScriptCharacter::AI_GetCurrentHintType() // FUNCTION: SHH 0x1059d450
{
	ICharacter* pCharacter = m_scriptData->pCharacter;
	IAIHint* pHint = pCharacter->GetAI()->GetCurrentHint(false);
	if (pHint)
		return pHint->GetHintType();
	return HINTTYPE_INVALID;
}




// STUB: SHH 0x1059d4a0 ?AI_GetDestinationHint@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.













bool scripting::TScriptCharacter::AI_AtHint() // FUNCTION: SHH 0x1059d4f0
{
	return AI_GetCurrentHint() != 0;
}

bool scripting::TScriptCharacter::AI_DisableDefaultAnim() // FUNCTION: SHH 0x1059d510
{
	return AI_GetBrain().Get_OverrideAnims();
}

// STUB: SHH 0x1059d540 ?AI_NotifyDisengageHint@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.


















// STUB: SHH 0x1059d620 ?AI_GetFacingDirWorld@TScriptCharacter@scripting@@QAE_NAAUTVector@@PAM@Z // Retail body remains to be reconstructed.


































// STUB: SHH 0x1059d7e0 ?AI_GetMovementDirection@TScriptCharacter@scripting@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.













bool scripting::TScriptCharacter::AI_GetNavMessage(const TVector& position, const TVector& destination, float& urgency) // FUNCTION: SHH 0x1059d8e0
{
	return false;
}

void scripting::TScriptCharacter::AI_NotifyActionComplete() // FUNCTION: SHH 0x1059d8f0
{
	ICharacter* pCharacter = m_scriptData->pCharacter;
	if (pCharacter)
	{
		TAI* pAI = pCharacter->GetAI();
		if (pAI)
		{
			TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
			if (pState)
				pState->NotifyActionComplete();
			pState = pAI->GetActiveState(STATE_UseHint);
			if (pState)
				pState->NotifyActionComplete();
			pState = pAI->GetActiveState(STATE_Goto);
			if (pState)
				pState->NotifyActionComplete();
		}
	}
}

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




















int scripting::TScriptCharacter::AI_GetCharClass() // FUNCTION: SHH 0x1059e4a0
{
	if (m_owner)
	{
		return m_owner->GetAI()->GetAttributes()->Get_CharClass();
	}
	return -1;
}
int scripting::TScriptCharacter::AI_GetTargetCharClass() // FUNCTION: SHH 0x1059e4e0
{
	ICharacter* pTarget = TAITools::FastCharacterCast(m_scriptData->m_pTargetFinder->GetTarget());
	if (pTarget)
		return pTarget->GetAI()->GetAttributes()->Get_CharClass();
	return -1;
}


// STUB: SHH 0x1059e540 ?AI_GetFacingToTarget@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e5f0 ?AI_GetFacingToAimPosition@TScriptCharacter@scripting@@QAEXAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e690 ?AI_GetPositionOfObjectByID@TScriptCharacter@scripting@@QAE_NHAAUTVector@@@Z // Retail body remains to be reconstructed.












// STUB: SHH 0x1059e710 ?AI_GetFacingToObjectByID@TScriptCharacter@scripting@@QAEXHAAUTVector@@@Z // Retail body remains to be reconstructed.



















void scripting::TScriptCharacter::AI_GetPositionOfTarget(TVector& position) // FUNCTION: SHH 0x1059e8e0
{
	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		const TVector& vTarget = pAI->GetBrain()->Get_TargetLastVisiblePosition();
		position = vTarget;
	}
	else
	{
		position.x = 0.0f;
		position.y = 0.0f;
		position.z = 0.0f;
	}
}

void scripting::TScriptCharacter::AI_GetAngleToTarget(float& angleDegs) // FUNCTION: SHH 0x1059e980
{
	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		TVector facing;
		AI_GetFacingToTarget(facing);
		angleDegs = AI_GetAngleToFacing(facing);
	}
	else
		angleDegs = 0.0f;
}


// STUB: SHH 0x1059e9f0 ?AI_GetAngleToFacing@TScriptCharacter@scripting@@QAEMABUTVector@@@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x1059eab0 ?AI_GetAngleBetweenFacings@TScriptCharacter@scripting@@QAEMABUTVector@@0@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x1059eb70 ?AI_SafeToShoot@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x1059eba0 ?AI_DisallowFightOwnership@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.








void scripting::TScriptCharacter::AI_ResetGuardVars() // FUNCTION: SHH 0x1059ec00 ?AI_ResetGuardVars@TScriptCharacter@scripting@@QAEXXZ
{
	TAI* unk1 = m_owner->GetAI();

	if (unk1) unk1->GetAttackMgr()->ResetAutoBlockVars();

}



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

bool scripting::TScriptCharacter::AI_IsDisabled() // FUNCTION: SHH 0x1059f650
{
	if (AI_IsGloballyDisabled())
		return true;

	if (!m_owner->GetAI()->Enabled()) return true;


	return false;
}


// STUB: SHH 0x1059f6a0 ?AI_Counter_Valid@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.







void scripting::TScriptCharacter::AI_Counter_Offer(const char* key, bool bActivate, float overrideCounterRuleChance) // FUNCTION: SHH 0x1059f6f0
{



	m_owner->OfferCounterToTarget(key, bActivate, overrideCounterRuleChance, overrideCounterRuleChance > 0.0f);

}








// STUB: SHH 0x1059f740 ?AI_Counter_Offer_Group@TScriptCharacter@scripting@@QAEXPBD_NM1HM@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x1059f7a0 ?AI_Counter_Rule@TScriptCharacter@scripting@@QAEXPBDFM@Z // Retail body remains to be reconstructed.












void scripting::TScriptCharacter::AI_Offer_Dodge(const char* key, int index, bool bActivate) // FUNCTION: SHH 0x1059f8a0
{
	m_owner->OfferDodgeToTarget(key, bActivate, index);
}





void scripting::TScriptCharacter::AI_Accept_Dodge() // FUNCTION: SHH 0x1059f8d0
{
	if (m_owner->GetAI())
	{
		m_owner->GetAI()->AcceptCurrentDodge();
	}
}



// STUB: SHH 0x1059f910 ?AI_IsDodgeActive@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.











// STUB: SHH 0x1059f970 ?AI_InvalidateFightOwner@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




















// STUB: SHH 0x1059fa40 ?AI_ForceFightOwner@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




















void scripting::TScriptCharacter::AI_SetCanBeATarget(bool canBeATarget) // FUNCTION: SHH 0x1059fb30
{
	m_owner->m_canBeATarget = canBeATarget;
}


bool scripting::TScriptCharacter::AI_CanIBeATarget() // FUNCTION: SHH 0x1059fb50
{
	return m_owner->m_canBeATarget;
}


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
