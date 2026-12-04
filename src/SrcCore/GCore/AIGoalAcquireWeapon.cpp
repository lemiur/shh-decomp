#include "AIGoalAcquireWeapon.h"
#include "AIWorldState.h"
#include "AITools.h"






























TAIGoalAcquireWeapon::TAIGoalAcquireWeapon() : m_pTask(0), m_bScripted(false) // FUNCTION: SHH 0x10683e70
{

}

TAIGoalAcquireWeapon::~TAIGoalAcquireWeapon() // FUNCTION: SHH 0x10683ee0
{

}

void TAIGoalAcquireWeapon::CalculateGoalRelevance() // STUB: SHH 0x10683f40
{



	// Recover the relevance checks and thresholds.

































}

bool TAIGoalAcquireWeapon::ReplanRequired() // STUB: SHH 0x10684180
{


	// Recover the retail control flow and call sites.

	return false;






}

void TAIGoalAcquireWeapon::ActivateGoal() // STUB: SHH 0x106841b0
{
	// Recover the activation and state-machine calls.





}

void TAIGoalAcquireWeapon::DeactivateGoal() // STUB: SHH 0x10684210
{
	// Recover the activation and state-machine calls.






}

void TAIGoalAcquireWeapon::SetWSSatisfaction(TAIWorldState& worldState) // STUB: SHH 0x10684250 // Resolve the retail stack layout for the AI object ID lookup.
{
	TAI* pAI = m_pAI;
	int nObjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_ObjectUsed, nObjectID, WST_HObject, m_hWeaponToPickup);
}
bool TAIGoalAcquireWeapon::IsWSSatisfied(TAIWorldState& worldState) // STUB: SHH 0x10684290
{


	// Recover the world-state satisfaction checks.

	return false;




}

void TAIGoalAcquireWeapon::UpdateTaskStatus() // STUB: SHH 0x10684320
{
	// Recover the update calls and state transitions.




}

void TAIGoalAcquireWeapon::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684360
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);

}


void TAIGoalAcquireWeapon::ClearTasks(bool bForceClear) // STUB: SHH 0x10684390
{
	// Recover the retail control flow and call sites.






}



int CompareWeaponConfidence(TAIWMFact* const* ppFact1, TAIWMFact* const* ppFact2) // STUB: SHH 0x10684450
{
	// Recover the retail control flow and call sites.












	return 0;
}

TAIWMFact* TAIGoalAcquireWeapon::FindBetterWeapon() // STUB: SHH 0x106844b0
{




	// Recover the retail control flow and call sites.



	return 0;
































































































}

void TAIGoalAcquireWeapon::ClaimWeapon(unsigned int hWeapon) // STUB: SHH 0x106846f0
{
	// Recover the retail control flow and call sites.






}

void TAIGoalAcquireWeapon::ReleaseWeapon(unsigned int hWeapon) // STUB: SHH 0x10684730
{
	// Recover the retail control flow and call sites.






}

bool TAIGoalAcquireWeapon::IsWeaponOwned(unsigned int hWeapon) // STUB: SHH 0x10684770
{
	// Recover the retail control flow and call sites.
	return false;


















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10684ab0 ??_ETAIGoalAcquireWeapon@@UAEPAXI@Z

// FUNCTION: SHH 0x10684a90 ?GetNextRecalcTime@TAIGoalBase@@UAEMXZ
