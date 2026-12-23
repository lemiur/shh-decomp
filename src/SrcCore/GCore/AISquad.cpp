#include "AISquad.h"
#include "AIActivity.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "AITools.h"
#include "AIDatabase.h"
#include "AITriggers.h"
#include "AIEvents.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "StdTimer.h"
































// Creates every type of squad activity that has settings in the AI database, sorted from high to low priority.
// The squad has no members or ID yet.
TAISquad::TAISquad() // FUNCTION: SHH 0x106e1d30
	: m_pCurrentActivity(0), m_squadID(~0u), m_eCharClass(CHARCLASS_INVALID), m_pSquadLeader(0), m_bTestedAllActivities(true), m_iNextActivityToTest(0)
{


	for (int i = 0; i < TAITools::GetNumActivities(); i++)
	{
		TAIActivity* pActivity = TAIActivity::AllocateActivity(static_cast<EAIActivityType>(i));
		if (pActivity)
		{
			TAIDB_ActivityRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetActivityRecord(static_cast<EAIActivityType>(i));
			if (!pRecord)
				Warning(WARNING_Programming, TString("Failed to load activity set record for \"%s\".  Please ensure you have the latest Engine/AI folder.", TAITools::ActivityNameFromEnum(pActivity->m_eActivityType)).GetBufPtr());
			if (!pRecord)
				continue;

			if (pActivity->Initialize(pRecord))
			{
				m_dActivityList.Add(pActivity);
			}
		}
	}

	m_dActivityList.Sort((int (*)(TAIActivity* const*, TAIActivity* const*))CompareActivities);
}
// Deletes the activities; the members are not owned by the squad.
TAISquad::~TAISquad() // FUNCTION: SHH 0x106e1f80
{


	for (int i = 0; i < m_dActivityList.Length(); i++)
	{
		TAIActivity* pActivity = m_dActivityList.At(i);
		if (pActivity) delete pActivity;
	}
	m_dActivityList.Clear();




}
// Sorts activities from high to low priority. Never returns 0, not even for equal priorities.
int TAISquad::CompareActivities(const TAIActivity** ppActivity1, const TAIActivity** ppActivity2) // FUNCTION: SHH 0x106e2060
{
	int iPriority1 = (*ppActivity1)->GetPriority();
	int iPriority2 = (*ppActivity2)->GetPriority();
	if (iPriority1 <= iPriority2)
		return 1;

	return -1;
}







// Empties the squad and gives it a new ID and character class, which makes the object usable for a new group.
// The bounding box of the old group is kept. Always returns true.
bool TAISquad::Initialize(unsigned int squadID, EAICharClass eCharClass) // FUNCTION: SHH 0x106e20a0
{
	m_squadID = squadID;
	m_eCharClass = eCharClass;
	m_bTestedAllActivities = true;
	m_pCurrentActivity = 0;
	m_iNextActivityToTest = 0;
	ClearMembers();
	for (int i = 0; i < m_dActivityList.Length(); i++)
	{
		m_dActivityList[i]->SetParentSquad(this);
	}
	return true;
}





// Sets the ID by which the squad manager finds this squad.
void TAISquad::SetSquadID(unsigned int squadID) // FUNCTION: SHH 0x106e2130
{
	m_squadID = squadID;
}
// Sets the character class that new members must like in order to join.
void TAISquad::SetCharClass(EAICharClass eCharClass) // FUNCTION: SHH 0x106e2150
{
	m_eCharClass = eCharClass;
}








// Adds a member, extends the squad's bounding box by bbox and picks a leader if there is none.
void TAISquad::AddSquadMember(TAI* pAI, TBoundBox& bbox) // FUNCTION: SHH 0x106e2170
{


	if (pAI)
	{
		m_dSquadMembers.Add(pAI);



		if (!m_squadBound.IsValid())
			m_squadBound = bbox;
		else
			m_squadBound += bbox;




		UpdateSquadLeader();
	}
}







// Takes a dead member out of the squad and its activities, and picks a new leader if it was the leader. The
// "squad member died" event goes to the dead AI, once for each member that is left, and not to the members.
void TAISquad::HandleDeath(TAI* pAI) // FUNCTION: SHH 0x106e21f0
{
	int iAt = -1;
	if (m_dSquadMembers.FindItem(pAI, iAt))
	{



		for (TAIActivity** ppActivity = m_dActivityList.Begin(); ppActivity != m_dActivityList.End(); ++ppActivity)
		{
			TAIActivity* pActivity = *ppActivity;
			if (pActivity)
			{
				pActivity->IgnoreMember(pAI);
			}
		}



		m_dSquadMembers.Remove(iAt);

		if (pAI == m_pSquadLeader)
		{
			ClearSquadLeader();
			UpdateSquadLeader();
		}
	}








	for (unsigned int i = 0; i < m_dSquadMembers.Length(); i++)
	{
		TAI* pSquadMember = m_dSquadMembers.At(i);
		pAI->GetEvents()->HandleEvent(AIEVENT_SquadMemberDied, 0); // the original notifies the dead AI, not pSquadMember
	}
}







// Removes all members and the leader; the bounding box and the activities are not changed.
void TAISquad::ClearMembers() // FUNCTION: SHH 0x106e2340
{
	ClearSquadLeader();
	m_dSquadMembers.Clear();
}








// Takes over all members and the area of another squad, which is left empty and with an invalid ID.
void TAISquad::MergeSquad(TAISquad* pSquad) // FUNCTION: SHH 0x106e2370
{
	if (!pSquad)
		return;

	if (pSquad)
	{
		for (unsigned int i = 0; i < pSquad->GetNumSquadMembers(); ++i)
		{
			TAI* pAI = pSquad->m_dSquadMembers[i];
			m_dSquadMembers.Add(pAI);
		}
	}

	m_squadBound += pSquad->m_squadBound;
	pSquad->m_squadID = -1;
	pSquad->ClearMembers();

	UpdateSquadLeader();
}


















// Lets every activity work out which of the current members could take part in it.
void TAISquad::InitActivities() // FUNCTION: SHH 0x106e2410
{
	for (int unk1 = 0; unk1 < m_dActivityList.Length(); unk1++)
	{
		TAIActivity* unk2 = m_dActivityList.At(unk1);
		if (unk2)
		{
			unk2->InitializeSquad();
		}
	}
}


// Removes all members and marks the squad's ID as invalid.
void TAISquad::Reset() // FUNCTION: SHH 0x106e2470
{
	m_squadID = ~0u;
	ClearMembers();
}




// Removes dead members from the squad and its activities; returns true if there were any. The leader is not
// replaced here, even if it is one of them.
bool TAISquad::ClearDeadMembers() // FUNCTION: SHH 0x106e2490
{
	bool bRemovedMember = false;
	for (int i = m_dSquadMembers.Length() - 1; i >= 0; i--)
	{
		TAI* pAI = m_dSquadMembers.At(i);
		if (pAI)
		{
			ICharacter* pCharacter = pAI->m_pCharacter;
			if (!pCharacter || TAITools::CharacterIsDead(pCharacter))
			{
				m_dSquadMembers.Remove(i);
				if (m_pCurrentActivity)
					m_pCurrentActivity->IgnoreMember(pAI);
				for (unsigned int j = 0; j < m_dActivityList.Length(); j++)
				{
					TAIActivity* pActivity = m_dActivityList.At(j);
					if (pActivity)
						pActivity->IgnoreMember(pAI);
				}
				bRemovedMember = true;
			}
		}
	}
	return bRemovedMember;
}

























// Runs the current activity, or tests whether the next one in line can start. At most one activity is really
// tested per call, which spreads the cost over several frames. Returns true if it ran or rejected an activity;
// false if members had died, nothing was due or a new activity has just started.
bool TAISquad::Update() // FUNCTION: SHH 0x106e25a0
{
	float fElapsedTime = TAITools::GetElapsedTime();

	if (ClearDeadMembers())
		return false;


	if (m_pCurrentActivity)
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "_Squad_ActivityUpdate");
		if (!m_pCurrentActivity->Update())
		{
			m_pCurrentActivity->Deactivate();
			m_pCurrentActivity = 0;
		}
		TTimerManager::PopTimer(__FILE__, __LINE__);

		return true;
	}





	for (unsigned int i = m_iNextActivityToTest; i < m_dActivityList.Length(); i++)
	{
		TAIActivity* pActivity = m_dActivityList.At(i);

		m_iNextActivityToTest++;
		if (m_iNextActivityToTest >= m_dActivityList.Length())
		{
			m_iNextActivityToTest = 0;
			m_bTestedAllActivities = true;
		}

		if (!pActivity)
			continue;



		if (fElapsedTime < pActivity->GetNextUpdateTime())
			continue;



		if (!pActivity->GetNumPotentialParticipants())
			continue;





		TTimerManager::PushTimer(__FILE__, __LINE__, TAITools::ActivityNameFromEnum(pActivity->GetActivityType()));


		if (pActivity->IsRelevant() && pActivity->Activate())
		{
			pActivity->Update();

			m_pCurrentActivity = pActivity;

			TTimerManager::PopTimer(__FILE__, __LINE__);
			break;
		}

		TTimerManager::PopTimer(__FILE__, __LINE__);

		return true;
	}

	return false;

}








// Returns true if at least one member has a target of this type.
bool TAISquad::HasTarget(EAITargetType eTargetType) // FUNCTION: SHH 0x106e2790
{
	for (unsigned int unk1 = 0; unk1 < m_dSquadMembers.Length(); unk1++)
	{
		TAI* unk2 = m_dSquadMembers.At(unk1);
		if (unk2->GetBrain()->Get_TargetType() & eTargetType)
		{
			if (unk2->GetBrain()->Get_TargetObject())
			{
				return true;
			}
		}
	}
	return false;
}
bool TAISquad::SquadCanSeeTarget(EAITargetType eTargetType, unsigned int hTarget) // FUNCTION: SHH 0x106e2820
{
	for (unsigned int unk1 = 0; unk1 < m_dSquadMembers.Length(); unk1++)
	{
		TAI* unk2 = m_dSquadMembers.At(unk1);
		if ((unk2->GetBrain()->Get_TargetType() & eTargetType) && unk2->GetBrain()->Get_TargetVisibleFromEye() && (hTarget == 0 || hTarget == unk2->GetBrain()->Get_TargetObject()))
		{
			return true;
		}
	}
	return false;
}



// Returns true if a member saw its target of this type a short while ago; hTarget 0 stands for any target.
bool TAISquad::SquadRecentlySawTarget(EAITargetType eTargetType, unsigned int hTarget) // FUNCTION: SHH 0x106e28d0
{
	for (unsigned int unk1 = 0; unk1 < m_dSquadMembers.Length(); unk1++)
	{
		TAI* unk2 = m_dSquadMembers.At(unk1);
		if ((unk2->GetBrain()->Get_TargetType() & eTargetType) && unk2->GetBrain()->Get_TargetVisibleRecently() && (hTarget == 0 || hTarget == unk2->GetBrain()->Get_TargetObject()))
		{
			return true;
		}
	}
	return false;
}











// Returns true while the squad is carrying out an activity.
bool TAISquad::IsSquadEngaged() // FUNCTION: SHH 0x106e2980
{
	return m_pCurrentActivity != 0;
}








// Returns true if the box touches the area that the squad covers; false while the squad has no area.
bool TAISquad::OverlapsSquad(TBoundBox& boundBox) // FUNCTION: SHH 0x106e29a0
{
	if (!m_squadBound.IsValid())
		return false;

	return m_squadBound.CollidesWith(boundBox, 0.0f);
}









// Makes the first member that is allowed to lead squads the leader, unless the squad still has a valid one.
// Without such a member there is no leader.
void TAISquad::UpdateSquadLeader() // FUNCTION: SHH 0x106e29e0
{
	if (!m_pSquadLeader || !m_dSquadMembers.Contains(m_pSquadLeader))
	{
		ClearSquadLeader();
		for (unsigned int i = 0; i < GetNumSquadMembers(); ++i)
		{
			TAI* pAI = m_dSquadMembers[i];
			if (pAI && pAI->GetAttributes()->Get_CanLeadSquads())
			{
				m_pSquadLeader = pAI;
				break;
			}
		}
	}
}











// Removes members that no longer like the squad's character class. A leader that leaves can be chosen again,
// because the new leader is picked before the old one is taken off the list.
void TAISquad::MonitorStanceChanges() // FUNCTION: SHH 0x106e2a80
{



	for (TAI** ppAI = m_dSquadMembers.Begin(); ppAI != m_dSquadMembers.End(); ++ppAI)
	{
		TAI* pAI = *ppAI;

		if (pAI && pAI->GetAttributes()->Get_CharacterStance(m_eCharClass))
		{
			if (pAI == m_pSquadLeader)
			{
				ClearSquadLeader();
				UpdateSquadLeader();
			}

			m_dSquadMembers.Erase(ppAI--);

		}
	}
}

// FUNCTION: SHH 0x106e2f90 ??0?$TArray@PAUTAIActivity@@@@QAE@XZ
// FUNCTION: SHH 0x106e3010 ??1?$TArray@PAUTAIActivity@@@@UAE@XZ
// FUNCTION: SHH 0x106e3100 ?Clear@?$TArray@PAUTAIActivity@@@@QAEXXZ
// FUNCTION: SHH 0x106e3180 ?OnHeapSwitch@?$TArray@PAUTAIActivity@@@@UAEXXZ
// FUNCTION: SHH 0x106e31c0 ?OnHeapReset@?$TArray@PAUTAIActivity@@@@UAEXXZ
// FUNCTION: SHH 0x106e3280 ?Add@?$TArray@PAUTAIActivity@@@@QAEHABQAUTAIActivity@@@Z
// FUNCTION: SHH 0x106e33e0 ?Sort@?$TArray@PAUTAIActivity@@@@QAEXP6AHPBQAUTAIActivity@@0@Z@Z
// FUNCTION: SHH 0x106e3410 ??_G?$TArray@PAUTAIActivity@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106e3450 ?At@?$TArray@PAUTAIActivity@@@@QAEAAPAUTAIActivity@@H@Z
// FUNCTION: SHH 0x106e3540 ?Sort@?$TArray@PAUTAIActivity@@@@QAEXHHP6AHPBQAUTAIActivity@@0@Z@Z
// FUNCTION: SHH 0x106e3650 ?Expand@?$TArray@PAUTAIActivity@@@@AAEXH@Z
// FUNCTION: SHH 0x106e36f0 ?MoveToNewBuffer@?$TArray@PAUTAIActivity@@@@AAEXXZ
// FUNCTION: SHH 0x106e37a0 ?SetAllocLength@?$TArray@PAUTAIActivity@@@@QAEXH@Z
// FUNCTION: SHH 0x106e3950 ?Allocate@?$TArray@PAUTAIActivity@@@@CAPAPAUTAIActivity@@H@Z
// FUNCTION: SHH 0x106e39a0 ?Erase@?$TArray@PAUTAIActivity@@@@QAEXPAPAUTAIActivity@@0@Z
// FUNCTION: SHH 0x106e2ed0 ??_GTAISquad@@UAEPAXI@Z















