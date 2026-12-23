// include: c:\slayer\PC
#include "AIActionTargetDisturbance.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AISquad.h"
#include "AITriggers.h"
#include "AIEvents.h"




























// Creates the action that picks a noise or another disturbance as the target.
TAIActionTargetDisturbance::TAIActionTargetDisturbance() // FUNCTION: SHH 0x10681f70
{

}








// Allows the action if the AI knows of a disturbance that it has not lost interest in.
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








// Makes the most alarming disturbance the AI's target, unless it is the target already.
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







// Returns the most alarming disturbance that the AI remembers, or null if there is none or its confidence has
// dropped to 0.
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







// Makes the disturbance the AI's target and notes in its world state that there is one. If the source is
// someone to attack, the first threat of all is recorded with its time and reported as an event.
void TAIActionTargetDisturbance::TargetDisturbance(TAI* pAI, TAIWMFact* pFact) // FUNCTION: SHH 0x106820d0
{
	if (!pAI)
		return;

	float fTime = TAITools::GetElapsedTime();
	unsigned int hTarget = pFact->GetTargetObject();

	pAI->GetBrain()->Set_TargetType(TARGET_Disturbance);
	pAI->GetBrain()->Set_TargetChangeTime(fTime);
	pAI->GetBrain()->Set_PreviousTargetObject(pAI->GetBrain()->Get_TargetObject());
	pAI->GetBrain()->Set_TargetObject(hTarget);
	pAI->GetBrain()->Set_TargetPosition(pFact->GetPos());

	pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, 0, WST_Int, 1);

	if (pAI->GetBrain()->Get_TargetFirstThreatTime() == 0.0 && TAITools::ShouldAttack(pAI, hTarget, true))
	{
		pAI->GetBrain()->Set_TargetFirstThreatTime(fTime);
		pAI->GetEvents()->HandleEvent(0, 0);
	}






























}







// Keeps the disturbance as the target while its source is alive, the AI still remembers it with some
// confidence, and nobody in its squad has recently seen an enemy.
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
