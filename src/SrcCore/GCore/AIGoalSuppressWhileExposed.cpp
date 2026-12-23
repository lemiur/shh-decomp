#include "AIGoalSuppressWhileExposed.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIStateGoto.h"
#include "IAIHint.h"
#include "AIDatabase.h"
#include "VariableOperationNames.h"
























// Starts with the plain goal defaults.
TAIGoalSuppressWhileExposed::TAIGoalSuppressWhileExposed() // FUNCTION: SHH 0x1068ab60
{

}
// Nothing to release beyond the members.
TAIGoalSuppressWhileExposed::~TAIGoalSuppressWhileExposed() // FUNCTION: SHH 0x1068ab80
{

}







// Relevant while the AI is walking in the open with its target in its weapon's view, more than 96 units from
// its destination and allowed to attack on the way. If the target is too close for ranged attacks, the old
// relevance is kept.
void TAIGoalSuppressWhileExposed::CalculateGoalRelevance() // FUNCTION: SHH 0x1068aba0
{


	if (!m_pAI->GetBrain()->Get_TargetObject())
	{
		ClearGoalRelevance();
		return;
	}

	if (!m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		ClearGoalRelevance();
		return;
	}



	if (m_pAI->GetBrain()->Get_DistanceToEnemy() < m_pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return;
	}



	if (m_pAI->GetCurrentHint(true))
	{
		ClearGoalRelevance();
		return;
	}



	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(m_pAI->GetActiveState(STATE_Goto));
	if (!pGoto || pGoto->GetStatus() != STATESTATUS_Ready || !pGoto->AllowAttacking() || m_pAI->GetBrain()->Get_NavStatus() != NAV_Set)
	{
		ClearGoalRelevance();
		return;
	}



	if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetBrain()->Get_DestPos(), m_pAI->GetPosition(), 96.0f))
	{
		ClearGoalRelevance();
		return;
	}



	if (pGoto && pGoto->GetStatus() == STATESTATUS_Ready)
	{
		IAIHint* pDestHint = m_pAI->GetBrain()->Get_DestinationHint();
		if (pDestHint && !pDestHint->CanAttackDuringTask())
		{
			ClearGoalRelevance();
			return;
		}
	}


	m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;

}








// Asks for a new plan when the AI stops walking or is within 96 units of its destination.
bool TAIGoalSuppressWhileExposed::ReplanRequired() // FUNCTION: SHH 0x1068ade0
{
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(m_pAI->GetActiveState(STATE_Goto));
	if (!pGoto || pGoto->GetStatus() != STATESTATUS_Ready || m_pAI->GetBrain()->Get_NavStatus() != NAV_Set)
	{
		return true;
	}

	if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetBrain()->Get_DestPos(), m_pAI->GetPosition(), 96.0f))
	{
		return true;
	}

	return false;
}








// Starts the goal without any extra setup.
void TAIGoalSuppressWhileExposed::ActivateGoal() // FUNCTION: SHH 0x1068ae80
{
	Parent::ActivateGoal();
}








// Ends the goal without any extra cleanup.
void TAIGoalSuppressWhileExposed::DeactivateGoal() // FUNCTION: SHH 0x1068aea0
{
	Parent::DeactivateGoal();
}








// The goal is reached when the target is suppressed.
void TAIGoalSuppressWhileExposed::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x1068aec0
{
	worldState.SetWSProp(WSK_TargetIsSuppressed, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
}








// Never satisfied by itself: the AI goes on until the goal is no longer relevant.
bool TAIGoalSuppressWhileExposed::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x1068aef0
{
	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068aff0 ??_GTAIGoalSuppressWhileExposed@@UAEPAXI@Z
