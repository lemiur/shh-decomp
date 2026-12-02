#include "SHV_IInvestigationFocusState_Inspect.h"





















































IInvestigationFocusState_Inspect::IInvestigationFocusState_Inspect() // STUB: SHH 0x10e68a80 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
	: m_eExtraMode(INSPECT_EXTRA_NONE), m_bNoBackup(false), m_bUIMode(false), m_bInspectFromInventory(false),
	  m_XInitialRot(0.0f), m_YInitialRot(0.0f), m_fObjectDistance(20.0f), m_eState(INSPECT_HAND_SETUP),
	  m_XRotCur(0.0f), m_YRotCur(0.0f), m_XRotRate(0.0f), m_YRotRate(0.0f),
	  m_XRotTarget(0.0f), m_YRotTarget(0.0f), m_RotXVel(0.0f), m_RotYVel(0.0f),
	  m_bOutsideOfInvestigation(false)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_INSPECT");
}
