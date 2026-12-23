#include "AIActivity.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "AI.h"
#include "StdDynArray.hpp"
#include "AISquad.h"
#include "TGCoreInterface.h"
#include "VariableOperationNames.h"
const char* s_activityStatusNames[] = {
	"Ready",
	"Complete",
	"Failed",
	"Advancing",
	"Updating",
	NULL
};
































// Starts without a type or a squad and asks to be told when the AI database is reloaded.
TAIActivity::TAIActivity() // FUNCTION: SHH 0x106dce20
	: m_eActivityType(ACTIVITYTYPE_INVALID), m_pActivityRecord(0), m_eStatus(ACTIVITYSTATUS_INVALID),
	  m_pSquad(0), m_fNextUpdateTime(0.0f), m_fTimeActivated(0.0f), m_fExpirationTime(0.0f)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}


// Unregisters from the AI database. The squad members are not owned.
TAIActivity::~TAIActivity() // FUNCTION: SHH 0x106dcef0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
	m_dPotentialParticipants.Clear();
}
// Takes a squad member out of the possible participants, for example because it died.
void TAIActivity::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106dcf70
{
	int iAt = -1;
	if (m_dPotentialParticipants.FindItem(pAI, iAt))
	{
		m_dPotentialParticipants.Remove(iAt);
	}
}














// Remembers the activity's settings from the AI database. Returns false if there are none.
bool TAIActivity::Initialize(TAIDB_ActivityRecord* pRecord) // FUNCTION: SHH 0x106dcfb0
{
	m_pActivityRecord = pRecord;
	if (m_pActivityRecord)
		return true;
	return false;
}













// Collects the squad members whose character class allows this activity. The squad calls this when its members
// change.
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





























// Returns true if the squad has members who could start this activity now. Also sets the time of the next
// check.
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














// Starts the activity and its time limit, if its record has one.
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








// Ends the activity and sets the earliest time at which the squad may consider it again.
void TAIActivity::Deactivate() // FUNCTION: SHH 0x106dd1f0
{
	m_fNextUpdateTime = TAITools::GetElapsedTime() + m_pActivityRecord->fUpdateRate;
}





















// Drops dead members and sets the time of the next update. Returns false once the time limit has run out, which
// ends the activity.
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














// Removes members that are dead or have lost their character from the possible participants.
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


















// Always returns false, so an activity can only start if the derived class chooses its participants.
bool TAIActivity::FindActivityParticipants() // FUNCTION: SHH 0x106dd310
{
	return false;
}







// Asks the game for a new activity object of this type. Asserts and returns null if the game does not know the
// type. The caller owns the object.
TAIActivity* TAIActivity::AllocateActivity(EAIActivityType eActivityType) // FUNCTION: SHH 0x106dd320
{
	TAIActivity* pActivity = TGCoreInterface::GetGCoreInterface()->AI_AllocateActivity(eActivityType);
	if (!pActivity)
	{


		ASSERTMSG(0, TAITools::ActivityNameFromEnum(eActivityType));
	}
	return pActivity;
}








// Returns true if the AI's attributes allow it to take part in this activity.
bool TAIActivity::IsActivityInActivitySet(EAIActivityType eActivity, TAI* pAI) // FUNCTION: SHH 0x106dd3f0
{
	if (eActivity <= ACTIVITYTYPE_INVALID || eActivity >= TAITools::GetNumActivities())
		return false;

	if (!pAI->GetAttributes()->ActivityInSet(eActivity))
		return false;

	return true;
}














// Fetches the activity's record again after the AI database was reloaded, as the old one is no longer valid.
void TAIActivity::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x106dd440
{
	m_pActivityRecord = TAIDatabaseMgr::GetInstance()->GetActivityRecord(m_eActivityType);
}

// FUNCTION: SHH 0x106dd600 ??_GTAIActivity@@UAEPAXI@Z

// FUNCTION: SHH 0x106dd640 ?FindItem@?$TArray@PAUTAI@@@@QBE_NABQAUTAI@@AAH@Z


