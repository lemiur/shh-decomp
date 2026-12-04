#include "AIActionTargetCharacter.h"


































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









void TAIActionTargetCharacter::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x106815c0
{

	// Recover the activation and state-machine calls.












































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









bool TAIActionTargetCharacter::ValidateAction(TAI* pAI) // STUB: SHH 0x10681ba0
{


	// Recover the condition checks and early returns.

	return false;































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681f30 ??_GTAIActionTargetCharacter@@UAEPAXI@Z
