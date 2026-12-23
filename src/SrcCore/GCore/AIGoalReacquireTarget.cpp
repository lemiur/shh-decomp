#include "AIGoalReacquireTarget.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AIDatabase.h"



























// Starts without a target to find.
TAIGoalReacquireTarget::TAIGoalReacquireTarget() : m_hReacquireTarget(0) // FUNCTION: SHH 0x106891e0
{

}
// Nothing to release beyond the members.
TAIGoalReacquireTarget::~TAIGoalReacquireTarget() // FUNCTION: SHH 0x10689210
{

}







// Relevant if the AI has an order to search, or if its weapon has no clear view of the character it is after.
// Without a search order, it must have no other order and not be on its way to a hint.
void TAIGoalReacquireTarget::CalculateGoalRelevance() // FUNCTION: SHH 0x10689230
{


	TAIWMFact factTaskQuery;
	factTaskQuery.SetFactType(FACT_Task, 1.0f);
	factTaskQuery.SetTaskType(TASK_Search, 1.0f);
	TAIWMFact* pTaskFact = m_pAI->GetWorkingMemory()->FindWMFact(factTaskQuery);
	if (pTaskFact)
	{
		m_hReacquireTarget = pTaskFact->IsSet(TAIWMFact::FACTMASK_TargetObject) ? pTaskFact->GetTargetObject() : m_pAI->GetBrain()->Get_TargetObject();
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		m_bTask = true;
		return;
	}



	if (!m_pAI->GetBrain()->Get_TargetObject() || m_pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		ClearGoalRelevance();
		return;
	}



	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		ClearGoalRelevance();
		return;
	}



	if (m_pAI->GetBrain()->Get_DestinationHint() && !m_pAI->GetCurrentHint(true))
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (m_pAI->GetWorkingMemory()->FindWMFact(factQuery))
	{
		ClearGoalRelevance();
		return;
	}

	m_hReacquireTarget = m_pAI->GetBrain()->Get_TargetObject();
	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
}








// Makes the AI prefer paths that keep away from the enemy.
void TAIGoalReacquireTarget::ActivateGoal() // FUNCTION: SHH 0x10689600
{
	Parent::ActivateGoal();


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);
}
// Goes back to standard paths and stops treating the search as an order.
void TAIGoalReacquireTarget::DeactivateGoal() // FUNCTION: SHH 0x10689630
{
	Parent::DeactivateGoal();


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_Standard);
	m_bTask = false;
}
// The goal is reached when the target has been found.
void TAIGoalReacquireTarget::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689670
{
	worldState.SetWSProp(WSK_TargetFound, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);

}
// Asks for a new plan if the weapon can see the target, or if the target changed without a search order.
bool TAIGoalReacquireTarget::ReplanRequired() // FUNCTION: SHH 0x106896a0
{


	if (!m_bTask && m_hReacquireTarget != m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}



	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10689850 ??_GTAIGoalReacquireTarget@@UAEPAXI@Z
