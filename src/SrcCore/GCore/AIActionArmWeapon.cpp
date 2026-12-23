#include "AIActionArmWeapon.h"
#include "AI.h"
#include "AIWeaponTools.h"
#include "AIStateBase.h"

























// Creates the action that draws a weapon; its effect is set in InitAction().
TAIActionArmWeapon::TAIActionArmWeapon() // FUNCTION: SHH 0x10676770
{

}
// Nothing to release beyond the members.
TAIActionArmWeapon::~TAIActionArmWeapon() // FUNCTION: SHH 0x10676790
{

}









// Offers this action to the planner as the way to get a weapon in hand. It has no preconditions there.
void TAIActionArmWeapon::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106767b0
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);

}









// Tells the character's script that the action starts, then enters the sequence state for the animation.
void TAIActionArmWeapon::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x106767e0
{
	Parent::ActivateAction(pAI, worldState);
	pAI->SetState(STATE_Sequence);




}








// Allows the action only if the character has a ranged or melee weapon.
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








// Always returns true: the action sets no condition that would stop it once it has started.
bool TAIActionArmWeapon::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676860
{



	return true;
}








// Returns true once the sequence state reports that it is complete. The world state is looked up, but ignored.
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

// Adds nothing to the standard debug text of name and running time.
void TAIActionArmWeapon::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x106768c0
{
	Parent::DebugText(debugText, pAI);
}

// Does nothing: the armed state is not written into the world state here.
void TAIActionArmWeapon::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x106768e0
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10676950 ??_ETAIActionArmWeapon@@UAEPAXI@Z
