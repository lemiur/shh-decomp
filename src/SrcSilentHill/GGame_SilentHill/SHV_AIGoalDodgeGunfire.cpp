#include "SHV_AIGoalDodgeGunfire.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "../../SrcCore/GCore/AIActionAttack.h"

















TAIGoalDodgeGunfire::TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04620
{

}

TAIGoalDodgeGunfire::~TAIGoalDodgeGunfire() // FUNCTION: SHH 0x10e04640
{

}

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

bool TAIGoalDodgeGunfire::ReplanRequired() // FUNCTION: SHH 0x10e047c0
{
	return false;
}

void TAIGoalDodgeGunfire::ActivateGoal() // FUNCTION: SHH 0x10e047d0
{
	Parent::ActivateGoal();
}

void TAIGoalDodgeGunfire::DeactivateGoal() // FUNCTION: SHH 0x10e047f0
{
	Parent::DeactivateGoal();

	ClearDodgeDesire();
}

void TAIGoalDodgeGunfire::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04810
{
	worldState.SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 0);

	if (!TAIActionAttack::SafeToAttack(m_pAI, 0))
	{
		worldState.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, WSE_FriendlyInWay);
	}
}

bool TAIGoalDodgeGunfire::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04860
{
	return false;
}

void TAIGoalDodgeGunfire::HandleBuildPlanFailure() // FUNCTION: SHH 0x10e04870
{
	ClearGoalRelevance();
	ClearDodgeDesire();
}


void TAIGoalDodgeGunfire::ClearDodgeDesire() // FUNCTION: SHH 0x10e048a0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Dodge, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e04a10 ??_ETAIGoalDodgeGunfire@@UAEPAXI@Z
