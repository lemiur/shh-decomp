#include "AIGoalSearchForLostTarget.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"


































TAIGoalSearchForLostTarget::TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a2a0
{

}

TAIGoalSearchForLostTarget::~TAIGoalSearchForLostTarget() // FUNCTION: SHH 0x1068a300
{

}









void TAIGoalSearchForLostTarget::CalculateGoalRelevance() // STUB: SHH 0x1068a360
{



	// Recover the relevance checks and thresholds.















































}









void TAIGoalSearchForLostTarget::ActivateGoal() // FUNCTION: SHH 0x1068a6d0
{
	Parent::ActivateGoal();
}









void TAIGoalSearchForLostTarget::DeactivateGoal() // FUNCTION: SHH 0x1068a6f0
{
	Parent::DeactivateGoal();
}









IAIHint* TAIGoalSearchForLostTarget::FindBestSearchHint() // STUB: SHH 0x1068a710
{






	// Recover the retail control flow and call sites.
	return 0;
















































}









bool TAIGoalSearchForLostTarget::ReplanRequired() // FUNCTION: SHH 0x1068a930
{
	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068ab20 ??_GTAIGoalSearchForLostTarget@@UAEPAXI@Z
