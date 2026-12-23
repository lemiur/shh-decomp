#include "AIActionLoadWeapon.h"
#include "AI.h"
#include "AIWeaponTools.h"
#include "VariableOperationNames.h"





























TAIActionLoadWeapon::TAIActionLoadWeapon() // FUNCTION: SHH 0x1067cb60
{

}

TAIActionLoadWeapon::~TAIActionLoadWeapon() // FUNCTION: SHH 0x1067cb80
{

}










void TAIActionLoadWeapon::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067cba0
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);

}










void TAIActionLoadWeapon::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067cbe0
{
	Parent::ActivateAction(pAI, worldState);
	pAI->LayerState(STATE_Sequence);








}









bool TAIActionLoadWeapon::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067cc10
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAIWeaponTools::HasRangedWeapon(pAI, true))
	{
		return false;
	}

	return true;
}









bool TAIActionLoadWeapon::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067cc60
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	if (StateFailed(pAI, STATE_Sequence))
	{
		return false;
	}



	return true;
}










bool TAIActionLoadWeapon::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067cca0
{
	if (StateComplete(pAI, STATE_Sequence))
		return true;
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067cd30 ??_ETAIActionLoadWeapon@@UAEPAXI@Z
