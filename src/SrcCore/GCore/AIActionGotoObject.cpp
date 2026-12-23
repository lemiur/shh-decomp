#include "AIActionGotoObject.h"
#include "AI.h"
#include "AIStateGoto.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AIGoalAcquireWeapon.h"




















// Creates the action that walks to an object; its effect is set in InitAction().
TAIActionGotoObject::TAIActionGotoObject() // FUNCTION: SHH 0x1067c530
{

}
// Nothing to release beyond the members.
TAIActionGotoObject::~TAIActionGotoObject() // FUNCTION: SHH 0x1067c550
{

}








// Offers this action to the planner as the way to get to whichever object the goal asks for.
void TAIActionGotoObject::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067c570
{
	Parent::InitAction(pActionRecord);











	m_worldStateEffects.SetWSProp(WSK_AtObjectPos, 0, WST_Variable, WSK_AtObjectPos);

}







// Allows the action if the goal names an existing object that the AI can reach by a safe path, and that lies
// inside any containment region.
bool TAIActionGotoObject::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067c5a0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	unsigned int hObject = GetWorldStateObject(worldStateGoal);
	if (hObject)
	{
		TVector vObjectPos;



		if (!TAITools::GetObjectPosition(hObject, vObjectPos))
		{
			return false;
		}



		if (!TAITools::CanMoveTo(pAI, vObjectPos, 6.0f))
		{
			return false;
		}




		if (TAIMgr::GetPathFinder()->HasSafePath(pAI, vObjectPos))
		{
			return true;
		}
	}

	return false;
}








// Walks to the object that the plan names, and follows it if it moves.
void TAIActionGotoObject::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067c660
{

	unsigned int hObject = GetWorldStateObject(worldState);


	if (hObject)
	{
		pAI->SetState(STATE_Goto);

		TAIStateGoto* pGoto = static_cast<TAIStateGoto*>(pAI->GetActiveState(STATE_Goto));
		if (pGoto)
		{
			pGoto->SetDestObject(hObject, TVector::ZERO);
			pAI->GetBrain()->Set_DestIsDynamic(true);
		}
	}
	Parent::ActivateAction(pAI, worldState);
}








// Ends the action and stops treating the destination as a moving one.
void TAIActionGotoObject::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x1067c6e0
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_DestIsDynamic(false);
}








// Stops the action if the movement fails.
bool TAIActionGotoObject::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x1067c710
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}



	if (StateFailed(pAI, STATE_Goto))
	{
		return false;
	}


	return true;
}








// Returns true once the AI has arrived or is no longer moving there.
bool TAIActionGotoObject::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x1067c750
{
	if (StateComplete(pAI, STATE_Goto))
		return true;
	return false;



}








// Also shows the number of the weapon that the AI is walking to, if its goal is to get a weapon.
void TAIActionGotoObject::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067c780
{
	Parent::DebugText(debugText, pAI);

	TAIGoalBase* pGoal = pAI->GetBrain()->Get_CurrentGoal();
	if (pGoal && pGoal->GetGoalType() == GOALTYPE_AcquireWeapon)
	{
		TAIGoalAcquireWeapon* pAcquireGoal = static_cast<TAIGoalAcquireWeapon*>(pGoal);
		debugText.Add(TString("Approaching object %d", pAcquireGoal->GetWeapon()));
	}
}








// Returns the handle of the object that the goal wants the AI to be at, or 0 if it names none.
unsigned int TAIActionGotoObject::GetWorldStateObject(TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x1067c840
{
	TAIWorldStateProperty* pProp = worldStateGoal.GetWSProp(WSK_AtObjectPos);
	if (pProp && pProp->m_hWSValue)
	{
		return pProp->m_hWSValue;
	}

	return 0;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1067c950 ??_ETAIActionGotoObject@@UAEPAXI@Z
