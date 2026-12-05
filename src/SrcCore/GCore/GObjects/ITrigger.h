#ifndef ITRIGGER_H
#define ITRIGGER_H

#include "IEntity.h"
#include "GPhysicsData.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.h"
#include "StdString.h"

struct TScriptDef;
struct TArchive;
struct TGTickParams;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
struct RPCParameters;
struct IObject;
struct TVector;

// The members' offsets in the comments are the PC ones (the X360 ones are 0x10 lower).

struct TTriggerGroup {
	bool m_bCharacters; /* +0x000 */
	bool m_bPickups; /* +0x001 */
	bool m_bPlayer; /* +0x002 */
	bool m_bDamage; /* +0x003 */
	TArray<IInstancePtr<IObject> > m_dSpecificObjects; /* +0x004 */
	TTriggerGroup() { m_bCharacters = false; m_bPickups = false; m_bPlayer = true; } // itrigger.h:78
	void Prop_Serialize(TScriptDef* pScriptDef); // itrigger.cpp:1720
}; // sizeof 0x24

struct ITrigger : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ITrigger, IEntity, false) // FUNCTION: SHH 0x1035bcf0
	TArray<IInstancePtr<IObject> > dTriggerInstance; /* +0x220 */
	TArray<IInstancePtr<IObject> >* m_pTriggerList; /* +0x240 */
	bool m_triggerOnlyOnce; /* +0x244 */
	bool m_allowRepeatedSources; /* +0x245 */
	unsigned int m_TriggerBehavior; /* +0x248 */
	unsigned int m_TriggerAction; /* +0x24C */
	float m_MaxInterval; /* +0x250 */
	float m_MinInterval; /* +0x254 */
	virtual void HasBeenTriggered() {} // FUNCTION: SHH 0x1035bb30
	virtual void HasBeenUnTriggered() {} // FUNCTION: SHH 0x1035bb40
	virtual void Trigger(); // override, itrigger.cpp:558
	virtual void UnTrigger(); // override, itrigger.cpp:591
	void SlayEd_Trigger(); // itrigger.cpp:664
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:678
	void SlayEd_Link(IInstance* pInstance); // itrigger.cpp:692
	bool SlayEd_IsLinkable() const { return true; } // FUNCTION: SHH 0x1035bb50
	ITrigger(); // itrigger.cpp:92
	virtual ~ITrigger(); // override, itrigger.cpp:97
	virtual void Tick(const TGTickParams& params); // override, itrigger.cpp:189
	virtual bool SerializePersistentData(TArchive& aArchive); // override, itrigger.cpp:101
	virtual bool Init(); // override, itrigger.cpp:109
	virtual void Prop_Serialize(); // override, itrigger.cpp:142
	virtual bool ShouldObjectRespondToTrigger(); // vtbl slot 132, itrigger.cpp:501
	virtual bool CanObjectCauseTrigger(IObject* pObject); // vtbl slot 133, itrigger.cpp:520
	virtual const TTriggerGroup& TriggeredBy() const { return m_triggeredBy; } // FUNCTION: SHH 0x1035bb60
	virtual bool CanTrigger(bool calledFromNetCode) const; // vtbl slot 135, itrigger.cpp:543
	void __cdecl NetTrigger(RPCParameters* rpcParms); // itrigger.cpp:551
	virtual void WaitTriggerDelayEnded() {} // vtbl slot 136, itrigger.h:129
	virtual bool SerializeSaveGame(TArchive& aArchive); // override, itrigger.cpp:525
	static bool L_TriggerSequenceContains(IObject* pFrom, IObject* pCompare) { while (pFrom) { if (pFrom == pCompare) return true; pFrom = pFrom->m_pPreviousTrigger; } return false; } // itrigger.h:133
protected:
	TTriggerGroup m_triggeredBy; /* +0x258 */
	bool m_hasBeenTriggered; /* +0x27C */
	TTriggerGroup saveGroup; /* +0x280 */
	float m_Time; /* +0x2A4 */
	float m_Elapsed; /* +0x2A8 */
	float m_waitTriggerDelay; /* +0x2AC */
	virtual void CallStatus(bool unTrigger); // vtbl slot 137, itrigger.cpp:658
	virtual void UnTriggerObject(IObject* pObj); // vtbl slot 138, itrigger.cpp:618
	virtual void TriggerObject(IObject* pObj); // vtbl slot 139, itrigger.cpp:623
	float m_MinTime; /* +0x2B0 */
	bool m_bTimedTriggerActive; /* +0x2B4 */
	bool m_bUnTrigger; /* +0x2B5 */
	int m_numAttachedObjects; /* +0x2B8 */
	int m_curAttachedObject; /* +0x2BC */
	bool m_reverse; /* +0x2C0 */
	float m_triggerDelay; /* +0x2C4 */
	int m_nDamageAmount; /* +0x2C8 */
	virtual bool HandleSequentialTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 140, itrigger.cpp:333
	virtual bool HandleRandomTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 141, itrigger.cpp:410
	virtual bool HandlePingPongTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 142, itrigger.cpp:372
	virtual bool HandleSporadicTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 143, itrigger.cpp:306
	virtual bool HandleConstantTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 144, itrigger.cpp:280
	virtual bool HandleStandardTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 145, itrigger.cpp:429
	virtual void HandleSequentialUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 146, itrigger.cpp:456
	virtual void HandleRandomUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 147, itrigger.cpp:462
	virtual void HandlePingPongUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 148, itrigger.cpp:468
	virtual void HandleSporadicUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 149, itrigger.cpp:474
	virtual void HandleConstantUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 150, itrigger.cpp:484
	virtual void HandleStandardUnTrigger(TArray<IInstancePtr<IObject> >& dList); // vtbl slot 151, itrigger.cpp:494
	virtual void HandleEditorGrouping(); // vtbl slot 152, itrigger.cpp:251
}; // sizeof 0x2D0 (X360: 0x2C0)

struct BoundDescriptor {
	PHYSICS_CLASS m_physclass; /* +0x000 */
	unsigned int m_boundShape; /* +0x004 */
	unsigned int m_boundType; /* +0x008 */
	TMatrix4 m_matrix; /* +0x010 */
	TVector m_offset; /* +0x050 */
	float m_radius; /* +0x060 */
	float m_height; /* +0x064 */
	float m_width; /* +0x068 */
	float m_length; /* +0x06C */
	BoundDescriptor() : m_physclass(PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER), m_boundShape(0), m_boundType(0), m_matrix(true), m_offset(TVector::ZERO), m_radius(16.0f), m_height(64.0f), m_width(64.0f), m_length(64.0f) {} // FUNCTION: SHH 0x104e79d0
	void CreateBounds(IObject* pAttachedTo); // itrigger.cpp:791
}; // sizeof 0x70

struct ITriggerBound : public ITrigger /* +0x0 */ {
	INSTANCE_DECLARE(ITriggerBound, ITrigger, true) // FUNCTION: SHH 0x1035bc50
	TArray<IInstancePtr<IObject> > m_dTriggerUponExitList; /* +0x2D0 */
	BoundDescriptor m_boundproperties; /* +0x2F0 */
	bool m_triggerUponExit; /* +0x360 */
	bool m_untriggerUponExit; /* +0x361 */
	bool m_bRetestAfterWait; /* +0x362 */
	bool m_NoTriggerWhenOccupied; /* +0x363 */
	int m_OccupantId; /* +0x364 */
	bool m_bTriggerWhenFacing; /* +0x368 */
	float m_fFacingDotCompare; /* +0x36C */
	ITriggerBound(); // itrigger.cpp:765
	virtual ~ITriggerBound(); // override, itrigger.cpp:771
	virtual bool Init(); // override, itrigger.cpp:775
	virtual void Prop_Serialize(); // override, itrigger.cpp:1047
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:1032
	virtual void Event_Touch(const TEventParams_Touch& params); // override, itrigger.cpp:1074
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, itrigger.cpp:1104
	virtual bool CanObjectCauseTrigger(IObject* pObject); // override, itrigger.cpp:1175
	virtual void WaitTriggerDelayEnded(); // override, itrigger.cpp:1164
	virtual float GetPointInBoundWeight(const TVector& point); // vtbl slot 153, itrigger.cpp:1200
protected:
	virtual void HandleTouch(IObject* pObject); // vtbl slot 154, itrigger.cpp:1079
	virtual const char* GetIconName(); // vtbl slot 155, itrigger.cpp:1232
}; // sizeof 0x370 (X360: 0x360)

struct TCinematicTriggerData {
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	TArray<IInstancePtr<IObject> > m_dObject; /* +0x004 */
	int m_nTriggerFlags; /* +0x024 */
	TString m_strCinematic; /* +0x028 */
	float m_fCineStartTime; /* +0x02C */
	float m_fCineTimeScale; /* +0x030 */
	bool m_bStartAtFirstEventTime; /* +0x034 */
	bool m_bLoop; /* +0x035 */
	TCinematicTriggerData(); // itrigger.cpp:1735
	void Prop_Serialize(TScriptDef* pScriptDef); // itrigger.cpp:1745
}; // sizeof 0x38

struct TSequenceUsageTracker;
struct TWatchText;
struct IPickup;

struct TTriggerObjectList
{
	void Prop_Serialize(const char* pszName, TScriptDef* pScriptDef);
	void SendTrigger(IObject* pSource, bool bUntrigger);
	void GlobalSendTrigger(IObject* pSource, bool bUntrigger, bool bCinematicsTrigger, const TString* pCinematic, bool bRelative);
	virtual void SlayEd_QueryDrawInfo(IObject* pObject, TArray<TInstRenderData*>& dList);
	TArray<IInstancePtr<IObject> > m_dObjects;
};

struct ITriggerMulti : public ITrigger
{
	INSTANCE_DECLARE(ITriggerMulti, ITrigger, true)
	ITriggerMulti() {} // itrigger.h:195
	virtual ~ITriggerMulti() {} // override, itrigger.h:196
	virtual void Trigger(); // override, itrigger.cpp:712
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:722
};

struct ITriggerVisible : public ITrigger
{
protected:
	float m_radius;
	float m_inViewportTimer;
	float m_outViewportTimer;
	float m_maxViewableDistance;
	int m_numberOfRayCasts;
	int m_numberOfFramesBetweenRayCasts;
	bool m_bContinuous;
	bool m_bUnTriggerOnExit;
	bool m_bTriggerOnExit;
	float m_timer;
	bool m_bInView;
	bool m_bUseingTimer;
	int m_numberOfFramesSinceRayCast;
	virtual const char* GetIconName(); // vtbl slot 153, itrigger.cpp:1448
	void RenderBoundsDebug(); // itrigger.cpp:1453
public:
	INSTANCE_DECLARE(ITriggerVisible, ITrigger, true)
	ITriggerVisible(); // itrigger.cpp:1245
	virtual ~ITriggerVisible(); // override, itrigger.cpp:1250
	virtual void Tick(const TGTickParams& params); // override, itrigger.cpp:1255
	virtual void Prop_Serialize(); // override, itrigger.cpp:1425
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:1439
};

struct ITriggerAnimChanger : public ITrigger
{
	INSTANCE_DECLARE(ITriggerAnimChanger, ITrigger, true)
	TString sequenceToSwitchTo;
	float tweenTime;
	virtual void TriggerObject(IObject* pObj); // override, itrigger.cpp:1510
	ITriggerAnimChanger(); // itrigger.cpp:1472
	virtual ~ITriggerAnimChanger(); // override, itrigger.cpp:1477
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:1480
	virtual void GatherSequences(TSequenceUsageTracker* pSequences); // override, itrigger.cpp:1487
	virtual void Prop_Serialize(); // override, itrigger.cpp:1502
};

struct IFilterCounter : public ITrigger
{
	INSTANCE_DECLARE(IFilterCounter, ITrigger, true)
private:
	int filterCounter;
	TArray<int> dListTriggeredBy;
	bool m_bLogCount;
	bool m_bNumericMode;
public:
	IFilterCounter(); // itrigger.cpp:1541
	virtual ~IFilterCounter(); // override, itrigger.cpp:1549
	virtual void Prop_Serialize(); // override, itrigger.cpp:1552
	virtual void Trigger(); // override, itrigger.cpp:1561
	virtual void UnTrigger(); // override, itrigger.cpp:1601
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:1631
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, itrigger.cpp:1639
	virtual bool SerializeSaveGame(TArchive& aArchive); // override, itrigger.cpp:1661
	virtual bool SerializePersistentData(TArchive& aArchive); // override, itrigger.cpp:1671
};

struct ITriggerMessage : public ITrigger
{
	INSTANCE_DECLARE(ITriggerMessage, ITrigger, true)
	TString m_specialTag;
	float m_additionalDisplayTime;
	ITriggerMessage(); // itrigger.cpp:1683
	virtual void Trigger(); // override, itrigger.cpp:1687
	virtual void UnTrigger(); // override, itrigger.cpp:1698
	virtual void Prop_Serialize(); // override, itrigger.cpp:1709
};

struct ITriggerCinematics : public IEntity
{
	INSTANCE_DECLARE(ITriggerCinematics, IEntity, true)
	ITriggerCinematics(); // itrigger.cpp:1770
	virtual ~ITriggerCinematics(); // override, itrigger.cpp:1775
	virtual void Prop_Serialize(); // override, itrigger.cpp:1779
	virtual void Serialize(TArchive& aArchive); // override, itrigger.cpp:1786
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itrigger.cpp:1811
	virtual void Trigger(); // override, itrigger.cpp:1829
private:
	void DoTrigger(const TCinematicTriggerData& aData, int nObjectIndex); // itrigger.cpp:1840
protected:
	TArray<TCinematicTriggerData> m_dData;
};

struct IInventoryTrigger : public ITriggerBound
{
	INSTANCE_DECLARE(IInventoryTrigger, ITriggerBound, true)
	IInventoryTrigger(); // itrigger.cpp:1896
	virtual void Prop_Serialize(); // override, itrigger.cpp:1909
	virtual bool Init(); // override, itrigger.cpp:1901
protected:
	virtual void UnTriggerObject(IObject* pObj); // override, itrigger.cpp:1915
	virtual void TriggerObject(IObject* pObj); // override, itrigger.cpp:1922
	IPickup* GetInventoryItem(IObject* pObj); // itrigger.cpp:1930
	TTypeInfoPrim m_inventoryItem;
};

#endif
