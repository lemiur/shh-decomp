#ifndef SHV_IINVESTIGATION_BASE_H
#define SHV_IINVESTIGATION_BASE_H
#include "SHV_CharClassNames.h"
#include "StdString.h"
#include "../../SrcCore/GCore/GObjects/ITriggerSequence.h"

struct TScriptDef;

struct TInvestigationAnimationEvent {
	TInvestigationAnimationEvent(); // shv_iinvestigation.cpp:2368
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_iinvestigation.cpp:2374
	TSequenceController m_controller; /* +0x000 */
	float m_TweenValue; /* +0x014 */
	TString m_LimitToChar; /* +0x018 */
}; // sizeof 0x1C

enum TInvestigationInputEnum
{
	INPUT_NONE,
	INPUT_INTERRUPT,
	INPUT_ACTION2,
	INPUT_ACTION,
	INPUT_BACK,
	INPUT_LSTICK_UP,
	INPUT_LSTICK_DN,
	INPUT_LSTICK_LT,
	INPUT_LSTICK_RT,
	INPUT_LDPAD_UP,
	INPUT_LDPAD_DN,
	INPUT_LDPAD_LT,
	INPUT_LDPAD_RT,
	INPUT_RSTICK_UP,
	INPUT_RSTICK_DN,
	INPUT_RSTICK_LT,
	INPUT_RSTICK_RT
};

enum E_DIRECTION
{
	NONE = 0,
	UP = 1,
	DOWN = 2,
	LEFT = 3,
	RIGHT = 4,
};

#endif

#ifndef SHV_IINVESTIGATION_H
#if !defined(SHV_IINVESTIGATIONFOCUS_H) && !defined(SHV_IINVESTIGATIONFOCUSSTATES_H) && !defined(SHV_IINVESTIGATIONFOCUSSTATE_PUZZLES_H)
#include "SHV_IInvestigationFocus.h"
#endif

#ifdef SHV_IINVESTIGATIONFOCUS_DEFINED
#define SHV_IINVESTIGATION_H

#include "../../SrcCore/GCore/GObjects/ITrigger.h"
#include "SHV_TInvitationManager.h"
#include "SHV_TFlashlight.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "StdList.h"

struct IWeapon;
struct TScriptMessage;
struct IInvestigationPuzzleController;
struct TGMMesh;

struct IInvestigation : public ITriggerBound /* +0x0 */ {
	friend struct IInvestigationFocusState_Place;
	INSTANCE_DECLARE(IInvestigation, ITriggerBound, true)
	IInvestigation(); // shv_iinvestigation.cpp:116
	virtual ~IInvestigation(); // override, shv_iinvestigation.cpp:131
	virtual void PreCache(); // override, shv_iinvestigation.cpp:2323
	virtual void SerializeProperties(TArchive& aArchive); // override, shv_iinvestigation.cpp:370
	virtual void Prop_Serialize(); // override, shv_iinvestigation.cpp:378
	virtual void Serialize(TArchive& aArchive); // override, shv_iinvestigation.cpp:365
	virtual bool Init(); // override, shv_iinvestigation.cpp:318
	virtual void InitInLevel(); // override, shv_iinvestigation.cpp:436
	virtual void HasBeenTriggered(); // override, shv_iinvestigation.cpp:664
	virtual void HasBeenUnTriggered(); // override, shv_iinvestigation.cpp:696
	virtual void Tick(const TGTickParams& params); // override, shv_iinvestigation.cpp:717
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_iinvestigation.cpp:759
	virtual void Ghost(); // override, shv_iinvestigation.cpp:801
	virtual void UnGhost(); // override, shv_iinvestigation.cpp:806
	virtual bool IsInventoryWheelAllowed() { return !m_PuzzleController; } // FUNCTION: SHH 0x10e5bcc0
	void ActivateTick(); // shv_iinvestigation.cpp:833
	void DeactivateTick(); // shv_iinvestigation.cpp:838
	static IInvestigation* GetActiveInvestigation(); // shv_iinvestigation.cpp:63
	static bool AnInvestigationIsActive() { return s_m_dActiveInvestigations.Length() > 0; } // shv_iinvestigation.h:63
	static bool IsCurrentInvestigationInviting() { if (s_m_dActiveInvestigations.Length() == 0) return false; return s_m_dActiveInvestigations.GetFirstItem()->InvitingOrOff(); } // shv_iinvestigation.h:64 // FUNCTION: SHH 0x10d8c410
	static bool IsCurrentInvestigationEntering();
	static bool DoesCurrentInvestigationAllowInventory() { if (s_m_dActiveInvestigations.Length() == 0) return true; return s_m_dActiveInvestigations.GetFirstItem()->IsInventoryWheelAllowed(); } // shv_iinvestigation.h:67 // FUNCTION: SHH 0x10dc0110
	static bool CanUseItemNow(); // shv_iinvestigation.cpp:141
	static bool UseItemExternally(IWeapon* pItem); // shv_iinvestigation.cpp:166
	static bool UseItem(IWeapon* pItem); // shv_iinvestigation.cpp:235
	static bool PlaceItem(IWeapon* pItem); // shv_iinvestigation.cpp:287
	bool CharacterStatePreventsEntry(); // shv_iinvestigation.cpp:2336
	short GetSequenceIndex(int index); // shv_iinvestigation.cpp:2159
	int GetSequenceTweenTicks(int index); // shv_iinvestigation.cpp:2170
	void SetSequenceTweenTicks(int index, int tween); // shv_iinvestigation.cpp:2181
	int CurrentIndex() const { return m_CurrentIndex; } // shv_iinvestigation.h:81
	bool IsSequenceTransitionRequested() { bool bTransSeq = m_bTransSeq; m_bTransSeq = false; return bTransSeq; } // shv_iinvestigation.h:82
	void PlayerInput_Action(); // shv_iinvestigation.cpp:1363
	void PlayerInput_Action2(); // shv_iinvestigation.cpp:1373
	void PlayerInput_Back(); // shv_iinvestigation.cpp:1383
	void SystemInput_Interrupt(); // shv_iinvestigation.cpp:1514
	bool InvitationActive() { return m_eState == INVESTIGATION_STATE_INVITATION_STANDS; } // shv_iinvestigation.h:89
	bool PreInvitationActive() { return m_eState == INVESTIGATION_STATE_INVITE; } // shv_iinvestigation.h:90
	bool IsInviting() { return InvitationActive() || PreInvitationActive(); } // shv_iinvestigation.h:91
	bool InvitingOrOff() { return IsInviting() || m_eState == INVESTIGATION_STATE_OFF || m_eState == INVESTIGATION_STATE_EXIT; } // shv_iinvestigation.h:92 // FUNCTION: SHH 0x10d8c480
	bool IsEntering();
	bool IsActingOnAction();
	IInvestigationFocusPoint* GetActiveFocusPoint() { return m_pActiveFocusPoint; } // shv_iinvestigation.h:97
	bool HasActiveFocusPoint() { return m_pActiveFocusPoint && m_pActiveFocusPoint->IsActive(); } // shv_iinvestigation.h:98
	IInvestigationFocusPoint::TIPActionEnum GetActiveFocusPointAction(); // shv_iinvestigation.cpp:1825
	bool IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint); void SelectNewFocus(IInvestigationFocusPoint* pObj); // shv_iinvestigation.cpp:1773
	bool IsGrabInitiated(); // shv_iinvestigation.cpp:1834
	bool IsGrabDone(); // shv_iinvestigation.cpp:1852
	bool IsSwipeInitiated(); // shv_iinvestigation.cpp:1866
	bool IsInvitingToFocusPoint() { return m_eState == INVESTIGATION_STATE_INVITE_TO_ACTION_POINT || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS; } // shv_iinvestigation.h:105
	bool IsOverInteractionTarget() { return IsInvitingToFocusPoint() || m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION; } // shv_iinvestigation.h:107
	bool IsPuzzleActive() { return m_eState == INVESTIGATION_STATE_BEGIN_FIRST_PERSON || m_eState == INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON || m_eState == INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS || m_eState == INVESTIGATION_STATE_INVITE_TO_ACTION_POINT || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS || m_eState == INVESTIGATION_STATE_FP_CONSUME_ACTION || m_eState == INVESTIGATION_STATE_PERFORM_ACTION || m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION || m_eState == INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION || m_eState == INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION; } // shv_iinvestigation.h:110 // FUNCTION: SHH 0x10e96b90
	void SetPerformAction(bool bPerformAction); // shv_iinvestigation.cpp:2192
	virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // vtbl slot 157, shv_iinvestigation.cpp:2201
	IInvestigationPuzzleController* GetPuzzleController() { return m_PuzzleController.GetPtr(); } // shv_iinvestigation.h:126
	void AddFocusPoint(IInvestigationFocusPoint* pFP); // shv_iinvestigation.cpp:2298
	void SetActionDelay(float actionDelay); // shv_iinvestigation.cpp:2307
	void SetExitDelay(float exitDelay); // shv_iinvestigation.cpp:2315
	void SetInputLockoutTimer() { m_fSelectionLockoutTimer = 0.17f; } // shv_iinvestigation.h:133
	void SetFixedCameraView(bool);
	void GhostAllPlacedItems(); // shv_iinvestigation.cpp:2353
	TInvitationManager m_InvitationMgr; /* +0x370 */
	enum TInvestigationStateEnum {
		INVESTIGATION_STATE_OFF = 0,
		INVESTIGATION_STATE_INVITE = 1,
		INVESTIGATION_STATE_ITEM_PLACED_EXTERNALLY = 2,
		INVESTIGATION_STATE_INVITATION_STANDS = 3,
		INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION = 4,
		INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION = 5,
		INVESTIGATION_STATE_INVITATION_EXIT = 6,
		INVESTIGATION_STATE_SURPRISE = 7,
		INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END = 8,
		INVESTIGATION_STATE_BEGIN_FIRST_PERSON = 9,
		INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON = 10,
		INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS = 11,
		INVESTIGATION_STATE_INVITE_TO_ACTION_POINT = 12,
		INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS = 13,
		INVESTIGATION_STATE_FP_CONSUME_ACTION = 14,
		INVESTIGATION_STATE_PERFORM_ACTION = 15,
		INVESTIGATION_STATE_WAIT_FOR_ACTION = 16,
		INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION = 17,
		INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION = 18,
		INVESTIGATION_STATE_END_FIRST_PERSON = 19,
		INVESTIGATION_STATE_EXIT = 20,
		INVESTIGATION_STATE_MAX = 21,
	};
	enum TInvestigationFPSelectModeEnum {
		FP_SELECTION_MODE_LOOK = 0,
		FP_SELECTION_MODE_LEFT_STICK_GRID = 1,
		FP_SELECTION_MODE_LEFT_STICK_DIRECTION = 2,
		FP_SELECTION_MODE_RIGHT_STICK = 3,
	};
	enum TInvestigationMessageEnum {
		INVITE_TO_INVESTIGATE = 0,
		INVITE_TO_ACTION = 1,
	};
private:
	IInvestigation::TInvestigationStateEnum m_eState; /* +0x394 */
	bool m_bInterrupted; /* +0x398 */
	bool CharWithinAcceptableAngle(); // shv_iinvestigation.cpp:1183
	void PlayerInput_SetLStickInputFromDirection(E_DIRECTION dir); // shv_iinvestigation.cpp:1396
	void PlayerInput_SetRStickInputFromDirection(E_DIRECTION dir); // shv_iinvestigation.cpp:1418
	void PlayerInput_LDPadInputFromDirection(E_DIRECTION dir); // shv_iinvestigation.cpp:1440
	void PlayerInput_LStick(E_DIRECTION dir); // shv_iinvestigation.cpp:1462
	void PlayerInput_RStick(E_DIRECTION dir); // shv_iinvestigation.cpp:1487
	void PlayerInput_DPad(E_DIRECTION dir); // shv_iinvestigation.cpp:1499
	static void SetActiveInvestigation(IInvestigation* pInvestigation); // shv_iinvestigation.cpp:72
	static void RemoveActiveInvestigation(IInvestigation* pInvestigation); // shv_iinvestigation.cpp:78
	bool CurrentlyActive() { return GetActiveInvestigation() == this; } // shv_iinvestigation.h:201
	IInvestigation::TInvestigationStateEnum NextState(); // shv_iinvestigation.cpp:533
	void ProcessState(float elapsed); // shv_iinvestigation.cpp:844
	unsigned int NumActiveFocusPoints(); // shv_iinvestigation.cpp:2036
	unsigned int GetActiveFocusPoints(TArray<IInvestigationFocusPoint *>& active); // shv_iinvestigation.cpp:2052
	IInvestigationFocusPoint* GetNearestToCameraAim(TArray<IInvestigationFocusPoint *>& active); // shv_iinvestigation.cpp:2076
	void SelectNewFocusBasedOnLocation(); // shv_iinvestigation.cpp:1530
	void SelectNewFocusBasedOnCursor(); void SelectNewFocusBasedOnStick(); // shv_iinvestigation.cpp:1637
	void WakeAllFocusPoints(); // shv_iinvestigation.cpp:1796
	void SleepAllFocusPoints(); // shv_iinvestigation.cpp:1806
	void DisableAllFocusPoints(); // shv_iinvestigation.cpp:1815
	void Character_StopHeadTracking(); // shv_iinvestigation.cpp:1220
	void Character_StartHeadTracking(); // shv_iinvestigation.cpp:1236
	void Character_InformOfInvitation(); // shv_iinvestigation.cpp:1194
	void Character_SetInvestigationBound(IInvestigation* ptr); // shv_iinvestigation.cpp:1200
	void Character_ClearInvestigationBound(); // shv_iinvestigation.cpp:1206
	void Character_BeginTween(); // shv_iinvestigation.cpp:1250
	void Character_EndTween(); // shv_iinvestigation.cpp:1269
	bool Character_IsTweenDone();
	bool Camera_IsTweenDone(); // shv_iinvestigation.h:225
	bool FindActiveFocusPoint(bool bSelectClosestToCamera); // shv_iinvestigation.cpp:1306
	void SendSurpriseTriggers(); // shv_iinvestigation.cpp:1873
	void SendExitTriggers(); // shv_iinvestigation.cpp:1885
	void HideInactiveInvitations(); // shv_iinvestigation.cpp:1897
	void HideAllInvitations(); // shv_iinvestigation.cpp:1910
	void DisplayInvitation(IInvestigation::TInvestigationMessageEnum eMsg); // shv_iinvestigation.cpp:1921
	void RemoveInvitation(); // shv_iinvestigation.cpp:1944
	void StartFirstPersonCamera(); // shv_iinvestigation.cpp:1972
	void RestoreCamera(); // shv_iinvestigation.cpp:1967
	void StartFlashlight(); // shv_iinvestigation.cpp:1980
	void StopFlashlight(); // shv_iinvestigation.cpp:2011
	bool HandleInterrupt(); // shv_iinvestigation.cpp:455
	bool PerformAction(); // shv_iinvestigation.cpp:2110
	bool CheckForExternalActions(); // shv_iinvestigation.cpp:2120
	bool CheckForInterruption(); // shv_iinvestigation.cpp:2129
	void CheckForCharacterNotTouchingBound(); // shv_iinvestigation.cpp:2138
	void QueueItemForFP(IWeapon* pItem) { m_pItemQueuedForFP = pItem; } // shv_iinvestigation.h:249
	void SetNewActiveFP(IInvestigationFocusPoint* pNewFP); // shv_iinvestigation.cpp:1286
	bool UpdateActiveFPAction(); // shv_iinvestigation.cpp:1294
	bool ActiveFPHasChanged(); // shv_iinvestigation.h:253
	void AcceptNewFP(); // shv_iinvestigation.h:254
	bool UseItemOnAllFP(IWeapon* pItem); // shv_iinvestigation.cpp:196
	static TSList<IInvestigation *> s_m_dActiveInvestigations;
	IInvestigationFocusPoint::TIPActionEnum m_highlightedAction; /* +0x39C */
	IInvestigationFocusPoint::TIPActionEnum m_lastHighlightedAction; /* +0x3A0 */
	IInvestigationFocusPoint* m_pActiveFocusPoint; /* +0x3A4 */
	IInvestigationFocusPoint* m_pLastFP; /* +0x3A8 */
	TInvestigationInputEnum m_input; /* +0x3AC */
	TIDString m_idsInvitationMsg; /* +0x3B0 */
	static TIDString m_idsScriptFn_Start;
	float m_fFocusAngleCOS; /* +0x3BC */
	TFlashlightProperties m_SavedLightProps; /* +0x3C0 */
	bool m_bPrevFlashlightState; /* +0x414 */
	bool m_bFlashlightStateSaved; /* +0x415 */
	float m_fSelectionLockoutTimer; /* +0x418 */
	IInvestigation::TInvestigationFPSelectModeEnum m_FocusPointSelectionMode; /* +0x41C */
	bool m_bFixedCameraView; /* +0x420 */
	int m_CurrentIndex; /* +0x424 */
	bool m_bTransSeq; /* +0x428 */
	bool m_bPlayerPositioned; /* +0x429 */
	TMatrix4 m_SavePlayerMtx; /* +0x430 */
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dPointsOfFocus; /* +0x470 */
	TArray<IInstancePtr<IObject> > m_dSurpriseTriggerList; /* +0x490 */
	TArray<IInstancePtr<IObject> > m_dExitTriggerList; /* +0x4B0 */
	bool m_bAllowStand; /* +0x4D0 */
	bool m_bAllowCrouch; /* +0x4D1 */
	bool m_bAllowKneel; /* +0x4D2 */
	float m_fFocusAngle; /* +0x4D4 */
	int m_nLightBrightness; /* +0x4D8 */
	int m_nAcceptanceAngle; /* +0x4DC */
	TGMMeshSpec m_RiggingMeshSpec; /* +0x4E0 */
	TArray<TInvestigationAnimationEvent> m_dSequences; /* +0x538 */
	IInstancePtr<IInvestigationPuzzleController> m_PuzzleController; /* +0x558 */
	int m_nCountDown; /* +0x55C */
	IWeapon* m_pItemQueuedForFP; /* +0x560 */
public:
	static bool m_bShowRig;
	TGMMesh* m_pRigMesh; /* +0x564 */
}; // sizeof 0x570

inline void IInvestigationFocusPoint::SetInvestigationObject(IInvestigation* pObject) { m_pInvestigationObject = pObject; }

#endif
#endif
