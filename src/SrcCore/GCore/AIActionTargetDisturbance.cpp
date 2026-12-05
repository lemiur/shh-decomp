#include "AIActionTargetDisturbance.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AISquad.h"































TAIActionTargetDisturbance::TAIActionTargetDisturbance() // FUNCTION: SHH 0x10681f70
{

}









bool TAIActionTargetDisturbance::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10681f90
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!FindValidTarget(pAI))
	{
		return false;
	}

	return true;
}









void TAIActionTargetDisturbance::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10681fd0
{



	if (!pAI)
		return;





	TAIWMFact* pFact = FindValidTarget(pAI);
	if (!pFact)
		return;





	unsigned int hTarget = pFact->GetTargetObject();

	if (hTarget == pAI->GetBrain()->Get_TargetObject() && pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
		return;





	TargetDisturbance(pAI, pFact);
}









TAIWMFact* TAIActionTargetDisturbance::FindValidTarget(TAI* pAI) // FUNCTION: SHH 0x10682060
{


	if (!pAI)
	{
		return 0;
	}



	TAIWMFact* pDisturbance = pAI->GetWorkingMemory()->FindFactDisturbanceMax();
	if (pDisturbance)
	{

		if (!pDisturbance->IsSet(TAIWMFact::FACTMASK_Stimulus) || pDisturbance->GetConfidence(TAIWMFact::FACTMASK_Stimulus) > 0.0f)
		{
			return pDisturbance;
		}
	}

	return 0;
}









void TAIActionTargetDisturbance::TargetDisturbance(TAI* pAI, TAIWMFact* pFact) // STUB: SHH 0x106820d0
{


	// Recover the retail control flow and call sites.






























}









bool TAIActionTargetDisturbance::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10682270
{


	if (!pAI)
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_TargetObject()))
	{
		return false;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Disturbance, 1.0f);
	factQuery.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{

		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus) && pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) <= 0.0f)
		{
			return false;
		}
	}
	else
	{
		return false;
	}



	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (pSquad && pSquad->SquadRecentlySawTarget(TARGET_Character, 0))
	{
		return false;
	}



	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10682580 ??_GTAIActionTargetDisturbance@@UAEPAXI@Z
