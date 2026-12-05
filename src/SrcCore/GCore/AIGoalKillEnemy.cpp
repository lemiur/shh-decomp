#include "AIGoalKillEnemy.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIDatabase.h"






















TAIGoalKillEnemy::TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e70
{

}

TAIGoalKillEnemy::~TAIGoalKillEnemy() // FUNCTION: SHH 0x10687e90
{

}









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









bool TAIGoalKillEnemy::ReplanRequired() // FUNCTION: SHH 0x10687f40
{







	return false;
}









void TAIGoalKillEnemy::ActivateGoal() // FUNCTION: SHH 0x10687f50
{
	Parent::ActivateGoal();
	m_pAI->ClearState(STATE_Goto);




}

void TAIGoalKillEnemy::DeactivateGoal() // FUNCTION: SHH 0x10687f70
{
	Parent::DeactivateGoal();
}









void TAIGoalKillEnemy::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687f90
{
	worldState.SetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);


}










bool TAIGoalKillEnemy::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10687fc0
{
	TAIWorldStateProperty* pProp = worldState.GetWSProp(WSK_TargetIsDead, TAITools::GetAIObjectID(m_pAI));
	if (pProp && pProp->m_nWSValue > 0)
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10688070 ??_ETAIGoalKillEnemy@@UAEPAXI@Z
