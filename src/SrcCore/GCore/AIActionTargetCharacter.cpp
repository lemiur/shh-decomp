#include "AIActionTargetCharacter.h"
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AIBrain.h"




























TAIActionTargetCharacter::TAIActionTargetCharacter() : m_bRecordFirstThreat(true) // FUNCTION: SHH 0x10681550
{

}









bool TAIActionTargetCharacter::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10681580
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









void TAIActionTargetCharacter::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x106815c0
{

	Parent::ActivateAction(pAI, worldStateGoal);



	if (!pAI)
		return;





	TAIWMFact* pFact = FindValidTarget(pAI);
	if (!pFact)
		return;





	if (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == 0.0f)
	{

		TAIWMFact* pNearest = pAI->GetWorkingMemory()->FindFactCharacterNearest(pAI, pAI->GetPosition(), true, false);
		if (pNearest)
		{




			if (TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true) && TAIMgr::GetPathFinder()->HasPath(pAI, pFact->GetPos(), PATHTYPE_INVALID))

				pFact = pNearest;
		}
		else
		{
			return;
		}
	}





	TargetCharacter(pAI, pFact);

}









TAIWMFact* TAIActionTargetCharacter::FindValidTarget(TAI* pAI) // STUB: SHH 0x106816b0
{


	// Recover the retail control flow and call sites.

	return 0;





























































































}










void TAIActionTargetCharacter::TargetCharacter(TAI* pAI, TAIWMFact* pFact) // STUB: SHH 0x10681900
{


	// Recover the retail control flow and call sites.










































}









bool TAIActionTargetCharacter::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10681ba0
{


	if (!pAI)
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_TargetObject()))
	{
		return false;
	}



	if (!TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		return false;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Character, 1.0f);
	factQuery.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact || pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == 0.0f)
	{
		return false;
	}



	return true;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681f30 ??_GTAIActionTargetCharacter@@UAEPAXI@Z
