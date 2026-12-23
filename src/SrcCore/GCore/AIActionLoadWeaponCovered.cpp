#include "AIActionLoadWeaponCovered.h"
#include "IAIHint.h"
#include "XMLHeader.h"

























// Creates the action that reloads in cover, a stricter version of the normal reload action.
TAIActionLoadWeaponCovered::TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd70
{

}
// Nothing to release beyond the members.
TAIActionLoadWeaponCovered::~TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd90
{

}








// Allows reloading only while the AI is using a cover point that is still tactically valid.
bool TAIActionLoadWeaponCovered::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067cdb0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}








// Stops the reload if the cover point is no longer tactically valid.
bool TAIActionLoadWeaponCovered::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067ce00
{



	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!AtValidCoverHint(pAI, 0, true, TACTICS_Standard))
	{
		return false;
	}

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067ce80 ??_ETAIActionLoadWeaponCovered@@UAEPAXI@Z
