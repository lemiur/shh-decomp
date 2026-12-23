#ifndef IPICKUP_H
#define IPICKUP_H
#include "XMLHeader.h"
#include "IMesh.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathBound.h"
#include "StdMathTransform.h"
#include "../IInstancePtr.hpp"
#include "../GSound.h"

enum SETUPMODE {
	SETUPMODE_PHYSICS = 0,
	SETUPMODE_STOPPED = 1,
	SETUPMODE_STOPONFIRSTBUMP = 2,
};

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IObject;
struct TGTargetProspect;
struct TGTargeterTransform;
struct ICharacter;
struct TReactionExt;
struct TAttackCollision;
struct TGTickParams;
namespace scripting { struct TSequence; }
struct TGMMeshSpec;
struct TGMMesh;
struct TReactionTable;
struct TInstRenderData;
struct TDebugDrawOptions;
struct TEventParams_Bump;
struct TEventParams_LoseParent;
struct TEventOutput_Bump;
struct ICharacterCapsules;
struct TEventParams_Die;
struct TEventParams_PostPhysics;
struct ISectorInfo;
struct TPlane;
struct TWatchText;
struct TEventParams_TakeDamage;
struct TRule_PickupRule;
struct TFXHandle;
struct TGMAttachment;
struct TResource_Base;
struct TCollisionResponseParams;

// Member offsets in the comments are PC (X360 + 0x10 from IInstance).
struct IPickup : public IMesh /* +0x0 */ {
	INSTANCE_DECLARE(IPickup, IMesh, true) // FUNCTION: SHH 0x10437310 // FUNCTION: SHH 0x10437340 // FUNCTION: SHH 0x104373e0 // FUNCTION: SHH 0x10437410 // FUNCTION: SHH 0x10437430
	int m_moveMode; /* +0x390 */
	IObject* GetPickedUpTrigger();
	void SetPickedUpTrigger(IObject*);
	virtual void PlayAnimation(char* pszAnim, bool loop, float speed, short skipTicks, float fTweenTime); // vtbl slot 173, ipickup.cpp:2899
	virtual void StopAnimation(); // vtbl slot 174, ipickup.cpp:2915
	virtual bool QueryAttackerClassify(TArray<TString>& dList) const; // override, ipickup.cpp:2288
	virtual bool QueryReactionClassify(TArray<TString>& dList) const; // override, ipickup.cpp:2281
	virtual int GetPower() const; // vtbl slot 175, ipickup.cpp:1137
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // override, ipickup.cpp:3140
	virtual bool IsObjectTriggerActivateReady() { return true; } // vtbl slot 176, ipickup.h:91 // FUNCTION: SHH 0x10437440
	virtual bool CanInteractFade() { return GetHand() == 2; } // vtbl slot 177, ipickup.h:92 // FUNCTION: SHH 0x10437450
	virtual bool SetAnimation(TString, bool, float); // vtbl slot 178, ipickup.cpp:662
	virtual void Position(); // vtbl slot 179, ipickup.cpp:3160
	virtual bool HandlePickup(IPickup* pickedUpItem); // vtbl slot 180, ipickup.cpp:2679
	virtual void BePickedUp(ICharacter* pNewOwner); // vtbl slot 181, ipickup.cpp:2793
	virtual void BeHeld(ICharacter* pCharacter, bool bShow); // vtbl slot 182, ipickup.cpp:2858
	virtual void BeOwned(ICharacter* pCharacter); // vtbl slot 183, ipickup.cpp:2829
	virtual void BeDropped(); // vtbl slot 184, ipickup.cpp:1179
	virtual void Attach(const TIDString& objectAttachment, const TIDString& pickUpAttachment); // vtbl slot 186, ipickup.cpp:2938
	virtual void Attach(const TIDString& boneName, const TMatrix4& offSet); // vtbl slot 185, ipickup.cpp:2969
	virtual void AttachToObject(IObject* pObject, const TMatrix4& attachLoc); // vtbl slot 187, ipickup.cpp:2740
	virtual void AttachToObjectAt(IObject* pAttachTo, const TIDString); // vtbl slot 188, ipickup.cpp:2750
	virtual void AttachToCharacter(ICharacter* pCharacter, const TMatrix4& attachLoc, short boneIndex); // vtbl slot 189, ipickup.cpp:2684
	virtual bool IsHeld() const; // vtbl slot 190, ipickup.cpp:2114
	virtual void AddSpin(float spin); // vtbl slot 191, ipickup.cpp:3108
	virtual void AddMotion(const TVector& wsVel); // vtbl slot 192, ipickup.cpp:3028
	virtual bool Reaction_Handle(const TReactionExt& reaction, const TAttackCollision* pAttackCollision); // vtbl slot 193, ipickup.cpp:2318
	virtual void Tick(const TGTickParams& params); // override, ipickup.cpp:925
	void TickFade(const TGTickParams& params); // ipickup.cpp:986
	virtual void UpdatePhysicsAndCollisions(const TGTickParams& params); // vtbl slot 194, ipickup.cpp:908
	virtual void SetVisible(bool bState); // vtbl slot 195, ipickup.cpp:3004
	virtual void Pack(); // vtbl slot 196, ipickup.cpp:2987
	virtual void SpecialTickCases(); // vtbl slot 197, ipickup.cpp:1157
	virtual void SetGravity(); // vtbl slot 198, ipickup.cpp:3023
	virtual bool HandAttackSticks(ICharacter* pCharacter) { return true; } // vtbl slot 199, ipickup.h:121 // FUNCTION: SHH 0x10437480
	virtual bool CanPickup(ICharacter* pCharacter) const; // vtbl slot 200, ipickup.cpp:1235
	virtual bool CanAIPickup() const { return m_pickupRule == 0; } // vtbl slot 201, ipickup.h:123 // FUNCTION: SHH 0x104374a0
	virtual bool HandleProcessUse(ICharacter* pCharacter) const { return pCharacter != 0; } // vtbl slot 202, ipickup.h:124 // FUNCTION: SHH 0x104374d0
	virtual void SetPickupMode(unsigned int mode) { m_pickupRule = mode; } // vtbl slot 203, ipickup.h:125 // FUNCTION: SHH 0x104374f0
	virtual void SetAttackerSequence(ICharacter* pCharacter); // vtbl slot 204, ipickup.cpp:1810
	virtual void FireEvent(int style, const TVector& target); // vtbl slot 206, ipickup.cpp:1987
	virtual void FireEvent(int group, int mode, int style, const TVector& target); // vtbl slot 205, ipickup.cpp:1993
	virtual void PlayFireFX(int style); // vtbl slot 207, ipickup.cpp:1999
	virtual void Event_Swing(); // vtbl slot 208, ipickup.cpp:2017
	virtual void Event_Manipulate(); // vtbl slot 209, ipickup.cpp:2025
	virtual void Event_TakeOut(); // vtbl slot 210, ipickup.cpp:2031
	virtual void Event_PutAway(); // vtbl slot 211, ipickup.cpp:2037
	virtual void UnFire(const scripting::TSequence* pSequence, const TVector& target); // vtbl slot 212, ipickup.cpp:2044
	virtual const TMatrix4& GetRenderPosition() const; // override, ipickup.cpp:2337
	virtual void RenderSetup(const TGTickParams& params); // override, ipickup.cpp:3308
	virtual bool IsVisible() { return m_bVisible; } // vtbl slot 213, ipickup.h:138 // FUNCTION: SHH 0x10437510
	virtual bool Inventory_Use() { return false; } // vtbl slot 214, ipickup.h:139 // FUNCTION: SHH 0x10437530
	virtual bool Inventory_MeshGet(TGMMeshSpec*& _spec, TGMMesh*& _mesh); // vtbl slot 215, ipickup.cpp:2359
	virtual void Ghost(); // override, ipickup.cpp:2392
	virtual void UnGhost(); // override, ipickup.cpp:2429
	virtual bool ForceInstantPack(ICharacter* pCharacter) { return false; } // vtbl slot 216, ipickup.h:143 // FUNCTION: SHH 0x10437540
	virtual ICharacter* CharacterOwner() const; // vtbl slot 217, ipickup.cpp:2708
	virtual IObject* Owner() const; // vtbl slot 218, ipickup.cpp:2715
	virtual void SetOwner(IObject* pObject); // vtbl slot 219, ipickup.cpp:1123
	virtual const int& GetOwnerID() const { return m_owner; } // vtbl slot 220, ipickup.h:148 // FUNCTION: SHH 0x10437560
	virtual bool HasOwner() const { return m_owner != 0; } // vtbl slot 221, ipickup.h:149 // FUNCTION: SHH 0x10437580
	virtual void Trigger(); // override, ipickup.cpp:844
	virtual void SnapTween() { m_bSnapTween = true; } // vtbl slot 222, ipickup.h:152 // FUNCTION: SHH 0x104375b0
	virtual bool AllowImpact() { return true; } // vtbl slot 223, ipickup.h:153 // FUNCTION: SHH 0x104375d0
	virtual void FadeUp(float rate, int delayTicks); // vtbl slot 224, ipickup.cpp:870
	virtual void FadeDown(float rate); // vtbl slot 225, ipickup.cpp:886
	virtual void SetFadePercent(float percent); // vtbl slot 226, ipickup.cpp:901
	virtual bool Faded(); // vtbl slot 227, ipickup.cpp:857
	virtual TReactionTable* UseReactionTable(); // vtbl slot 228, ipickup.cpp:1885
	virtual bool CanProvideTargetRequirement(TTypeInfoPrim type) { return IsTypeOf(type); } // vtbl slot 229, ipickup.h:159 // FUNCTION: SHH 0x104375e0
	virtual bool AllowFXImpact() { return true; } // vtbl slot 230, ipickup.h:160 // FUNCTION: SHH 0x10437620
	virtual void PlayHitEnemyDialog(ICharacter* pEnemy); // vtbl slot 231, ipickup.cpp:1966
	virtual const char* GetPickupRuleName() const { return GetScriptName() + 1; } // vtbl slot 232, ipickup.h:163 // FUNCTION: SHH 0x10437630
	virtual TMatrix4 Weapon_GetMuzzle(bool bSecondWeaponMode) { return Mtx_GetWorld(); } // vtbl slot 233, ipickup.h:165 // FUNCTION: SHH 0x10437660
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override on PC, ipickup.cpp:2324
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, ipickup.cpp:2487
	virtual void SetCollision(bool bEnable, bool bIgnoreCharacters, bool bAllowSelfDamage, bool bKeyframe); // vtbl slot 234, ipickup.cpp:1718
	virtual void Event_MakeNoise(const TEventParams_Bump* pBumpParams); // vtbl slot 235, ipickup.cpp:1580
	virtual void Event_LoseParent(const TEventParams_LoseParent& params); // override, ipickup.cpp:2170
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // override, ipickup.cpp:1587
	virtual void Event_BumpEnv(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 236, ipickup.cpp:2061
	virtual void Event_BumpOther(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 237, ipickup.cpp:2221
	virtual void Event_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex); // vtbl slot 238, ipickup.cpp:1890
	virtual void Event_Die(TEventParams_Die& params); // override, ipickup.cpp:2146
	virtual void Event_Delete(); // override, ipickup.cpp:2190
	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics); // override, ipickup.cpp:2216
	virtual void Event_ChangeSector(const ISectorInfo* pNewSector, const ISectorInfo* pOldSector); // override, ipickup.cpp:1705
	virtual void Event_ComeToRest(IObject* pRestUponObject); // vtbl slot 239, ipickup.cpp:2128
	virtual bool StickToWorld(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 240, ipickup.cpp:2097
	virtual bool StickToCharacter(ICharacter* pCharacter, const TMatrix4& stickPoint, short boneIndex); // vtbl slot 241, ipickup.cpp:1789
	virtual void ModifyAttackData(TAttackCollision& data) {} // vtbl slot 242, ipickup.h:190 // FUNCTION: SHH 0x10437690
	virtual void CauseReaction(ICharacter* pCharacter, int capsuleIndex); // vtbl slot 243, ipickup.cpp:1829
	virtual const scripting::TSequence* GetAttackSequence() { return m_pPickupAttackerSequence; } // vtbl slot 244, ipickup.h:192 // FUNCTION: SHH 0x104376a0
	virtual TString GetAttackLabel() { return m_pickupAttackerLabel; } // vtbl slot 245, ipickup.h:193 // FUNCTION: SHH 0x104376c0
	virtual ICharacter* GetAttackOwningCharacter() const; // override, ipickup.cpp:1821
	virtual void RestOnPlane(IObject* pRestUponObject, const TMatrix4& tmStartMatrix, const TPlane& aPlane, float fTween); // vtbl slot 246, ipickup.cpp:2246
	IPickup(); // ipickup.cpp:294
	virtual ~IPickup(); // override, ipickup.cpp:322
	virtual void Object_Remove(); // override, ipickup.cpp:328
	virtual void Prop_Serialize(); // override, ipickup.cpp:2294
	virtual bool Init(); // override, ipickup.cpp:432
	virtual void InitInLevel(); // override, ipickup.cpp:574
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, ipickup.cpp:3241
	virtual bool Sleep_AttemptToSleep(); // override, ipickup.cpp:419
	virtual bool AutoGhostForGiveController(); // vtbl slot 247, ipickup.cpp:2366
	virtual int SpecialPickupCode() { return 0; } // vtbl slot 248, ipickup.h:210 // FUNCTION: SHH 0x10437700
	void SetHandedness(int Handedness) { m_handedness = Handedness; } // ipickup.h:212
	void SetHoldPosition(bool);
	virtual int GetHand() const; // vtbl slot 249, ipickup.cpp:1142
	virtual TMatrix4 UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix); // vtbl slot 250, ipickup.cpp:673
	virtual bool CanEquip() const; // vtbl slot 251, ipickup.cpp:2102
	virtual void SetCanEquip(bool bCanEquip) { m_bCanEquip = bCanEquip; } // vtbl slot 252, ipickup.h:219 // FUNCTION: SHH 0x10437710
	virtual bool CanPack(ICharacter* pCharacter) const; // vtbl slot 253, ipickup.cpp:3102
	virtual bool IsWearWhenPacked() const { return m_bWearWhenPacked; } // vtbl slot 254, ipickup.h:221 // FUNCTION: SHH 0x10437730
	virtual void SetWearWhenPacked(bool bState) { m_bWearWhenPacked = bState; } // vtbl slot 255, ipickup.h:222 // FUNCTION: SHH 0x10437750
	virtual void SetWearAttachmentPoint(const TIDString& pName) { m_wearAttachmentPoint = pName; } // vtbl slot 256, ipickup.h:224 // FUNCTION: SHH 0x10437770
	virtual const TIDString& GetWearAttachmentPoint() const { return m_wearAttachmentPoint; } // vtbl slot 257, ipickup.h:225 // FUNCTION: SHH 0x104377a0
	virtual void BeWorn(); // vtbl slot 258, ipickup.cpp:2836
	virtual bool StraightToInventory(IPickup* pCurrentHeldItem) const; // vtbl slot 259, ipickup.cpp:2107
	virtual void IgnoreObject(IObject* pObject) { m_dIgnoreObjects.Add(pObject->GetID()); } // vtbl slot 260, ipickup.h:230 // FUNCTION: SHH 0x104377c0
	virtual bool Ignores(const IObject* pObject) const; // vtbl slot 261, ipickup.cpp:3119
	virtual const GSound& GetPickupSound() const; // vtbl slot 262, ipickup.cpp:548
	virtual void SetDefaultPickupSound(); // vtbl slot 263, ipickup.cpp:553
	virtual bool PlayPickupSound(); // vtbl slot 264, ipickup.cpp:567
	virtual bool CanPlayerDrop() { return !m_bPlayerCannotDrop; } // vtbl slot 265, ipickup.h:237 // FUNCTION: SHH 0x10437810
	virtual void SetDroppable(bool bDrop) { m_bDrop = bDrop; } // vtbl slot 266, ipickup.h:238 // FUNCTION: SHH 0x10437840
	const bool& CanBeDropped() { return m_bDrop; } // ipickup.h:239
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, ipickup.cpp:2766
	virtual void SetSetupMode(const SETUPMODE mode) { m_nSetupMode = mode; } // vtbl slot 267, ipickup.h:242 // FUNCTION: SHH 0x10437860
	void TerminateFX();
	virtual void CapsuleScale(float scaleRadius, float scaleLength); // vtbl slot 268, ipickup.cpp:1404
	virtual void Reset(); // vtbl slot 269, ipickup.cpp:1710
	virtual bool ReadyToUse() { return true; } // vtbl slot 270, ipickup.h:251 // FUNCTION: SHH 0x10437880
	virtual void LockPosition(bool bLock); // vtbl slot 271, ipickup.cpp:2930
	virtual bool MatchDialogCondition(const char* pName); // vtbl slot 272, ipickup.cpp:394
	virtual void Event_Used(); // vtbl slot 273, ipickup.cpp:865
	virtual bool Condition(int type); // vtbl slot 274, ipickup.cpp:413
	virtual float GetInitialHealth(); // override, ipickup.cpp:3236
	virtual void Event_NoRoomInInventory(); // vtbl slot 275, ipickup.cpp:1023
	virtual bool ExceedsMaximum(ICharacter* pOwner); // vtbl slot 276, ipickup.cpp:373
	virtual bool CountsForMaximum(IPickup* pPickup); // vtbl slot 277, ipickup.cpp:345
	virtual void Event_Grabbed(ICharacter* pOwner, bool bMessages); // vtbl slot 278, ipickup.cpp:339
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, ipickup.cpp:616
	virtual int Break(); // vtbl slot 279, ipickup.cpp:629
	void SetPickupID(const int PickupId) { m_pickupID = PickupId; } // ipickup.h:273
	const int& GetPickupID() const { return m_pickupID; } // ipickup.h:274
	const TString& GetPickupName() const { return m_PickupName; }
	TString& GetPickupName() { return m_PickupName; } // ipickup.h:277
	virtual void SetSwitchHand(bool bState) { m_bSwitchHand = bState; } // vtbl slot 280, ipickup.h:279 // FUNCTION: SHH 0x10437890
	virtual void AmmoRequestCollisionFX(const TVector& collPoint, const TVector& collNorm, float offset) {} // vtbl slot 281, ipickup.h:280 // FUNCTION: SHH 0x104378b0
	virtual void WeaponAnimSet(TString, bool, float, short, float) {} // vtbl slot 282, ipickup.h:281 // FUNCTION: SHH 0x104378c0
	virtual void Weapon_ReloadAmmo(bool bUnlimited) {} // vtbl slot 283, ipickup.h:283 // FUNCTION: SHH 0x104378e0
	virtual bool Weapon_IsAbleToReload() { return false; } // vtbl slot 284, ipickup.h:284 // FUNCTION: SHH 0x104378f0
	virtual bool Weapon_FireReady(int group, int mode) { return false; } // vtbl slot 285, ipickup.h:285 // FUNCTION: SHH 0x10437900
	virtual bool Weapon_PointingAt(IObject* pTarget, float maxDot) { return false; } // vtbl slot 286, ipickup.h:286 // FUNCTION: SHH 0x10437920
	virtual bool Weapon_HasAmmo() { return false; } // vtbl slot 287, ipickup.h:287 // FUNCTION: SHH 0x10437940
	virtual bool Weapon_HasRangedComponent() { return false; } // vtbl slot 288, ipickup.h:288 // FUNCTION: SHH 0x10437950
	virtual bool Weapon_HasMeleeComponent() { return false; } // vtbl slot 289, ipickup.h:289 // FUNCTION: SHH 0x10437960
	virtual bool Weapon_CanAutoFire() { return false; } // vtbl slot 290, ipickup.h:290 // FUNCTION: SHH 0x10437970
	virtual bool Weapon_CanBurstFire() { return false; } // vtbl slot 291, ipickup.h:291 // FUNCTION: SHH 0x10437980
	virtual TVector Weapon_AimVector() { return Mtx_GetWorld().rz; } // vtbl slot 292, ipickup.h:292 // FUNCTION: SHH 0x10437990
	virtual bool Weapon_AddAmmo(int amount) { return false; } // vtbl slot 293, ipickup.h:293 // FUNCTION: SHH 0x104379f0
	virtual void SetWearingAcessory(bool bWear, bool bSnapped) { m_bWearAccessory = bWear; } // vtbl slot 294, ipickup.h:294 // FUNCTION: SHH 0x10437a10
	virtual bool IsWearingAcessory() { return m_bWearAccessory; } // vtbl slot 295, ipickup.h:295 // FUNCTION: SHH 0x10437a30
	virtual bool UseSameWearAttachment(IPickup* pCompare); // vtbl slot 296, ipickup.cpp:2849
	virtual bool IsRootRelForced() { return m_bRootRelForced; } // vtbl slot 297, ipickup.h:297 // FUNCTION: SHH 0x10437a50
	virtual void SetRootRelForced(bool bForced) { m_bRootRelForced = bForced; } // vtbl slot 298, ipickup.h:298 // FUNCTION: SHH 0x10437a70
	virtual bool IsWorn() { return m_bUseWearAttachment; } // vtbl slot 299, ipickup.h:299 // FUNCTION: SHH 0x10437a90
	void ApplyAccuracy(TVector& vDir, float fAccuracy); // ipickup.cpp:3296
	virtual void Inventory_Ghost(); // vtbl slot 300, ipickup.cpp:2375
	virtual void Inventory_UnGhost(); // vtbl slot 301, ipickup.cpp:2384
	virtual TRule_PickupRule* GetPickupRules() { return m_pPickupRules; } // vtbl slot 302, ipickup.h:304 // FUNCTION: SHH 0x10437ab0
	virtual int GetMaxPack() { return m_maxPack; } // vtbl slot 303, ipickup.h:306 // FUNCTION: SHH 0x10437ad0
	virtual bool MustStayInHand(ICharacter* pOwner); // vtbl slot 304, ipickup.cpp:350
	virtual void SetCanPack(const bool CanPack) { m_bCanPack = CanPack; } // vtbl slot 305, ipickup.h:310 // FUNCTION: SHH 0x10437af0
	virtual bool SpawnParticleEventProcessor(const TIDString& __formal, const TIDString& strAttachment); // vtbl slot 306, ipickup.cpp:645
	virtual TFXHandle* GetEventProcessor() { return m_pFXEvent; } // vtbl slot 307, ipickup.h:313 // FUNCTION: SHH 0x10437b10
	void SetAttachment(TGMAttachment* pAttach); // ipickup.cpp:2720
	void SetAttachment2(TGMAttachment* pAttach); // ipickup.cpp:2730
	TGMAttachment* GetAttachment() const;
	TGMAttachment* GetAttachment2() const;
	void SetCanPickup(bool Value) { m_bCanPickup = Value; } // ipickup.h:320
	void ClearAttackData(); // ipickup.cpp:1804
	bool GetPhysicsKeyframed();
	void ForceAllowCanPickup(); // ipickup.h:324
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // ipickup.cpp:604
protected:
	virtual void Execute_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex); // vtbl slot 308, ipickup.cpp:1916
	virtual void AdjustStickPoint(ICharacter* pCharacter, TMatrix4& stickPoint); // vtbl slot 309, ipickup.cpp:1910
	virtual TMatrix4 GetTwoHandedTransform(); // vtbl slot 310, ipickup.cpp:1258
	virtual void Event_Stopped() {} // vtbl slot 311, ipickup.h:332 // FUNCTION: SHH 0x10437b30
	virtual const char* GetAttackSequenceName(); // vtbl slot 312, ipickup.cpp:1816
	void Tween(const TMatrix4& target, float percent); // ipickup.cpp:822
	bool Serializing();
	virtual void InitBounds(); // override, ipickup.cpp:1293
	virtual TMatrix4 GetAlignmentMatrix(const TVector& path); // vtbl slot 313, ipickup.cpp:1264
	virtual void RegisterStreamingMesh(); // override, ipickup.cpp:581
	TGMAttachment* m_pAttachment; /* +0x394 */
	TGMAttachment* m_pAttachment2; /* +0x398 */
	struct TRootRelFallback {
		TRootRelFallback() : m_attachment(0), m_lerpTime(0.0f), m_lerpElapsed(0.0f), m_lerpToAttachment(false), m_active(false) {} // ipickup.h:345
		TGMAttachment* m_attachment; /* +0x000 */
		float m_lerpTime; /* +0x004 */
		float m_lerpElapsed; /* +0x008 */
		bool m_lerpToAttachment; /* +0x00C */
		bool m_active; /* +0x00D */
		TMatrix4 m_lerpFrom; /* +0x010 */
	}; // sizeof 0x50
	IPickup::TRootRelFallback m_rootRelFallback; /* +0x3A0 */
	TMatrix4 m_attachInv; /* +0x3F0 */
	bool m_bHoldPosition; /* +0x430 */
	float m_fadePercent; /* +0x434 */
	bool m_bFadingUp; /* +0x438 */
	float m_fadeRate; /* +0x43C */
	bool m_bLockPosition; /* +0x440 */
	TMatrix4 m_lockOffset; /* +0x450 */
	bool m_keyframedPhysics; /* +0x490 */
	const scripting::TSequence* m_pPickupAttackerSequence; /* +0x494 */
	TString m_pickupAttackerLabel; /* +0x498 */
	int m_pickupRule; /* +0x49C */
	bool m_bCanEquip; /* +0x4A0 */
	bool m_bCanPack; /* +0x4A1 */
	bool m_bCanPickup; /* +0x4A2 */
	bool m_bCanNPCPickup; /* +0x4A3 */
	bool m_bWearWhenPacked; /* +0x4A4 */
	TIDString m_strFXEventKey; /* +0x4A8 */
	TIDString m_strFXAttachmentPoint; /* +0x4B4 */
	TFXHandle* m_pFXEvent; /* +0x4C0 */
public:
	TIDString m_cinematicAttachmentPoint; /* +0x4C4 */
	TIDString m_wearAttachmentPoint; /* +0x4D0 */
	bool m_bUseWearAttachment; /* +0x4DC */
	bool m_bIsUpgraded; /* +0x4DD */
	IPickup* m_pUpgrade; /* +0x4E0 */
	TGMMesh* m_pOldMesh; /* +0x4E4 */
protected:
	int m_maxPack; /* +0x4E8 */
	static bool s_bInventoryGhosting;
	bool m_bGhostedByInventory; /* +0x4EC */
	int m_handedness; /* +0x4F0 */
	TVector m_spinAxis; /* +0x500 */
	bool m_bDrop; /* +0x510 */
	bool m_bVisible; /* +0x511 */
	bool m_bWearAccessory; /* +0x512 */
	TString reactionTableName; /* +0x514 */
	TReactionTable* pReactionTable; /* +0x518 */
	IInstancePtr<IObject> m_pTriggerWhenPickedUp; /* +0x51C */
	bool m_bTriggerWhenPickedUpOnlyOnce; /* +0x520 */
	bool m_bNoFadeUpUntilTweenComplete; /* +0x521 */
	TBoundBox m_bbLocal; /* +0x524 */
	SETUPMODE m_nSetupMode; /* +0x53C */
	int m_hSphereBound; /* +0x540 */
	int m_nSphereBoundIndex; /* +0x544 */
	TMatrix4 m_tempReturnRenderMatrix; /* +0x550 */
	TArray<unsigned int> m_dIgnoreObjects; /* +0x590 */
	TRotation m_spinRotation; /* +0x5B0 */
	bool m_bPlayerCannotDrop; /* +0x5D0 */
	bool m_bIgnoreCharacters; /* +0x5D1 */
	bool m_bSnapTween; /* +0x5D2 */
	bool m_bNoDamage; /* +0x5D3 */
	int m_delayFadeTicks; /* +0x5D4 */
	IInstancePtr<ICharacter> m_pInitToThisInventory; /* +0x5D8 */
	bool m_bSwitchHand; /* +0x5DC */
	bool m_bInitIntoHand; /* +0x5DD */
	bool m_bInitToPlayerInventory; /* +0x5DE */
	GSound mSoundCanPickup; /* +0x5E0 */
	float m_fTimeUntilPickupSoundTest; /* +0x608 */
	bool m_bWaitForTriggerToInitOwner; /* +0x60C */
	int m_pickupID; /* +0x610 */
	TString m_PickupName; /* +0x614 */
	void AlignToVelocity(); // ipickup.cpp:1286
	int GetCollisionHandle(); // ipickup.cpp:2052
	virtual void GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams); // vtbl slot 314, ipickup.cpp:2238
	void UpdateMeshFX(const TMatrix4& tmWorld); // ipickup.cpp:637
	virtual void UpdatePhysics(float fElapsed); // vtbl slot 315, ipickup.cpp:1028
	bool m_bRootRelForced; /* +0x618 */
	TRule_PickupRule* m_pPickupRules; /* +0x61C */
private:
	void PrepareCollisionForPhysicsMode(); // ipickup.cpp:3054
	void PrepareCollisionForNonPhysicsMode(); // ipickup.cpp:3086
	int m_owner; /* +0x620 */
	bool m_bCharacterOwner; /* +0x624 */
	TVector m_vLastInWorldCheckPosition; /* +0x630 */
	static bool m_bCheckedPickupDefault;
}; // sizeof 0x640 (X360: 0x630)

#endif
