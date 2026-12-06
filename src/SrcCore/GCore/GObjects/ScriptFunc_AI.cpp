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
#include "../AIDatabase.h"
#include "../IInterestPoint.h"
#include "../AIActivityBrawl.h"
#include "../IPartnerManager.h"
#include "../AIStimulusMgr.h"
#include "../AIPathFinder.h"
#include "../ICoverHint.h"
#include "../AITarget.h"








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















int scripting::TScriptCharacter::AI_ExecuteInterpretedScript(const char* szScript) // FUNCTION: SHH 0x1059c3b0
{
	return 0;
}






bool scripting::TScriptCharacter::AI_AllowAttackMovement() // STUB: SHH 0x1059c3c0 // Open: needs TAIStateGoto::AllowAttacking() to return m_bActionAllowAttacking && m_bStateAllowAttacking (retail tests +0x51 then +0x50; no other callers; existing shared body not changed), then retail calls TVector::Normal on the operator- temporary where ours expands it inline.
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

const TIDString& scripting::TScriptCharacter::AI_GetAggressionLevel() // FUNCTION: SHH 0x1059cf70
{

	const TArray<TIDString>& dAggressionLevels = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->m_dAggressionLevels;
	int nLevel = AI_GetAggressionLevelIndex();
	if (nLevel >= 0 && nLevel < dAggressionLevels.Length())

		return dAggressionLevels[nLevel];


	static TIDString invalidAggression("");
	return invalidAggression;
}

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



void scripting::TScriptCharacter::AI_TriggerBestHint(int* hintIDArray, int numHints, const TVector& vAvoidPos, int* pOptionalCharacter) // STUB: SHH 0x1059d1e0 // Open: retail calls TVector::Normal on both operator- temporaries; ours expands StdMathVector.h's inline Normal there (frame 0xa0 vs 0x80). Same wall as AI_AllowAttackMovement.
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

TAIBrain& scripting::TScriptCharacter::AI_GetBrain() // FUNCTION: SHH 0x1059d990
{
	ICharacter* pChar = m_scriptData->pCharacter;
	ASSERTMSG(pChar, "TScriptCharacter::AI_GetBrain(): FATAL - unable to find ICharacter.  See BillM");
	ASSERTMSG(pChar->GetAI(), "TScriptCharacter::AI_GetBrain(): FATAL - unable to find ICharacter's AI.  See BillM");
	return *pChar->GetAI()->GetBrain();
}

TAIAttributes& scripting::TScriptCharacter::AI_GetAttributes() // FUNCTION: SHH 0x1059dad0
{
	ICharacter* pChar = m_scriptData->pCharacter;
	ASSERTMSG(pChar, "TScriptCharacter::AI_GetAttributes(): FATAL - unable to find ICharacter.  See BillM");
	ASSERTMSG(pChar->GetAI(), "TScriptCharacter::AI_GetAttributes(): FATAL - unable to find ICharacter's AI.  See BillM");
	return *pChar->GetAI()->GetAttributes();
}

// STUB: SHH 0x1059dc10 ?AI_GetEvents@TScriptCharacter@scripting@@QAEAAUTAIEvents@@XZ // Blocked: retail's TAI::GetEvents inline asserts m_pEvents at ai.h line 162 (lowercase include path); AI.h line 69 has the body without the assert, and shared bodies are not changed from a lane.







void scripting::TScriptCharacter::AI_DirWorldToCharRel(TVector& dir) // FUNCTION: SHH 0x1059dd80
{
	TMatrix4 mWorld = m_owner->Mtx_GetWorld();
	TMatrix3 mWorldRot(mWorld.rx, mWorld.ry, mWorld.rz);
	TMatrix3 mWorldRotInv;
	Matrix3Inverse(&mWorldRotInv, &mWorldRot);

	dir = mWorldRotInv * dir;
}

void scripting::TScriptCharacter::AI_DirCharRelToWorld(TVector& dir) // FUNCTION: SHH 0x1059dea0
{
	const TMatrix4& mWorld = m_owner->Mtx_GetWorld();
	TMatrix3 mWorldRot(*mWorld.Get_Matrix3());
	dir = mWorldRot * dir;
}

void scripting::TScriptCharacter::AI_PressMovementWorld(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059df80
{
	if (dir.IsZero())
		return;



	TVector vDir = dir;
	AI_DirWorldToCharRel(vDir);



	AI_PressMovementLocal(vDir, magnitude, noBackwards);
}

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

void scripting::TScriptCharacter::AI_PressRightStickWorld(const TVector& dir, float magnitude, bool noBackwards) // FUNCTION: SHH 0x1059e1e0
{
	if (dir.IsZero())
		return;



	TVector vDirLoc = dir;
	AI_DirWorldToCharRel(vDirLoc);



	AI_PressRightStickLocal(vDirLoc, magnitude, noBackwards);
}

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

bool scripting::TScriptCharacter::AI_StraightPathExistsTo(const TVector& vWorldPos, const TVector* pOptionalFrom) // FUNCTION: SHH 0x1059f310
{
	ICharacter* pChar = m_owner;
	return TAIMgr::GetPathFinder()->StraightPathExists(m_owner->GetAI(), vWorldPos, pOptionalFrom, NULL);
}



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



bool scripting::TScriptCharacter::AI_IsDodgeActive() // FUNCTION: SHH 0x1059f910
{
	if (m_owner->GetAI())
		return m_owner->GetAI()->IsDodgeActive();
	return false;
}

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






void scripting::TScriptCharacter::AI_SetCanBeATarget(bool canBeATarget) // FUNCTION: SHH 0x1059fb30
{
	m_owner->m_canBeATarget = canBeATarget;
}


bool scripting::TScriptCharacter::AI_CanIBeATarget() // FUNCTION: SHH 0x1059fb50
{
	return m_owner->m_canBeATarget;
}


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
