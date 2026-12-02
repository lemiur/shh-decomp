#ifndef SHV_IINVESTIGATIONFOCUSSTATE_PUZZLES_H
#define SHV_IINVESTIGATIONFOCUSSTATE_PUZZLES_H

#include "SHV_IInvestigationFocusStates.h"
#include "StdMathMatrix.h"
#include "../../SrcCore/GCore/GSound.h"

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

#endif
