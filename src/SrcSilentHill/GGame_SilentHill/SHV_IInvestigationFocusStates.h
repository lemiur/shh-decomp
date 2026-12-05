#ifndef SHV_IINVESTIGATIONFOCUSSTATES_H
#define SHV_IINVESTIGATIONFOCUSSTATES_H

#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationFocusPointGrid.h"
#include "SHV_TBlurJitter.h"
#include "StdIDString.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TRGB;
struct TScriptDef;
struct TPuzzleControllerMessage;
struct TBlurJitter;



struct IInvestigationFocusState
{
	inline IInvestigationFocusState(); // FUNCTION: SHH 0x10e614d0
	TIDString* GetInvitationTID() { return &m_tidInvitation; }
	void SetInvitationTID(TIDString tid) { m_tidInvitation = tid; }
	void SetFocusPoint(IInvestigationFocusPoint* pFP) { m_pFP = pFP; }
	void SetObject(IObject* pObj);
	IObject* GetObject() { return m_pObject.GetPtr(); } // shv_iinvestigationfocusstates.h:38
	bool HasObjectAttached() { return m_pObject.GetPtr() != 0; }
	void HighlightAdditionalObjects(float elapsed, const TRGB& color);
	virtual void Init();
	virtual void StartState() = 0;
	virtual void NextState(TInvestigationInputEnum) = 0;
	virtual bool ProcessInterrupt() = 0;
	virtual void ProcessState(TInvestigationInputEnum, float) = 0;
	virtual bool IsDone() { return true; } // FUNCTION: SHH 0x10e616a0
	virtual void Prop_Serialize(TScriptDef*) = 0;
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual bool CheckForExternalActions() { return false; } // FUNCTION: SHH 0x10e616b0
	virtual void SendActivateFPTriggers();
	virtual void SendDeactivateFPTriggers();
	virtual void SendSuccessTriggers();
	virtual void SendAllTriggers();
	virtual void Display_InvitationTID();
	virtual void Remove_InvitationTID();
	virtual void Remove_AllMessageTIDs();
	virtual void Highlight() {} // FUNCTION: SHH 0x10e616c0
	void SetPerformAction(bool bPerformAction) { m_bPerformAction = bPerformAction; }
	virtual void PuzzleControllerMessage(TPuzzleControllerMessage* pMessage);
	void ReplicateTriggerList(TArray<IInstancePtr<IObject> >& dSrcTriggerList);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum) { return false; } // FUNCTION: SHH 0x10e616d0
	virtual bool DoesThisInputActivateThisFocusPoint() { return false; } // FUNCTION: SHH 0x10e616f0
	virtual bool IsCursorInBounds(int) { return false; } // FUNCTION: SHH 0x10e61700
	void SetActionDelay(float actionDelay) { m_fActionDelay = actionDelay; m_fDelayTimer = actionDelay; }
	void SetExitDelay(float exitDelay) { m_fExitDelay = exitDelay; m_fDelayTimer = exitDelay; }
	void StartActionDelay() { m_fDelayTimer = m_fActionDelay; m_bDelayPaused = false; }
	void ProcessActionDelay(float elapsed);
	void SetActionDelayPaused(bool);
	bool ActionDelayOver() { return m_fDelayTimer <= 0.0; }
	bool ActionDelayPaused();
	bool InActionDelay();
	const TXML2DGridLocation& GetLocation() { return m_location; }

	IInvestigationFocusPoint* m_pFP;
	IInstancePtr<IObject> m_pObject;
	bool m_bDeactivateSelf;
	TIDString m_tidInvitation;
	float m_fDelayTimer;
	bool m_bPerformAction;
	bool m_bDelayPaused;
	TXML2DGridLocation m_location;
	TArray<TIDString> unk2C; // PC-only invitation strings
	TArray<TBlurJitter> m_dBlurJitters;
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dSuccessActivateFPList;
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dSuccessDeactivateFPList;
	TArray<IInstancePtr<IObject> > m_dSuccessTriggerList;
	float m_fActionDelay;
	float m_fExitDelay;
	TArray<IInstancePtr<IObject> > m_dAdditionalHighlightObjects;
	IInstancePtr<IObject> m_pAttachTo;
	TIDString m_idsAttachPntName;
};

inline IInvestigationFocusState::IInvestigationFocusState()
	: m_pFP(0), m_pObject(0), m_bDeactivateSelf(false), m_tidInvitation(""), m_fDelayTimer(0.0f),
	  m_bPerformAction(true), m_bDelayPaused(false), m_fActionDelay(0.0f), m_fExitDelay(0.0f),
	  m_pAttachTo(0), m_idsAttachPntName("")
{
}

#endif
