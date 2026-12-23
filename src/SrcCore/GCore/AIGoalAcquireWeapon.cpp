// include: c:\slayer\PC
#include "AIGoalAcquireWeapon.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#undef GetObject
#include "AIWorkingMemory.h"
#include "AIWeaponTools.h"
#include "ICharacter.h"
#include "GObjects/CharacterInventory.h"
#include "AIDatabase.h"
#include "AIAttributes.h"
#include "AITriggers.h"
#include "AIEvents.h"















// Starts without a weapon to pick up.
TAIGoalAcquireWeapon::TAIGoalAcquireWeapon() : m_pTask(0), m_bScripted(false) // FUNCTION: SHH 0x10683e70
{

}
// Nothing to release beyond the members.
TAIGoalAcquireWeapon::~TAIGoalAcquireWeapon() // FUNCTION: SHH 0x10683ee0
{

}
// Relevant with a pickup order or a better weapon in reach, but not at a hint if the AI owns a ranged weapon.
void TAIGoalAcquireWeapon::CalculateGoalRelevance() // FUNCTION: SHH 0x10683f40
{



	if (m_pAI->GetCurrentHint(false) && TAIWeaponTools::HasRangedWeapon(m_pAI, false))
	{
		ClearGoalRelevance();
		return;
	}



	TAIWMFact taskQuery;
	taskQuery.SetFactType(FACT_Task, 1.0f);
	taskQuery.SetTaskType(TASK_PickupWeapon, 1.0f);
	TAIWMFact* pTask = m_pAI->GetWorkingMemory()->FindWMFact(taskQuery);
	if (pTask)
	{

		m_pTask = pTask;
		m_hWeaponToPickup = pTask->GetTargetObject();
		m_bScripted = (pTask->GetFactFlags() & FLAG_Scripted) > 0;
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}



	TAIWMFact* pWeaponFact = FindBetterWeapon();
	if (pWeaponFact)
	{
		m_pTask = 0;
		m_hWeaponToPickup = pWeaponFact->GetTargetObject();
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_pGoalRecord->eGoalType);
		return;
	}

	ClearGoalRelevance();
}
// Asks for a new plan once somebody else owns or has claimed the weapon.
bool TAIGoalAcquireWeapon::ReplanRequired() // FUNCTION: SHH 0x10684180
{


	if (m_hWeaponToPickup && IsWeaponOwned(m_hWeaponToPickup))


	{
		return true;
	}


	return false;
}
// Makes the AI run to within 24 units of the weapon and claims it, so that other AIs leave it alone.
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
// The goal is reached when the AI has used the weapon object, that is, picked it up.
void TAIGoalAcquireWeapon::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10684250
{
	TAI* pAI = m_pAI;
	unsigned int subjectID = TAITools::GetAIObjectID(pAI);
	worldState.SetWSProp(WSK_ObjectUsed, subjectID, WST_HObject, m_hWeaponToPickup);
}
bool TAIGoalAcquireWeapon::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x10684290
{
	if (TAIWeaponTools::HasWeaponOfSameType(m_pAI, m_hWeaponToPickup))
	{
		m_pAI->GetEvents()->HandleEvent(AIEVENT_WeaponAcquired, 0);
		return true;
	}

	return false;
}
// Drops the pickup order, even a scripted one, once the AI has a weapon of that kind.
void TAIGoalAcquireWeapon::UpdateTaskStatus() // FUNCTION: SHH 0x10684320
{
	if (IsWSSatisfied(*m_pAI->GetWorldState()))
	{

		ClearTasks(true);
	}
}
// Gives up on the weapon if no plan leads to it, and drops the pickup order.
void TAIGoalAcquireWeapon::HandleBuildPlanFailure() // FUNCTION: SHH 0x10684360
{
	m_fGoalRelevance = 0.0f;
	ClearTasks(true);

}

// Makes the AI forget its orders to pick up a weapon. A scripted order is only dropped if bForceClear is set.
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

static TAI* __pAI = 0;
// Sort order for known weapons: the ones whose position the AI is most sure of come first.
int CompareWeaponConfidence(TAIWMFact* const* ppFact1, TAIWMFact* const* ppFact2) // FUNCTION: SHH 0x10684450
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
// Returns what the AI knows about the best free weapon it can reach, if that beats the held one, or NULL.
TAIWMFact* TAIGoalAcquireWeapon::FindBetterWeapon() // FUNCTION: SHH 0x106844b0
{




	TAIWMFact* pFact = 0;
	TAIWMFact* pBestFact = 0;


	float fBestRank = TAIWeaponTools::GetCurrentWeaponRank(m_pAI);
	m_dWeaponFactList.Reserve(8);


	m_dWeaponFactList.Clear();

	const TArray<TAIWMFact*>& dFacts = m_pAI->GetWorkingMemory()->GetFactList();

	for (unsigned int i = 0; i < dFacts.Length(); i++)
	{


		pFact = dFacts.At(i);




		if (pFact->GetFactType() == FACT_Knowledge && pFact->GetKnowledgeType() == KNOWLEDGE_WeaponItem)
		{

































			if (IsWeaponOwned(pFact->GetTargetObject()))
			{


				continue;
			}






			if (!TAITools::CanMoveTo(m_pAI, pFact->GetPos(), 6.0f))
			{


				continue;
			}
			m_dWeaponFactList.Add(pFact);
		}
	}

	if (m_dWeaponFactList.Length() == 0)
		return 0;
	__pAI = m_pAI;
	m_dWeaponFactList.Sort(CompareWeaponConfidence);
	for (unsigned int j = 0; j < m_dWeaponFactList.Length(); j++)
	{
		pFact = m_dWeaponFactList.At(j);
		float fRank = TAIWeaponTools::GetWeaponRank(m_pAI, pFact->GetTargetObject());
		if (fRank > fBestRank)
		{
			pBestFact = pFact;
			fBestRank = fRank;
		}
	}
	if (pBestFact)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pAI->m_pCharacter->Inventory()->HeldItem());
		if (!pWeapon || TAIWeaponTools::CompareWeapons(m_pAI, pWeapon->GetID(), pBestFact->GetTargetObject()) > 0)
		{
			return pBestFact;
		}
	}
	return 0;
}
// Marks the weapon as claimed by this AI. IsWeaponOwned() then returns true for other AIs.
void TAIGoalAcquireWeapon::ClaimWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x106846f0
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = TAITools::GetAIObjectID(m_pAI);
}
// Removes the claim on the weapon, whoever made it.
void TAIGoalAcquireWeapon::ReleaseWeapon(unsigned int hWeapon) // FUNCTION: SHH 0x10684730
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (!pWeapon)
	{
		return;
	}

	pWeapon->m_ClaimedID = 0;
}
// Returns true if somebody else owns the weapon, or if another AI that is still alive has claimed it.
bool TAIGoalAcquireWeapon::IsWeaponOwned(unsigned int hWeapon) // FUNCTION: SHH 0x10684770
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
