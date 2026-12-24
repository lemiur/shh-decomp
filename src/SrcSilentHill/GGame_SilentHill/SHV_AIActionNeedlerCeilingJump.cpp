#include "SHV_AIActionNeedlerCeilingJump.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIStateBase.h"
#include "SHV_CharClassNames.h"




















// Sets nothing up beyond the base action. InitAction() adds the retreat condition and the effect.
TAIActionNeedlerCeilingJump::TAIActionNeedlerCeilingJump() // FUNCTION: SHH 0x10e02710
{

}
// Has nothing to release beyond the base action.
TAIActionNeedlerCeilingJump::~TAIActionNeedlerCeilingJump() // FUNCTION: SHH 0x10e02730
{

}







// Declares that the Needler must be at its retreat position, and that the jump to the ceiling removes the
// disturbance.
void TAIActionNeedlerCeilingJump::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e02750
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), 0, WST_Bool, 1);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);










}








// Adds no conditions of its own: the character's script alone decides whether the jump is possible.
bool TAIActionNeedlerCeilingJump::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e02790
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;





}







// Ends all running states and starts the sequence state, which plays queued animations. The jump animation is
// not queued here.
void TAIActionNeedlerCeilingJump::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10e027c0
{
	Parent::ActivateAction(pAI, worldStateGoal);
	pAI->SetState(STATE_Sequence);
}








// Returns true once the jump sequence has finished. Returns false if no sequence is active.
bool TAIActionNeedlerCeilingJump::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e027f0
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (pState && pState->GetStatus() == STATESTATUS_Complete)
		return true;
	return false;
}











// Returns false once the jump sequence has failed or is no longer active.
bool TAIActionNeedlerCeilingJump::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02830
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Sequence);
	if (!pState || pState->GetStatus() == STATESTATUS_Failed)
		return false;
	return true;
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x10e028c0 ??_ETAIActionNeedlerCeilingJump@@UAEPAXI@Z
