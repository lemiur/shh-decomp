#include "AIActionArmWeapon.h"
#include "GObjects/AI.h"
#include "AIWeaponTools.h"
#include "AIStateBase.h"


























TAIActionArmWeapon::TAIActionArmWeapon() // FUNCTION: SHH 0x10676770
{

}

TAIActionArmWeapon::~TAIActionArmWeapon() // FUNCTION: SHH 0x10676790
{

}










void TAIActionArmWeapon::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106767b0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);

}










void TAIActionArmWeapon::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x106767e0
{
	Parent::ActivateAction(pAI, worldState);
	pAI->SetState(STATE_Sequence);




}









bool TAIActionArmWeapon::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676810
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAIWeaponTools::HasAnyWeapon(pAI))
	{
		return false;
	}

	return true;
}









bool TAIActionArmWeapon::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676860
{



	return true;
}









bool TAIActionArmWeapon::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676870
{


	TAIWorldStateProperty* pProp = pAI->GetWorldState()->GetWSProp(WSK_WeaponArmed); // R36: The original looks up weapon state before checking the sequence.

	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}

	return false;

}


void TAIActionArmWeapon::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x106768c0
{
	Parent::DebugText(debugText, pAI);
}


void TAIActionArmWeapon::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x106768e0
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10676950 ??_ETAIActionArmWeapon@@UAEPAXI@Z
