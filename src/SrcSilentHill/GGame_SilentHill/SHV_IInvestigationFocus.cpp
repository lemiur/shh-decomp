#include "SHV_IInvestigationFocus.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "InstanceManager.h"













INSTANCE_IMPLEMENT(IInvestigationFocusPoint, IEntity) // FUNCTION: SHH 0x10e5f580 // FUNCTION: SHH 0x10e5f590 // FUNCTION: SHH 0x10e5f5a0 // FUNCTION: SHH 0x10e5f5b0 // FUNCTION: SHH 0x10e5f5c0




















IInvestigationFocusPoint::IInvestigationFocusPoint() // STUB: SHH 0x10e5f600 // Open. The three inlined puzzle-state constructors place their this temporaries at different frame offsets.
	: m_input(INPUT_NONE), m_eAction(TYPE_EXAMINE), m_bActive(false), m_bSwitchedStates(false),
	  m_bPerformingAction(false), m_pInvestigationObject(0), m_pStateMachine(0), m_nDisplayCount(0)
{
	m_dActionTriggerList.Clear();
}


































































































































































































































































































void IInvestigationFocusPoint::CompleteAction() // FUNCTION: SHH 0x10e60420
{
	m_bPerformingAction = false;
}









void IInvestigationFocusPoint::Trigger() // FUNCTION: SHH 0x10e60480
{
	Parent::Trigger();
	Activate();
}
void IInvestigationFocusPoint::UnTrigger() // FUNCTION: SHH 0x10e604a0
{
	Parent::UnTrigger();
	Deactivate();
}
void IInvestigationFocusPoint::Ghost() // FUNCTION: SHH 0x10e604c0
{
	Deactivate();
}











void IInvestigationFocusPoint::Deactivate() // FUNCTION: SHH 0x10e60530
{
	m_bActive = false;
}

void IInvestigationFocusPoint::Activate() // FUNCTION: SHH 0x10e60550
{
	m_bActive = true;
}

bool IInvestigationFocusPoint::IsActive() // FUNCTION: SHH 0x10e60570
{
	return m_bActive;
}

bool IInvestigationFocusPoint::IsPerformingAction() // FUNCTION: SHH 0x10e60590
{
	return m_bPerformingAction;
}







bool IInvestigationFocusPoint::HasItemAttached() // FUNCTION: SHH 0x10e60620
{
	return m_pStateMachine->HasObjectAttached();
}

IInvestigationFocusState* IInvestigationFocusPoint::GetState() // FUNCTION: SHH 0x10e60650
{
	return m_pStateMachine;
}

void IInvestigationFocusPoint::PlayerInput(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e60670
{
	m_input = input;
}

void IInvestigationFocusPoint::SystemInput_Interrupt() // FUNCTION: SHH 0x10e60690
{
	m_input = INPUT_INTERRUPT;
}












bool IInvestigationFocusPoint::IsPuzzle() // FUNCTION: SHH 0x10e60760
{
	if (m_eAction == TYPE_PUZZLE_LOCK_DIGIT || m_eAction == TYPE_PUZZLE_BOOK
		|| m_eAction == TYPE_PUZZLE_BLOCK_SLIDER || m_eAction == TYPE_PUZZLE_WIRE_SWAP
		|| m_eAction == TYPE_PUZZLE_KEYPAD)
		return true;
	return false;
}


























































































void IInvestigationFocusPoint::SetAction(TIPActionEnum action) // FUNCTION: SHH 0x10e60a50
{
	m_eAction = action;
}











































const char* IInvestigationFocusPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e60de0
{
	return "TriggerBound";
}

void IInvestigationFocusPoint::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10e60df0
{
	Parent::UpdateIDLinks(aIDLinkHash, nUpdateTypes);
}











void IInvestigationFocusPoint::DisplayInvitation() // FUNCTION: SHH 0x10e60e60
{
}





void IInvestigationFocusPoint::RemoveInvitation() // FUNCTION: SHH 0x10e60e70
{
}






void IInvestigationFocusPoint::RemoveAllMessages() // FUNCTION: SHH 0x10e60e80
{
}





// STUB: SHH 0x10e61aa0 ??_GIInvestigationFocusPoint@@UAEPAXI@Z // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61ed0 ??1IInvestigationFocusPoint@@UAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.


// STUB: SHH 0x10e61ae0 ??1IInvestigationFocusState_Inspect@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61b10 ??1IInvestigationFocusState_Move@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61bb0 ??1IInvestigationFocusState_Take@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61c50 ??1IInvestigationFocusState_Place@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61d80 ??1IInvestigationFocusState_Examine@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61db0 ??1TInvestigationFocusState_PuzzleKeyPad@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61de0 ??1TInvestigationFocusState_PuzzleBlockSlider@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61e10 ??1TInvestigationFocusState_PuzzleDigitLock@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.
// STUB: SHH 0x10e61ea0 ??1TInvestigationFocusState_PuzzleWirePlacement@@QAE@XZ // Open. The base-state destructor call and its declined inline frame differ from retail.

// FUNCTION: SHH 0x10e62160 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateInstance();
// FUNCTION: SHH 0x10e622e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IInvestigationFocusPoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e62310 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateDefaultInstance();
