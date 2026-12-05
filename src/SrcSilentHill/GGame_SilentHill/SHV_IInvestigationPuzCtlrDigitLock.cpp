#include "SHV_IInvestigationPuzCtlrDigitLock.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
INSTANCE_IMPLEMENT(IInvestigationPuzzle_DigitLock, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e81070 // FUNCTION: SHH 0x10e81080 // FUNCTION: SHH 0x10e81090 // FUNCTION: SHH 0x10e810a0 // FUNCTION: SHH 0x10e810b0




void IInvestigationPuzzle_DigitLock::Prop_Serialize() // FUNCTION: SHH 0x10e810f0
{
	IInvestigationPuzzleController::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Is this the master puzzle", m_bIsMasterPuzzle, 0)->SetHelpText("Is this the digit lock puzzle that will query the others for success");
	GetClassScriptDef()->Prop_AddInstPtrList("Other digit lock puzzles", m_dDigitPuzzles, 255, 0)->SetHelpText("If this is the master puzzle then all other digit lock puzzles in this list must be solved for this one to be solved");
}

void IInvestigationPuzzle_DigitLock::Tick() // FUNCTION: SHH 0x10e81170
{
}


void IInvestigationPuzzle_DigitLock::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e81180
{
	if (m_bSolved && !m_bAlreadySolved)
	{
		if (m_bDisableOnSuccess)
			for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
			{
				m_dDigitPuzzles.At(i)->SetAllSolved();
			}

		if (m_bIsMasterPuzzle)
			SendSuccessTriggers();
	}
	IInvestigationPuzzleController::Tick(params);

	if (!IInvestigation::GetActiveInvestigation())
	{
		End();
	}
}

bool IInvestigationPuzzle_DigitLock::ProcessInterrupt() // FUNCTION: SHH 0x10e81260
{
	return true;
}

bool IInvestigationPuzzle_DigitLock::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e81270
{
	return false;
}




bool IInvestigationPuzzle_DigitLock::TestForSolution() // STUB: SHH 0x10e81280 // Frame 0x4c against retail 0x48: one unused slot ahead of the loop At() temps that no spelling tried removes
{
	if (m_dDigitPuzzles.Length() == 0 && !m_bIsMasterPuzzle)
		m_bIsMasterPuzzle = true;

	if (m_bIsMasterPuzzle)
	{
		for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
		{
			if (m_dDigitPuzzles.At(i) && !m_dDigitPuzzles.At(i)->TestForSolution())
			{
				return false;
			}
		}
	}
	else if (m_bSolved)
	{
		ASSERTMSG(m_dDigitPuzzles[0], TString("Digit lock puzzle has no master puzzle controllers."));
		m_dDigitPuzzles[0]->RequestSolutionTest();
	}

	return m_bIsMasterPuzzleFocusPointSolved;
}

void IInvestigationPuzzle_DigitLock::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // STUB: SHH 0x10e81490 // Slot order: retail puts pRequestMessage (else block) above the loop index i; ours the reverse
{
	TPuzzleDigitLockStateMachineMessage* pDigitMessage = rtti_cast<TPuzzleDigitLockStateMachineMessage>(pMessage);
	if (pDigitMessage)
	{
		m_dSolutionTrackers[pDigitMessage->m_id] = pDigitMessage->m_bSolved;





		if (pDigitMessage->m_bSolved || m_bSolved)
		{
			m_bSolved = true;
			for (int i = m_dSolutionTrackers.Length() - 1; i >= 0; --i)
			{
				if (!m_dSolutionTrackers[i])
				{
					m_bSolved = false;
					break;
				}
			}
			m_bIsMasterPuzzleFocusPointSolved = m_bSolved;
			m_bSolved = TestForSolution();
		}
	}
	else
	{
		TPuzzleDigitLockStateMachineMessageRequestID* pRequestMessage = rtti_cast<TPuzzleDigitLockStateMachineMessageRequestID>(pMessage);
		if (pRequestMessage)
		{
			m_dSolutionTrackers.Add(pRequestMessage->m_bSolved);
			pRequestMessage->m_id = m_dSolutionTrackers.Length() - 1;
		}
	}
}

bool IInvestigationPuzzle_DigitLock::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e815d0
{
	int i = 0; // the original counts and discards; the test itself is not written
	i++;

	return false;
}

bool IInvestigationPuzzle_DigitLock::Init() // FUNCTION: SHH 0x10e81600
{
	if (!IInvestigationPuzzleController::Init())
	{
		return false;
	}

	if (!m_bIsMasterPuzzle)
	{
		m_bDisableOnSuccess = false;
	}
	else
	{
		for (int i = m_dDigitPuzzles.Length() - 1; i >= 0; --i)
		{
			ASSERTMSG(!m_dDigitPuzzles[i]->IsMasterPuzzle(), TString("Digit lock puzzle has multiple master puzzles this can lead to unexpected behavior please choose a single master puzzle"));
			m_dDigitPuzzles.At(i)->AddMasterPuzzle(this);
		}
	}
	return true;
}

void IInvestigationPuzzle_DigitLock::SetAllSolved() // FUNCTION: SHH 0x10e817a0
{
	for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
	{
		m_dPuzzleFPList.At(i)->Deactivate();
	}
}

void IInvestigationPuzzle_DigitLock::AddMasterPuzzle(IInvestigationPuzzle_DigitLock* pMasterPuzzle) // FUNCTION: SHH 0x10e81800
{
	m_dDigitPuzzles.Clear();
	m_dDigitPuzzles.Add(IInstancePtr<IInvestigationPuzzle_DigitLock>(pMasterPuzzle));
}

void IInvestigationPuzzle_DigitLock::RequestSolutionTest() // FUNCTION: SHH 0x10e81890
{
	if (m_bTestingForSolution)
		return;



	if (m_bIsMasterPuzzle)
	{

		m_bTestingForSolution = true;


		m_bSolved = TestForSolution();
		if (m_bSolved)
			SendSuccessTriggers();
	}
	m_bTestingForSolution = false;
}

// FUNCTION: SHH 0x10e82590 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e82710 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e82740 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@MAEPAUIInstance@@XZ // Open. The declined default object constructor reserves a different frame in retail.
// FUNCTION: SHH 0x10e82ad0 ??_GIInvestigationPuzzle_DigitLock@@UAEPAXI@Z
// FUNCTION: SHH 0x10e82b70 ??_E?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e81bf0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEHABU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@Z
template int TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Add(IInstancePtr<IInvestigationPuzzle_DigitLock> const&);
// FUNCTION: SHH 0x10e820d0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e821b0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::SetAllocLength(int);

// FUNCTION: SHH 0x10e81b30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Clear();
// FUNCTION: SHH 0x10e81e50 ??1?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzle_DigitLock>::~IInstancePtr();
// FUNCTION: SHH 0x10e81f40 ?At@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEAAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z
template IInstancePtr<IInvestigationPuzzle_DigitLock>& TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::At(int);
// FUNCTION: SHH 0x10e82030 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Expand(int);
// FUNCTION: SHH 0x10e82380 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@CAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z
template IInstancePtr<IInvestigationPuzzle_DigitLock>* TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Allocate(int);
// FUNCTION: SHH 0x10e823d0 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@0@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Erase(IInstancePtr<IInvestigationPuzzle_DigitLock>*, IInstancePtr<IInvestigationPuzzle_DigitLock>*);
// FUNCTION: SHH 0x10e82bc0 ??0?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::TArray();
// FUNCTION: SHH 0x10e82c40 ??1?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::~TArray();
// FUNCTION: SHH 0x10e82d70 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapSwitch();
// FUNCTION: SHH 0x10e82db0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapReset();
// FUNCTION: SHH 0x10e82eb0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e81d90 ??$Prop_AddInstPtrList@UIInvestigationPuzzle_DigitLock@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@FG@Z

// FUNCTION: SHH 0x10e824f0 ??$Move@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00@Z

#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10e81e60 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessage@@@@YAPAUTPuzzleDigitLockStateMachineMessage@@PAUTRTTI@@@Z
template TPuzzleDigitLockStateMachineMessage* rtti_cast<TPuzzleDigitLockStateMachineMessage>(TRTTI*);
// FUNCTION: SHH 0x10e81ed0 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessageRequestID@@@@YAPAUTPuzzleDigitLockStateMachineMessageRequestID@@PAUTRTTI@@@Z
template TPuzzleDigitLockStateMachineMessageRequestID* rtti_cast<TPuzzleDigitLockStateMachineMessageRequestID>(TRTTI*);
