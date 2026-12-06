#ifndef SHV_IINVESTIGATIONFOCUS_H
#define SHV_IINVESTIGATIONFOCUS_H

#include "SHV_IInvestigationFocusState_Inspect.h"
#include "SHV_IInvestigationFocusState_Move.h"
#include "SHV_IInvestigationFocusState_Take.h"
#include "SHV_IInvestigationFocusState_Place.h"
#include "SHV_IInvestigationFocusState_Examine.h"
#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "../../SrcCore/GCore/GObjects/IEntity.h"

struct IInvestigationFocusPoint : public IEntity
{
	INSTANCE_DECLARE(IInvestigationFocusPoint, IEntity, true) // FUNCTION: SHH 0x10e618d0 // FUNCTION: SHH 0x10e61900 // FUNCTION: SHH 0x10e61990 // FUNCTION: SHH 0x10e619c0 // FUNCTION: SHH 0x10e619e0
	enum TIPActionEnum
	{
		TYPE_NONE = -1,
		TYPE_INSPECT = 0,
		TYPE_EXAMINE = 1,
		TYPE_MOVE = 2,
		TYPE_TAKE = 3,
		TYPE_PLACE = 4,
		TYPE_INTERACT = 5,
		TYPE_PUZZLE_KEYPAD = 6,
		TYPE_PUZZLE_LOCK_DIGIT = 7,
		TYPE_PUZZLE_BLOCK_SLIDER = 8,
		TYPE_PUZZLE_WIRE_SWAP = 9,
		TYPE_PUZZLE_BOOK = 10,
		TYPE_MAX = 11,
	};
	IInvestigationFocusPoint();
	void CreateStateMachine();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void WakeUp();
	virtual void Sleep();
	virtual void Ghost();
	virtual void UnGhost();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void Serialize(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes);
	TIDString* GetInvitationTID() { return m_pStateMachine ? m_pStateMachine->GetInvitationTID() : 0; }
	virtual void SetInvitation(TIDString invitation) { if (m_pStateMachine) m_pStateMachine->SetInvitationTID(invitation); } // FUNCTION: SHH 0x10e619f0
	virtual void DisplayInvitation();
	virtual void RemoveInvitation();
	virtual void RemoveAllMessages();
	IInvestigationFocusPoint::TIPActionEnum GetAction() { return m_eAction; }
	void ConvertToAction(IInvestigationFocusPoint::TIPActionEnum eNewAction, bool bSetForTransitionBack);
	void SetAction(IInvestigationFocusPoint::TIPActionEnum action);
	void HandleTakePlaceSerialize();
	void PerformAction();
	void SetInvestigationObject(IInvestigation* pObject);
	bool CheckForExternalActions();
	virtual void Trigger();
	virtual void UnTrigger();
	void Deactivate();
	void Activate();
	bool IsActive();
	bool IsPerformingAction();
	void AttachItem(IInstancePtr<IObject>);
	bool HasItemAttached();
	IInvestigationFocusState* GetState();
	bool IsPuzzle();
	void SetActionDelay(float actionDelay);
	void SetExitDelay(float exitDelay);
	void PlayerInput(TInvestigationInputEnum input);
	void SystemInput_Interrupt();
	void SetPerformAction(bool bPerformAction) { m_pStateMachine->SetPerformAction(bPerformAction); }
	bool IsPreformingAction();
	void HighlightFocusPoint() { m_pStateMachine->Highlight(); }
	bool IsThisInputConsumed(TInvestigationInputEnum input);
	bool DoesThisInputActivateThisFocusPoint();
	IInvestigation* GetInvestigationObject() { return m_pInvestigationObject.GetPtr(); }
	void SwitchedStates() { m_bSwitchedStates = true; }
	TInvestigationInputEnum GetInput() const;
protected:
	TInvestigationInputEnum m_input;
	IInvestigationFocusPoint::TIPActionEnum m_eAction;
	bool m_bActive;
	TArray<IInstancePtr<IObject> > m_dActionTriggerList;
	bool m_bSwitchedStates;
	bool m_bPerformingAction;
	IInstancePtr<IInvestigation> m_pInvestigationObject;
	IInvestigationFocusState* m_pStateMachine;
	IInvestigationFocusState_Inspect m_InspectStateMachine;
	IInvestigationFocusState_Move m_MovementStateMachine;
	IInvestigationFocusState_Take m_TakeStateMachine;
	IInvestigationFocusState_Place m_PlacementStateMachine;
	IInvestigationFocusState_Examine m_ExamineStateMachine;
	TInvestigationFocusState_PuzzleKeyPad m_puzzleKeyPadStateMachine;
	TInvestigationFocusState_PuzzleBlockSlider m_puzzleBlockSliderStateMachine;
	TInvestigationFocusState_PuzzleDigitLock m_puzzleDigitLockStateMachine;
	TInvestigationFocusState_PuzzleWirePlacement m_puzzleWireSwapStateMachine;
	int m_nDisplayCount;
	bool IsActionDone();
	void CompleteAction();
	void SendActionTriggers();
};

#define SHV_IINVESTIGATIONFOCUS_DEFINED
#endif
