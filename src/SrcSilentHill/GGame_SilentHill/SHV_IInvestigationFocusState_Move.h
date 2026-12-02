#ifndef SHV_IINVESTIGATIONFOCUSSTATE_MOVE_H
#define SHV_IINVESTIGATIONFOCUSSTATE_MOVE_H

#include "SHV_IInvestigationFocusStates.h"
#include "StdMathMatrix.h"
#include "../../SrcCore/GCore/GSound.h"

struct IInvestigationFocusState_Move : public IInvestigationFocusState
{
	IInvestigationFocusState_Move();
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputActivateThisFocusPoint();
	IInstancePtr<IInvestigationFocusPoint> GetTargetFP();
private:
	IInstancePtr<IInvestigationFocusPoint> m_pTargetFP;
	float m_fMovementTime;
	TString m_movementSound;
	enum TMoveStateEnum
	{
		MOVE_WAITING_FOR_ACTION = 0,
		MOVE_DELAY_ACTION = 1,
		MOVE_START_MOVE = 2,
		MOVE_MOVING_ITEM = 3,
		MOVE_DONE_MOVING_ITEM = 4,
	};
	IInvestigationFocusState_Move::TMoveStateEnum m_eState;
	TMatrix4 m_targetmat;
	float m_fTweenTime;
	GSound m_SndMovement;
	bool TweenToTarget(float elapsed);
	void StartMoveToTarget();
};

#endif
