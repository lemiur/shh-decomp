#include "SHV_AIGoalDodgeGunfire.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "AIDatabase.h"
#include "../../SrcCore/GCore/AIActionAttack.h"
















// Sets nothing up beyond the base goal.
TAIGoalDodgeGunfire::TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04620
{

}
// Has nothing to release beyond the base goal.
TAIGoalDodgeGunfire::~TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04640
{

}
// Makes the goal relevant while the target aims at the AI or while the AI remembers a wish to dodge.
void TAIGoalDodgeGunfire::CalculateGoalRelevance() // FUNCTION: SHH 0x10e04660
{
	TAIWMFact factQuery;

	TAIWorldStateProperty* pPropAiming = m_pAI->GetWorldState()->GetWSProp(WSK_TargetIsAimingAtMe);
	if (pPropAiming && pPropAiming->m_bWSValue)
	{
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		return;
	}

	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Dodge, 1.0f);
	TAIWMFact* pFactDodge = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFactDodge)
	{
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		return;
	}

	m_fGoalRelevance = 0.0f;


}
// Always returns false: a dodge that has begun is not planned again.
bool TAIGoalDodgeGunfire::ReplanRequired() // FUNCTION: SHH 0x10e047c0
{
	return false;
}
// Adds nothing to the activation of the base goal.
void TAIGoalDodgeGunfire::ActivateGoal() // FUNCTION: SHH 0x10e047d0
{
	Parent::ActivateGoal();
}
// Ends the goal and forgets the wish to dodge.
void TAIGoalDodgeGunfire::DeactivateGoal() // FUNCTION: SHH 0x10e047f0
{
	Parent::DeactivateGoal();

	ClearDodgeDesire();
}
// Asks for a plan that gets the AI out of the target's aim and, if a friend blocks its shot, out of the way.
void TAIGoalDodgeGunfire::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04810
{
	worldState.SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 0);

	if (!TAIActionAttack::SafeToAttack(m_pAI, 0))
	{
		worldState.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, WSE_FriendlyInWay);
	}
}
// Always returns false, so the goal never counts as already reached.
bool TAIGoalDodgeGunfire::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04860
{
	return false;
}
// Gives up when no plan can be found: resets the relevance and forgets the wish to dodge.
void TAIGoalDodgeGunfire::HandleBuildPlanFailure() // FUNCTION: SHH 0x10e04870
{
	ClearGoalRelevance();
	ClearDodgeDesire();
}

// Removes every remembered wish to dodge from the AI's memory.
void TAIGoalDodgeGunfire::ClearDodgeDesire() // FUNCTION: SHH 0x10e048a0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Dodge, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e04a10 ??_ETAIGoalDodgeGunfire@@UAEPAXI@Z
