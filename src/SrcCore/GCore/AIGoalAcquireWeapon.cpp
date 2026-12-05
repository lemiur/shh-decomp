#include "AIGoalAcquireWeapon.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#undef GetObject
#include "AIWorkingMemory.h"

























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

bool TAIGoalAcquireWeapon::ReplanRequired() // FUNCTION: SHH 0x10684180
{


	if (m_hWeaponToPickup && IsWeaponOwned(m_hWeaponToPickup))


	{
		return true;
	}


	return false;
}

void TAIGoalAcquireWeapon::ActivateGoal() // FUNCTION: SHH 0x106841b0
{
	Parent::ActivateGoal();


	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);

	m_pAI->GetBrain()->Set_DestDistanceThreshold(24.0f);
	ClaimWeapon(m_hWeaponToPickup);
}
void TAIGoalAcquireWeapon::DeactivateGoal() // FUNCTION: SHH 0x10684210
{
	Parent::DeactivateGoal();


	m_pTask = 0;
	m_bScripted = false;

	ReleaseWeapon(m_hWeaponToPickup);
}

void TAIGoalAcquireWeapon::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10684250
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_ObjectUsed, subjectID, WST_HObject, m_hWeaponToPickup);
}
bool TAIGoalAcquireWeapon::IsWSSatisfied(TAIWorldState& worldState) // STUB: SHH 0x10684290
{


	// Recover the world-state satisfaction checks.

	return false;




}

void TAIGoalAcquireWeapon::UpdateTaskStatus() // FUNCTION: SHH 0x10684320
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{

		ClearTasks(true);
	}
}

void TAIGoalAcquireWeapon::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684360
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);

}


void TAIGoalAcquireWeapon::ClearTasks(bool bForceClear) // FUNCTION: SHH 0x10684390
{
	if (bForceClear || !m_bScripted)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_PickupWeapon, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	}
}



int CompareWeaponConfidence(TAIWMFact* const* ppFact1, TAIWMFact* const* ppFact2) // STUB: SHH 0x10684450
{
	if (!ppFact1 || !ppFact2)
	{
		return 0;
	}

	float fConf1 = (*ppFact1)->GetConfidence(TAIWMFact::FACTMASK_Position);
	float fConf2 = (*ppFact2)->GetConfidence(TAIWMFact::FACTMASK_Position);

	if (fConf1 > fConf2)
	{
		return -1;
	}

	return 1;
}

TAIWMFact* TAIGoalAcquireWeapon::FindBetterWeapon() // STUB: SHH 0x106844b0
{




	// Recover the retail control flow and call sites.



	return 0;
































































































}

void TAIGoalAcquireWeapon::ClaimWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x106846f0
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = TAITools::GetAIObjectID(m_pAI);
}

void TAIGoalAcquireWeapon::ReleaseWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x10684730
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = 0;
}

bool TAIGoalAcquireWeapon::IsWeaponOwned(unsigned int hWeapon) // STUB: SHH 0x10684770
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return false;
	}


	if (pWeapon->GetOwnerID() && pWeapon->GetOwnerID() != TAITools::GetAIObjectID(m_pAI))
	{
		return true;
	}



	if (pWeapon->m_ClaimedID && pWeapon->m_ClaimedID != TAITools::GetAIObjectID(m_pAI) && !TAITools::ObjectIsDead(pWeapon->m_ClaimedID))
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10684ab0 ??_ETAIGoalAcquireWeapon@@UAEPAXI@Z

// FUNCTION: SHH 0x10684a90 ?GetNextRecalcTime@TAIGoalBase@@UAEMXZ
