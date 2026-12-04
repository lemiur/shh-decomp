#include "SHV_AIGoalFollow.h"
#include "../../SrcCore/GCore/AIWorldState.h"

































TAIGoalFollow::TAIGoalFollow() // FUNCTION: SHH 0x10e04a50
	: m_hFollowPartner(0), m_fFollowDistOuter(160.0f), m_fFollowDistInner(120.0f),
	  m_fFollowDistOuter_NoSight(120.0f), m_fFollowDistInner_NoSight(90.0f), m_fCurrentFollowDistInner(m_fFollowDistInner)
{
}
void TAIGoalFollow::InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord) // FUNCTION: SHH 0x10e04ad0
{
	Parent::InitGoal(pAI, eGoalType, pRecord);

	NotifyDatabaseRefreshed();
}

void TAIGoalFollow::NotifyDatabaseRefreshed() // STUB: SHH 0x10e04b00
{
	Parent::NotifyDatabaseRefreshed();

	// Custom distance fields require TXMLCustomFieldContainer and TMap.

















}









void TAIGoalFollow::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04ee0
{
	worldState.SetWSProp(WSK_AtObjectPos, 0, WST_HObject, m_hFollowPartner);
}










void TAIGoalFollow::CalculateGoalRelevance() // STUB: SHH 0x10e04f10
{


	// Evaluate follow distance using the AI movement plane and working memory.


































































}









void TAIGoalFollow::ActivateGoal() // STUB: SHH 0x10e05370
{
	Parent::ActivateGoal();


	// Set the inner tolerance and heading tolerance through TAIMovement.
}









void TAIGoalFollow::DeactivateGoal() // FUNCTION: SHH 0x10e053d0
{
	Parent::DeactivateGoal();
}


bool TAIGoalFollow::ReplanRequired() // STUB: SHH 0x10e053f0
{





	// Replan while the follow partner still has an AI controller.





	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e056b0 ??_ETAIGoalFollow@@UAEPAXI@Z
