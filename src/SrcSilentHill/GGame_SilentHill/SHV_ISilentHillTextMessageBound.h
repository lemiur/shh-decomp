#ifndef SHV_ISILENTHILLTEXTMESSAGEBOUND_H
#define SHV_ISILENTHILLTEXTMESSAGEBOUND_H
#include "CameraPriorityNames.h"
#include "SHV_IBound.h"
#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "CameraDebugModes.h"
struct TScriptDef;
struct TTextMessageBoundHull {
	TArray<int> m_dBoundIndices; /* +0x000 */
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:968
}; // sizeof 0x20

struct TTextMessageBoundData {
	TTextMessageBoundData(); // shv_isilenthilltextmessagebound.cpp:47
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:55
	TIDString Tag; /* +0x000 */
	TIDString ColorName; /* +0x00C */
	float TimeToDisplay; /* +0x018 */
	unsigned int Location; /* +0x01C */
	unsigned int Justification; /* +0x020 */
}; // sizeof 0x24

struct TTextMessageBoundHull;
struct TTextMessageBoundSector {
	TArray<TTextMessageBoundHull> m_dHulls; /* +0x000 */
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:963
}; // sizeof 0x20

struct TVector;
struct TBoundInfo {
	float m_BoundRadius; /* +0x000 */
	float m_BoundRadiusSq; /* +0x004 */
	float m_BoundWidth; /* +0x008 */
	float m_BoundHalfWidth; /* +0x00C */
	float m_BoundDepth; /* +0x010 */
	float m_BoundHalfDepth; /* +0x014 */
	float m_BoundHeight; /* +0x018 */
	float m_BoundHalfHeight; /* +0x01C */
	int m_BoundType; /* +0x020 */
	TMatrix4 m_matrix; /* +0x030 */ // check alignment
	bool PointInBound(const TVector& point); // shv_isilenthilltextmessagebound.cpp:1623
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:1671
	void Init(); // shv_isilenthilltextmessagebound.cpp:1681
}; // sizeof 0x70

struct ISilentHillTextMessageBound;
struct TMatrix4;
struct TTextMessageBoundData;
struct IObject;
struct TTextMessageBound {
	TTextMessageBound(); // shv_isilenthilltextmessagebound.cpp:992
	void Init(); // shv_isilenthilltextmessagebound.cpp:997
	void SetData(ISilentHillTextMessageBound* pBound); // shv_isilenthilltextmessagebound.cpp:1579
	void Tick(const TMatrix4& playerMatrix); // shv_isilenthilltextmessagebound.cpp:1034
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:1002
	void Activate(); // shv_isilenthilltextmessagebound.cpp:1205
	void Deactivate(); // shv_isilenthilltextmessagebound.cpp:1260
	bool IsTextMessageActive(); // shv_isilenthilltextmessagebound.cpp:1508
	void QueueTextMessage(); // shv_isilenthilltextmessagebound.cpp:1392
	void RemoveTextMessage(); // shv_isilenthilltextmessagebound.cpp:1400
	void IncrementCurrentIndex(); // shv_isilenthilltextmessagebound.cpp:1417
	void DecrementCurrentIndex(); // shv_isilenthilltextmessagebound.cpp:1442
	void DeactivateThroughPlayerAction(); // shv_isilenthilltextmessagebound.cpp:1408
	void ResetCurrentIndex(); // shv_isilenthilltextmessagebound.cpp:1460
	void EnableActionPrompt(); // shv_isilenthilltextmessagebound.cpp:1356
	void DisableActionPrompt(); // shv_isilenthilltextmessagebound.cpp:1370
	bool IsActionPromptDisplaying(); // shv_isilenthilltextmessagebound.cpp:1378
	bool CheckActionButton(); // shv_isilenthilltextmessagebound.cpp:1513
	bool CheckBackButton(); // shv_isilenthilltextmessagebound.cpp:1525
	bool CheckOrientation(const TMatrix4& playerMatrix); // shv_isilenthilltextmessagebound.cpp:1560
	void SetupInspectItem(); // shv_isilenthilltextmessagebound.cpp:1281
	void ClearInspectItem(); // shv_isilenthilltextmessagebound.cpp:1308
	void RemovePlayerControl(); // shv_isilenthilltextmessagebound.cpp:1318
	void ReturnPlayerControl(); // shv_isilenthilltextmessagebound.cpp:1329
	void StartScreenBlur(); // shv_isilenthilltextmessagebound.cpp:1340
	void ClearScreenBlur(); // shv_isilenthilltextmessagebound.cpp:1348
	void EnableHelpButtons(); // shv_isilenthilltextmessagebound.cpp:1465
	void DisableHelpButtons(); // shv_isilenthilltextmessagebound.cpp:1481
	void EnableBackgroundVeil(); // shv_isilenthilltextmessagebound.cpp:1492
	void DisableBackgroundVeil(); // shv_isilenthilltextmessagebound.cpp:1500
	void HandleStickInput(); // shv_isilenthilltextmessagebound.cpp:1543
	void Event_Touch(); // shv_isilenthilltextmessagebound.cpp:1164
	void Event_UnTouch(); // shv_isilenthilltextmessagebound.cpp:1179
	void EnableMessageTick(); // shv_isilenthilltextmessagebound.cpp:1193
	void DisableMessageTick(); // shv_isilenthilltextmessagebound.cpp:1199
	TBoundInfo m_bound; /* +0x000 */ // check alignment (holds TMatrix4)
	TArray<TTextMessageBoundData> m_dTextTagList; /* +0x070 */
	IInstancePtr<IObject> m_pLinkedObject; /* +0x090 */
	IInstancePtr<IObject> m_pTriggerOnUse; /* +0x094 */
	IInstancePtr<IObject> m_pTriggerOnExit; /* +0x098 */
	IInstancePtr<IObject> m_pTriggerOnFinished; /* +0x09C */
	TIDString m_actionPromptTag; /* +0x0A0 */
	float m_acceptableAngle; /* +0x0AC */
	float m_linkedItemDepth; /* +0x0B0 */
	float m_linkedItemXRotation; /* +0x0B4 */
	float m_linkedItemYRotation; /* +0x0B8 */
	float m_linkedItemZRotation; /* +0x0BC */
	int m_currentIndex; /* +0x0C0 */
	bool m_bDisplayAutomatically; /* +0x0C4 */
	bool m_bUnderLDControl; /* +0x0C5 */
	bool m_bImmobilizePlayer; /* +0x0C6 */
	bool m_bBlurScreen; /* +0x0C7 */
	bool m_bActive; /* +0x0C8 */
	bool m_bAllowStickInput; /* +0x0C9 */
	bool m_bRequiresBackButtonToExit; /* +0x0CA */
	bool m_bCannotExitManually; /* +0x0CB */
	bool m_bExitWhenCombatWheelActive; /* +0x0CC */
	bool m_bExitWhenQuickInventoryActive; /* +0x0CD */
	bool m_bCannotBackOut; /* +0x0CE */
	bool m_TickEnabled; /* +0x0CF */
	bool m_InBound; /* +0x0D0 */
}; // sizeof 0xE0


struct ISilentHillTextMessageBound : public IBound
{
	friend struct TTextMessageBound; // TTextMessageBound::SetData copies the bound's settings
	static ISilentHillTextMessageBound* GetCurrentBound() { return m_spCurrentBound; }
	INSTANCE_DECLARE(ISilentHillTextMessageBound, IBound, true) // FUNCTION: SHH 0x10d615a0 // FUNCTION: SHH 0x10d615d0 // FUNCTION: SHH 0x10d61670 // FUNCTION: SHH 0x10d616a0 // FUNCTION: SHH 0x10d616c0
	ISilentHillTextMessageBound();
	virtual bool Init();
	virtual void Object_Remove();
	virtual void Prop_Serialize();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
protected:
	void Activate();
	void Deactivate();
	bool IsTextMessageActive();
	void QueueTextMessage();
	void RemoveTextMessage();
	void IncrementCurrentIndex();
	void DecrementCurrentIndex();
	void DeactivateThroughPlayerAction();
	void ResetCurrentIndex();
	void EnableMessageTick();
	void DisableMessageTick();
	void EnableActionPrompt();
	void DisableActionPrompt();
	bool IsActionPromptDisplaying();
	bool CheckActionButton();
	bool CheckBackButton();
	bool CheckOrientation();
	void SetupInspectItem();
	void ClearInspectItem();
	void RemovePlayerControl();
	void ReturnPlayerControl();
	void StartScreenBlur();
	void ClearScreenBlur();
	void EnableHelpButtons();
	void DisableHelpButtons();
	void EnableBackgroundVeil();
	void DisableBackgroundVeil();
	void HandleStickInput();
private:
	TArray<TTextMessageBoundData> m_dTextTagList;
	IInstancePtr<IObject> m_pLinkedObject;
	IInstancePtr<IObject> m_pTriggerOnUse;
	IInstancePtr<IObject> m_pTriggerOnExit;
	IInstancePtr<IObject> m_pTriggerOnFinished;
	TIDString m_actionPromptTag;
	float m_acceptableAngle;
	float m_linkedItemDepth;
	float m_linkedItemXRotation;
	float m_linkedItemYRotation;
	float m_linkedItemZRotation;
	int m_currentIndex;
	bool m_bDisplayAutomatically;
	bool m_bUnderLDControl;
	bool m_bImmobilizePlayer;
	bool m_bBlurScreen;
	bool m_bActive;
	bool m_bAllowStickInput;
	bool m_bRequiresBackButtonToExit;
	bool m_bCannotExitManually;
	bool m_bExitWhenCombatWheelActive;
	bool m_bExitWhenQuickInventoryActive;
	bool m_bCannotBackOut;
	bool m_bActivatedThisFrame;
	static ISilentHillTextMessageBound* m_spCurrentBound;
};


struct ISHTextMessageBoundManager : public IEntity
{
	INSTANCE_DECLARE(ISHTextMessageBoundManager, IEntity, true) // FUNCTION: SHH 0x10d617a0 // FUNCTION: SHH 0x10d617d0 // FUNCTION: SHH 0x10d61860 // FUNCTION: SHH 0x10d61890 // FUNCTION: SHH 0x10d618b0
	ISHTextMessageBoundManager();
	virtual ~ISHTextMessageBoundManager() {}
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual bool SlayEd_BorrowData(IObject* pObject);
	virtual void Tick(const TGTickParams& params);
	TArray<TTextMessageBoundSector> m_dSectors;
	TArray<TTextMessageBound> m_dBounds;
	bool m_bInitialized;
};

#endif
