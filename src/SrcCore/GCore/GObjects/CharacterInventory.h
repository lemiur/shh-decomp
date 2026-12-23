#ifndef CHARACTERINVENTORY_H
#define CHARACTERINVENTORY_H
#include "VariableOperationNames.h"
#include "StdDynArray.h"
#include "StdString.h"

struct ICharacter;
struct IPickup;
struct TTypeInfoPrim;
namespace scripting { struct TSequence; }
struct IObject;
struct ITriggerActivate;
struct TIDString;
struct TCharacterInventory
{
	TCharacterInventory();
	TCharacterInventory(ICharacter* pCharacter); // characterinventory.cpp:29
	virtual ~TCharacterInventory(); // vtbl slot 0, characterinventory.cpp:34
	virtual void SetOwner(ICharacter* pCharacter); // vtbl slot 1, characterinventory.cpp:987
	virtual void Tick(float deltaTime); // vtbl slot 2, characterinventory.cpp:998
	bool Contains(IPickup* pPickup); // characterinventory.cpp:146
	IPickup* FindByName(const TString& name); // characterinventory.cpp:115
	int FindItemCountByName(const TString& name); // characterinventory.cpp:129
	IPickup* Find(const TString& name, const char* pMeshName); // characterinventory.cpp:83
	IPickup* Find(TTypeInfoPrim); // characterinventory.cpp:58
	IPickup* Find(const int PickupID, const char* pMeshName); // characterinventory.cpp:70
	IPickup* FindNextOfSameType(IPickup* pPickup); // characterinventory.cpp:96
	bool CanAdd(IPickup* pPickup) const; // characterinventory.cpp:223
	virtual bool Grab(IPickup* pPickup, bool bMessages, bool UseSecondary); // vtbl slot 3, characterinventory.cpp:236
	virtual void Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary); // vtbl slot 4, characterinventory.cpp:555
	virtual void Wear(IPickup* pPickup, bool bSnapped); // vtbl slot 5, characterinventory.cpp:373
	virtual bool Pack(IPickup* pPickup); // vtbl slot 6, characterinventory.cpp:467
	virtual void Drop(IPickup* pPickup); // vtbl slot 7, characterinventory.cpp:295
	virtual bool IsHeld(IPickup* pPickup) const; // vtbl slot 8, characterinventory.cpp:286
	virtual void PackAll(bool bDropUnPackable); // vtbl slot 9, characterinventory.cpp:455
	virtual void TakeOut(IPickup* pPickup, bool bInTransition, bool bSuperFast); // vtbl slot 10, characterinventory.cpp:707
	virtual void PutAway(IPickup* pPickup, bool bSuperFast, IPickup* pItemWeWillGrab); // vtbl slot 11, characterinventory.cpp:782
	bool AddUpgrade(int sourceID, int upgradeID); // characterinventory.cpp:620
	int HeldHand() const; // characterinventory.cpp:613
	IPickup* HeldItem() const { return m_pHeldItem; } // characterinventory.h:54
	IPickup* ToggleableItem() const; // characterinventory.cpp:591
	virtual void DropAll(); // vtbl slot 12, characterinventory.cpp:360
	int Count(const IPickup* pPickup) const; // characterinventory.cpp:271
	unsigned int Size() const;
	const TArray<IPickup *>& Items() const { return m_dItems; } // characterinventory.h:60
	virtual void ToggleHeld(bool bSnap); // vtbl slot 13, characterinventory.cpp:426
	virtual void InformLeavingSequence(const scripting::TSequence* pSequence); // vtbl slot 14, characterinventory.cpp:1021
	virtual void InitiateInteract(const scripting::TSequence* pSequence, IObject* pTarget, IPickup* pPickup, ITriggerActivate* pTriggerActivate); // vtbl slot 15, characterinventory.cpp:823
	void LayeredTakeOut(IPickup* pPickup); // characterinventory.cpp:649
	void LayeredPutAway(); // characterinventory.cpp:674
	void Execute_PutAway(); // characterinventory.cpp:1121
	void Execute_TakeOut(); // characterinventory.cpp:1111
	void QuickPack(); // characterinventory.cpp:382
	void Clear(); // characterinventory.cpp:39
	void PickupDeleted(IPickup* pPickup); // characterinventory.cpp:388
	void FadeControlled(bool bState); // characterinventory.cpp:935
	bool DroppingAll() { return m_bDroppingAll; } // characterinventory.h:77
	IPickup* ItemMatchesWearAttachmentOfWornItem(IPickup* pPickup, IPickup* pIgnoreItem); // characterinventory.cpp:768
	virtual IPickup* FindKey(const TIDString& strKey); // vtbl slot 16, characterinventory.cpp:1193
	virtual void Remove(IPickup* pPickup); // vtbl slot 17, characterinventory.cpp:206
	void Ghost(); // characterinventory.cpp:158
	void UnGhost(); // characterinventory.cpp:164
	void StopPendingChanges(); // characterinventory.cpp:404
	bool IsPendingChanges(); // characterinventory.cpp:410
	virtual void DeleteAll(); // vtbl slot 18, characterinventory.cpp:349
	virtual bool IsHeldItem_NeedRemove(IPickup* aboutToEquip) const; // vtbl slot 19, characterinventory.cpp:1211
	int GetBufferedItem() const;
	int GetBufferedCommand() const;
	ITriggerActivate* GetTriggerActivate();
	int GetLastHeld() { return m_lastHeldItem; } // characterinventory.h:98
	void SetLastHeld(int lLastHeld) { m_lastHeldItem = lLastHeld; } // characterinventory.h:102
	bool IsLoading() const { return m_bIsLoading; } // characterinventory.h:106
	void IsLoading(bool val) { m_bIsLoading = val; } // characterinventory.h:107
protected:
	void CancelInteraction(); // characterinventory.cpp:417
	void Add(IPickup* pPickup); // characterinventory.cpp:171
	bool PreventEquip(); // characterinventory.cpp:638
	bool ToHand(IPickup* pPickup); // characterinventory.cpp:262
	bool PlayAnim(IPickup* pPickup, int type, bool bSuperFast, bool bLayer); // characterinventory.cpp:1128
	void ExecuteInteract(); // characterinventory.cpp:957
	void FinishTakeOut(); // characterinventory.cpp:758
	void FinishPutAway(bool bInTransition); // characterinventory.cpp:813
	void InitFadeDown(); // characterinventory.cpp:940
	void ProcessAnimState(); // characterinventory.cpp:1064
	TArray<IPickup *> m_dItems; /* +0x004 */
	TString m_activeSequence; /* +0x024 */
	IPickup* m_pHeldItem; /* +0x028 */
	ICharacter* m_pCharacter; /* +0x02C */
	IPickup* m_pPendingItem; /* +0x030 */
	const scripting::TSequence* m_pPickupSequence; /* +0x034 */
	IPickup* m_pRestoreItem; /* +0x038 */
	ITriggerActivate* m_pTriggerActivate; /* +0x03C */
	int m_lastHeldItem; /* +0x040 */
	int m_animState; /* +0x044 */
	int m_bufferItem; /* +0x048 */
	int m_bufferCommand; /* +0x04C */
	bool m_bFadeExternalControlled; /* +0x050 */
	bool m_bDroppingAll; /* +0x051 */
	bool m_bDoInteract; /* +0x052 */
	bool m_bActiveLayer; /* +0x053 */
	bool m_bIsLoading; /* +0x054 */
}; // sizeof 0x58

#endif
