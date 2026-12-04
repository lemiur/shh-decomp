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
#include "../AIActionAttack.h"
#include "../AIMgr.h"
#include "../AISquad.h"
#include "../AISquadMgr.h"
#include "../AIStateGoto.h"
#include "../IAIHint.h"
#include "../AIWorkingMemory.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "../AIMovement.h"
#include "../AIStateUseHint.h"
















const TMatrix4& scripting::TScriptCharacter::AI_GetCharMtx(int* pOptionalID) // FUNCTION: SHH 0x1059c140
{
	ICharacter* pCharacter = pOptionalID ? TAITools::FastCharacterCast(*pOptionalID) : m_owner;
	if (pCharacter)
		return pCharacter->Mtx_GetWorld();
	return TMatrix4::IDENTITY;
}
bool scripting::TScriptCharacter::AI_IsMovementOverriden() // FUNCTION: SHH 0x1059c190
{
	TAI* pAI = m_owner->GetAI();
	if (pAI && pAI->GetMovement()->IsBypassed())
	{
		return true;
	}
	return false;
}



// STUB: SHH 0x1059c1e0 ?AI_NotifySound@TScriptCharacter@scripting@@QAEXHM_NPAHPAUTVector@@0@Z // Retail body remains to be reconstructed.







































int scripting::TScriptCharacter::AI_ExecuteInterpretedScript(const char* szScript) // FUNCTION: SHH 0x1059c3b0
{
	return 0;
}






// STUB: SHH 0x1059c3c0 ?AI_AllowAttackMovement@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.
































int scripting::TScriptCharacter::AI_GetBestKnownEnemy() // FUNCTION: SHH 0x1059c500
{

	TAIWMFact* pBestEnemy = m_owner->GetAI()->GetWorkingMemory()->FindFactCharacterMax(m_owner->GetAI(), true, false);

	if (pBestEnemy && pBestEnemy->IsSet(TAIWMFact::FACTMASK_TargetObject))
	{
		return pBestEnemy->GetTargetObject();
	}
	return 0;
}

TAISquad* scripting::AI_GetSquad(scripting::TScriptCharacter* pChar) // FUNCTION: SHH 0x1059c570
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pChar->GetOwner()->GetAI());
	TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
	return pSquad;
}

int scripting::TScriptCharacter::AI_GetNumSquadMembers() // FUNCTION: SHH 0x1059c5d0
{
	TAISquad* pSquad = AI_GetSquad(this);
	if (pSquad)
	{
		return pSquad->GetNumSquadMembers();
	}
	return 0;
}

void scripting::TScriptCharacter::AI_GetSquadPartnerID(int iPartnerIndex, int& nPartnerID) // STUB: SHH 0x1059c610 // Retail copies the partner pointer into one more temporary before GetAIObjectID; not reproduced yet.
{
	TAISquad* pSquad = AI_GetSquad(this);


	if (pSquad && iPartnerIndex >= 0 && iPartnerIndex < pSquad->GetNumSquadMembers())

		nPartnerID = TAITools::GetAIObjectID(pSquad->GetSquadMembers()[iPartnerIndex]);

	nPartnerID = 0; // BUG: original clears the ID it has just found
}

bool scripting::TScriptCharacter::AI_IsSquadLeader() // FUNCTION: SHH 0x1059c680
{

	TAISquad* pSquad = AI_GetSquad(this);
	if (pSquad)
	{
		if (m_owner->GetAI() == pSquad->GetSquadLeader())
		{
			return true;
		}
	}

	return false;
}

bool scripting::TScriptCharacter::AI_GetSquadLeaderInfo(int* id, int* charClass) // FUNCTION: SHH 0x1059c6d0
{
	TAISquad* pSquad = AI_GetSquad(this);
	if (pSquad)
	{
		TAI* pLeader = pSquad->GetSquadLeader();
		if (pLeader)
		{
			if (id)
				*id = TAITools::GetAIObjectID(pLeader);
			if (charClass)
				*charClass = pLeader->GetAttributes()->Get_CharClass();

			return true;
		}
	}

	return false;
}

// STUB: SHH 0x1059c740 ?AI_GetTargetAimPosition@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.



































void scripting::TScriptCharacter::AI_AddSquadConfidence(float change) // FUNCTION: SHH 0x1059c8f0
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(m_owner->GetAI());

	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);

		if (pSquad)
		{
			ICharacter* pMe = m_owner;
			ICharacter* pSquadChar = 0;

			for (int i = 0; i < pSquad->GetNumSquadMembers(); ++i)
			{
				TAI* pSquadAI = pSquad->GetSquadMembers().At(i);

				pSquadAI->GetBrain()->Add_Confidence(change);
			}
		}
	}
}

void scripting::TScriptCharacter::AI_MultSquadConfidence(float change) // FUNCTION: SHH 0x1059c9b0
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(m_owner->GetAI());

	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);

		if (pSquad)
		{
			ICharacter* pMe = m_owner;
			ICharacter* pSquadChar = 0;

			for (int i = 0; i < pSquad->GetNumSquadMembers(); ++i)
			{
				TAI* pSquadAI = pSquad->GetSquadMembers().At(i);

				pSquadAI->GetBrain()->Mult_Confidence(change);
			}
		}
	}
}

void scripting::TScriptCharacter::AI_OfferDialog(char* szType) // FUNCTION: SHH 0x1059ca70
{
	m_owner->PlayDialogLine(szType, 0, false, false, 0);
}

// STUB: SHH 0x1059caa0 ?AI_HasPartner@TScriptCharacter@scripting@@QAE_NMPAH@Z // Retail body remains to be reconstructed.
































// STUB: SHH 0x1059cc50 ?AI_GetDestinationHintFacing@TScriptCharacter@scripting@@QAE_NAAUTVector@@@Z // Retail body remains to be reconstructed.




























void scripting::TScriptCharacter::AI_Log(const TString& str) // FUNCTION: SHH 0x1059cd30
{
	Log(str.GetBufPtr());
}

bool scripting::TScriptCharacter::AI_IsRunningToCover() // FUNCTION: SHH 0x1059cdb0
{
	TAIStateGoto* pStateGoto = static_cast<TAIStateGoto*>(m_owner->GetAI()->GetActiveState(STATE_Goto));
	if (pStateGoto)
	{
		unsigned int hHint = pStateGoto->GetDestHint();
		if (hHint)
		{
			IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(hHint, false));
			if (pHint && pHint->IsCombatHint())
			{
				return true;
			}
		}
	}
	return false;
}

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

bool scripting::TScriptCharacter::AI_ShouldAttack(int id, bool bAlsoCheckTheirStance) // FUNCTION: SHH 0x1059d050
{
	if (TAITools::ShouldAttack(m_owner->GetAI(), id, true))
	{
		if (bAlsoCheckTheirStance)
		{

			ICharacter* pThem = TAITools::FastCharacterCast(id);
			if (pThem)
			{

				if (!TAITools::ShouldAttack(pThem->GetAI(), m_owner->GetID(), true))
				{
					return false;
				}
			}
		}


		return true;
	}


	return false;
}

int scripting::TScriptCharacter::AI_GetObjectIDByName(const TIDString& name) // FUNCTION: SHH 0x1059d0f0
{
	IObject* pObject = TGO::GetObjectByName(name);
	if (pObject)
	{
		return pObject->GetID();
	}
	return 0;
}

void scripting::TScriptCharacter::AI_TriggerHint(int id, int pOptionalCharacter) // FUNCTION: SHH 0x1059d130
{

	IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(id, false));

	if (pHint)
	{

		ICharacter* pTriggerCharacter = 0;
		if (pOptionalCharacter)

			pTriggerCharacter = TAITools::FastCharacterCast(pOptionalCharacter);




		if (pTriggerCharacter)

			pHint->TriggerCharacter(pTriggerCharacter);



		else

			pHint->Trigger();
	}

}


void scripting::TScriptCharacter::AI_TriggerBestHint(int id1, int id2, const TVector& vAvoidPos, int* pOptionalCharacter) // FUNCTION: SHH 0x1059d1a0
{
	int ids[] = { id1, id2 };
	AI_TriggerBestHint(ids, 2, vAvoidPos, pOptionalCharacter);
}



// STUB: SHH 0x1059d1e0 ?AI_TriggerBestHint@TScriptCharacter@scripting@@QAEXPAHHABUTVector@@0@Z // Retail body remains to be reconstructed.







































bool scripting::TScriptCharacter::AI_HintTasksComplete() // FUNCTION: SHH 0x1059d340
{
	ICharacter* pChar = m_scriptData->pCharacter;
	TAIStateUseHint* pStateUseHint = static_cast<TAIStateUseHint*>(pChar->GetAI()->GetActiveState(STATE_UseHint));
	if (pStateUseHint)
		return pStateUseHint->TasksComplete();

	return true;
}





float scripting::TScriptCharacter::AI_GetElapsed() // FUNCTION: SHH 0x1059d390
{
	return TAITools::GetLastDelta();
}

bool scripting::TScriptCharacter::AI_EnRouteToCover() // FUNCTION: SHH 0x1059d3a0
{
	ICharacter* pChar = m_scriptData->pCharacter;
	IAIHint* pHint = pChar->GetAI()->GetBrain()->Get_DestinationHint();
	if (pHint && pHint->IsCombatHint())
		return true;

	return false;
}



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




int scripting::TScriptCharacter::AI_GetDestinationHint() // FUNCTION: SHH 0x1059d4a0
{
	TAIStateGoto* pStateGoto = static_cast<TAIStateGoto*>(m_owner->GetAI()->GetActiveState(STATE_Goto));
	if (pStateGoto)
	{
		unsigned int hHint = pStateGoto->GetDestHint();
		if (hHint)
		{
			return hHint;
		}
	}
	return 0;
}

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









void scripting::TScriptCharacter::AI_DirCharRelToWorld(TVector& dir) // FUNCTION: SHH 0x1059dea0
{
	const TMatrix4& mWorld = m_owner->Mtx_GetWorld();
	TMatrix3 mWorldRot(*mWorld.Get_Matrix3());
	dir = mWorldRot * dir;
}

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


void scripting::TScriptCharacter::AI_GetFacingToTarget(TVector& facing) // FUNCTION: SHH 0x1059e540
{
	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		const TVector& vTargetPos = pAI->GetBrain()->Get_TargetPosition();
		const TVector& vMyPos = pAI->GetPosition();
		TVector vDelta = vTargetPos - vMyPos;
		vDelta.y = 0.0f;
		facing = vDelta.Normal();
	}
}

void scripting::TScriptCharacter::AI_GetFacingToAimPosition(TVector& facing) // FUNCTION: SHH 0x1059e5f0
{
	TAI* pAI = m_owner->AI();

	if (pAI)
	{
		TVector targetPos = AI_GetTargetAimPosition();
		TVector delta = targetPos - pAI->GetPosition();
		delta.y = 0.0f;
		facing = delta.Normal();
	}
}

bool scripting::TScriptCharacter::AI_GetPositionOfObjectByID(int id, TVector& position) // FUNCTION: SHH 0x1059e690
{
	IObject* pObj = TGO::GetObject(id, false);
	if (pObj)
	{
		position = pObj->Mtx_GetPosition();
		return true;
	}

	position.Zero();
	return false;
}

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


float scripting::TScriptCharacter::AI_GetAngleToFacing(const TVector& facing) // FUNCTION: SHH 0x1059e9f0
{
	ASSERT(m_owner);
	float angleDegs = 0.0f; // NOTE: original sets this and never reads it
	const TVector& vLook = m_owner->Mtx_GetWorld().rz;
	const TVector& vFace = facing.Normal();
	if (!vLook.ValidNumbers() || !vFace.ValidNumbers())
		return 0.0f;
	return AI_GetAngleBetweenFacings(vLook, vFace);
}

float scripting::TScriptCharacter::AI_GetAngleBetweenFacings(const TVector& facing1, const TVector& facing2) // FUNCTION: SHH 0x1059eab0
{
	float angleDegs = 0.0f;
	float dot = facing1 ^ facing2;
	float angleError = MACos(dot) * 57.29578f;
	float sign = facing1.x * facing2.z - facing1.z * facing2.x;
	angleDegs = sign < 0.0f ? angleError : -angleError;
	return angleDegs;
}

bool scripting::TScriptCharacter::AI_SafeToShoot() // FUNCTION: SHH 0x1059eb70
{
	return TAIActionAttack::SafeToAttack(m_owner->GetAI(), 0);
}

void scripting::TScriptCharacter::AI_DisallowFightOwnership(float fSeconds) // FUNCTION: SHH 0x1059eba0
{
	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		pAI->GetBrain()->Set_DisallowBrawlOwnerUntil(TAITools::GetElapsedTime() + fSeconds);
	}
}

void scripting::TScriptCharacter::AI_ResetGuardVars() // FUNCTION: SHH 0x1059ec00 ?AI_ResetGuardVars@TScriptCharacter@scripting@@QAEXXZ
{
	TAI* unk1 = m_owner->GetAI();

	if (unk1) unk1->GetAttackMgr()->ResetAutoBlockVars();

}



// STUB: SHH 0x1059ec40 ?AI_GetCoverInfo@TScriptCharacter@scripting@@QAE_NAAUTAICoverWallInfo@@@Z // Retail body remains to be reconstructed.
































































// STUB: SHH 0x1059f0a0 ?AI_IsSuppressed@TScriptCharacter@scripting@@QAE_NM@Z // Retail body remains to be reconstructed.


















bool scripting::TScriptCharacter::AI_IsPausedAtHint() // FUNCTION: SHH 0x1059f180
{
	ICharacter* pChar = m_owner;
	if (pChar->AI())
	{
		TAIStateUseHint* pState = static_cast<TAIStateUseHint*>(pChar->GetAI()->GetActiveState(STATE_UseHint));
		if (pState)
		{
			return pState->IsPaused();
		}
	}

	return false;
}

// STUB: SHH 0x1059f1e0 ?AI_GetNumEnemiesInRange@TScriptCharacter@scripting@@QAEHM@Z // Retail body remains to be reconstructed.

























// STUB: SHH 0x1059f310 ?AI_StraightPathExistsTo@TScriptCharacter@scripting@@QAE_NABUTVector@@PBU3@@Z // Retail body remains to be reconstructed.







bool scripting::TScriptCharacter::AI_CanMoveInDirectionCharRel(const TVector& vDirCharRel, float fDist) // FUNCTION: SHH 0x1059f360
{


	TVector vDirWorld = vDirCharRel;
	AI_DirCharRelToWorld(vDirWorld);

	TVector vWorldPos = m_owner->Mtx_GetPosition() + vDirWorld.Normal() * fDist;
	return AI_StraightPathExistsTo(vWorldPos, 0);
}

bool scripting::TScriptCharacter::AI_CanMoveInDirectionWorld(const TVector& vDirWorld, float fDist) // FUNCTION: SHH 0x1059f400
{
	TVector vWorldPos = m_owner->Mtx_GetPosition() + vDirWorld.Normal() * fDist;
	return AI_StraightPathExistsTo(vWorldPos, 0);
}

// STUB: SHH 0x1059f470 ?AI_GetTurnSpeedRange@TScriptCharacter@scripting@@QAEXAAM0@Z // Retail body remains to be reconstructed.
























bool scripting::TScriptCharacter::AI_Controlled() // FUNCTION: SHH 0x1059f590
{
	return m_owner->IsAIControlled();
}

void scripting::TScriptCharacter::AI_Declare_Branch(scripting::TSequence* pSequence, float weight) // FUNCTION: SHH 0x1059f5b0
{
	m_scriptData->m_dAIBranches.Add(new TAIBranch(pSequence, weight));
}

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


bool scripting::TScriptCharacter::AI_Counter_Valid() // FUNCTION: SHH 0x1059f6a0
{
	if (m_owner->GetAI() && m_owner->GetAI()->m_counterCharacterID)
		return true;

	return false;
}

void scripting::TScriptCharacter::AI_Counter_Offer(const char* key, bool bActivate, float overrideCounterRuleChance) // FUNCTION: SHH 0x1059f6f0
{



	m_owner->OfferCounterToTarget(key, bActivate, overrideCounterRuleChance, overrideCounterRuleChance > 0.0f);

}








void scripting::TScriptCharacter::AI_Counter_Offer_Group(const char* key, bool bActive, float Radius, bool check360, int coolDownTicks, float overrideCounterRuleChance) // FUNCTION: SHH 0x1059f740
{


	m_owner->OfferCounterToGroup(key, bActive, Radius, check360, coolDownTicks, overrideCounterRuleChance, overrideCounterRuleChance > 0.0f);
}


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

// FUNCTION: SHH 0x105a0cf0 ?Add_Confidence@TAIBrain@@QAEXM@Z
// FUNCTION: SHH 0x105a0dc0 ?Mult_Confidence@TAIBrain@@QAEXM@Z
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
