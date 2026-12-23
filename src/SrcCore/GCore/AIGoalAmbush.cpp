#include "AIGoalAmbush.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "IAIHint.h"
#include "AIAttributes.h"
#include "VariableOperationNames.h"



























TAIGoalAmbush::TAIGoalAmbush() : m_pAmbushFact(0), m_eAmbushStatus(AMBUSHSTATUS_INVALID), m_eAmbushStatusActive(AMBUSHSTATUS_INVALID) // FUNCTION: SHH 0x10684af0
{

}

TAIGoalAmbush::~TAIGoalAmbush() // FUNCTION: SHH 0x10684b30
{

}









void TAIGoalAmbush::CalculateGoalRelevance() // FUNCTION: SHH 0x10684b50
{


	IAIHint* pHint = m_pAI->GetCurrentHint(false);
	if (pHint && pHint->GetHintType() == HINTTYPE_AmbushPoint)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(GetGoalType());
		m_eAmbushStatus = AMBUSHSTATUS_Waiting;



		TAIWMFact factQuery;
		factQuery.SetTaskType(TASK_Ambush, 1.0f);
		TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);

		if (pFact)
		{

			m_pAmbushFact = pFact;


			m_eAmbushStatus = AMBUSHSTATUS_Attacking;
		}
	}
	else
	{
		ClearGoalRelevance();
	}
}








bool TAIGoalAmbush::ReplanRequired() // FUNCTION: SHH 0x10684cd0
{
	if (m_eAmbushStatus != m_eAmbushStatusActive)
		return true;
	return false;





}









void TAIGoalAmbush::ActivateGoal() // FUNCTION: SHH 0x10684cf0
{
	Parent::ActivateGoal();
	m_eAmbushStatusActive = m_eAmbushStatus;

}

void TAIGoalAmbush::DeactivateGoal() // FUNCTION: SHH 0x10684d10
{
	Parent::DeactivateGoal();
	m_pAmbushFact = 0;

}









void TAIGoalAmbush::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10684d30
{
	switch (m_eAmbushStatus)
	{
	case AMBUSHSTATUS_Waiting:
		worldState.SetWSProp(WSK_Idling, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
		break;
	case AMBUSHSTATUS_Attacking:
		worldState.SetWSProp(WSK_AmbushedEnemy, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
		break;
	}







}










bool TAIGoalAmbush::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10684da0
{
	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return true;
	}

	return false;

}

void TAIGoalAmbush::UpdateTaskStatus() // FUNCTION: SHH 0x10684de0
{


	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{
		ClearTasks(false);
	}
}

void TAIGoalAmbush::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684e20
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);
}

void TAIGoalAmbush::ClearTasks(bool bForceClear) // FUNCTION: SHH 0x10684e50
{


	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_Ambush, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10685020 ??_ETAIGoalAmbush@@UAEPAXI@Z
