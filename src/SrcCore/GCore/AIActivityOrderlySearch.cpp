#include "AIActivityOrderlySearch.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdDynArray.hpp"






































bool TAIActivityOrderlySearch::InitializeSquad() // FUNCTION: SHH 0x106e0740
{
	if (!Parent::InitializeSquad())
		return false;

	m_hSearchTarget = 0;
	m_pPointAI = 0;
	m_bWaitingForRegroup = false;
	m_pNullTask = 0;
	m_vSearchDest.Zero();
	return false;



}











bool TAIActivityOrderlySearch::FindActivityParticipants() // STUB: SHH 0x106e07d0 // Needs the orderly search candidate selection pass.
{
	// Needs the orderly search candidate selection pass.
	return false;







































































































}









bool TAIActivityOrderlySearch::Activate() // FUNCTION: SHH 0x106e0d40
{
	if (!Parent::Activate())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	m_eStatus = ACTIVITYSTATUS_Ready;
	return true;











}









void TAIActivityOrderlySearch::Deactivate() // STUB: SHH 0x106e0d80 // Needs the search task transitions, dispatch, or participant cleanup.
{












}









bool TAIActivityOrderlySearch::Update() // STUB: SHH 0x106e0e40 // Needs the search and regroup state transitions.
{
	// Needs the search and regroup state transitions.
	return false;












































































}










unsigned int TAIActivityOrderlySearch::ClearCompleted() // STUB: SHH 0x106e1030 // Needs the completed search task filters.
{
	// Needs the completed search task filters.
	return 0;











}









unsigned int TAIActivityOrderlySearch::SendRegroupOrders() // STUB: SHH 0x106e1100 // Needs regroup task dispatch.
{
	// Needs regroup task dispatch.
	return 0;

























}









unsigned int TAIActivityOrderlySearch::SendSearchOrders() // STUB: SHH 0x106e12a0 // Needs search task dispatch.
{
	// Needs search task dispatch.
	return 0;























}










bool TAIActivityOrderlySearch::AllCharactersReachedPoint() // STUB: SHH 0x106e1430 // Needs the participant arrival checks.
{
	// Needs the participant arrival checks.
	return false;

























}










void TAIActivityOrderlySearch::IgnoreMember(TAI* pAI) // STUB: SHH 0x106e15d0 // Needs the search task transitions, dispatch, or participant cleanup.
{




















}










bool TAIActivityOrderlySearch::ValidParticipantsRemain() // STUB: SHH 0x106e1680 // Needs the search completion and participant checks.
{
	// Needs the search completion and participant checks.
	return false;












}









void TAIActivityOrderlySearch::SetScriptedTarget(unsigned int hTarget) // STUB: SHH 0x106e1730 // Needs the search task transitions, dispatch, or participant cleanup.
{






}









void TAIActivityOrderlySearch::ClearScriptedTarget() // FUNCTION: SHH 0x106e17a0
{
	SetScriptedTarget(0);
}









void TAIActivityOrderlySearch::SetAllMembersAlert() // STUB: SHH 0x106e17c0 // Needs the search task transitions, dispatch, or participant cleanup.
{
	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
			pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}
}









void TAIActivityOrderlySearch::ClearSearchTasks(TAI* pAI) // STUB: SHH 0x106e1830 // Needs the search task transitions, dispatch, or participant cleanup.
{





}
