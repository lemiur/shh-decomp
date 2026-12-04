#include "AIGoalReacquireTarget.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
































TAIGoalReacquireTarget::TAIGoalReacquireTarget() : m_hReacquireTarget(0) // FUNCTION: SHH 0x106891e0
{

}

TAIGoalReacquireTarget::~TAIGoalReacquireTarget() // FUNCTION: SHH 0x10689210
{

}









void TAIGoalReacquireTarget::CalculateGoalRelevance() // STUB: SHH 0x10689230
{


	// Recover the relevance checks and thresholds.


















































}









void TAIGoalReacquireTarget::ActivateGoal() // FUNCTION: SHH 0x10689600
{
	Parent::ActivateGoal();


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_PenalizeUnsafe);
}

void TAIGoalReacquireTarget::DeactivateGoal() // FUNCTION: SHH 0x10689630
{
	Parent::DeactivateGoal();


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_Standard);
	m_bTask = false;
}

void TAIGoalReacquireTarget::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10689670
{
	worldState.SetWSProp(WSK_TargetFound, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);

}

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
