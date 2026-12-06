#ifndef SHV_IINVESTIGATIONFOCUSSTATE_INSPECT_H
#define SHV_IINVESTIGATIONFOCUSSTATE_INSPECT_H

#include "SHV_IInvestigationFocusStates.h"
#include "StdMathMatrix.h"

struct IInvestigationFocusState_Inspect : public IInvestigationFocusState
{
	IInvestigationFocusState_Inspect();
	virtual void StartState() { m_eState = INSPECT_HAND_SETUP; } // FUNCTION: SHH 0x10e6ab60
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt();
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone() { return m_eState == INSPECT_DONE; } // FUNCTION: SHH 0x10e6ab80
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	void SetToRunOutsideOfInvestigation() { m_bOutsideOfInvestigation = true; }
	void SetObjectDistance(float fDist) { m_fObjectDistance = fDist; }
	void SetObjectRotation(float fXRot, float fYRot) { m_XInitialRot = fXRot; m_YInitialRot = fYRot; }
	void SetUIMode(bool bUIMode) { m_bUIMode = bUIMode; }
	void SetInspectFromInventory(bool bInspectFromInventory) { m_bInspectFromInventory = bInspectFromInventory; }
	int GetState() { return m_eState; }
	bool IsInspecting() const { return m_eState == INSPECT_ROTATE_OBJECT; }
	enum TInspectStateEnum
	{
		INSPECT_HAND_SETUP = 0,
		INSPECT_DELAY_FOR_HAND = 1,
		INSPECT_SCREEN_SETUP = 2,
		INSPECT_ROTATE_OBJECT = 3,
		INSPECT_BOOK_MODE_SETUP = 4,
		INSPECT_BOOK_MODE_FLIP_PAGES = 5,
		INSPECT_BOOK_MODE_EXIT = 6,
		INSPECT_ADD_TO_INVENTORY = 7,
		INSPECT_SCREEN_REMOVE = 8,
		INSPECT_EXIT = 9,
		INSPECT_DONE = 10,
	};
	enum TInspectExtraModeEnum
	{
		INSPECT_EXTRA_NONE = 0,
		INSPECT_EXTRA_INVENTORY = 1,
		INSPECT_EXTRA_BOOK = 2,
	};
private:
	IInvestigationFocusState_Inspect::TInspectExtraModeEnum m_eExtraMode;
	bool m_bNoBackup;
	bool m_bUIMode;
	bool m_bInspectFromInventory;
	float m_XInitialRot;
	float m_YInitialRot;
	float m_fObjectDistance;
	TMatrix4 m_SaveObjTM;
	IInvestigationFocusState_Inspect::TInspectStateEnum m_eState;
	float m_XRotCur;
	float m_YRotCur;
	float m_XRotRate;
	float m_YRotRate;
	float m_XRotTarget;
	float m_YRotTarget;
	float m_RotXVel;
	float m_RotYVel;
	static TIDString m_idsAddToInventoryMsg;
	static TIDString m_idsAddToInventoryMsg2;
	static TIDString m_idsBackMsg;
	bool m_bOutsideOfInvestigation;
	void SetCollision(bool bEnable, bool bKeyframe, bool bWake);
	void SaveObjTM();
	void RestorObjTM();
	void MoveObjectToScreen();
	void RestoreObjectToInvestigationScene(bool bUnGhost);
	void EnableScreenEffects();
	void DisableScreenEffects();
	void UpdateObjectRotation(float elapsed);
	void ResetRotation();
	void InviteToExtraAction();
	void RemoveInviteToExtraAction();
	void TakeItem();
};

#endif
