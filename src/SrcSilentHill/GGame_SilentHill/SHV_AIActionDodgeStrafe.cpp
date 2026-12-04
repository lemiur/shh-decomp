#include "SHV_AIActionDodgeStrafe.h"
#include "AI.h"
























TAIActionDodgeStrafe::TAIActionDodgeStrafe() // FUNCTION: SHH 0x10e00b80
{

}

TAIActionDodgeStrafe::~TAIActionDodgeStrafe() // FUNCTION: SHH 0x10e00ba0
{

}

void TAIActionDodgeStrafe::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e00bc0
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Bool, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Bool, 1);
	m_worldStateEffects.SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 0);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);
	m_worldStateEffects.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, WSE_FriendlyInWay);










}

bool TAIActionDodgeStrafe::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e00c40
{
	// Pending the planner context and action prerequisites.
	return false;

















































}

void TAIActionDodgeStrafe::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e00e10
{
	// Pending the action-specific state and navigation setup.





























}

bool TAIActionDodgeStrafe::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e00f00
{
	if (StateFailed(pAI, STATE_Goto) || StateComplete(pAI, STATE_Goto))
	{
		pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, pAI->GetHOBJECT(), WST_Bool, 0);
		return true;
	}
	return false;



}

bool TAIActionDodgeStrafe::ValidateAction(TAI* pAI) // STUB: SHH 0x10e00f70
{
	// Pending the action's state transition and status checks.
	return false;
















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01180 ??_ETAIActionDodgeStrafe@@UAEPAXI@Z
