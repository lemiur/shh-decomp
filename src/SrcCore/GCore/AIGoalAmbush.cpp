#include "AIGoalAmbush.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "IAIHint.h"
#include "AIAttributes.h"
#include "VariableOperationNames.h"


























// Starts without an ambush.
TAIGoalAmbush::TAIGoalAmbush() : m_pAmbushFact(0), m_eAmbushStatus(AMBUSHSTATUS_INVALID), m_eAmbushStatusActive(AMBUSHSTATUS_INVALID) // FUNCTION: SHH 0x10684af0
{

}
// Nothing to release beyond the members.
TAIGoalAmbush::~TAIGoalAmbush() // FUNCTION: SHH 0x10684b30
{

}







// Relevant while the AI is at an ambush point. It waits there until it gets an ambush order, then switches to
// attacking.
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







// Asks for a new plan when the AI switches between waiting and attacking.
bool TAIGoalAmbush::ReplanRequired() // FUNCTION: SHH 0x10684cd0
{
	if (m_eAmbushStatus != m_eAmbushStatusActive)
		return true;
	return false;





}








// Remembers whether the plan was made for waiting or for attacking.
void TAIGoalAmbush::ActivateGoal() // FUNCTION: SHH 0x10684cf0
{
	Parent::ActivateGoal();
	m_eAmbushStatusActive = m_eAmbushStatus;

}
// Forgets the ambush order that the goal was based on.
void TAIGoalAmbush::DeactivateGoal() // FUNCTION: SHH 0x10684d10
{
	Parent::DeactivateGoal();
	m_pAmbushFact = 0;

}








// While waiting, the goal is to stay idle; while attacking, it is to have ambushed the enemy.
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









// The ambush counts as done as soon as the AI's weapon has a clear view of the target.
bool TAIGoalAmbush::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10684da0
{
	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return true;
	}

	return false;

}
// Drops the ambush order, scripted or not, once the weapon can see the target.
void TAIGoalAmbush::UpdateTaskStatus() // FUNCTION: SHH 0x10684de0
{


	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{
		ClearTasks(false);
	}
}
// Gives up on the ambush if no plan can be made, and drops the ambush order.
void TAIGoalAmbush::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684e20
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);
}
// Makes the AI forget its ambush orders. The goal is never marked as scripted, so bForceClear has no effect.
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
