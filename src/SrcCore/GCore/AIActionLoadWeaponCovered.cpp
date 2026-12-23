#include "AIActionLoadWeaponCovered.h"
#include "IAIHint.h"
#include "XMLHeader.h"


























TAIActionLoadWeaponCovered::TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd70
{

}

TAIActionLoadWeaponCovered::~TAIActionLoadWeaponCovered() // FUNCTION: SHH 0x1067cd90
{

}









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
