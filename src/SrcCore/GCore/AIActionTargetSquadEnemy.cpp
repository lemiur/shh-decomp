#include "AIActionTargetSquadEnemy.h"
#include "GObjects/AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"






























TAIActionTargetSquadEnemy::TAIActionTargetSquadEnemy() : m_bRecordFirstThreat(false) // FUNCTION: SHH 0x10682b60
{

}

TAIActionTargetSquadEnemy::~TAIActionTargetSquadEnemy() // FUNCTION: SHH 0x10682b90
{

}









bool TAIActionTargetSquadEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10682bb0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!FindSquadTarget(pAI))
	{
		return false;
	}


	return true;
}









void TAIActionTargetSquadEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10682bf0
{



	if (!pAI)
		return;





	TAIWMFact* pFact = FindSquadTarget(pAI);
	if (!pFact)
		return;





	unsigned int hTarget = pFact->GetTargetObject();

	if (hTarget == pAI->GetBrain()->Get_TargetObject() && pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		return;





	TargetCharacter(pAI, pFact);

	Parent::ActivateAction(pAI, worldStateGoal);

}









TAIWMFact* TAIActionTargetSquadEnemy::FindSquadTarget(TAI* pAI) // STUB: SHH 0x10682c90
{


	// Recover the retail control flow and call sites.

	return 0;





































}










void TAIActionTargetSquadEnemy::TargetCharacter(TAI* pAI, TAIWMFact* pFact) // STUB: SHH 0x10682f00
{


	// Recover the retail control flow and call sites.






































































}









bool TAIActionTargetSquadEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10683300
{


	if (!pAI)
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_TargetObject()))
	{
		return false;
	}







	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10683540 ??_GTAIActionTargetSquadEnemy@@UAEPAXI@Z
