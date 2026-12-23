#include "AIActionApproachEnemy.h"
#include "AI.h"
#include "AIStateBase.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AITools.h"
#include "ICharacter.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "VariableOperationNames.h"
























// Creates the approach action; its planner conditions are set in InitAction().
TAIActionApproachEnemy::TAIActionApproachEnemy() // FUNCTION: SHH 0x106760c0
{

}
// Nothing to release beyond the members.
TAIActionApproachEnemy::~TAIActionApproachEnemy() // FUNCTION: SHH 0x106760e0
{

}








// Offers this action to the planner as a step towards killing a target that is still alive, although it only
// closes the distance.
void TAIActionApproachEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10676100
{
	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);









	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);
}







// Announces the target as the one this AI is stalking and jogs towards it, following it as it moves. It stops
// at a distance of twice the AI's own bounding radius.
void TAIActionApproachEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10676140
{
	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());

	pAI->SetState(STATE_Goto);
	TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));

	if (pGoto)
	{



		pGoto->SetDestObject(pAI->GetBrain()->Get_TargetObject(), TVector::ZERO);




		float fThreshold = pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f;

		pGoto->SetDistanceThreshold(fThreshold);
		pAI->GetBrain()->Set_DestIsDynamic(true);
		pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Jog);
	}

	Parent::ActivateAction(pAI, worldState);
}






// Allows the approach if the AI has a visible target that it may reach: a path exists, any containment region
// permits it, and it is not yet in melee range with a walkable way to it. Never allowed in a cutscene that
// forbids combat.
bool TAIActionApproachEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676230
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAITools::CanAttackMelee(pAI))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject())
		return false;

	if (pAI->GetBrain()->Get_TargetType() == TARGET_None)
		return false;

	if (!pAI->GetBrain()->Get_TargetVisibleFromEye())
		return false;

	if (TargetInMeleeRange(pAI) && pAI->GetBrain()->Get_TargetIsWalkable())
		return false;

	if (!TAITools::CanMoveToTarget(pAI))
		return false;

	if (!TAIMgr::GetPathFinder()->HasPath(pAI, pAI->GetBrain()->Get_TargetPosition(), PATHTYPE_INVALID))
		return false;

	return true;





















































}







// Returns true if the target is within twice the AI's bounding radius. For a visible character, twice the
// target's radius is added to that range.
bool TAIActionApproachEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x10676370
{

	float fRange = pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f;



	if (pAI->GetBrain()->Get_TargetVisibleFromEye())
	{
		ICharacter* pTarget = TAITools::FastCharacterCast(pAI->GetBrain()->Get_TargetObject());
		if (pTarget)
			fRange += pTarget->GetPrimaryBoundRadius() * 2.0f;
	}

	if (pAI->GetBrain()->Get_DistanceToEnemy() > fRange)
	{
		return false;
	}

	return true;
}







// Keeps the approach going until the target is lost or not seen for a while, the movement fails, or the target
// is within melee range and can be walked to.
bool TAIActionApproachEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676440
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}

	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Failed)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}



	if (TargetInMeleeRange(pAI) && pAI->GetBrain()->Get_TargetIsWalkable())
	{
		return false;
	}



	return true;
}








// Returns true once the AI has arrived at its target.
bool TAIActionApproachEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676510
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;






}








// Announces that this AI is no longer stalking anyone.
void TAIActionApproachEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10676550
{
	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);

}
// Shows only the standard action text: its name and how long it has been running.
void TAIActionApproachEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10676580
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10676730 ??_ETAIActionApproachEnemy@@UAEPAXI@Z
// FUNCTION: SHH 0x106766e0 ?FailActionProbability@TAIActionBase@@UAEXPAUTAI@@@Z
// FUNCTION: SHH 0x106766f0 ?SetDynPlanWSPreconditions@TAIActionBase@@UAEXPAUTAI@@AAUTAIWorldState@@@Z
// FUNCTION: SHH 0x10676720 ?ApplyContextEffect@TAIActionBase@@UAEXPAUTAI@@PAUTAIWorldState@@1@Z
