#include "SHV_AIActionEvadeBackpedal.h"



























void TAIActionEvadeBackpedal::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e011c0
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);



}









bool TAIActionEvadeBackpedal::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10e011f0
{
	// Pending the planner context and action prerequisites.
	return false;






















































}









void TAIActionEvadeBackpedal::ActivateAction(TAI* pAI, TAIWorldState& worldState) // STUB: SHH 0x10e01360
{
	// Pending the action-specific state and navigation setup.
































}









void TAIActionEvadeBackpedal::DeactivateAction(TAI* pAI) // STUB: SHH 0x10e01490
{
	// Pending the state cleanup and movement controls.



}









bool TAIActionEvadeBackpedal::ValidateAction(TAI* pAI) // STUB: SHH 0x10e014e0
{
	// Pending the action's state transition and status checks.
	return false;






















}

bool TAIActionEvadeBackpedal::UpdateAction(TAI* pAI, float fElapsed) // STUB: SHH 0x10e01540
{
	// Pending the movement update and cancellation conditions.
	return false;















}










bool TAIActionEvadeBackpedal::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e015e0
{
	return false;



}









void TAIActionEvadeBackpedal::GetBackpedalPosition(TAI* pAI, TVector& vBehindPos) // STUB: SHH 0x10e015f0
{
	// Pending the backpedal vector and navigation queries.



}










void TAIActionEvadeBackpedal::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x10e01730
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}











TAIWMFact* TAIActionEvadeBackpedal::GetValidDangerFact(TAI* pAI) // STUB: SHH 0x10e01760
{
	// Pending the danger memory fact search.
	return 0;

















}
