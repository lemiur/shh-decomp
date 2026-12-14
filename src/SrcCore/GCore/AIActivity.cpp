#include "AIActivity.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "StdDynArray.hpp"
#include "AISquad.h"
#include "TGCoreInterface.h"

const char* s_activityStatusNames[] = {
	"Ready",
	"Complete",
	"Failed",
	"Advancing",
	"Updating",
	NULL
};

































TAIActivity::TAIActivity() // FUNCTION: SHH 0x106dce20
	: m_eActivityType(ACTIVITYTYPE_INVALID), m_pActivityRecord(0), m_eStatus(ACTIVITYSTATUS_INVALID),
	  m_pSquad(0), m_fNextUpdateTime(0.0f), m_fTimeActivated(0.0f), m_fExpirationTime(0.0f)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}



TAIActivity::~TAIActivity() // FUNCTION: SHH 0x106dcef0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
	m_dPotentialParticipants.Clear();
}

void TAIActivity::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106dcf70
{
	int iAt = -1;
	if (m_dPotentialParticipants.FindItem(pAI, iAt))
	{
		m_dPotentialParticipants.Remove(iAt);
	}
}















bool TAIActivity::Initialize(TAIDB_ActivityRecord* pRecord) // FUNCTION: SHH 0x106dcfb0
{
	m_pActivityRecord = pRecord;
	if (m_pActivityRecord)
		return true;
	return false;
}















bool TAIActivity::InitializeSquad() // FUNCTION: SHH 0x106dcfe0
{
	const TArray<TAI*>& dMembers = m_pSquad->GetSquadMembers();
	m_dPotentialParticipants.Clear();

	TAI* pAI = 0;
	for (int i = 0; i < dMembers.Length(); i++)
	{
		pAI = dMembers[i];
		if (IsActivityInActivitySet(m_eActivityType, pAI))
			m_dPotentialParticipants.Add(pAI);
	}

	return true;
}































bool TAIActivity::IsRelevant() // FUNCTION: SHH 0x106dd070
{
	if (!m_pSquad)
		return false;

	ClearDeadMembers();
	m_fNextUpdateTime = TAITools::GetElapsedTime() + m_pActivityRecord->fUpdateRate;

	if (m_dPotentialParticipants.Length() == 0)
		return false;

	if (!FindActivityParticipants())
		return false;

	return true;
}















bool TAIActivity::Activate() // FUNCTION: SHH 0x106dd0e0
{
	if (m_pActivityRecord->fTimeout > 0.0)
	{
		m_fExpirationTime = TAITools::GetElapsedTime() + m_pActivityRecord->fTimeout;
	}
	for (int i = 0; i < m_dPotentialParticipants.Length(); i++)
	{
		AI_DEBUG_MSG(~0u, m_dPotentialParticipants[i], "\"Activity\"", TString("Activating activity \"%s\".", TAITools::ActivityNameFromEnum(m_eActivityType)));
	}

	return true;
}









void TAIActivity::Deactivate() // FUNCTION: SHH 0x106dd1f0
{
	m_fNextUpdateTime = TAITools::GetElapsedTime() + m_pActivityRecord->fUpdateRate;
}























bool TAIActivity::Update() // FUNCTION: SHH 0x106dd210
{
	ClearDeadMembers();

	if (m_fExpirationTime != 0.0 && TAITools::GetElapsedTime() >= m_fExpirationTime)
	{
		return false;
	}

	m_fNextUpdateTime = TAITools::GetElapsedTime() + m_pActivityRecord->fUpdateRate;
	return true;
}















void TAIActivity::ClearDeadMembers() // FUNCTION: SHH 0x106dd270
{
	for (TArray<TAI*>::iterator it = m_dPotentialParticipants.Begin(); it != m_dPotentialParticipants.End(); ++it)
	{
		TAI* pAI = *it;
		if (!pAI->m_pCharacter || TAITools::CharacterIsDead(pAI->m_pCharacter))
		{
			m_dPotentialParticipants.Erase(it--);

		}
	}
}



















bool TAIActivity::FindActivityParticipants() // FUNCTION: SHH 0x106dd310
{
	return false;
}









TAIActivity* TAIActivity::AllocateActivity(EAIActivityType eActivityType) // FUNCTION: SHH 0x106dd320
{
	TAIActivity* pActivity = TGCoreInterface::GetGCoreInterface()->AI_AllocateActivity(eActivityType);
	if (!pActivity)
	{


		ASSERTMSG(0, TAITools::ActivityNameFromEnum(eActivityType));
	}
	return pActivity;
}









bool TAIActivity::IsActivityInActivitySet(EAIActivityType eActivity, TAI* pAI) // FUNCTION: SHH 0x106dd3f0
{
	if (eActivity <= ACTIVITYTYPE_INVALID || eActivity >= TAITools::GetNumActivities())
		return false;

	if (!pAI->GetAttributes()->ActivityInSet(eActivity))
		return false;

	return true;
}















void TAIActivity::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x106dd440
{
	m_pActivityRecord = TAIDatabaseMgr::GetInstance()->GetActivityRecord(m_eActivityType);
}

// FUNCTION: SHH 0x106dd600 ??_GTAIActivity@@UAEPAXI@Z

// FUNCTION: SHH 0x106dd640 ?FindItem@?$TArray@PAUTAI@@@@QBE_NABQAUTAI@@AAH@Z

template bool TArray<TAI*>::FindItem(TAI* const&, int&)const ;
