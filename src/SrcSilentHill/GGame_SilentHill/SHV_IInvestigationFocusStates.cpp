#include "SHV_IInvestigationFocusStates.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocus.h"
































void IInvestigationFocusState::SendActivateFPTriggers() // FUNCTION: SHH 0x10e74720
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}


























void IInvestigationFocusState::SendAllTriggers() // FUNCTION: SHH 0x10e74950
{
	SendActivateFPTriggers();
	SendDeactivateFPTriggers();
	SendSuccessTriggers();
}







































void IInvestigationFocusState::Display_InvitationTID() // FUNCTION: SHH 0x10e74c00
{
}








void IInvestigationFocusState::Remove_InvitationTID() // FUNCTION: SHH 0x10e74c10
{
}








void IInvestigationFocusState::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e74c20
{
}


















void IInvestigationFocusState::ProcessActionDelay(float elapsed) // FUNCTION: SHH 0x10e75490
{
	if (m_fDelayTimer > 0.0 && !m_bDelayPaused)
		m_fDelayTimer -= elapsed;
}



void IInvestigationFocusState::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e754e0
{
	TFocusPointGridLocationMessage* pLocation = rtti_cast<TFocusPointGridLocationMessage>(pMessage);
	if (pLocation)
		m_location = pLocation->m_location;
}

// FUNCTION: SHH 0x10e75e60 ??$rtti_cast@UTFocusPointGridLocationMessage@@@@YAPAUTFocusPointGridLocationMessage@@PAUTRTTI@@@Z

void IInvestigationFocusState::ReplicateTriggerList(TArray<IInstancePtr<IObject> >& dSrcTriggerList) // FUNCTION: SHH 0x10e75530
{
	m_dSuccessTriggerList.Clear();

	for (int i = 0; i < dSrcTriggerList.Length(); ++i)
		m_dSuccessTriggerList.Add(dSrcTriggerList.At(i));
}

#include "SHV_TBlurJitter.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e75c10 ?Add@?$TArray@UTBlurJitter@@@@QAEHABUTBlurJitter@@@Z
template int TArray<TBlurJitter>::Add(TBlurJitter const&);
// FUNCTION: SHH 0x10e76050 ?At@?$TArray@UTBlurJitter@@@@QAEAAUTBlurJitter@@H@Z
template TBlurJitter& TArray<TBlurJitter>::At(int);
// FUNCTION: SHH 0x10e76150 ?Expand@?$TArray@UTBlurJitter@@@@AAEXH@Z
template void TArray<TBlurJitter>::Expand(int);
// STUB: SHH 0x10e761f0 ?MoveToNewBuffer@?$TArray@UTBlurJitter@@@@AAEXXZ // TBlurJitter copy emission differs in the retail array move.
template void TArray<TBlurJitter>::MoveToNewBuffer();
// STUB: SHH 0x10e76270 ?SetAllocLength@?$TArray@UTBlurJitter@@@@QAEXH@Z // TBlurJitter copy emission differs in the retail array allocation.
template void TArray<TBlurJitter>::SetAllocLength(int);
// FUNCTION: SHH 0x10e763e0 ?Allocate@?$TArray@UTBlurJitter@@@@CAPAUTBlurJitter@@H@Z
template TBlurJitter* TArray<TBlurJitter>::Allocate(int);
// FUNCTION: SHH 0x10e76500 ?Erase@?$TArray@UTBlurJitter@@@@QAEXPAUTBlurJitter@@0@Z
template void TArray<TBlurJitter>::Erase(TBlurJitter*, TBlurJitter*);

// STUB: SHH 0x10e75ed0 ??0TBlurJitter@@QAE@ABU0@@Z // The generated TBlurJitter copy constructor lacks retail member-copy expansion.
// STUB: SHH 0x10e76430 ??$UninitializedCopy@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z // The TBlurJitter uninitialized copy takes a different member-copy path.
// STUB: SHH 0x10e76610 ??$Move@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z // The TBlurJitter move takes a different member-copy path.
// FUNCTION: SHH 0x10e766e0 ??4TBlurJitter@@QAEAAU0@ABU0@@Z
