#include "ICharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ScriptCharacter.h"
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
#include "AIMgr.h"
#include "../AISquad.h"
#include "../AISquadMgr.h"
#include "../AIStateGoto.h"
#include "../IAIHint.h"
#include "../AIWorkingMemory.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../AIMovement.h"
#include "../AIStateUseHint.h"
#include "AIDatabase.h"
#include "../IInterestPoint.h"
#include "../AIActivityBrawl.h"
#include "../IPartnerManager.h"
#include "../AIStimulusMgr.h"
#include "../AIPathFinder.h"
#include "../ICoverHint.h"
#include "../AITarget.h"






// Returns the world matrix of the character with the given ID, or of this character when no ID is passed. The
// result is the identity matrix if the ID does not belong to a character.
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

// Registers a sound that other AI characters can hear, unless one of this type is already registered for the
// same source. A volume of 100 gives the stimulus its normal radius.
void scripting::TScriptCharacter::AI_NotifySound(int eStimType, float volume, bool bTrackNoisemaker, int* pOptionalID, TVector* pOptionalLocation, bool bRequireLOS) // FUNCTION: SHH 0x1059c1e0
{
	unsigned int hSource = GetMyID();
	if (pOptionalID)
		hSource = *pOptionalID;

	TVector vPos = m_owner->Mtx_GetPosition();
	if (pOptionalLocation)
		vPos = *pOptionalLocation;

	TAIStimulusRecord* pRecord = TAIMgr::GetStimulusMgr()->GetStimulusRecord(static_cast<EAIStimulusType>(eStimType), hSource);
	if (!pRecord)
	{
		TAIStimulusRecordCreateStruct createStruct(static_cast<EAIStimulusType>(eStimType), pOptionalLocation ? *pOptionalLocation : m_owner->Mtx_GetPosition(), hSource);
		createStruct.m_hStimulusTarget = hSource;
		createStruct.m_hStimulusSource = hSource;
		createStruct.m_fRadiusScalar = volume * 0.01f;
		if (bRequireLOS)
			createStruct.m_dwDetectionFlags |= TAIStimulusRecord::DETECTIONFLAG_LOS;
		if (bTrackNoisemaker)
			createStruct.m_dwDynamicPosFlags = TAIStimulusRecord::DYNAMICPOS_TrackSource;
		unsigned int hStim = TAIMgr::GetStimulusMgr()->RegisterStimulus(createStruct);
		int registered = 1;
	}
}














// Does nothing and always returns 0.
int scripting::TScriptCharacter::AI_ExecuteInterpretedScript(const char* szScript) // FUNCTION: SHH 0x1059c3b0
{
	return 0;
}



// Decides whether the character may attack while it moves. The target must be a character. During a goto state
// that allows attacks, the answer is no if the destination is more than 180 units away and the character is
// moving away from its target. A goto state that forbids attacks is not respected: the answer is yes.
bool scripting::TScriptCharacter::AI_AllowAttackMovement() // FUNCTION: SHH 0x1059c3c0
{
	TAI* pAI = m_owner->GetAI();

	if (pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		return false;
	}


	TAIStateGoto* pStateGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
	if (pStateGoto && pStateGoto->AllowAttacking())
	{
		TVector vToTarget = (pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition()).Normal();
		const TVector& vMoveDir = pAI->GetBrain()->Get_MovementDir();








		if (pAI->GetBrain()->Get_DistanceToDest() > 180.0f)
		{
			if ((vToTarget ^ vMoveDir) < -0.1f)
				return false;
		}
		return true;
	}
	return true;
}
// Returns the ID of the enemy this character's working memory rates highest, or 0 if it knows none.
int scripting::TScriptCharacter::AI_GetBestKnownEnemy() // FUNCTION: SHH 0x1059c500
{

	TAIWMFact* pBestEnemy = m_owner->GetAI()->GetWorkingMemory()->FindFactCharacterMax(m_owner->GetAI(), true, false);

	if (pBestEnemy && pBestEnemy->IsSet(TAIWMFact::FACTMASK_TargetObject))
	{
		return pBestEnemy->GetTargetObject();
	}
	return 0;
}
// Returns the squad this character belongs to, or NULL if it has none.
TAISquad* scripting::AI_GetSquad(scripting::TScriptCharacter* pChar) // FUNCTION: SHH 0x1059c570
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pChar->GetOwner()->GetAI());
	TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
	return pSquad;
}
// Returns the size of the character's squad, or 0 if it is not in one.
int scripting::TScriptCharacter::AI_GetNumSquadMembers() // FUNCTION: SHH 0x1059c5d0
{
	TAISquad* pSquad = AI_GetSquad(this);
	if (pSquad)
	{
		return pSquad->GetNumSquadMembers();
	}
	return 0;
}
// Always sets nPartnerID to 0: the ID of the squad member is looked up and then overwritten.
void scripting::TScriptCharacter::AI_GetSquadPartnerID(int iPartnerIndex, int& nPartnerID) // FUNCTION: SHH 0x1059c610
{
	TAISquad* pSquad = AI_GetSquad(this);


	if (pSquad && iPartnerIndex >= 0 && iPartnerIndex < pSquad->GetNumSquadMembers())

		nPartnerID = pSquad->GetSquadMembers()[iPartnerIndex]->GetHOBJECT();

	nPartnerID = 0; // BUG: original clears the ID it has just found
}
// Returns true if this character leads its squad.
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
// Outputs the object ID and character class of the squad's leader. Returns false if there is no leader.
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
// Returns the target's eyes if the AI sees the target, else its last visible point, else its known position.
TVector scripting::TScriptCharacter::AI_GetTargetAimPosition() // FUNCTION: SHH 0x1059c740
{
	TAIBrain* pBrain = m_owner->GetAI()->GetBrain();
	const TVector& vVisiblePos = m_owner->GetAI()->GetTarget()->GetVisiblePosition();
	if (pBrain->Get_TargetVisibleFromEye())
	{
		IObject* pObj = TGO::GetObject(pBrain->Get_TargetObject(), false);
		if (pObj)
			return TGO::GetEyeLocation(pObj);
	}
	else if (vVisiblePos.IsNonZero())
	{
		return m_owner->GetAI()->GetTarget()->GetVisiblePosition();
	}

	unsigned int targetID = m_owner->GetAI()->GetBrain()->Get_TargetObject();
	return m_owner->GetAI()->GetBrain()->Get_TargetPosition();
}

















// Adds the given amount to the confidence of every member of the character's squad, itself included.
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
// Multiplies the confidence of every member of the character's squad, itself included, by the given factor.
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
// Asks the character to speak a dialog line of the given type. Most lines are refused during cutscenes.
void scripting::TScriptCharacter::AI_OfferDialog(char* szType) // FUNCTION: SHH 0x1059ca70
{
	m_owner->PlayDialogLine(szType, 0, false, false, 0);
}
// Returns true and outputs the ID if this character leads a follower within the radius (FLT_MAX = any).
bool scripting::TScriptCharacter::AI_HasPartner(float fWithinRadius, int* pID) // FUNCTION: SHH 0x1059caa0
{
	const TArray<IPartnerManager*>& dManagers = IPartnerManager::s_dPartnerManagers;
	for (unsigned int iMgr = 0; iMgr < dManagers.Length(); ++iMgr)
	{


		const IPartnerManager* pMgr = dManagers.At(iMgr);
		const ICharacter* pLeader = pMgr->GetLeader();
		if (pLeader && pLeader->GetID() == m_owner->GetID())
		{


			for (unsigned int iPartner = 0; iPartner < pMgr->GetFollowers().Length(); ++iPartner)
			{
				const ICharacter* pPartner = pMgr->GetFollowers()[iPartner];
				if (pPartner)
				{
					float fDistToPartnerSq = (pPartner->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).LengthSquared();

					if (fWithinRadius == FLT_MAX || fWithinRadius * fWithinRadius > fDistToPartnerSq)
					{
						if (pID)
							*pID = pPartner->GetID();
						return true;
					}
				}
			}
		}
	}
	return false;
}
// Outputs the facing of the hint the character is heading for, or else of its current hint.
bool scripting::TScriptCharacter::AI_GetDestinationHintFacing(TVector& hintFacing) // FUNCTION: SHH 0x1059cc50
{
	TAIStateGoto* pStateGoto = static_cast<TAIStateGoto*>(m_owner->GetAI()->GetActiveState(STATE_Goto));
	unsigned int hHint = 0;
	if (pStateGoto)
	{
		hHint = pStateGoto->GetDestHint();
	}

	if (!hHint && m_owner->GetAI()->GetCurrentHint(false))
	{
		hHint = m_owner->GetAI()->GetCurrentHint(false)->GetID();
	}
	if (hHint)
	{

		IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(hHint, false));

		if (pHint)
		{
			hintFacing = pHint->Facing();

			return true;
		}
	}

	return false;
}
// Writes a string to the log.
void scripting::TScriptCharacter::AI_Log(const TString& str) // FUNCTION: SHH 0x1059cd30
{
	Log(str.GetBufPtr());
}
// Returns true while the character is moving to a combat hint, such as a cover point.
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
// Returns the type of the AI action in progress, for this or another character, or -1 if there is none.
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


// Returns the type of the AI goal being pursued by this character, or by another one if an ID above 0 is given.
// Returns -1 when there is no goal.
int scripting::TScriptCharacter::AI_GetCurrentGoalID(int optionalID) // FUNCTION: SHH 0x1059cea0
{
	ICharacter* pOwner = m_owner;
	if (optionalID > 0)
		pOwner = TAITools::FastCharacterCast(optionalID);

	if (pOwner->GetAI()->GetBrain()->Get_CurrentGoal())
		return pOwner->GetAI()->GetBrain()->Get_CurrentGoal()->GetGoalType();
	return -1;
}



// Returns the character's aggression level as an index into the AI database's list of level names.
int scripting::TScriptCharacter::AI_GetAggressionLevelIndex() // FUNCTION: SHH 0x1059cf30
{
	return m_owner->GetAI()->GetBrain()->Get_AggressionLevel();
}
// Returns the name of the character's aggression level, or an empty name if the index is out of range.
const TIDString& scripting::TScriptCharacter::AI_GetAggressionLevel() // FUNCTION: SHH 0x1059cf70
{

	const TArray<TIDString>& dAggressionLevels = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->m_dAggressionLevels;
	int nLevel = AI_GetAggressionLevelIndex();
	if (nLevel >= 0 && nLevel < dAggressionLevels.Length())

		return dAggressionLevels[nLevel];


	static TIDString invalidAggression("");
	return invalidAggression;
}
// Sets the character's open level. Transitions and attacks overwrite it, and nothing ever reads it.
void scripting::TScriptCharacter::SetCharOpenLevel(int openness) // FUNCTION: SHH 0x1059d030
{
	m_owner->m_openLevel = openness;
}
// Returns true if this character should attack the given one and, on request, the reverse holds as well.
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
// Looks up an object by name and returns its ID, or 0 if no such object exists.
int scripting::TScriptCharacter::AI_GetObjectIDByName(const TIDString& name) // FUNCTION: SHH 0x1059d0f0
{
	IObject* pObject = TGO::GetObjectByName(name);
	if (pObject)
	{
		return pObject->GetID();
	}
	return 0;
}
// Sends the given character to use an AI hint, or triggers the hint for its own list of characters.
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

// Triggers whichever of two AI hints lies more in the direction away from vAvoidPos.
void scripting::TScriptCharacter::AI_TriggerBestHint(int id1, int id2, const TVector& vAvoidPos, int* pOptionalCharacter) // FUNCTION: SHH 0x1059d1a0
{
	int ids[] = { id1, id2 };
	AI_TriggerBestHint(ids, 2, vAvoidPos, pOptionalCharacter);
}

// Triggers the hint that lies most nearly in the opposite direction to vAvoidPos, seen from this character.
// pOptionalCharacter must not be NULL, despite its name.
void scripting::TScriptCharacter::AI_TriggerBestHint(int* hintIDArray, int numHints, const TVector& vAvoidPos, int* pOptionalCharacter) // FUNCTION: SHH 0x1059d1e0
{
	TVector vToAvoidPosNM = (vAvoidPos - m_owner->Mtx_GetPosition()).Normal();




	int bestID = -1;
	float fBestRank = 0.0f;
	for (int iID = 0; iID < numHints; ++iID)
	{

		IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(hintIDArray[iID], false));

		if (pHint)
		{
			TVector vToHintNM = (pHint->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).Normal();




			float fDot = vToHintNM ^ vToAvoidPosNM;
			float fRank = 1.0 - fDot;
			if (fRank > fBestRank)
			{
				bestID = hintIDArray[iID];

				fBestRank = fRank;
			}
		}
	}



	if (bestID > 0)
	{
		AI_TriggerHint(bestID, *pOptionalCharacter);
	}
}
// Returns true when the hint in use has no tasks left, or when the character is not using a hint.
bool scripting::TScriptCharacter::AI_HintTasksComplete() // FUNCTION: SHH 0x1059d340
{
	ICharacter* pChar = m_scriptData->pCharacter;
	TAIStateUseHint* pStateUseHint = static_cast<TAIStateUseHint*>(pChar->GetAI()->GetActiveState(STATE_UseHint));
	if (pStateUseHint)
		return pStateUseHint->TasksComplete();

	return true;
}




// Returns the time in seconds that the last AI update covered.
float scripting::TScriptCharacter::AI_GetElapsed() // FUNCTION: SHH 0x1059d390
{
	return TAITools::GetLastDelta();
}
// Returns true if the hint the character is heading for is a combat hint, such as a cover point.
bool scripting::TScriptCharacter::AI_EnRouteToCover() // FUNCTION: SHH 0x1059d3a0
{
	ICharacter* pChar = m_scriptData->pCharacter;
	IAIHint* pHint = pChar->GetAI()->GetBrain()->Get_DestinationHint();
	if (pHint && pHint->IsCombatHint())
		return true;

	return false;
}


// Returns the ID of the AI hint the character is at, or 0 if there is none.
int scripting::TScriptCharacter::AI_GetCurrentHint() // FUNCTION: SHH 0x1059d400
{
	ICharacter* pCharacter = m_scriptData->pCharacter;
	IAIHint* pHint = pCharacter->GetAI()->GetCurrentHint(false);
	if (pHint)
		return pHint->GetID();
	return 0;
}


// Returns the type of the AI hint the character is at, or HINTTYPE_INVALID if there is none.
EAIHintType scripting::TScriptCharacter::AI_GetCurrentHintType() // FUNCTION: SHH 0x1059d450
{
	ICharacter* pCharacter = m_scriptData->pCharacter;
	IAIHint* pHint = pCharacter->GetAI()->GetCurrentHint(false);
	if (pHint)
		return pHint->GetHintType();
	return HINTTYPE_INVALID;
}



// Returns the ID of the hint the character is walking to, or 0 if it is not on its way to one.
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
// Returns true if the character has a current AI hint.
bool scripting::TScriptCharacter::AI_AtHint() // FUNCTION: SHH 0x1059d4f0
{
	return AI_GetCurrentHint() != 0;
}
// Returns true while an AI hint task plays its own animation in place of the default ones.
bool scripting::TScriptCharacter::AI_DisableDefaultAnim() // FUNCTION: SHH 0x1059d510
{
	return AI_GetBrain().Get_OverrideAnims();
}
// Tells the current hint that the character has left it and clears the "at node" facts of its AI.
void scripting::TScriptCharacter::AI_NotifyDisengageHint() // FUNCTION: SHH 0x1059d540
{
	ICharacter* pChar = m_scriptData->pCharacter;
	if (pChar)
	{
		TAI* pAI = pChar->GetAI();
		if (pAI)
		{
			if (pAI->GetCurrentHint(false))
			{
				pAI->GetCurrentHint(false)->HandleDeparture(pAI);
			}
			pAI->GetWorldState()->SetWSProp(WSK_AtNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);
			pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);
			pAI->GetWorldState()->SetWSProp(WSK_AtNodeType, TAITools::GetAIObjectID(pAI), WST_EnumNodeType, -1);
		}
	}
}
// Outputs the direction the AI wants to face, and the turn needed in degrees (positive to the right).
bool scripting::TScriptCharacter::AI_GetFacingDirWorld(TVector& dir, float* pfTurnAngleDeg) // FUNCTION: SHH 0x1059d620
{
	ICharacter* pChar = m_scriptData->pCharacter;
	if (pChar)
	{
		TAI* pAI = pChar->GetAI();
		if (pAI)
		{
			const TVector& vFace = pAI->GetMovement()->GetActualFaceDir();
			if (!vFace.IsZero())
			{
				const TVector& vLook = pChar->Mtx_GetWorld().rz;
				float dot = vFace.Normal() ^ vLook.Normal();
				float angleError = MACos(dot) * 57.29578f;
				float sign = vLook.x * vFace.z - vLook.z * vFace.x;
				if (pfTurnAngleDeg)
					*pfTurnAngleDeg = angleError * (sign < 0.0f ? 1.0f : -1.0f);
				dir = vFace;
				return true;
			}
		}
	}
	return false;
}









// Outputs the direction the AI wants to move in. Returns false if the AI is not in control or has no direction
// to move in.
bool scripting::TScriptCharacter::AI_GetMovementDirection(TVector& dir) // FUNCTION: SHH 0x1059d7e0
{
	ICharacter* pChar = m_owner;


	if (pChar && pChar->AI() && pChar->GetAI()->GetBrain()->Get_MovementDir().IsNonZero())
	{
		dir = pChar->GetAI()->GetBrain()->Get_MovementDir();
		return true;
	}

	return false;
}
// Always returns false and leaves the urgency unset.
bool scripting::TScriptCharacter::AI_GetNavMessage(const TVector& position, const TVector& destination, float& urgency) // FUNCTION: SHH 0x1059d8e0
{
	return false;
}
// Tells the AI's active sequence and use-hint states that the action has finished. The goto state ignores it.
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
// Returns the brain of the character's AI. The character must have an AI.
TAIBrain& scripting::TScriptCharacter::AI_GetBrain() // FUNCTION: SHH 0x1059d990
{
	ICharacter* pChar = m_scriptData->pCharacter;
	ASSERTMSG(pChar, "TScriptCharacter::AI_GetBrain(): FATAL - unable to find ICharacter.  See BillM");
	ASSERTMSG(pChar->GetAI(), "TScriptCharacter::AI_GetBrain(): FATAL - unable to find ICharacter's AI.  See BillM");
	return *pChar->GetAI()->GetBrain();
}
// Returns the attributes of the character's AI. The character must have an AI.
TAIAttributes& scripting::TScriptCharacter::AI_GetAttributes() // FUNCTION: SHH 0x1059dad0
{
	ICharacter* pChar = m_scriptData->pCharacter;
	ASSERTMSG(pChar, "TScriptCharacter::AI_GetAttributes(): FATAL - unable to find ICharacter.  See BillM");
	ASSERTMSG(pChar->GetAI(), "TScriptCharacter::AI_GetAttributes(): FATAL - unable to find ICharacter's AI.  See BillM");
	return *pChar->GetAI()->GetAttributes();
}
// Returns the event records of the character's AI. The character must have an AI.
TAIEvents& scripting::TScriptCharacter::AI_GetEvents() // FUNCTION: SHH 0x1059dc10
{
	ICharacter* pChar = m_scriptData->pCharacter;
	ASSERTMSG(pChar, "TScriptCharacter::AI_GetEvents(): FATAL - unable to find ICharacter.  See BillM");
	ASSERTMSG(pChar->GetAI(), "TScriptCharacter::AI_GetEvents(): FATAL - unable to find ICharacter's AI.  See BillM");
	return *pChar->GetAI()->GetEvents();
}
// Rotates a world-space direction into the character's own space.
void scripting::TScriptCharacter::AI_DirWorldToCharRel(TVector& dir) // FUNCTION: SHH 0x1059dd80
{
	TMatrix4 mWorld = m_owner->Mtx_GetWorld();
	TMatrix3 mWorldRot(mWorld.rx, mWorld.ry, mWorld.rz);
	TMatrix3 mWorldRotInv;
	Matrix3Inverse(&mWorldRotInv, &mWorldRot);

	dir = mWorldRotInv * dir;
}
// Rotates a direction from the character's own space into world space.
void scripting::TScriptCharacter::AI_DirCharRelToWorld(TVector& dir) // FUNCTION: SHH 0x1059dea0
{
	const TMatrix4& mWorld = m_owner->Mtx_GetWorld();
	TMatrix3 mWorldRot(*mWorld.Get_Matrix3());
	dir = mWorldRot * dir;
}
// Moves the AI's virtual left stick towards a world-space direction. A zero direction is ignored.
void scripting::TScriptCharacter::AI_PressMovementWorld(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059df80
{
	if (dir.IsZero())
		return;



	TVector vDir = dir;
	AI_DirWorldToCharRel(vDir);



	AI_PressMovementLocal(vDir, magnitude, noBackwards);
}
// Pushes the AI's movement stick in a character-relative direction, optionally never backwards.
void scripting::TScriptCharacter::AI_PressMovementLocal(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059e040
{
	if (dir.IsZero())
		return;

	TVector v(dir.x, 0.0f, dir.z);



	if (noBackwards && v.z < 0)
	{
		v.z = 0.0f;



		if (fabsf(v.x) < 0.1f)
			v.x = v.x < 0 ? -1.0f : 1.0f;

	}




	v.Normalize();
	v *= magnitude;

	m_owner->GetAI()->PressStick(v.x, v.z);
}
// Moves the AI's virtual right stick towards a world-space direction. A zero direction is ignored.
void scripting::TScriptCharacter::AI_PressRightStickWorld(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059e1e0
{
	if (dir.IsZero())
		return;



	TVector vDirLoc = dir;
	AI_DirWorldToCharRel(vDirLoc);



	AI_PressRightStickLocal(vDirLoc, magnitude, noBackwards);
}
// Pushes the AI's right stick in a character-relative direction, optionally never backwards.
void scripting::TScriptCharacter::AI_PressRightStickLocal(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059e2a0
{
	if (dir.IsZero())
		return;

	TVector v(dir.x, 0.0f, dir.z);



	if (noBackwards && v.z < 0)
	{
		v.z = 0.0f;
	}






	v.Normalize();
	v *= magnitude;

	m_owner->GetAI()->PressStickSecondary(v.x, v.z);
}
// Returns the type name of the interest point the character is at, or an empty name if it is not at one.
const TIDString& scripting::TScriptCharacter::AI_GetInterestPointType() // FUNCTION: SHH 0x1059e3d0
{


	TAI* pAI = m_owner->AI();
	if (pAI)
	{


		IAIHint* pHint = pAI->GetCurrentHint(false);
		if (pHint && pHint->GetHintType() == HINTTYPE_InterestPoint)
		{
			const IInterestPoint* pPoint = static_cast<const IInterestPoint*>(pHint);
			return pPoint->GetInterestPointType();
		}
	}

	static TIDString dummyString;
	return dummyString;
}
// Returns the character's AI class, or -1 if there is no character.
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

// Outputs the horizontal direction to the target. Leaves it unchanged if the AI is not in control.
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
// Outputs the horizontal direction to the point to aim at. Leaves it unchanged if the AI is not in control.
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
// Outputs an object's position. Returns false and a zero vector if the object does not exist.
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
// Outputs the horizontal direction to an object, or to the origin if it is missing. Needs AI control.
void scripting::TScriptCharacter::AI_GetFacingToObjectByID(int id, TVector& facing) // FUNCTION: SHH 0x1059e710
{
	if (!m_owner->AI())
		return;
	TVector vTargetPos;
	AI_GetPositionOfObjectByID(id, vTargetPos);
	if (!m_owner->AI())
	{
		Warning(WARNING_Programming, TString("Error, the AI seemed to be disabled so the facing is going to be wrong"));
		facing.Zero();
		return;
	}
	const TVector& vMyPos = m_owner->AI()->GetPosition();
	TVector vDelta = vTargetPos - vMyPos;
	vDelta.y = 0.0f;
	facing = vDelta.Normal();
}


// Outputs the place where the target was last seen, or a zero vector if the AI is not in control.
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
// Outputs the turn towards the target in degrees, positive to the right, or 0 without AI control.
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

// Returns the turn from the character's look direction to the given one, in degrees, positive to the right.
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
// Returns the signed angle in degrees from one horizontal unit direction to another, positive to the right.
float scripting::TScriptCharacter::AI_GetAngleBetweenFacings(const TVector& facing1, const TVector& facing2) // FUNCTION: SHH 0x1059eab0
{
	float angleDegs = 0.0f;
	float dot = facing1 ^ facing2;
	float angleError = MACos(dot) * 57.29578f;
	float sign = facing1.x * facing2.z - facing1.z * facing2.x;
	angleDegs = sign < 0.0f ? angleError : -angleError;
	return angleDegs;
}
// Returns false if a squad member has no target, or a mate or friendly player is in the line of fire.
bool scripting::TScriptCharacter::AI_SafeToShoot() // FUNCTION: SHH 0x1059eb70
{
	return TAIActionAttack::SafeToAttack(m_owner->GetAI(), 0);
}
// Bars the character from being chosen as fight owner in a brawl for the given number of seconds.
void scripting::TScriptCharacter::AI_DisallowFightOwnership(float fSeconds) // FUNCTION: SHH 0x1059eba0
{
	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		pAI->GetBrain()->Set_DisallowBrawlOwnerUntil(TAITools::GetElapsedTime() + fSeconds);
	}
}
// Restarts the AI's block counters and rolls new hit counts before it next blocks or is blown back.
void scripting::TScriptCharacter::AI_ResetGuardVars() // FUNCTION: SHH 0x1059ec00 ?AI_ResetGuardVars@TScriptCharacter@scripting@@QAEXXZ
{
	TAI* unk1 = m_owner->GetAI();

	if (unk1) unk1->GetAttackMgr()->ResetAutoBlockVars();

}

// Describes the cover point or ambush point the character is at or heading for: wall height, whether it stands
// within 18 units of either edge, and to which side it may move. Returns false for any other hint.
bool scripting::TScriptCharacter::AI_GetCoverInfo(TAICoverWallInfo& coverInfo) // FUNCTION: SHH 0x1059ec40
{
	ICharacter* pChar = m_owner;
	IAIHint* pHint = pChar->GetAI()->GetCurrentHint(false);
	if (!pHint)
	{
		pHint = pChar->GetAI()->GetBrain()->Get_DestinationHint();
		if (!pHint)
			return false;
	}

	coverInfo.bAtLeftEdge = false;
	coverInfo.bAtRightEdge = false;
	coverInfo.bAllowMoveLeft = false;
	coverInfo.bAllowMoveRight = false;
	coverInfo.eWallType = WALLTYPE_INVALID;

	const TVector& vHintPos = pHint->Mtx_GetPosition();
	const TMatrix4& mHint = pHint->Mtx_GetWorld();
	TVector vCharPos = pChar->Mtx_GetPosition();
	vCharPos.y = 0.0f;

	switch (pHint->GetHintType())
	{
	case HINTTYPE_CoverPoint:
	case HINTTYPE_AmbushPoint:
	{
		ICoverHint* pCover = static_cast<ICoverHint*>(pHint);
		coverInfo.eWallType = pCover->GetAllowsStanding() ? WALLTYPE_High : WALLTYPE_Low;
		TVector vRight, vLeft;
		vRight = vHintPos + mHint.rx * pCover->GetWidth() * 0.5f;
		vLeft = vHintPos + (-mHint.rx) * pCover->GetWidth() * 0.5f;
		vRight.y = 0.0f;
		vLeft.y = 0.0f;

		float fDistLeftSq = (vCharPos - vLeft).LengthSquared();
		float fDistRightSq = (vCharPos - vRight).LengthSquared();

		if (fDistLeftSq < 324.0f)
			coverInfo.bAtLeftEdge = true;
		else
			coverInfo.bAllowMoveLeft = (AI_GetBrain().Get_HintUsageInfo().m_coverFlags & 1) > 0;

		if (fDistRightSq < 324.0f)
			coverInfo.bAtRightEdge = true;
		else
			coverInfo.bAllowMoveRight = (AI_GetBrain().Get_HintUsageInfo().m_coverFlags & 2) > 0;
	}
	break;
	default:
		return false;
	}
	return true;
}









// Returns true if the character can be suppressed and was suppressed within its suppression time. A positive
// argument replaces the suppression time from its attributes.
bool scripting::TScriptCharacter::AI_IsSuppressed(float fSuppressionTimeOverride) // FUNCTION: SHH 0x1059f0a0
{
	if (!AI_GetAttributes().Get_CanBeSuppressed())
	{
		return false;
	}


	float fSuppressionTime = fSuppressionTimeOverride > 0 ? fSuppressionTimeOverride : AI_GetAttributes().Get_SuppressionTime();


	if (AI_GetBrain().Get_LastTimeSuppressed() > 0 && AI_GetBrain().Get_LastTimeSuppressed() > TAITools::GetElapsedTime() - fSuppressionTime)
	{
		return true;
	}

	return false;
}
// Returns true while the character is waiting in a pause task of the AI hint it is using.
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
// Counts the known living enemies within the given range.
int scripting::TScriptCharacter::AI_GetNumEnemiesInRange(float range) // FUNCTION: SHH 0x1059f1e0
{
	ICharacter* pChar = m_owner;
	if (pChar->GetAI())
	{
		int nEnemiesInRange = 0;
		float fRangeSq = range * range;
		const TVector& vCharPos = pChar->Mtx_GetPosition();
		const TArray<unsigned int>& dEnemies = pChar->GetAI()->GetWorkingMemory()->GetCachedEnemies(pChar->GetAI());
		for (unsigned int iEnemy = 0; iEnemy < dEnemies.Length(); ++iEnemy)
		{
			TVector vEnemyPos;

			if (TAITools::GetObjectPosition(dEnemies[iEnemy], vEnemyPos))
			{
				if ((vEnemyPos - vCharPos).LengthSquared() < fRangeSq)
				{
					++nEnemiesInRange;
				}
			}
		}
		return nEnemiesInRange;
	}
	return 0;
}
// Returns true if the navigation mesh has a straight path to a point, from the character or another start.
bool scripting::TScriptCharacter::AI_StraightPathExistsTo(const TVector& vWorldPos, const TVector* pOptionalFrom) // FUNCTION: SHH 0x1059f310
{
	ICharacter* pChar = m_owner;
	return TAIMgr::GetPathFinder()->StraightPathExists(m_owner->GetAI(), vWorldPos, pOptionalFrom, NULL);
}

// Returns true if the character can walk the given distance in a straight line in a direction relative to
// itself.
bool scripting::TScriptCharacter::AI_CanMoveInDirectionCharRel(const TVector& vDirCharRel, float fDist) // FUNCTION: SHH 0x1059f360
{


	TVector vDirWorld = vDirCharRel;
	AI_DirCharRelToWorld(vDirWorld);

	TVector vWorldPos = m_owner->Mtx_GetPosition() + vDirWorld.Normal() * fDist;
	return AI_StraightPathExistsTo(vWorldPos, 0);
}
// Returns true if the character can walk the given distance in a straight line in a world-space direction.
bool scripting::TScriptCharacter::AI_CanMoveInDirectionWorld(const TVector& vDirWorld, float fDist) // FUNCTION: SHH 0x1059f400
{
	TVector vWorldPos = m_owner->Mtx_GetPosition() + vDirWorld.Normal() * fDist;
	return AI_StraightPathExistsTo(vWorldPos, 0);
}
// Outputs the minimum and maximum turn speed; they differ for movement along a spline and without one.
void scripting::TScriptCharacter::AI_GetTurnSpeedRange(float& fMin, float& fMax) // FUNCTION: SHH 0x1059f470
{



	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();

	if (m_owner->GetAI()->GetMovement()->IsUsingSpline())
	{
		fMin = m_owner->GetAI()->GetAttributes()->Get_Nav_WithSplineTurnSpeedMin();
		fMax = m_owner->GetAI()->GetAttributes()->Get_Nav_WithSplineTurnSpeedMax();
	}
	else
	{
		fMin = m_owner->GetAI()->GetAttributes()->Get_Nav_NoSplineTurnSpeedMin();
		fMax = m_owner->GetAI()->GetAttributes()->Get_Nav_NoSplineTurnSpeedMax();
	}
}





// Returns true if the AI is in control of the character. This includes a player character that is carrying out
// a scripted goto.
bool scripting::TScriptCharacter::AI_Controlled() // FUNCTION: SHH 0x1059f590
{
	return m_owner->IsAIControlled();
}
// Adds a sequence to the pool from which the AI picks a branch at random, in proportion to the weights.
void scripting::TScriptCharacter::AI_Declare_Branch(scripting::TSequence* pSequence, float weight) // FUNCTION: SHH 0x1059f5b0
{
	m_scriptData->m_dAIBranches.Add(new TAIBranch(pSequence, weight));
}
// Turns the character's AI on or off.
void scripting::TScriptCharacter::AI_Enable(bool bEnabled) // FUNCTION: SHH 0x1059f620
{
	m_owner->EnableAI(bEnabled);
}
// Returns true if AI is switched off for the whole game.
bool scripting::TScriptCharacter::AI_IsGloballyDisabled() // FUNCTION: SHH 0x1059f640
{
	return TGO::AIDisabled();
}
// Returns true if AI is off for the whole game or for this character.
bool scripting::TScriptCharacter::AI_IsDisabled() // FUNCTION: SHH 0x1059f650
{
	if (AI_IsGloballyDisabled())
		return true;

	if (!m_owner->GetAI()->Enabled()) return true;


	return false;
}

// Returns true while the character has an accepted offer to counter another character's attack.
bool scripting::TScriptCharacter::AI_Counter_Valid() // FUNCTION: SHH 0x1059f6a0
{
	if (m_owner->GetAI() && m_owner->GetAI()->m_counterCharacterID)
		return true;

	return false;
}
// Opens or closes the target's chance to counter this attack. A chance above 0 overrides the target's own.
void scripting::TScriptCharacter::AI_Counter_Offer(const char* key, bool bActivate, float overrideCounterRuleChance) // FUNCTION: SHH 0x1059f6f0
{



	m_owner->OfferCounterToTarget(key, bActivate, overrideCounterRuleChance, overrideCounterRuleChance > 0.0f);

}

// Opens or closes the chance to counter this attack for every living enemy within the radius. With check360
// set, only the enemies in front of the character count, despite the name.
void scripting::TScriptCharacter::AI_Counter_Offer_Group(const char* key, bool bActive, float Radius, bool check360, int coolDownTicks, float overrideCounterRuleChance) // FUNCTION: SHH 0x1059f740
{


	m_owner->OfferCounterToGroup(key, bActive, Radius, check360, coolDownTicks, overrideCounterRuleChance, overrideCounterRuleChance > 0.0f);
}

// Teaches the character to answer attacks offered under this key with a counter sequence, at a given chance.
void scripting::TScriptCharacter::AI_Counter_Rule(const char* key, short counterAttack, float chanceUse) // FUNCTION: SHH 0x1059f7a0
{


	TAICounterRule rule;
	rule.m_pCounterSequence = m_owner->m_script->GetMySequence(counterAttack).GetSequence();
	ASSERT(rule.m_pCounterSequence != NULL);
	rule.m_key = key;
	rule.m_chanceUse = chanceUse;
	if (m_owner->GetAI())
		m_owner->GetAI()->m_dCounterRule.Add(rule);
}




// Opens or closes one step of the target's chance to dodge this attack. A player without a target offers it to
// the friendly characters close in front instead.
void scripting::TScriptCharacter::AI_Offer_Dodge(const char* key, int index, bool bActivate) // FUNCTION: SHH 0x1059f8a0
{
	m_owner->OfferDodgeToTarget(key, bActivate, index);
}



// Makes the character play the dodge sequence that is currently on offer, and the attacker its matching
// sequence if there is one.
void scripting::TScriptCharacter::AI_Accept_Dodge() // FUNCTION: SHH 0x1059f8d0
{
	if (m_owner->GetAI())
	{
		m_owner->GetAI()->AcceptCurrentDodge();
	}
}


// Returns true while the character has a dodge selected and the attacker's offer is still open.
bool scripting::TScriptCharacter::AI_IsDodgeActive() // FUNCTION: SHH 0x1059f910
{
	if (m_owner->GetAI())
		return m_owner->GetAI()->IsDodgeActive();
	return false;
}
// Makes the squad's brawl choose the fight owner for this character's target again. False without such a brawl.
bool scripting::TScriptCharacter::AI_InvalidateFightOwner() // FUNCTION: SHH 0x1059f970
{


	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(m_owner->GetAI());

	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);

		if (pSquad && pSquad->GetCurrentActivity() && pSquad->GetCurrentActivity()->GetActivityType() == ACTIVITYTYPE_Brawl)
		{
			TAIActivityBrawl* pActivity = static_cast<TAIActivityBrawl*>(pSquad->GetCurrentActivity());

			return pActivity->InvalidateFightOwner(TGO::GetObject(m_owner->GetAI()->GetBrain()->Get_TargetObject(), false));
		}
	}

	return false;
}
// Makes this character the fight owner against its target in the squad's brawl. Returns false if refused.
bool scripting::TScriptCharacter::AI_ForceFightOwner() // FUNCTION: SHH 0x1059fa40
{


	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(m_owner->GetAI());

	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);

		if (pSquad && pSquad->GetCurrentActivity() && pSquad->GetCurrentActivity()->GetActivityType() == ACTIVITYTYPE_Brawl)
		{
			TAIActivityBrawl* pActivity = static_cast<TAIActivityBrawl*>(pSquad->GetCurrentActivity());

			return pActivity->ForceFightOwner(m_owner->GetAI(), TGO::GetObject(m_owner->GetAI()->GetBrain()->Get_TargetObject(), false));
		}
	}

	return false;
}





// Sets whether attacks may pick this character as their target. The AI can still choose it as its enemy.
void scripting::TScriptCharacter::AI_SetCanBeATarget(bool canBeATarget) // FUNCTION: SHH 0x1059fb30
{
	m_owner->m_canBeATarget = canBeATarget;
}

// Returns whether attacks may pick this character as their target; see AI_SetCanBeATarget.
bool scripting::TScriptCharacter::AI_CanIBeATarget() // FUNCTION: SHH 0x1059fb50
{
	return m_owner->m_canBeATarget;
}

// Returns whether a squad mate is nearer than the AI's target and within the angle; ignores targetID.
bool scripting::TScriptCharacter::AI_FriendlyInWayOfTarget(int targetID, float fAngleThreshold) // FUNCTION: SHH 0x1059fb70
{
	if (!m_owner->GetAI()->GetBrain()->Get_TargetObject())
		return false;

	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(m_owner->GetAI());
	TVector vToTarget;
	AI_GetFacingToTarget(vToTarget);
	const TVector& vMyPos = m_owner->Mtx_GetPosition();
	float fDistToTargetSq = m_owner->GetAI()->GetBrain()->Get_DistanceToEnemy();
	fDistToTargetSq *= fDistToTargetSq;

	if (squadID != (unsigned int)-1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
		if (pSquad && pSquad->GetNumSquadMembers() > 1)
		{
			for (unsigned int iMember = 0, nMembers = pSquad->GetNumSquadMembers(); iMember < nMembers; ++iMember)
			{
				TAI* pSquadPartner = pSquad->GetSquadMembers()[iMember];
				if (pSquadPartner == m_owner->GetAI())
					continue;
				const TVector& vFriendlyPos = pSquadPartner->GetPosition();
				TVector vToFriendly = vFriendlyPos - vMyPos;
				float fAngle = MACos(vToTarget ^ vToFriendly.Normal()) * 57.29578f;
				if (fAngle <= fAngleThreshold)
				{
					float fDistToFriendlySq = vToFriendly.LengthSquared();
					if (fDistToFriendlySq < fDistToTargetSq)
						return true;
				}
			}
		}
	}
	return false;
}


struct TAIBranch;
struct IPartnerManager;

// FUNCTION: SHH 0x105a0cf0 ?Add_Confidence@TAIBrain@@QAEXM@Z
// FUNCTION: SHH 0x105a0dc0 ?Mult_Confidence@TAIBrain@@QAEXM@Z
// FUNCTION: SHH 0x105a0e90 ??1TAICounterRule@@QAE@XZ
// FUNCTION: SHH 0x105a0eb0 ?Add@?$TArray@UTAICounterRule@@@@QAEHABUTAICounterRule@@@Z

// FUNCTION: SHH 0x105a10d0 ?Add@?$TArray@PAUTAIBranch@@@@QAEHABQAUTAIBranch@@@Z

// FUNCTION: SHH 0x105a1230 ?At@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBEABU?$IInstancePtr@UICharacter@@@@H@Z

// FUNCTION: SHH 0x105a1320 ?Expand@?$TArray@UTAICounterRule@@@@AAEXH@Z

// FUNCTION: SHH 0x105a13c0 ?MoveToNewBuffer@?$TArray@UTAICounterRule@@@@AAEXXZ

// FUNCTION: SHH 0x105a1440 ?At@?$TArray@UTSequenceMapping@scripting@@@@QBEABUTSequenceMapping@scripting@@H@Z

// FUNCTION: SHH 0x105a1530 ?Expand@?$TArray@PAUTAIBranch@@@@AAEXH@Z

// FUNCTION: SHH 0x105a15d0 ?MoveToNewBuffer@?$TArray@PAUTAIBranch@@@@AAEXXZ

// FUNCTION: SHH 0x105a1680 ?At@?$TArray@PAUIPartnerManager@@@@QBEABQAUIPartnerManager@@H@Z

// FUNCTION: SHH 0x105a1770 ?SetAllocLength@?$TArray@UTAICounterRule@@@@QAEXH@Z

// FUNCTION: SHH 0x105a18e0 ?Allocate@?$TArray@UTAICounterRule@@@@CAPAUTAICounterRule@@H@Z

// FUNCTION: SHH 0x105a1930 ??$UninitializedCopy@PAUTAICounterRule@@PAU1@@opt@@YAXPAUTAICounterRule@@00@Z
// FUNCTION: SHH 0x105a1a10 ?SetAllocLength@?$TArray@PAUTAIBranch@@@@QAEXH@Z

// FUNCTION: SHH 0x105a1bc0 ?Allocate@?$TArray@PAUTAIBranch@@@@CAPAPAUTAIBranch@@H@Z

// FUNCTION: SHH 0x105a1c10 ?Erase@?$TArray@UTAICounterRule@@@@QAEXPAUTAICounterRule@@0@Z

// FUNCTION: SHH 0x105a1d10 ??$Destroy@PAUTAICounterRule@@@opt@@YAXPAUTAICounterRule@@0@Z

// FUNCTION: SHH 0x105a1d70 ?Erase@?$TArray@PAUTAIBranch@@@@QAEXPAPAUTAIBranch@@0@Z

// FUNCTION: SHH 0x105a1e50 ??$MoveOpt@PAUTAICounterRule@@PAU1@@detail@opt@@YAXPAUTAICounterRule@@00U?$IsPODTag@$0A@@01@@Z
