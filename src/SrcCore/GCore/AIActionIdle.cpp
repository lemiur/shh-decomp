#include "AIActionIdle.h"
#include "AI.h"
































// Creates the idle action; its effect is set in InitAction().
TAIActionIdle::TAIActionIdle() // FUNCTION: SHH 0x1067c990
{

}
// Nothing to release beyond the members.
TAIActionIdle::~TAIActionIdle() // FUNCTION: SHH 0x1067c9b0
{

}








// Offers this action to the planner as the way to idle. It has no preconditions there.
void TAIActionIdle::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067c9d0
{
	Parent::InitAction(pActionRecord);















	m_worldStateEffects.SetWSProp(WSK_Idling, 0, WST_Int, 1);

}









// Only does the standard start of an action; the character's script supplies the idle behavior.
void TAIActionIdle::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ca00
{
	Parent::ActivateAction(pAI, worldState);
}








// Adds no conditions of its own, so only the character's script can prevent idling.
bool TAIActionIdle::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067ca20
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;





}







// Offers an "AMB" dialog line at every update. As soon as the AI has a character as its target, it asks for a
// new action to be chosen.
bool TAIActionIdle::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x1067ca50
{
	Parent::UpdateAction(pAI, fElapsed);
	TAITools::OfferDialog(pAI, "AMB");
	if (pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		pAI->GetBrain()->Set_SelectAction(true);

	return true;


}

// Adds nothing to the standard debug text of name and running time.
void TAIActionIdle::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067cab0
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067cb20 ??_GTAIActionIdle@@UAEPAXI@Z
