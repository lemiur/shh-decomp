#include "XMLHeader.h"
#include "AIGoalUseHint.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AIStateBase.h"
#include "AIBrain.h"
#include "ICharacter.h"
#include "StdSimple.h"
#include "IContainmentRegion.h"
#include "AIAttributes.h"
#include "AIDatabase.h"





































// Starts without a hint.
TAIGoalUseHint::TAIGoalUseHint() : m_pTaskHint(0), m_pCurrentHint(0), m_pPrimaryHint(0), m_bScripted(false) // FUNCTION: SHH 0x1068b030
{

}
// Nothing to release beyond the members.
TAIGoalUseHint::~TAIGoalUseHint() // FUNCTION: SHH 0x1068b090
{

}








// Does nothing: there is no state to save.
void TAIGoalUseHint::Save() // FUNCTION: SHH 0x1068b0b0
{

}
// Does nothing: there is no state to load.
void TAIGoalUseHint::Load() // FUNCTION: SHH 0x1068b0c0
{

}






// Relevant if the AI has an order to use a hint of this goal's type and can get there. An order that is done,
// that leads outside the AI's containment region or whose hint is gone is dropped. So is one whose hint is not
// tactically valid, unless the order that this goal last accepted was scripted.
void TAIGoalUseHint::CalculateGoalRelevance() // FUNCTION: SHH 0x1068b0d0
{



	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindFactHintTask(m_pAI, 0);
	if (pFact && (pFact->GetTargetObject() || !pFact->GetPos().IsZero()) && pFact->GetConfidence(TAIWMFact::FACTMASK_TaskType) == 1.0f)
	{
		unsigned int hHint = pFact->GetTargetObject();
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hHint));
		if (!pHint)
		{
			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			ClearGoalRelevance();
			return;
		}

		m_pPrimaryHint = pHint;
		IAIHint* pDelegate = pHint->SelectDelegateHint(m_pAI, 0, 0, false);
		if (pDelegate)
		{
			pHint = pDelegate;
		}

		if (pHint->GetHintType() != m_pGoalRecord->eHintType)
		{
			ClearGoalRelevance();
			return;
		}

		if (m_pAI->GetCurrentHint(true) == pHint)
		{
			ClearTasks(true);
			ClearGoalRelevance();
			return;
		}

		const TVector& vHintPos = pHint->GetHintUsePosition(m_pAI);

		if (m_pAI->GetBrain()->Get_ContainmentRegion() && !TAITools::CanMoveToHint(m_pAI, pHint, 6.0f))
		{
			Warning(WARNING_LevelDesign, TString("AI %d was sent to hint %d, which is outside containment region %d.", m_pAI->GetHOBJECT(), pHint->GetID(), m_pAI->GetBrain()->Get_ContainmentRegion()->GetID()));
			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			ClearGoalRelevance();
			return;
		}

		if (m_pAI->GetCurrentHint(false) != pHint && !TAITools::CanMoveToHint(m_pAI, pHint, 6.0f))
		{
			ClearGoalRelevance();
			return;
		}

		if (!IsHintValid(pHint))
		{
			Warning(WARNING_Programming, TString("AI %d was ordered to hint %d, which failed tactics tests.", m_pAI->GetHOBJECT(), pHint->GetID()));
			ClearTasks(false);
			ClearGoalRelevance();
			return;
		}

		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		m_pTaskHint = pHint;
		m_bScripted = pFact->GetFactFlags() & FLAG_Scripted;
		return;
	}

	ClearGoalRelevance();

































}
// Returns true if the hint exists and is tactically valid for the AI.
bool TAIGoalUseHint::IsHintValid(IAIHint* pHint) // FUNCTION: SHH 0x1068b6e0
{
	if (pHint)
		return pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard);

	return false;
}








// Asks for a new plan if the AI should use another hint or if the current one is no longer valid.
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







// Sends the AI to the hint: takes over the hint's movement speed and prefers paths that keep away from the
// enemy.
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








// Stops using the hint and clears the AI's destination. The order is dropped if its hint is no longer valid.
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








// Resets the relevance and forgets the hint to use, but not the one that the order named (m_pPrimaryHint).
void TAIGoalUseHint::OnMapUnload() // FUNCTION: SHH 0x1068b9d0
{
	Parent::OnMapUnload();

	m_pCurrentHint = 0;
	m_pTaskHint = 0;
}








// The goal is reached when the AI is using the hint.
void TAIGoalUseHint::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068ba60
{
	IAIHint* pNode = m_pTaskHint.GetPtr();
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_UsingNode, subjectID, WST_HObject, pNode->id);
}





// Returns true once the AI has finished using the hint.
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
// Drops the order to use the hint once that is done, unless the order is scripted.
void TAIGoalUseHint::UpdateTaskStatus() // FUNCTION: SHH 0x1068bb50
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{


		ClearTasks(false);
	}
}
// Warns that the character cannot get to the hint, and drops the order, even a scripted one.
void TAIGoalUseHint::HandleBuildPlanFailure() // FUNCTION: SHH 0x1068bb90
{


	ClearGoalRelevance();

	TString errorMessage;
	errorMessage.Set("Character %d is unable to fulfill goto task.  He cannot path to hint %d.", m_pAI->m_pCharacter->id, m_pTaskHint ? m_pTaskHint->id : 0);

	Warning(WARNING_LevelDesign, *errorMessage); AI_DEBUG_MSG(0xffffffff, m_pAI, "HintTask", TString(errorMessage));


	ClearTasks(true);
}
// Releases the hint and drops the orders to use it or take cover. If scripted, only if bForceClear is set.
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
