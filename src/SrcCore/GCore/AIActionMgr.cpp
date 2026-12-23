#include "AIActionMgr.h"
#include "AIActionBase.h"
#include "AIAttributes.h"
#include "AIDatabase.h"
#include "AI.h"
#include "StdDynArray.hpp"
#include "TGCoreInterface.h"
// GLOBAL: SHH 0x11a9d450
TAIActionMgr* TAIActionMgr::s_pActionMgr = 0;
#include "StdSimple.h"




















// Becomes the global action manager, with an empty slot for every action. InitAIActionMgr() fills them.
TAIActionMgr::TAIActionMgr() // FUNCTION: SHH 0x105e58c0
{
	s_pActionMgr = this;
	for (int i = 0; i < GetNumAIActions(); ++i)
	{
		m_dAIActions.Add(0);
	}
}
// Deletes all actions and stops being the global action manager.
TAIActionMgr::~TAIActionMgr() // FUNCTION: SHH 0x105e5950
{
	s_pActionMgr = 0;
	TermAIActionMgr();
}








// Creates one shared object for every action in the AI database, and warns about actions without a record. All
// characters use the same objects.
void TAIActionMgr::InitAIActionMgr() // FUNCTION: SHH 0x105e59b0
{
	TAIActionBase* pAction;
	TAIDB_ActionRecord* pRecord;

	const int nActions = GetNumAIActions();
	for (int i = 0; i < nActions; ++i)
	{
		pRecord = TAIDatabaseMgr::GetInstance()->GetActionRecord(static_cast<EAIActionType>(i));
		if (!pRecord)
		{
			Warning(WARNING_Programming, TString("Unable to locate database record for action \"%s\".  Please ensure you have the latest Engine/AI folder.", TAITools::ActionNameFromEnum(static_cast<EAIActionType>(i))));
		}

		if (pRecord && pRecord->eActionClass != ACTIONTYPE_INVALID)
		{
			pAction = AllocateAction(pRecord->eActionClass);
			if (pAction)
			{
				m_dAIActions[pRecord->eActionType] = pAction;
				pAction->InitAction(pRecord);
			}
		}
	}
}







// Deletes all action objects.
void TAIActionMgr::TermAIActionMgr() // FUNCTION: SHH 0x105e5b20
{
	for (int i = 0; i < GetNumAIActions(); i++)
	{
		if (m_dAIActions[i])
			delete m_dAIActions[i];
	}
	m_dAIActions.Clear();
}













// Asks the game for a new object of the given action class. Asserts and returns null if the game does not know
// the class.
TAIActionBase* TAIActionMgr::AllocateAction(EAIActionType eAction) // FUNCTION: SHH 0x105e5bb0
{
	TAIActionBase* pAction = TGCoreInterface::GetGCoreInterface()->AI_AllocateAction(eAction);
	if (!pAction)
	{


		ASSERTMSG(0, TString("TAIActionMgr::AllocateAction(): Failed to allocate action \"%s\".  Update TGCoreInterface::AllocateAIAction().", TAITools::ActionNameFromEnum(eAction)));
	}
	return pAction;
}









// Returns the shared object of an action, or null if the number is out of range or the action was not created.
TAIActionBase* TAIActionMgr::GetAIAction(EAIActionType eAction) // FUNCTION: SHH 0x105e5cc0
{
	if (eAction > ACTIONTYPE_INVALID && eAction < GetNumAIActions())
	{
		return m_dAIActions[eAction];
	}
	return 0;
}









// Returns true if this AI may use the action, because it is in the AI's action set. With bCheckRequired,
// actions that the database marks as required are allowed for every AI.
bool TAIActionMgr::IsActionInAIActionSet(TAI* pAI, EAIActionType eAction, bool bCheckRequired) // FUNCTION: SHH 0x105e5d00
{
	if (eAction <= ACTIONTYPE_INVALID || eAction >= GetNumAIActions())
		return false;

	if (bCheckRequired)
	{
		TAIDB_ActionRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetActionRecord(eAction);
		if (pRecord && pRecord->bRequired)
			return true;
	}

	return pAI->GetAttributes()->ActionInSet(eAction);
}



















// Returns true if the numbered action set in the AI database contains the action.
bool TAIActionMgr::IsActionInAIActionSet(unsigned int actionSetID, EAIActionType eAction) // FUNCTION: SHH 0x105e5d80
{
	if (eAction <= ACTIONTYPE_INVALID || eAction >= TAITools::GetNumActions())
		return false;

	TAIDB_ActionSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetActionSetRecord(actionSetID);
	if (!pRecord)
		return false;

	return pRecord->dActions.Contains(eAction);
}


// FUNCTION: SHH 0x105e5f20 ??_ETAIActionMgr@@MAEPAXI@Z
// FUNCTION: SHH 0x105e5fe0 ?Contains@?$TArray@W4EAIActionType@@@@QBE_NABW4EAIActionType@@@Z

// FUNCTION: SHH 0x105e5f60 ?Clear@?$TArray@PAUTAIActionBase@@@@QAEXXZ
// FUNCTION: SHH 0x105e6040 ?At@?$TArray@PAUTAIActionBase@@@@QAEAAPAUTAIActionBase@@H@Z



