#include "AIActionAttackExposed.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIWeaponTools.h"
#include "AIAttributes.h"


























// Creates the action that shoots without cover; its planner conditions are set in InitAction().
TAIActionAttackExposed::TAIActionAttackExposed() // FUNCTION: SHH 0x10677250
{

}
// Nothing to release beyond the members.
TAIActionAttackExposed::~TAIActionAttackExposed() // FUNCTION: SHH 0x10677270
{

}








// Offers shooting in the open to the planner as a way to kill the target or to suppress it. It needs a weapon
// that is drawn and loaded.
void TAIActionAttackExposed::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677290
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
	m_worldStateEffects.SetWSProp(WSK_TargetIsSuppressed, 0, WST_Int, 1);

}








// Starts the attack sequence without ending the AI's other states, such as its movement. It also records the
// time of the attack, informs the AI's containment region and offers a "HIT" dialog line.
void TAIActionAttackExposed::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677300
{
	Parent::ActivateAction(pAI, worldState);

	TAITools::HandleAIInCombat(pAI);

	pAI->GetBrain()->Set_LastAttackTimeRanged(TAITools::GetElapsedTime());

	pAI->LayerState(STATE_Sequence);

	TAITools::OfferDialog(pAI, "HIT");





}







// Allows the attack if the target can be hit from the weapon's position, the AI is able to shoot, and the
// target is not closer than the minimum distance for ranged attacks.
bool TAIActionAttackExposed::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10677370
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return false;
	}



	if (!TAIWeaponTools::CanShoot(pAI))
	{
		return false;
	}




	if (pAI->GetBrain()->Get_DistanceToEnemy() < pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return false;
	}









	if (TooCloseToDestination(pAI))
		return false;
	return true;
}





// Keeps the attack going while the target can be hit from the weapon's position, stays beyond the minimum
// distance for ranged attacks, the AI is able to shoot, and the weapon has ammunition.
bool TAIActionAttackExposed::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10677460
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return false;
	}




	if (pAI->GetBrain()->Get_DistanceToEnemy() < pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return false;
	}



	if (!TAIWeaponTools::CanShoot(pAI))
	{
		return false;
	}










	if (TooCloseToDestination(pAI))
	{
		return false;
	}

	if (!TAIWeaponTools::CurrentWeaponHasAmmo(pAI))
		return false;
	return true;
}








// Returns true once the attack sequence is complete or no longer active.
bool TAIActionAttackExposed::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677540
{
	if (!Parent::IsActionComplete(pAI))
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Complete)
	{
		return true;
	}

	return false;
}
// Adds nothing to the standard debug text of name and running time.
void TAIActionAttackExposed::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677590
{
	Parent::DebugText(debugText, pAI);
}
// Always returns false, so the distance to the destination never prevents an attack.
bool TAIActionAttackExposed::TooCloseToDestination(TAI* pAI) // FUNCTION: SHH 0x106775b0
{

















	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10677690 ??_GTAIActionAttackExposed@@UAEPAXI@Z
