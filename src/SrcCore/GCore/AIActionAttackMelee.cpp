#include "AIActionAttackMelee.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIStateStalk.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"


























// Creates the melee attack action; its planner conditions are set in InitAction().
TAIActionAttackMelee::TAIActionAttackMelee() // FUNCTION: SHH 0x10677b30
{

}
// Nothing to release beyond the members.
TAIActionAttackMelee::~TAIActionAttackMelee() // FUNCTION: SHH 0x10677b50
{

}









// Offers the melee attack to the planner as a way to kill a target that is still alive. No weapon is required.
void TAIActionAttackMelee::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10677b70
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);





	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}








// Circles the target inside the AI's attack zone, as close and as pushy as its attributes say, and announces it
// as the one this AI is stalking. Also informs the containment region and offers an "MTN" dialog line.
void TAIActionAttackMelee::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10677bb0
{
	TAITools::HandleAIInCombat(pAI);


	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());

	TAITools::OfferDialog(pAI, "MTN");

	pAI->SetState(STATE_Stalk);
	TAIStateStalk* pStalk = static_cast<TAIStateStalk*>(pAI->GetActiveState(STATE_Stalk));

	if (pStalk)
	{
		pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerAttackZoneRadius());
		pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterAttackZoneRadius());
		pStalk->SetApproachAggression(pAI->GetAttributes()->Get_EncroachmentAggression());
	}

	Parent::ActivateAction(pAI, worldState);

}






// Allows the attack if the target is a visible character inside the outer attack zone and the AI has permission
// to attack in melee. Some characters also need a walkable way to the target. Never allowed in a cutscene that
// forbids combat.
bool TAIActionAttackMelee::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10677ca0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject() || !pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}




	if (pAI->GetAttributes()->Get_AttacksRequireWalkable() && !pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}

	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterAttackZoneRadius())
		return false;



	return true;

}







// Keeps the attack going while the target stays visible and inside the outer attack zone, the AI keeps its
// melee permission and, if its attributes ask for it, the target can be walked to.
bool TAIActionAttackMelee::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10677e00
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject() || !pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_CanAttackMelee())
	{
		return false;
	}



	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterAttackZoneRadius())
	{
		return false;
	}




	if (pAI->GetAttributes()->Get_AttacksRequireWalkable() && !pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	return true;

}








// Returns true once the stalk state reports that it is complete.
bool TAIActionAttackMelee::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10677f20
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;





}








// Leaves the stalk state and announces that this AI is no longer stalking anyone.
void TAIActionAttackMelee::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10677f60
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);
}
// Adds nothing to the standard debug text of name and running time.
void TAIActionAttackMelee::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10677fa0
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x106780e0 ??_GTAIActionAttackMelee@@UAEPAXI@Z
