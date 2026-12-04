#include "AIGoalUseHint.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "GObjects/ICharacter.h"
#include "StdSimple.h"











































TAIGoalUseHint::TAIGoalUseHint() : m_pTaskHint(0), m_pCurrentHint(0), m_pPrimaryHint(0), m_bScripted(false) // FUNCTION: SHH 0x1068b030
{

}

TAIGoalUseHint::~TAIGoalUseHint() // FUNCTION: SHH 0x1068b090
{

}









void TAIGoalUseHint::Save() // FUNCTION: SHH 0x1068b0b0
{

}

void TAIGoalUseHint::Load() // FUNCTION: SHH 0x1068b0c0
{

}









void TAIGoalUseHint::CalculateGoalRelevance() // STUB: SHH 0x1068b0d0
{



	// Recover the relevance checks and thresholds.






























































































}

bool TAIGoalUseHint::IsHintValid(IAIHint* pHint) // FUNCTION: SHH 0x1068b6e0
{
	if (pHint)
		return pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard);

	return false;
}









bool TAIGoalUseHint::ReplanRequired() // FUNCTION: SHH 0x1068b720
{


	if (m_pTaskHint != m_pCurrentHint)
	{
		return true;
	}



	if (m_pCurrentHint && !IsHintValid(m_pCurrentHint))
	{
		return true;
	}



	return false;

}









void TAIGoalUseHint::ActivateGoal() // FUNCTION: SHH 0x1068b7a0
{
	Parent::ActivateGoal();

	if (m_pTaskHint)
	{



		if (m_bScripted)
		{
			m_pAI->GetBrain()->Set_ScriptedHint(m_pTaskHint->GetID());
		}


		m_pAI->GetBrain()->Set_TaskStatus(TASKSTATUS_Set);


		m_pAI->GetBrain()->Set_MovementUrgency(m_pTaskHint->GetMoveUrgency());


		m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);


		m_pCurrentHint = m_pTaskHint;
	}

}









void TAIGoalUseHint::DeactivateGoal() // FUNCTION: SHH 0x1068b890
{
	Parent::DeactivateGoal();






	if (m_pCurrentHint && m_pCurrentHint == m_pPrimaryHint && !IsHintValid(m_pCurrentHint))
	{
		ClearTasks(true);
	}



	m_pAI->GetBrain()->Set_ScriptedHint(0);



	m_pAI->GetBrain()->Set_DestinationHint(0);
	m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	m_pCurrentHint = 0;
}









void TAIGoalUseHint::OnMapUnload() // FUNCTION: SHH 0x1068b9d0
{
	Parent::OnMapUnload();

	m_pCurrentHint = 0;
	m_pTaskHint = 0;
}









void TAIGoalUseHint::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068ba60
{
	IAIHint* pNode = m_pTaskHint.GetPtr();
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, pNode->id);
}






bool TAIGoalUseHint::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068bab0
{


	TAIStateBase* pState = m_pAI->GetActiveState(STATE_UseHint);
	bool bComplete = (!pState || pState->GetStatus() == STATESTATUS_Complete);

	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_UsingNode);


	if (m_pCurrentHint && pProp && pProp->m_hWSValue == m_pCurrentHint->id && bComplete)
	{
		return true;
	}

	return false;
}

void TAIGoalUseHint::UpdateTaskStatus() // FUNCTION: SHH 0x1068bb50
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{


		ClearTasks(false);
	}
}

void TAIGoalUseHint::HandleBuildPlanFailure() // FUNCTION: SHH 0x1068bb90
{


	ClearGoalRelevance();

	TString errorMessage;
	errorMessage.Set("Character %d is unable to fulfill goto task.  He cannot path to hint %d.", m_pAI->m_pCharacter->id, m_pTaskHint ? m_pTaskHint->id : 0);

	Warning(WARNING_LevelDesign, *errorMessage); AI_DEBUG_MSG(0xffffffff, m_pAI, "HintTask", TString(errorMessage));


	ClearTasks(true);
}

void TAIGoalUseHint::ClearTasks(bool bForceClear) // FUNCTION: SHH 0x1068bd00
{


	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);



		if (m_pPrimaryHint)
		{
			if (m_pPrimaryHint->IsClaimedBy(m_pAI))
			{
				m_pPrimaryHint->UnclaimHint(m_pAI);
			}

			factQuery.SetTaskType(TASK_UseHint, 1.0f);
			factQuery.SetTargetObject(m_pPrimaryHint->GetID(), 1.0f);
			m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);
		}

		factQuery.SetTaskType(TASK_Cover, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068c260 ??_ETAIGoalUseHint@@UAEPAXI@Z
