#include "AIActivityCoverNow.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdDynArray.hpp"
#include "AIWorkingMemory.h"
#include "AISquad.h"
#include "AITools.h"
#include "AIWeaponTools.h"
#include "AIMgr.h"
#include "IAIHint.h"
#include "StdTimer.h"
#include "ICharacter.h"
#include "VariableOperationNames.h"































// Starts without targets. This activity sends squad members into cover, whether or not they are being shot at.
TAIActivityCoverNow::TAIActivityCoverNow() : m_hKillTarget(0), m_hSuppressTarget(0), m_bOnlyCoverIfShotAt(false) // FUNCTION: SHH 0x106dece0
{

}
// Nothing to release beyond the members.
TAIActivityCoverNow::~TAIActivityCoverNow() // FUNCTION: SHH 0x106ded60
{

}







// Collects the possible participants and forgets the old targets, but always returns false. The squad ignores
// the result.
bool TAIActivityCoverNow::InitializeSquad() // FUNCTION: SHH 0x106dedc0
{
	// The retail override always returns false.
	if (!Parent::InitializeSquad())
		return false;

	m_hSuppressTarget = 0;
	m_hKillTarget = 0;
	return false;


}






// Collects the squad members who should run for cover and know a place to go to. The squad must have seen an
// enemy recently. Members are left out if they are in valid cover or moving to it, busy with a scripted task or
// a melee, unable to shoot, or too aggressive and confident to hide. The enemy is also noted as the target of
// the whole squad.
bool TAIActivityCoverNow::FindActivityParticipants() // FUNCTION: SHH 0x106dee00
{
	m_dCoveringAI.Clear();
	bool bRecentlySaw = m_pSquad->SquadRecentlySawTarget(TARGET_Character, 0);
	if (!bRecentlySaw)
	{
		return false;
	}

	TAI* pAI = 0;
	bool bFound = false; // original dead store: never read
	for (unsigned int i = 0; i < (unsigned int)m_dPotentialParticipants.Length(); ++i)
	{
		pAI = m_dPotentialParticipants.At(i);
		if (!pAI)
			continue;

		if (TAITools::CharacterIsDead(pAI->m_pCharacter))
			continue;

		if (!pAI->GetBrain()->Get_TargetObject())
			continue;

		unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();

		if (!TAIWeaponTools::CanShoot(pAI))
			continue;

		if (!TAITools::AllowCover(pAI))
			continue;

		unsigned int hCurCover = GetCurrentCoverNode(pAI, false);
		if (hCurCover && IsCoverValid(pAI, hCurCover, hTarget))
			continue;

		if (pAI->GetBrain()->Get_StalkMode() != 0 && pAI->GetBrain()->Get_CanAttackMelee())
			continue;

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetFactFlags(1, 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact)
			continue;

		if (m_bOnlyCoverIfShotAt)
		{
			TAIWMFact factDisturbance;
			factDisturbance.SetFactType(FACT_Danger, 1.0f);
			if (!pAI->GetWorkingMemory()->FindWMFact(factDisturbance))
			{
				continue;
			}
		}








































		TTimerManager::PushTimer(__FILE__, __LINE__, "_FindValidFact");


		if (EnRouteToCover(pAI) || FindValidCoverFact(pAI, m_hKillTarget))
		{
			m_dCoveringAI.Add(pAI);
		}

		TTimerManager::PopTimer(__FILE__, __LINE__);


		m_hKillTarget = hTarget;
	}

	if (m_dCoveringAI.Length() == 0)
	{
		return false;
	}

	TAIWMFact factTargetQuery;
	factTargetQuery.SetFactType(FACT_Knowledge, 1.0f);
	factTargetQuery.SetKnowledgeType(KNOWLEDGE_SquadTarget, 1.0f);
	factTargetQuery.SetIndex(m_pSquad->GetSquadID(), 1.0f);

	TAIWMFact* pFact = TAIMgr::GetWorkingMemoryCentral()->FindWMFact(factTargetQuery);
	if (!pFact)
	{
		pFact = TAIMgr::GetWorkingMemoryCentral()->CreateWMFact(FACT_Knowledge);
	}
	if (pFact)
	{
		pFact->SetKnowledgeType(KNOWLEDGE_SquadTarget, 1.0f);
		pFact->SetIndex(m_pSquad->GetSquadID(), 1.0f);
		pFact->SetTargetObject(m_hKillTarget, 1.0f);
	}

	return m_dCoveringAI.Length() > 0;
}








// Starts the activity and offers the squad leader a "TCV" dialog line. Fails if nobody needs cover.
bool TAIActivityCoverNow::Activate() // FUNCTION: SHH 0x106df380
{
	if (!Parent::Activate())
	{
		return false;
	}




	if (!ValidParticipantsRemain())
	{
		return false;
	}








	TAI* pLeader = m_pSquad->GetSquadLeader();
	if (pLeader)
	{
		TAITools::OfferDialog(pLeader, "TCV");
	}





	m_eStatus = ACTIVITYSTATUS_Ready;
	return true;
}








// Ends the activity and forgets its targets.
void TAIActivityCoverNow::Deactivate() // FUNCTION: SHH 0x106df3f0
{
	Parent::Deactivate();
	m_hKillTarget = 0;
	m_hSuppressTarget = 0;

}







// Sends everyone into cover on the first update, then waits for them to arrive. Returns false, which ends the
// activity, when all have arrived or given up, when a place turns out not to be safe any more, or when a member
// gets a scripted task.
bool TAIActivityCoverNow::Update() // FUNCTION: SHH 0x106df420
{
	if (!Parent::Update())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	switch (m_eStatus)
	{
	case ACTIVITYSTATUS_Ready:
		{
			m_eStatus = ACTIVITYSTATUS_Advancing;
			unsigned int nOrders = SendCoverOrders();
			if (nOrders == 0)
			{
				m_eStatus = ACTIVITYSTATUS_Failed;
			}
		}
		break;

	case ACTIVITYSTATUS_Advancing:
		{
			if (!DestinationsStillValid())
			{
				m_eStatus = ACTIVITYSTATUS_Failed;
				return false;
			}





















			if (ClearCompleted() == 0)
			{
				AI_DEBUG_MSG(4, 0, "Activity", TString("Activity: CoverNow", "Suppression and covering complete."));
				m_eStatus = ACTIVITYSTATUS_Complete;
				return false;
			}
		}
		break;
	}

	return true;
}







// Claims a cover hint for each AI in the activity and orders the AI to use it; one that is on its way to valid
// cover keeps its destination. AIs without a place to go to are dropped. Returns how many remain.
unsigned int TAIActivityCoverNow::SendCoverOrders() // FUNCTION: SHH 0x106df560
{



	TArray<TAI*>::iterator it;

	unsigned int hNode = 0;
	bool bOrderGiven = false;
	TAIWMFact* pWMFact = 0;
	for (it = m_dCoveringAI.Begin(); it != m_dCoveringAI.End(); ++it)
	{
		TAI* pAI = *it;



		if (pAI)
		{
			bOrderGiven = false;
			hNode = EnRouteToCover(pAI);
			if (hNode)
			{
				if (IsCoverValid(pAI, hNode, m_hKillTarget))
				{
					bOrderGiven = true;
					TAITools::ClaimHint(hNode, pAI);
				}
				else
				{
					ClearCoverTasks(pAI);
				}
			}






			if (!bOrderGiven)
			{
				pWMFact = FindValidCoverFact(pAI, m_hKillTarget);
				if (pWMFact)
				{
					TAITools::ClaimHint(pWMFact->GetTargetObject(), pAI);
					IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pWMFact->GetTargetObject()));
					pAI->ProcOrder_UseHint(pHint->GetHintType(), TASK_UseHint, false, (EAIMemoryFactFlag)0, pWMFact->GetTargetObject());





					AI_DEBUG_MSG(~0u, pAI, "\"ActivityCoverNow\"", TString("Ordered to cover at %d", pHint->GetID()));

					bOrderGiven = true;
				}
			}


			if (!bOrderGiven)
			{
				m_dCoveringAI.Erase(it--);

			}
		}
	}





	return m_dCoveringAI.Length();

}








// Drops the AIs that have reached valid cover, or that no longer have the task to go to a cover point. Returns
// how many are still on their way.
unsigned int TAIActivityCoverNow::ClearCompleted() // FUNCTION: SHH 0x106df780
{



	for (TArray<TAI*>::iterator it = m_dCoveringAI.Begin(); it != m_dCoveringAI.End(); ++it)
	{
		TAI* pAI = *it;
		if (pAI)
		{
			unsigned int hCover = GetCurrentCoverNode(pAI, true);
			if (hCover && IsCoverValid(pAI, hCover, m_hKillTarget))
			{

				AI_DEBUG_MSG(4, pAI, "Activity", TString("CoverNow: AI %d reached cover", TAITools::GetAIObjectID(pAI)));

				m_dCoveringAI.Erase(it--);
			}
			else
			{


				TAIWMFact factQuery;
				factQuery.SetFactType(FACT_Task, 1.0f);
				factQuery.SetTaskType(TASK_UseHint, 1.0f);
				factQuery.SetHintType(HINTTYPE_CoverPoint, 1.0f);
				TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
				if (!pFact)
				{

					AI_DEBUG_MSG(4, pAI, "Activity", TString("CoverNow: AI apparently cancelled cover.", TAITools::GetAIObjectID(pAI)));

					m_dCoveringAI.Erase(it--);
				}
			}
		}
	}

	return m_dCoveringAI.Length();
}






// Returns the combat hint at which the AI stands, or 0 if there is none. Unless bMustHaveArrived is set, an AI
// that is not at any hint also counts with the hint to which it is moving.
unsigned int TAIActivityCoverNow::GetCurrentCoverNode(TAI* pAI, bool bMustHaveArrived) // FUNCTION: SHH 0x106dfac0
{
	if (!pAI)
		return 0;



	IAIHint* pHint = pAI->GetCurrentHint(false);
	if (!bMustHaveArrived && !pHint)
	{
		pHint = pAI->GetBrain()->Get_DestinationHint();
	}
	if (pHint && pHint->IsCombatHint())
	{
		return pHint->GetID();
	}

	return 0;
}








// Makes the AI forget all its tasks to use a cover point.
void TAIActivityCoverNow::ClearCoverTasks(TAI* pAI) // FUNCTION: SHH 0x106dfb40
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	factQuery.SetHintType(HINTTYPE_CoverPoint, 1.0f);
	pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}







// Returns false if any squad member able to join the activity has got a scripted task, or if the cover where it
// is or to which it is going is no longer tactically valid. An invalid destination is also removed from its
// tasks.
bool TAIActivityCoverNow::DestinationsStillValid() // FUNCTION: SHH 0x106dfbf0
{


	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
		{
			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Task, 1.0f);
			factQuery.SetFactFlags(1, 1.0f);
			if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
			{
				return false;
			}

			unsigned int hCover = EnRouteToCover(pAI);
			if (hCover)
			{
				IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hCover));
				if (pHint && !pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard))
				{
					ClearCoverTasks(pAI);
					return false;
				}
			}
			else
			{
				hCover = GetCurrentCoverNode(pAI, true);
				if (hCover)
				{
					IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hCover));
					if (pHint && !pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard))
					{
						return false;
					}
				}
			}
		}
	}

	return true;
}








// Returns true while at least one AI is still looking for cover.
bool TAIActivityCoverNow::ValidParticipantsRemain() // FUNCTION: SHH 0x106dfe40
{
	return m_dCoveringAI.Length() > 0;
}








// Forgets the target once it is dead, and drops AIs that are dead or hidden (ghosted) from the activity.
void TAIActivityCoverNow::ClearDeadMembers() // FUNCTION: SHH 0x106dfe60
{
	if (m_hKillTarget && TAITools::ObjectIsDead(m_hKillTarget))
	{
		m_hKillTarget = 0;
	}

	for (TArray<TAI*>::iterator it = m_dCoveringAI.Begin(); it != m_dCoveringAI.End(); ++it)
	{
		TAI* pAI = *it;
		if (TAITools::CharacterIsDead(pAI->m_pCharacter))
		{
			m_dCoveringAI.Erase(it--);

		}
		else if (pAI->m_pCharacter->Ghosted())
		{
			m_dCoveringAI.Erase(it--);

		}
	}
}









// Takes a squad member out of the activity completely.
void TAIActivityCoverNow::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106dff60
{
	Parent::IgnoreMember(pAI);



	int iAt = -1;
	if (m_dCoveringAI.FindItem(pAI, iAt))
	{
		m_dCoveringAI.Erase(m_dCoveringAI.Begin() + iAt);
	}

}








// Puts all possible participants on alert.
void TAIActivityCoverNow::SetAllMembersAlert() // FUNCTION: SHH 0x106dffd0
{
	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
			pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


}







// Returns the AI's memory of the best cover point it knows, or else of the best cover region, by the strict
// tactical rules. Returns null if there is none. The target argument is ignored.
TAIWMFact* TAIActivityCoverNow::FindValidCoverFact(TAI* pAI, unsigned int hTarget) // FUNCTION: SHH 0x106e0030
{
	// Needs the strict and fallback cover fact filters.
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindFactHintMax(pAI, HINTTYPE_CoverPoint, 0, TACTICS_Strict, 0);

	if (!pFact)
	{


		pFact = pAI->GetWorkingMemory()->FindFactHintMax(pAI, HINTTYPE_CoverRegion, 0, TACTICS_Strict, 0);
	}

	return pFact;

}







// Returns the cover point that the AI has been told to use, or 0 if it has no such task.
unsigned int TAIActivityCoverNow::EnRouteToCover(TAI* pAI) // FUNCTION: SHH 0x106e0090
{
	if (!pAI)
		return 0;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	factQuery.SetHintType(HINTTYPE_CoverPoint, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{
		return pFact->GetTargetObject();
	}

	return 0;
}










// Returns true if the hint exists and is tactically valid for this AI. The target argument is ignored.
bool TAIActivityCoverNow::IsCoverValid(TAI* pAI, unsigned int hNode, unsigned int hTarget) // FUNCTION: SHH 0x106e0180
{
	IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hNode));
	if (pHint)
		return pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard);
	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106e0700 ??_GTAIActivityCoverNow@@UAEPAXI@Z
