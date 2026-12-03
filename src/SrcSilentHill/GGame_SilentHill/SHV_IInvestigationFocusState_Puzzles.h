#ifndef SHV_IINVESTIGATIONFOCUSSTATE_PUZZLES_H
#define SHV_IINVESTIGATIONFOCUSSTATE_PUZZLES_H

#include "SHV_IInvestigationFocusStates.h"
#include "StdMathMatrix.h"
#include "../../SrcCore/GCore/GSound.h"
#include "SHV_IInvestigationFocusPointGrid.h"

struct TInvestigationFocusState_PuzzleDigitLock : public IInvestigationFocusState
{
protected:
	int m_numberOfSlots;
	int m_successSlot;
	int m_myID;
	int m_currentSlot;
	bool m_bLeftRight;
	float m_rotationTime;
	float m_timer;
	float unk120;
	float m_fTargetRotation;
	float m_fCurrentRotation;
	TMatrix4 m_sourceMatrix;
	TInvestigationInputEnum m_eInput;
	TString m_turnSound;
	GSound m_SndTurn;
public:
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void PuzzleControllerMessage(TPuzzleControllerMessage* pMessage);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputActivateThisFocusPoint();
	virtual bool IsCursorInBounds(int player);
	TInvestigationFocusState_PuzzleDigitLock() // STUB: SHH 0x10e61720 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
		: m_numberOfSlots(0), m_successSlot(0), m_myID(-1), m_currentSlot(0), m_bLeftRight(true),
		  m_timer(0.0f), unk120(m_timer), m_fTargetRotation(0.0f), m_fCurrentRotation(0.0f),
		  m_eInput(INPUT_NONE), m_turnSound(""), unk1A4(false)
	{
		m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_ROT_LOCK");
	}
protected:
	void TurnLockMechanism(bool bForward);
	void UpdateLockMechanism(float elapsed);
private:
	bool m_bUpdateInitialOrientation;
	bool unk1A4;
};

struct TInvestigationFocusState_PuzzleKeyPad : public IInvestigationFocusState
{
protected:
	bool m_bMoveDone;
public:
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Highlight();
	virtual void PuzzleControllerMessage(TPuzzleControllerMessage* pMessage);
	TInvestigationFocusState_PuzzleKeyPad() : m_bMoveDone(true) {}
};

struct TInvestigationFocusState_PuzzleBlockSlider : public IInvestigationFocusState
{
protected:
	bool m_bDone;
	bool m_bInAction;
	TInvestigationInputEnum m_eInput;
public:
	TInvestigationFocusState_PuzzleBlockSlider() : m_bDone(true), m_eInput(INPUT_NONE) {}
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void PuzzleControllerMessage(TPuzzleControllerMessage* pMessage);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputActivateThisFocusPoint();
};

struct TInvestigationFocusState_PuzzleWirePlacement : public IInvestigationFocusState
{
protected:
	bool m_bMoveDone;
public:
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Highlight();
	virtual void PuzzleControllerMessage(TPuzzleControllerMessage* pMessage);
	TInvestigationFocusState_PuzzleWirePlacement() : m_bMoveDone(true) {}
};

struct TPuzzleStateMachineMessage : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleStateMachineMessage, TRTTI) // shv_iinvestigationfocusstate_puzzles.h:20
}; // sizeof 0x4

struct TPuzzleDigitLockStateMachineMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleDigitLockStateMachineMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:75
	int m_id; /* +0x004 */
	bool m_bSolved; /* +0x008 */
}; // sizeof 0xC

struct TPuzzleDigitLockStateMachineMessageRequestID : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleDigitLockStateMachineMessageRequestID, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:82
	int m_id; /* +0x004 */
	bool m_bSolved; /* +0x008 */
}; // sizeof 0xC

struct TPuzzleKeypadStateMachineMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleKeypadStateMachineMessage, TPuzzleStateMachineMessage)
	TString m_value; /* +0x004 */
}; // sizeof 0x8

struct TPuzzleWireSwapActionMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleWireSwapActionMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:165
	TPuzzleWireSwapActionMessage() : m_bStartActionDelay(false) {} // shv_iinvestigationfocusstate_puzzles.h:166
	TXML2DGridLocation m_location; /* +0x004 */
	bool m_bStartActionDelay; /* +0x00C */
}; // sizeof 0x10

struct TPuzzleWireSwapSwitchMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleWireSwapSwitchMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:173
	TPuzzleWireSwapSwitchMessage() : m_bStartActionDelay(false) {} // shv_iinvestigationfocusstate_puzzles.h
	bool m_bStartActionDelay; /* +0x004 */
}; // sizeof 0x8

struct TPuzzleWireSwapActionDelayOverMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleWireSwapActionDelayOverMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:180
}; // sizeof 0x4

struct TPuzzleWireSwapHighlightMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleWireSwapHighlightMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:185
	TXML2DGridLocation m_location; /* +0x004 */
}; // sizeof 0xC

struct TPuzzleBlockSliderStateMachineMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleBlockSliderStateMachineMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:237
	TXML2DGridLocation m_from; /* +0x004 */
	TXML2DGridLocation m_to; /* +0x00C */
}; // sizeof 0x14

struct TPuzzleBlockSliderHighlightStateMachineMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleBlockSliderHighlightStateMachineMessage, TPuzzleStateMachineMessage)
	TXML2DGridLocation m_location; /* +0x004 */
}; // sizeof 0xC

struct TPuzzleBlockSliderInteruptStateMachineMessage : public TPuzzleStateMachineMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPuzzleBlockSliderInteruptStateMachineMessage, TPuzzleStateMachineMessage) // shv_iinvestigationfocusstate_puzzles.h:250
}; // sizeof 0x4

#endif
