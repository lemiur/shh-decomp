#include "AIActionIdle.h"
#include "GObjects/AI.h"

































TAIActionIdle::TAIActionIdle() // FUNCTION: SHH 0x1067c990
{

}

TAIActionIdle::~TAIActionIdle() // FUNCTION: SHH 0x1067c9b0
{

}









void TAIActionIdle::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x1067c9d0
{
	Parent::InitAction(pActionRecord);















	m_worldStateEffects.SetWSProp(WSK_Idling, 0, WST_Int, 1);

}










void TAIActionIdle::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x1067ca00
{
	Parent::ActivateAction(pAI, worldState);
}









bool TAIActionIdle::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x1067ca20
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;
	return true;





}









bool TAIActionIdle::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x1067ca50
{
	Parent::UpdateAction(pAI, fElapsed);
	TAITools::OfferDialog(pAI, "AMB");
	if (pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		pAI->GetBrain()->Set_SelectAction(true);

	return true;


}


void TAIActionIdle::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x1067cab0
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1067cb20 ??_GTAIActionIdle@@UAEPAXI@Z
