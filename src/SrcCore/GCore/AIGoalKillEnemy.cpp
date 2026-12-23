#include "AIGoalKillEnemy.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"





















// Starts with the plain goal defaults.
TAIGoalKillEnemy::TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e70
{

}
// Nothing to release beyond the members.
TAIGoalKillEnemy::~TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e90
{

}








// Relevant while the AI has a target that is not just a disturbance.
void TAIGoalKillEnemy::CalculateGoalRelevance() // FUNCTION: SHH 0x10687eb0
{



	if (m_pAI->GetBrain()->Get_TargetObject() && m_pAI->GetBrain()->Get_TargetType() != TARGET_Disturbance)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
	}
	else
	{
		ClearGoalRelevance();
	}

}








// Never asks for a new plan by itself.
bool TAIGoalKillEnemy::ReplanRequired() // FUNCTION: SHH 0x10687f40
{







	return false;
}








// Stops the AI from walking to its previous destination.
void TAIGoalKillEnemy::ActivateGoal() // FUNCTION: SHH 0x10687f50
{
	Parent::ActivateGoal();
	m_pAI->ClearState(STATE_Goto);




}
// Ends the goal without any extra cleanup.
void TAIGoalKillEnemy::DeactivateGoal() // FUNCTION: SHH 0x10687f70
{
	Parent::DeactivateGoal();
}








// The goal is reached when the target is dead.
void TAIGoalKillEnemy::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687f90
{
	worldState.SetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);


}









// Returns true if the AI knows that its target is dead.
bool TAIGoalKillEnemy::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687fc0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue > 0)
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10688070 ??_ETAIGoalKillEnemy@@UAEPAXI@Z
