#include "SHV_AIActionNeedlerCeilingJump.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"























TAIActionNeedlerCeilingJump::TAIActionNeedlerCeilingJump() // FUNCTION: SHH 0x10e02710
{

}

TAIActionNeedlerCeilingJump::~TAIActionNeedlerCeilingJump() // FUNCTION: SHH 0x10e02730
{

}









void TAIActionNeedlerCeilingJump::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02750
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), 0, WST_Bool, 1);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);










}









bool TAIActionNeedlerCeilingJump::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02790
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;





}









void TAIActionNeedlerCeilingJump::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10e027c0
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);
}









bool TAIActionNeedlerCeilingJump::IsActionComplete(TAI* pAI) // STUB: SHH 0x10e027f0
{
	// Pending the action's state transition and status checks.
	return false;





}









bool TAIActionNeedlerCeilingJump::ValidateAction(TAI* pAI) // STUB: SHH 0x10e02830
{
	// Pending the action's state transition and status checks.
	return false;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e028c0 ??_ETAIActionNeedlerCeilingJump@@UAEPAXI@Z
