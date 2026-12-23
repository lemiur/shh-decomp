// include: c:\slayer\PC
#include "AIActionStalkEnemy.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "AIStateBase.h"
#include "AIStateStalk.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AITriggers.h"
#include "AIEvents.h"
#include "ICharacter.h"
#include "GObjects/GO.h"
#include <math.h>






















// Creates the action that circles the enemy; its precondition is set in InitAction().
TAIActionStalkEnemy::TAIActionStalkEnemy() // FUNCTION: SHH 0x10680200
{

}
// Nothing to release beyond the members.
TAIActionStalkEnemy::~TAIActionStalkEnemy() // FUNCTION: SHH 0x10680220
{

}








// Requires a target that is still alive. It declares no effects, so the planner never finds it as a way to
// reach a goal.
void TAIActionStalkEnemy::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10680240
{

	Parent::InitAction(pActionRecord);





	m_worldStatePreconditions.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);







}








// Circles the target and announces it as the one this AI is stalking. The distance comes from the AI's attack
// zone if it may attack in melee, otherwise from its waiting zone.
void TAIActionStalkEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10680270
{


	pAI->UpdateStalkTarget(pAI->GetBrain()->Get_TargetObject());



	pAI->SetState(STATE_Stalk);
	TAIStateStalk* pStalk = static_cast<TAIStateStalk*>(pAI->GetActiveState(STATE_Stalk));

	if (pStalk)
	{
		if (pAI->GetBrain()->Get_CanAttackMelee())
		{
			pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerAttackZoneRadius());
			pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterAttackZoneRadius());
		}
		else
		{
			pStalk->SetInnerRadius(pAI->GetAttributes()->Get_InnerWaitRadius());
			pStalk->SetOuterRadius(pAI->GetAttributes()->Get_OuterWaitRadius());
		}

		pStalk->SetApproachAggression(1.0f);
	}

	Parent::ActivateAction(pAI, worldState);

}






// Allows stalking if the AI has seen the target recently, is within its outer waiting distance and may move to
// the target. If the target cannot be walked to directly, a path must exist; otherwise an event reports that
// the enemy cannot be reached. Never allowed in a cutscene that forbids combat.
bool TAIActionStalkEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x106803a0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!TAITools::CanAttackMelee(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetType())
	{
		return false;
	}



	if (!TargetInMeleeRange(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}



	if (!TAITools::CanMoveToTarget(pAI))
	{
		return false;
	}




	TVector vEnemyPos;
	if (TAITools::GetObjectPosition(pAI->GetBrain()->Get_TargetObject(), vEnemyPos))
	{
		if (!pAI->GetBrain()->Get_TargetIsWalkable())
		{
			if (!TAIMgr::GetPathFinder()->HasPath(pAI, vEnemyPos, PATHTYPE_INVALID))
			{
				pAI->GetEvents()->HandleEvent(AIEVENT_CantPathToEnemy, 0);
				return false;
			}
		}
	}


	return true;

}









// Keeps the AI stalking while it has seen the target recently and is within its outer waiting distance.
bool TAIActionStalkEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10680580
{

	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		return false;
	}

	if (!TargetInMeleeRange(pAI))
	{
		return false;
	}




	return true;

}








// Returns true once the stalk state reports that it is complete.
bool TAIActionStalkEnemy::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10680600
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Stalk);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;







}








// Leaves the stalk state and announces that this AI is no longer stalking anyone.
void TAIActionStalkEnemy::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10680640
{

	Parent::DeactivateAction(pAI);

	if (!pAI)
	{
		return;
	}

	pAI->UpdateStalkTarget(0);
	pAI->ClearState(STATE_Stalk);
}
// Also shows the side of the target this AI has claimed and its angle off the target's line of sight.
void TAIActionStalkEnemy::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10680680
{
	Parent::DebugText(debugText, pAI);

	ICharacter* pEnemy = (ICharacter*)TAITools::GetObject(pAI->GetBrain()->Get_TargetObject());

	TVector vMyPos(pAI->m_pCharacter->Mtx_GetWorld().rl);
	TVector vDest(pAI->GetBrain()->Get_TargetPosition());

	if (pEnemy)
	{
		vDest = pEnemy->Mtx_GetWorld().rl;

		TVector vTargetLook = TGO::GetEyeDirection(pEnemy);
		TVector vTargetToUs = TVector(vMyPos.x - vDest.x, vMyPos.y - vDest.y, vMyPos.z - vDest.z).Normal();
		float fCosA = vTargetLook ^ vTargetToUs;
		float fAngle = (float)(acos(MClamp(fCosA, -1.0f, 1.0f)) * 57.29578f);

		float sign = vTargetLook.x * vTargetToUs.z - vTargetLook.z * vTargetToUs.x;
		if (fAngle != 0.0 && sign < 0.0)
			fAngle = -fAngle;

		debugText.Add(TString("Angle= %.2f", fAngle));

		debugText.Add(TString("Quadrant= %s", TAITools::QuadrantTypeFromEnum(TAITools::GetOccupiedQuadrant(TAITools::GetAIObjectID(pAI), pAI->GetBrain()->Get_TargetObject()))));
	}
}
// Returns true if the target is within the AI's outer waiting distance, which is not the melee range itself.
bool TAIActionStalkEnemy::TargetInMeleeRange(TAI* pAI) // FUNCTION: SHH 0x10680ab0
{


	if (pAI->GetBrain()->Get_DistanceToEnemy() > pAI->GetAttributes()->Get_OuterWaitRadius())
	{
		return false;
	}

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10680d50 ??_ETAIActionStalkEnemy@@UAEPAXI@Z
