#include "AIActionMgr.h"
#include "AIActionBase.h"
#include "AIAttributes.h"
#include "AIDatabase.h"
#include "GObjects/AI.h"
#include "StdDynArray.hpp"
#include "TGCoreInterface.h"
// GLOBAL: SHH 0x11a9d450
TAIActionMgr* TAIActionMgr::s_pActionMgr = 0;
#include "StdSimple.h"





















TAIActionMgr::TAIActionMgr() // FUNCTION: SHH 0x105e58c0
{
	s_pActionMgr = this;
	for (int i = 0; i < GetNumAIActions(); ++i)
	{
		m_dAIActions.Add(0);
	}
}

TAIActionMgr::~TAIActionMgr() // FUNCTION: SHH 0x105e5950
{
	s_pActionMgr = 0;
	TermAIActionMgr();
}










void TAIActionMgr::InitAIActionMgr() // STUB: SHH 0x105e59b0 // The loop count, action and index occupy different VC8 stack slots.
{



	const int nActions = GetNumAIActions();
	for (int i = 0; i < nActions; ++i)
	{
		TAIDB_ActionRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetActionRecord(static_cast<EAIActionType>(i));
		if (!pRecord)
		{
			Warning(WARNING_Programming, TString("Unable to locate database record for action \"%s\".  Please ensure you have the latest Engine/AI folder.", TAITools::ActionNameFromEnum(static_cast<EAIActionType>(i))));
		}

		if (pRecord && pRecord->eActionClass != ACTIONTYPE_INVALID)
		{
			TAIActionBase* pAction = AllocateAction(pRecord->eActionClass);
			if (pAction)
			{
				m_dAIActions[pRecord->eActionType] = pAction;
				pAction->InitAction(pRecord);
			}
		}
	}
}








void TAIActionMgr::TermAIActionMgr() // FUNCTION: SHH 0x105e5b20
{
	for (int i = 0; i < GetNumAIActions(); i++)
	{
		if (m_dAIActions[i])
			delete m_dAIActions[i];
	}
	m_dAIActions.Clear();
}















TAIActionBase* TAIActionMgr::AllocateAction(EAIActionType eAction) // FUNCTION: SHH 0x105e5bb0
{
	TAIActionBase* pAction = TGCoreInterface::GetGCoreInterface()->AI_AllocateAction(eAction);
	if (!pAction)
	{


		ASSERTMSG(0, TString("TAIActionMgr::AllocateAction(): Failed to allocate action \"%s\".  Update TGCoreInterface::AllocateAIAction().", TAITools::ActionNameFromEnum(eAction)));
	}
	return pAction;
}










TAIActionBase* TAIActionMgr::GetAIAction(EAIActionType eAction) // FUNCTION: SHH 0x105e5cc0
{
	if (eAction > ACTIONTYPE_INVALID && eAction < GetNumAIActions())
	{
		return m_dAIActions[eAction];
	}
	return 0;
}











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

template void TArray<TAIActionBase*>::Clear();
template TAIActionBase*& TArray<TAIActionBase*>::At(int);
