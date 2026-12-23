#include "AIActionBase.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "AIStateBase.h"
#include "AI.h"
#include "StdAssert.h"
#include "StdString.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include "VariableOperationNames.h"


























TAIActionBase::TAIActionBase() // FUNCTION: SHH 0x10678a30
	: m_eActionType(ACTIONTYPE_INVALID), m_eActionClass(ACTIONTYPE_INVALID)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIActionBase::~TAIActionBase() // FUNCTION: SHH 0x10678ae0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);

	m_worldStatePreconditions.ResetWS();
	m_worldStateEffects.ResetWS();
	m_dynWorldStatePreconditions.ResetWS();
}








void TAIActionBase::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10678bb0
{
	m_pActionRecord = pActionRecord;
	if (m_pActionRecord)
	{
		m_eActionType = m_pActionRecord->eActionType;
		m_eActionClass = m_pActionRecord->eActionClass;
	}
}









void TAIActionBase::SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10678c00
{
	TAIWorldStateProperty* pPrecondition;
	TAIWorldStateProperty* pProp;

	for (int iPrecondition = 0; iPrecondition < TAITools::GetNumWorldStateProps(); ++iPrecondition)
	{
		pPrecondition = m_worldStatePreconditions.GetWSProp(iPrecondition);
		if (!pPrecondition)
		{
			pPrecondition = m_dynWorldStatePreconditions.GetWSProp(iPrecondition);
			if (!pPrecondition)
			{
				continue;
			}
		}

		if (pPrecondition->m_eWSType != WST_Variable)
		{
			worldStateGoal.SetWSProp(pPrecondition->m_eWSKey, pAI->GetHOBJECT(), pPrecondition->m_eWSType, pPrecondition->m_nWSValue);
		}
		else
		{
			pProp = worldStateGoal.GetWSProp(pPrecondition->m_eVariableWSKey, pAI->GetHOBJECT());
			if (pProp)
			{
				worldStateGoal.SetWSProp(pPrecondition->m_eWSKey, pAI->GetHOBJECT(), pProp->m_eWSType, pProp->m_nWSValue);
			}
		}
	}
}























bool TAIActionBase::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x10678d00
{
	TAIWorldStateProperty* pPrecondition;
	TAIWorldStateProperty* pPropA;
	TAIWorldStateProperty* pPropB;

	for (int iPrecondition = 0; iPrecondition < TAITools::GetNumWorldStateProps(); ++iPrecondition)
	{
		pPrecondition = m_worldStatePreconditions.GetWSProp(iPrecondition);
		if (!pPrecondition)
		{
			pPrecondition = m_dynWorldStatePreconditions.GetWSProp(iPrecondition);
			if (!pPrecondition)
			{
				continue;
			}
		}

		if (pPrecondition->m_eWSType != WST_Variable)
		{
			pPropA = worldStateCur.GetWSProp(pPrecondition->m_eWSKey, pAI->GetHOBJECT());
			if (pPropA &&
				(pPropA->m_nWSValue != pPrecondition->m_nWSValue ||
				 pPropA->m_eWSType != pPrecondition->m_eWSType))
			{
				if (pFailedWSK)
				{
					*pFailedWSK = pPrecondition->m_eWSKey;
				}
				return false;
			}
		}
		else
		{
			pPropA = worldStateGoal.GetWSProp(pPrecondition->m_eVariableWSKey, pAI->GetHOBJECT());
			pPropB = worldStateCur.GetWSProp(pPrecondition->m_eWSKey, pAI->GetHOBJECT());
			if (pPropA && pPropB)
			{
				if (pPropA->m_nWSValue != pPropB->m_nWSValue ||
					pPropA->m_eWSType != pPropB->m_eWSType)
				{
					if (pFailedWSK)
					{
						*pFailedWSK = pPrecondition->m_eWSKey;
					}
					return false;
				}
			}
		}
	}

	return true;
}



























bool TAIActionBase::ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10678e60
{
	TAIWorldStateProperty* pEffect;
	TAIWorldStateProperty* pPropA;
	TAIWorldStateProperty* pPropB;

	for (int iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
	{
		pEffect = m_worldStateEffects.GetWSProp(iEffect);
		if (!pEffect)
		{
			continue;
		}

		if (pEffect->m_eWSType != WST_Variable)
		{
			pPropA = worldStateCur.GetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT());
			if (pPropA &&
				pPropA->m_nWSValue == pEffect->m_nWSValue &&
				pPropA->m_eWSType == pEffect->m_eWSType &&
				pPropA->m_eWSType != WST_Unset &&
				pPropA->m_eWSType != WST_INVALID)
			{
				continue;
			}
		}
		else
		{
			pPropA = worldStateGoal.GetWSProp(pEffect->m_eVariableWSKey, pAI->GetHOBJECT());
			pPropB = worldStateCur.GetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT());
			if (pPropA && pPropB)
			{
				if (pPropA->m_nWSValue == pPropB->m_nWSValue &&
					pPropA->m_eWSType == pPropB->m_eWSType &&
					pPropA->m_eWSType != WST_Unset &&
					pPropA->m_eWSType != WST_INVALID &&
					pPropB->m_eWSType != WST_Unset &&
					pPropB->m_eWSType != WST_INVALID)
				{
					continue;
				}
			}
		}

		return true;
	}

	return false;
}



























bool TAIActionBase::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10678fc0
{
	if (!pAI)
		return false;
	if (!pAI->m_pCharacter->m_script->CheckActionPreconditions(m_eActionType, *pAI->GetBrain()))
		return false;
	return true;
}


















bool TAIActionBase::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10679030
{
	if (!pAI)
		return false;
	return true;
}

























bool TAIActionBase::CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10679050
{
	TAIWorldStateProperty* pEffect;
	TAIWorldStateProperty* pPropCur;
	TAIWorldStateProperty* pPropGoal;

	for (int iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
	{
		pEffect = m_worldStateEffects.GetWSProp(iEffect);
		if (!pEffect)
		{
			continue;
		}

		pPropCur = worldStateCur.GetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT());
		pPropGoal = worldStateGoal.GetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT());
		if (pPropCur && pPropGoal)
		{
			if (pPropCur->m_nWSValue != pPropGoal->m_nWSValue ||
				pPropCur->m_eWSType != pPropGoal->m_eWSType)
			{
				return true;
			}
		}
	}

	return false;
}





















void TAIActionBase::SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10679120
{
	TAIWorldStateProperty* pEffect;
	TAIWorldStateProperty* pProp;

	for (int iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
	{
		pEffect = m_worldStateEffects.GetWSProp(iEffect);
		if (!pEffect)
		{
			continue;
		}

		if (pEffect->m_eWSType != WST_Variable)
		{
			pProp = worldStateGoal.GetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT());
		}
		else
		{
			pProp = worldStateGoal.GetWSProp(pEffect->m_eVariableWSKey, pAI->GetHOBJECT());
		}

		if (pProp)
		{















			ASSERTMSG(pProp->m_eWSType != WST_Variable, "TAIActionBase::SolvePlanWSVariable: Setting a world prop to another variable!");
			worldStateCur.SetWSProp(pEffect->m_eWSKey, pProp);
		}
	}
}









void TAIActionBase::ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x10679270
{
	if (!pWorldStateCur || !pWorldStateGoal)
	{
		return;
	}

	TAIWorldStateProperty* pEffect;
	TAIWorldStateProperty* pProp;

	for (int iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
	{
		pEffect = m_worldStateEffects.GetWSProp(iEffect);
		if (!pEffect)
		{
			continue;
		}

		if (pEffect->m_eWSType != WST_Variable)
		{
			pWorldStateCur->SetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT(), pEffect->m_eWSType, pEffect->m_nWSValue);
		}
		else
		{
			pProp = pWorldStateGoal->GetWSProp(pEffect->m_eVariableWSKey, pAI->GetHOBJECT());
			if (pProp)
			{
				pWorldStateCur->SetWSProp(pEffect->m_eWSKey, pAI->GetHOBJECT(), pProp->m_eWSType, pProp->m_nWSValue);
			}
		}
	}
}
























bool TAIActionBase::IsActionInterruptible(TAI* pAI) // FUNCTION: SHH 0x10679370
{
	return m_pActionRecord->bInterruptible;
}









bool TAIActionBase::StateFailed(TAI* pAI, EAIState eState) // FUNCTION: SHH 0x10679390
{
	TAIStateBase* pState = pAI->GetActiveState(eState);
	if (!pState || pState->GetStatus() == STATESTATUS_Failed)
	{
		return true;
	}
	return false;
}










bool TAIActionBase::StateComplete(TAI* pAI, EAIState eState) // FUNCTION: SHH 0x106793d0
{
	TAIStateBase* pState = pAI->GetActiveState(eState);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}
	return false;
}










void TAIActionBase::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10679410
{
	ASSERTMSG(pAI, "TAIActionBase::ActivateAction(): Invalid AI pointer.");

	AI_DEBUG_MSG(2, pAI, "Action: \"Test\"", TString("Activated \"%s\" at %.2f", TAITools::ActionNameFromEnum(m_eActionType), TAITools::GetElapsedTime()));

	pAI->GetBrain()->Set_LastActionChangeTime(TAITools::GetElapsedTime());

	if (pAI &&
		m_pActionRecord->eAwareness != AWARE_INVALID &&
		m_pActionRecord->eAwareness != AWARE_None &&
		pAI->GetBrain()->Get_Awareness() < m_pActionRecord->eAwareness)
	{
		pAI->GetBrain()->Set_Awareness(m_pActionRecord->eAwareness);
	}

	TAITools::ScriptSendActionMsg(pAI, m_eActionType, SE_ActionStart, 0.0f, 0.0f, *pAI->GetBrain(), false);

	if (m_pActionRecord->bHeadTrackTarget)
	{
		pAI->GetBrain()->Set_HeadTrackTarget(true);
	}

	if (m_pActionRecord->bFaceTarget)
	{
		pAI->GetBrain()->Set_FaceType(FACETYPE_Object);
		pAI->GetBrain()->Set_FaceObject(pAI->GetBrain()->Get_TargetObject());
	}
}

















void TAIActionBase::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10679660
{
	bool bInterrupted = false;
	TAIStateBase* pStateSeq = pAI->GetActiveState(STATE_Sequence);
	if (pStateSeq && pStateSeq->GetStatus() == STATESTATUS_Ready)
	{
		bInterrupted = true;
	}

	float fElapsedInAction = TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastActionChangeTime();

	if (bInterrupted)
	{
		TAITools::ScriptSendActionMsg(pAI, m_eActionType, SE_ActionInterrupted, fElapsedInAction, 0.0f, *pAI->GetBrain(), bInterrupted);
	}

	TAITools::ScriptSendActionMsg(pAI, m_eActionType, SE_ActionEnd, fElapsedInAction, 0.0f, *pAI->GetBrain(), bInterrupted);

	if (m_pActionRecord->bHeadTrackTarget)
	{
		pAI->GetBrain()->Set_HeadTrackTarget(false);
	}

	if (m_pActionRecord->bFaceTarget)
	{
		pAI->GetBrain()->Set_FaceType(FACETYPE_None);
		pAI->GetBrain()->Set_FaceObject(0);
	}
}





























float TAIActionBase::GetActionCost() // FUNCTION: SHH 0x106797a0
{
	return m_pActionRecord->fActionCost;
}









float TAIActionBase::GetActionPrecedence() // FUNCTION: SHH 0x106797c0
{
	return m_pActionRecord->fActionPrecedence;
}









float TAIActionBase::GetActionProbability(TAI* pAI) // FUNCTION: SHH 0x106797e0
{
	return m_pActionRecord->fActionProbability;
}









void TAIActionBase::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10679800
{
	TString debugMsg;
	debugMsg.Set("%s: %.2fs", TAITools::ActionNameFromEnum(m_eActionType), TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastActionChangeTime());
	debugText.Add(debugMsg);
}





















float TAIActionBase::GetUpdateRate() // FUNCTION: SHH 0x106798a0
{
	if (m_pActionRecord)
	{
		return m_pActionRecord->fUpdateRate;
	}
	return 0.0f;
}
















bool TAIActionBase::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x106798d0
{
	pAI->GetBrain()->Set_LastActionUpdateTime(TAITools::GetElapsedTime());
	return true;
}









void TAIActionBase::UpdateScript(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x10679900
{
	pAI->ClearControls();
	float fElapsedInAction = TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastActionChangeTime();
	TAITools::ScriptSendActionMsg(pAI, m_eActionType, SE_ActionTick, fElapsedInAction, fElapsed, *pAI->GetBrain(), false);
}













bool TAIActionBase::HintIsValid(TAI* pAI, IAIHint* pHint, unsigned int coverFlags, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x10679970
{
	THintUsageRequest request;
	THintUsageResponse response;
	request.m_coverFlags = coverFlags;
	if (!pHint->IsTacticallyValid(pAI, &request, &response, eStrictness))
	{
		return false;
	}
	return true;
}














bool TAIActionBase::AtValidHint(TAI* pAI, unsigned int coverFlags, EAIHintType eHintType, bool bMustBeUsing, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106799f0
{
	IAIHint* pHint = pAI->GetCurrentHint(bMustBeUsing);
	if (!pHint || (eHintType != HINTTYPE_INVALID && !(pHint->GetHintType() & eHintType)))
	{
		return false;
	}
	if (!HintIsValid(pAI, pHint, coverFlags, eStrictness))
	{
		return false;
	}
	return true;
}

















bool TAIActionBase::AtValidCoverHint(TAI* pAI, unsigned int coverFlags, bool bMustBeUsing, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x10679a60
{
	IAIHint* pHint = pAI->GetCurrentHint(bMustBeUsing);
	if (!pHint || !pHint->IsCombatHint())
	{
		return false;
	}
	if (!HintIsValid(pAI, pHint, coverFlags, eStrictness))
	{
		return false;
	}
	return true;
}














void TAIActionBase::RefreshHintFlags(TAI* pAI) // FUNCTION: SHH 0x10679ac0
{
	IAIHint* pHint = pAI->GetCurrentHint(false);
	if (pHint)
	{
		THintUsageRequest request;
		THintUsageResponse response;
		request.m_coverFlags = 0;
		request.m_currentCoverSlot = pAI->GetBrain()->Get_HintUsageInfo().m_coverSlot;
		request.m_hTarget = pAI->GetBrain()->Get_TargetObject();
		if (pHint->GetUsageParams(pAI, request, response))
		{
			pAI->GetBrain()->Set_HintUsageInfo(response);
		}
	}
}











void TAIActionBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10679bb0
{
	m_pActionRecord = TAIDatabaseMgr::GetInstance()->GetActionRecord(m_eActionType);
}









bool TAIActionBase::IsAggressionValid(TAI* pAI) // FUNCTION: SHH 0x10679be0
{
	EAIAggressionLevel eCurrentAggression = pAI->GetBrain()->Get_AggressionLevel();
	EAIAggressionLevel eMinAggression = TAITools::GetAggressionIndex(m_pActionRecord->minAggression);
	EAIAggressionLevel eMaxAggression = TAITools::GetAggressionIndex(m_pActionRecord->maxAggression);

	if ((eMinAggression != AGGRESSION_INVALID && eCurrentAggression < eMinAggression) ||
		(eMaxAggression != AGGRESSION_INVALID && eCurrentAggression > eMaxAggression))
	{
		return false;
	}

	return true;
}

// FUNCTION: SHH 0x1067a110 ??_GTAIActionBase@@UAEPAXI@Z
