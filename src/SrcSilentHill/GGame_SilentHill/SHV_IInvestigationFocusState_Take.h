#ifndef SHV_IINVESTIGATIONFOCUSSTATE_TAKE_H
#define SHV_IINVESTIGATIONFOCUSSTATE_TAKE_H

#include "SHV_IInvestigationFocusStates.h"
#include "../../SrcCore/GCore/GSound.h"

struct IInvestigationFocusState_Take : public IInvestigationFocusState
{
	IInvestigationFocusState_Take();
	virtual void Init();
	virtual void StartState() {} // FUNCTION: SHH 0x10e74400
	virtual void NextState(TInvestigationInputEnum input) {} // FUNCTION: SHH 0x10e74410
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual bool IsDone();
	void SwitchToPlaceWhenDone() { m_bSwitchToPlaceWhenDone = true; }
	bool WillSwitchToPlaceWhenDone() { return m_bSwitchToPlaceWhenDone; }
	void SetHoldInHand(const bool bState) { m_bHoldInHand = bState; }
	void Detach();
	GSound m_SndTake;
private:
	void FinishAction();
	bool m_bSwitchToPlaceWhenDone;
	bool m_bJustLoaded;
	bool m_bHoldInHand;
	IInstancePtr<IInvestigationFocusPoint> m_pForcePassHighlight;
	TString m_takeSound;
	enum TTakeStateEnum
	{
		TAKE_DELAY_ACTION_START = 0,
		TAKE_DELAY_ACTION = 1,
		TAKE_ACTION = 2,
		TAKE_DELAY_COMPLETION = 3,
		TAKE_DELAY_DONE = 4,
	};
	IInvestigationFocusState_Take::TTakeStateEnum m_eState;
};

#endif
