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

TAISquad::~TAISquad() // FUNCTION: SHH 0x106e1f80
{


	for (int i = 0; i < m_dActivityList.Length(); i++)
	{
		TAIActivity* pActivity = m_dActivityList.At(i);
		if (pActivity) delete pActivity;
	}
	m_dActivityList.Clear();




}

int TAISquad::CompareActivities(const TAIActivity** ppActivity1, const TAIActivity** ppActivity2) // FUNCTION: SHH 0x106e2060
{
	int iPriority1 = (*ppActivity1)->GetPriority();
	int iPriority2 = (*ppActivity2)->GetPriority();
	if (iPriority1 <= iPriority2)
		return 1;

	return -1;
}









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






void TAISquad::SetSquadID(unsigned int squadID) // FUNCTION: SHH 0x106e2130
{
	m_squadID = squadID;
}

void TAISquad::SetCharClass(EAICharClass eCharClass) // FUNCTION: SHH 0x106e2150
{
	m_eCharClass = eCharClass;
}









void TAISquad::AddSquadMember(TAI* pAI, TBoundBox& bbox) // STUB: SHH 0x106e2170 // Retail reserves 24 more frame bytes, likely the locals of a declined TBoundBox inline as this unit saw it; the instructions match.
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








void TAISquad::ClearMembers() // FUNCTION: SHH 0x106e2340
{
	ClearSquadLeader();
	m_dSquadMembers.Clear();
}









void TAISquad::MergeSquad(TAISquad* pSquad) // STUB: SHH 0x106e2370 // Retail reserves 24 more frame bytes, likely the locals of a declined TBoundBox inline as this unit saw it; the instructions match.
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



void TAISquad::Reset() // FUNCTION: SHH 0x106e2470
{
	m_squadID = ~0u;
	ClearMembers();
}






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












bool TAISquad::IsSquadEngaged() // FUNCTION: SHH 0x106e2980
{
	return m_pCurrentActivity != 0;
}









bool TAISquad::OverlapsSquad(TBoundBox& boundBox) // FUNCTION: SHH 0x106e29a0
{
	if (!m_squadBound.IsValid())
		return false;

	return m_squadBound.CollidesWith(boundBox, 0.0f);
}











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













void TAISquad::MonitorStanceChanges() // STUB: SHH 0x106e2a80 // retail spills the Erase(T*) argument into a temp before Erase(first, last); the inline in StdDynArray.hpp does not (see the Erase wall)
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

			m_dSquadMembers.Erase(ppAI);
			--ppAI;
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

template TArray<TAIActivity*>::TArray();
template TArray<TAIActivity*>::~TArray();
template void TArray<TAIActivity*>::Clear();
template void TArray<TAIActivity*>::OnHeapSwitch();
template void TArray<TAIActivity*>::OnHeapReset();
template int TArray<TAIActivity*>::Add(TAIActivity* const&);
template void TArray<TAIActivity*>::Sort(int (__cdecl*)(TAIActivity* const*, TAIActivity* const*));
template TAIActivity*& TArray<TAIActivity*>::At(int);
template void TArray<TAIActivity*>::Sort(int, int, int (__cdecl*)(TAIActivity* const*, TAIActivity* const*));
template void TArray<TAIActivity*>::Expand(int);
template void TArray<TAIActivity*>::MoveToNewBuffer();
template void TArray<TAIActivity*>::SetAllocLength(int);
template TAIActivity** TArray<TAIActivity*>::Allocate(int);
template void TArray<TAIActivity*>::Erase(TAIActivity**, TAIActivity**);
