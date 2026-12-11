#ifndef SCRIPTCHARACTER_H
#define SCRIPTCHARACTER_H

#include "Scripting.h"
#include "../GCore/AIEnumValues.h"
#include "../GCore/TCameraInterp.h"
#include "../GCore/GObjects/GPhysicsData.h"
#include "../../Slayer/Engine/eGraphics/particles/FXEventMapper.h"
#include "../../Slayer/Standard/StdRTTI.h"
#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdMathVector.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../GCore/ScriptSystem.h"
template <class T> struct TArray;
struct TAIEvents; struct TScrCollision;
struct TScrScript;
struct ScriptTimer;
struct TScrWatch
{
	enum TVarType
	{
		type_slong = 0,
		type_float = 1,
		type_string = 2,
		type_bool = 3,
		type_sequence = 4,
		type_collision = 5,
		type_script = 6,
		type_timer = 7,
		FORCE_DWORD = 0x7FFFFFFF,
	};
	int index;
	TScrWatch::TVarType type;
	int offset;
	char* pDesc;
	TScrWatch();
	TScrWatch(int _index, TScrWatch::TVarType _type, int _offset, char* _pDesc) : index(_index), type(_type), offset(_offset), pDesc(_pDesc) {}
	static void Internal_AddWatch(int index, void* pStartAddress, bool& variable, char* pDesc, TArray<TScrWatch>& dList) { dList.Add(TScrWatch(index, type_bool, (char*)&variable - (char*)pStartAddress, pDesc)); }
	static void Internal_AddWatch(int index, void* pStartAddress, int& variable, char* pDesc, TArray<TScrWatch>& dList) { dList.Add(TScrWatch(index, type_slong, (char*)&variable - (char*)pStartAddress, pDesc)); }
	static void Internal_AddWatch(int, void*, char*&, char*, TArray<TScrWatch>&);
	static void Internal_AddWatch(int index, void* pStartAddress, float& variable, char* pDesc, TArray<TScrWatch>& dList) { dList.Add(TScrWatch(index, type_float, (char*)&variable - (char*)pStartAddress, pDesc)); }
	static void Internal_AddWatch(int, void*, TScrCollision*&, char*, TArray<TScrWatch>&);
	static void Internal_AddWatch(int, void*, TScrScript*&, char*, TArray<TScrWatch>&);
	static void Internal_AddWatch(int index, void* pStartAddress, ScriptTimer& variable, char* pDesc, TArray<TScrWatch>& dList) { dList.Add(TScrWatch(index, type_timer, (char*)&variable - (char*)pStartAddress, pDesc)); }
};

namespace scripting { struct TSequence; }
namespace scripting
{
struct TPendingTransForGrappleReactor
{
	TPendingTransForGrappleReactor() : m_tweenAnimSpeed(0.0f), m_seq(0), m_tweenTicks(0), m_skipTicks(0), m_shouldTransAfterTick(false) {}
	float m_tweenAnimSpeed;
	scripting::TSequence* m_seq;
	int m_tweenTicks;
	int m_skipTicks;
	bool m_shouldTransAfterTick;
};
} // namespace scripting

namespace scripting { struct TSequence; }
namespace scripting
{
struct TSequenceMapping
{
	TSequenceMapping() : m_sequence(0), m_baseIndex(-1) {}
	TSequenceMapping(const char* name, scripting::TSequence* seq, int baseIndex) : m_name(TIDStringLiteral(name)), m_sequence(seq), m_baseIndex(baseIndex) {}
	bool IsValid() const { return m_sequence != 0; }
	TIDString GetName() const { return m_name; } // FUNCTION: SHH 0x105b1fc0 // Verify the copy and return of the mapped name in the animation unit.
	scripting::TSequence* GetSequence() const { return m_sequence; }
	void SetSequence(scripting::TSequence* seq) { m_sequence = seq; }
	int GetBaseIndex() const { return m_baseIndex; }
	void SetBaseIndex(int index) { m_baseIndex = index; }
private:
	TIDString m_name;
	scripting::TSequence* m_sequence;
	int m_baseIndex;
};
} // namespace scripting

namespace scripting
{
struct TCollisionDef
{
	TCollisionDef(const TIDString& name, unsigned int zone) : m_name(name), m_zone(zone) {}
	TIDString m_name;
	unsigned int m_zone;
};
} // namespace scripting

namespace scripting
{
struct TStickyCapHierDef
{
	unsigned int direction;
	int capIndex;
};
} // namespace scripting

namespace scripting { struct TStickyCapHierDef; }
namespace scripting
{
struct TStickyCapsule
{
	TIDString m_name;
	TVector offset;
	float factor;
	float radius;
	float minTime;
	float maxTime;
	float minDist;
	float maxDist;
	bool precisionOnly;
	TArray<scripting::TStickyCapHierDef> m_capHierarchy;
	int GetNextCapsule(unsigned int direction) const;
};
} // namespace scripting

struct TTypeInfoPrim;
namespace scripting { struct TStyle; }
struct TIDString;
namespace scripting { struct TScriptState; }
namespace scripting { struct TScrSequenceInstanceData { short attackTableEntry; /* +0x000 */ unsigned char tableIndex; /* +0x002 */ TScrSequenceInstanceData() : attackTableEntry(-1), tableIndex(0) {} }; } // sizeof 0x4
namespace scripting { struct TScriptCharacterInfo; }
struct TScrWatch;
struct TString;
struct ICharacter;
namespace HavokAnimationAPI { struct THavokAnimData; }
struct TCharScriptData;
struct TVector;
struct TAIBrain;
struct TAttackTable;
struct TReactionGenericTable;
struct TDodgeTable;
struct GSound;
template <int N0> struct TBitField;
struct TMatrix4;
struct THoming;
struct TAttackEntry;
struct TGCharInteraction;
struct TGTargetProspect;
struct TAITrans;
struct TAnimatedCameraPotentialPathSet;
struct TAttachmentInfo;
struct TXYZ;
struct TScriptMessage;
struct TRGBA;
struct IObject;
struct IPickup;
struct ITriggerActivate;
struct TRGB;
struct TProjectileInfo;
struct TAICoverWallInfo;
struct TAIEvents;
struct TAIAttributes;
namespace scripting
{
struct TScriptCharacter : public TRTTI
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("TScriptCharacter", sizeof("TScriptCharacter"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } // FUNCTION: SHH 0x1119d5d0
	typedef TRTTI Parent;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || TRTTI::IsTypeOf(aTypeInfo); } // FUNCTION: SHH 0x108d0670
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } // FUNCTION: SHH 0x1119d600
	virtual const char* GetTypeName() { return "TScriptCharacter"; } // FUNCTION: SHH 0x1119d630
	virtual void InitLevelSpecific() {} // FUNCTION: SHH 0x108d0090
	virtual void OnMapUnload();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual void PreCache() {} // FUNCTION: SHH 0x1119d650
	virtual void PreCacheLevelSpecific() {} // FUNCTION: SHH 0x108d00a0
	virtual void StartFX() {} // FUNCTION: SHH 0x1119d660
	virtual void StopFX() {} // FUNCTION: SHH 0x1119d670
	virtual const char* GetScriptName() const { return "base"; } // FUNCTION: SHH 0x1119d680
	virtual void GetHierarchyNames(TArray<char const *>& names);
	virtual void SetState(int nextState, bool setAnim);
	virtual void SwitchState(int score, bool setAnim);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) { return false; } // FUNCTION: SHH 0x1119d6d0
	enum
	{
		MaxSequences = 33,
	};
	virtual bool IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) { return true; } // FUNCTION: SHH 0x1119d6f0
	static bool s_transed[33];
	scripting::TPendingTransForGrappleReactor m_pendingTransForGrappleReactor;
	TCharScriptData* m_scriptData;
	static int s_currentSlot;
	virtual ~TScriptCharacter();
protected: scripting::TStickyCapsule* GetStickyCapDef(const TIDString& name);
	friend struct ICharacter; friend TScriptCharacter* CreateScript(ICharacter* owner); virtual void Setup(ICharacter* owner);
	virtual void InitCollision() {} void InitStates(); // FUNCTION: SHH 0x108d05b0
	virtual void InitStickyCapsules() {} // FUNCTION: SHH 0x108cfc40
	virtual void TickScript(float elapsed);
	virtual void AddState(scripting::TScriptState* state);
	virtual void AddStates() {} // FUNCTION: SHH 0x1119d710
	TScriptCharacter(scripting::TScriptCharacterDef* scriptDef);
	scripting::TScriptCharacterInfo* m_classInfo;
	int m_currentState;
	bool m_currentStateUnset;
	ICharacter* m_owner;
	TArray<TScrWatch> m_watchList;
	TArray<TString> m_classifications;
	bool m_classInfoInitialized;
	bool m_bEditorTick;
public:
	virtual void SetupClassInfo() {} // FUNCTION: SHH 0x1119d720
	virtual void InitClassInfo() {} // FUNCTION: SHH 0x1119d730
	virtual void InitScript();
	virtual void HandleAction(EAIActionType eAction, EAIScriptEvent eEvent, float fTimeInAction, float fElapsedFrame, TAIBrain& Brain, bool bInterrupted);
	virtual bool CheckActionPreconditions(EAIActionType eAction, TAIBrain& Brain);
	virtual void DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& DamageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& DamageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void PreCacheAnimations();
	void Cleanup(); TIDString GetCharacterVariationName(int targetID); bool Weapon_CanInHandAutoFire(); const scripting::TScriptCharacterInfo* GetClassInfo() const { return m_classInfo; } const TArray<TString>& GetClassificationList() const { return m_classifications; } bool SetCharacterVariation(TIDString variationName, int targetID);
	void OverrideSequence(short original, short override);
	void OverrideSequence(short original, short override, short& overrideVar); void RestoreOverriddenSequence(short seqIndex);
	short GetSeqIndex(scripting::TSequence* seqPtr) const; bool IsTweening(int slot) const { return m_frameManagers[slot].IsTweening(); }
	scripting::TSequence* FindSequence(const char* seqName) const; scripting::TSequence* FindSequence(const TIDString& seqName) const; scripting::TSequence* GetDefaultSequence() const { return m_defaultSequence; } void SetEditorTick(bool bEditorTick) { m_bEditorTick = bEditorTick; }
	int FindSequenceIndex(const char* seqName) const; const TCollisionDef* FindCollisionDef(const TIDString& name) const; const TStickyCapsule* FindStickyCapDef(const TIDString& name) const; const TArray<TCollisionDef>& GetCapsuleCollisionList() const { return m_collision; }
private:
	bool LoadAnimations();
	bool LoadScriptBoundAnimations();
	void SortStates();
	void SetOrUnsetCatOverride(bool bAdd, int id, const TBitField<96>& categories, int slot);
	struct TSecondaryAnim
	{
		TSecondaryAnim(const char* name, TResource<HavokAnimationAPI::THavokAnimData> anim) : m_name(name), m_anim(anim) {}
		const char* m_name;
		TResource<HavokAnimationAPI::THavokAnimData> m_anim;
	};
	scripting::TSequence* m_sequences[33];
	TArray<scripting::TSequenceMapping> m_mySequences;
	TArray<int> m_overriddenSequences;
	TArray<scripting::TStyle *> m_remappedAnims;
	scripting::TSequence* m_defaultSequence;
	scripting::TScrSequenceInstanceData* m_seqData;
	scripting::TAnimFrameManager m_frameManagers[33];
	TArray<scripting::TScriptState *> m_states;
	TArray<scripting::TCollisionDef> m_collision;
	TArray<scripting::TStickyCapsule> m_stickyCaps;
	TArray<scripting::TScriptCharacter::TSecondaryAnim> m_secondaryAnims;
	scripting::TScriptCharacterDef* m_scriptDef;
	float m_lengthModSpeed;
public:
	TArray<TAttackTable *> m_attackTable;
	TArray<TReactionGenericTable *> m_reactTable;
	TArray<TDodgeTable *> m_dodgeTable;
	TArray<GSound *> m_dCachedSounds;
	void Coll_EnableAllOffensive(bool enabled);
	void Coll_EnableOffensive(int handle, bool enabled);
	void Coll_EnableAllDefensive(bool enabled);
	void CombatBound_Scale(float scaleRadius, float scaleHeight);
	bool IsInGrapple();
	bool IsInInfoBound(int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName);
	bool SoundPlay(GSound* pSound, float volume);
	int Weapon_GetID(const char* name);
	int giRandom(int min, int max);
	void AI_GetFacingToTarget(TVector& facing);
	float AI_GetAngleToFacing(const TVector& facing);
	TVector Target_Dir(int optionalTarget);
	void PressButton(int cmd);
	float DistToCeiling(bool bTraceDebug, int* pOptionalID);
protected:
	float DownwardCast(unsigned int physClasses, const TVector& vTraceStartPos, float rTraceTopOffset, float rTraceBottomOffset, bool bTraceDebug); int DefineCollisionCapsule(const char* name, unsigned int zone);
public: TSequence* GetPrimarySequence() const { return m_sequences[0]; }
	void Damage(float amount, int optionalType);
	float GetAnimTime(int slot) const { return GetSeqPtrAtSlot(slot)->GetRemappedAnimationTime(GetSequenceTime(slot)); }
	int GetAnimFirstFrame(int slot) const { return GetSeqPtrAtSlot(slot)->GetFirstAnimFrame(); }
	int GetAnimLastFrame(int slot) const
	{
		return GetSeqPtrAtSlot(slot)->GetLastAnimFrame();
	}

	float GetSequenceTime(int slot) const { return m_frameManagers[slot].GetTime(); }
	float GetSequenceLength(int slot) const { return m_frameManagers[slot].GetDuration(); } float GetTweenElapsed(int slot) const { return m_frameManagers[slot].GetTween(); } float GetTweenLength(int slot) const { return m_frameManagers[slot].GetTweenLength(); }
	int GetSequenceTick(int slot) const { return (int)m_frameManagers[slot].GetFrame(); } float GetSequenceSpeed(int slot) const { return m_frameManagers[slot].GetSpeed(); }
	int Anim_GetFirstFrame(int slot);
	int Anim_GetLastFrame(int slot);
	int GetAnimationLastFrame(int seqIndex);
	float Anim_GetTime(int slot);
	bool CurSequence_IsCategories(const TBitField<96>& categories, int slot);
	bool Target_CurSequence_IsCategory(unsigned int category, int slot, int optionalID);
	bool Target_CurSequence_IsCategories(const TBitField<96>& categories, int slot, int optionalID);
	void CurSequence_SetCategories(const TBitField<96>& categories, bool bAdd, int slot);
	void Target_CurSequence_SetCategory(unsigned int category, bool bAdd, int optionalID, int slot);
	void Target_CurSequence_SetCategories(const TBitField<96>& categories, bool bAdd, int optionalID, int slot);
	ICharacter* L_Target();
	short L_GetClosestHomingBone(ICharacter* pChar, ICharacter* pEnemy, float& closestDistHoriz, float& closestDeltaY);
	int GetNearestHomingBone(int target);
	bool StopHoming();
	bool DoCategoryCheck(ICharacter* target, const TBitField<96>& categories, int slot);
	TSequence* GetSeqPtrAtSlot(int slot) const { return slot < 0 ? 0 : m_sequences[slot]; }
	bool CurSequence_IsCategory(unsigned int category, int slot);
	void AI_PressMovementLocal(const TVector& dir, float magnitude, bool noBackwards); bool AI_BuddyTrans(float direction, float angle, const char* sequenceName, int tween, int skip, float distance, float bias, float tweenAnimSpeed);
	void AI_PressMovementWorld(const TVector& dir, float magnitude, bool noBackwards); void AI_DisallowFightOwnership(float fSeconds); bool AI_InvalidateFightOwner(); void NameAIState(EAIState eState, TIDString stateName);
	bool AI_IsSuppressed(float fSuppressionTimeOverride);
	void RemoveBoundFromWorld(int boundHandle);
	void AddBoundToWorld(int boundHandle);
	bool SetTargetingBone(int BoneIndex, int targetID);
	bool SetTargetingBone(const char* name, int targetID);
	float grCtrlAngle(float x, float z);
	void Anim_SetSpeed(float speed, int slot);
	float L_EnumToFacing(int facing);
	bool OnSpline();
	bool CurState(const char* name);
	bool Rotate(float degrees);
	int GetMyID();
	void Setup1AnimAnd1AdditiveBlend(float additiveweight);
	void Setup2AnimBlend(float ratio);
	void SetParams2Pose(float targetAimY);
	void Setup3AnimBlend(float ratio); void Setup4AnimAndCenterBlend(float movex, float movey, float& lastx, float& lasty, float innerRadius, float elapsed, float smoothness);
	void SetIMSReturnSeq(short retSeq);
	short GetIMSReturnSeq();
	int GetAnimTick(int slot) const { return static_cast<int>(GetSeqPtrAtSlot(slot)->GetRemappedAnimationFrame(m_frameManagers[slot].GetFrame())); } // FUNCTION: SHH 0x10197cb0
	int GetTweenTick(int slot) const { if (m_frameManagers[slot].IsTweening() && m_frameManagers[slot].GetTweenAnimSpeed() == 0.0f) return TTickTime::TimeToTicks(m_frameManagers[slot].GetTween() - m_frameManagers[slot].GetTweenLength()); else return static_cast<int>(m_frameManagers[slot].GetFrame()); } // FUNCTION: SHH 0x105b1e90
	int Sequence_GetTweenTick(int slot);
	float Sequence_GetTime(int slot);
	float Sequence_GetTotalElapsed(int slot);
	int Sequence_GetLength(int slot);
	float Anim_GetSpeed(int slot);
	int Sequence_GetTick(int slot);
	void Grapple_Grab(bool bKeepAtSameHeight, bool bDontAllowAttakerMovement, bool bSetMinimumY);
	void Grapple_Release(); int Grapple_Target();
	bool Inventory_EquipID(int PickupId, bool bInstantEquip, const char* meshName, bool secondary);
	TSequence* CurSequence_Get(int slot); static void MarkTransed(int slot) { ASSERTMSG(slot >= 0 && slot < MaxSequences, TErrorString("Invalid sequence slot accessing s_transed talk to Neal or Bill")); s_transed[slot] = true; } static void ClearTransed() { for (int i = 0; i < MaxSequences; ++i) s_transed[i] = false; } // FUNCTION: SHH 0x1119dae0
	TSequence* GetSeqPtr(short index) const { return index < 0 ? 0 : GetMySequence(index).GetSequence(); } TSequence* GetDefaultSeqPtr(short index) const { return index < 0 ? 0 : TSequenceTable::GetSequence(index); }
	const scripting::TSequenceMapping& GetMySequence(short index) const { return m_mySequences.At(index); }
	bool IsCurSequence(TSequence* seqPtr) { return CurSequence_Get(0) == seqPtr; }
	bool IsCurSequence(short seqIndex) { return CurSequence_Get(0) == GetSeqPtr(seqIndex); } // FUNCTION: SHH 0x105ed340
	void ResetTargetingBone(int targetID);
	void CharacterBound_SetParams(float Radius, float Height, bool bCharIsUpsideDown);
	void CharacterBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius, bool bCharIsUpsideDown);
	void CharacterBound_ResetParams();
	float CharacterBound_GetHeight();
	float CharacterBound_GetRadius();
	void CombatBound_SetParams(float Radius, float Height);
	void CombatBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius);
	float CombatBound_GetHeight();
	float CombatBound_GetRadius();
	void RenderBound_Reset();
	void RenderBound_SetOffset(const TVector& vOffset); static bool HasTransed(int slot) { ASSERTMSG(slot >= 0 && slot < MaxSequences, TErrorString("Invalid sequence slot accessing s_transed talk to Neal or Bill")); return s_transed[slot]; } // FUNCTION: SHH 0x111a98f0
	void ClearImmunity(int options);
	int AnimCam_Load(const char* filename);
	bool AnimCam_PreCache(const char* filename);
	int AnimCam_GetId(const char* filename);
	int AnimCam_WhichPathWouldYouPlayNow(TAnimatedCameraPotentialPathSet& pathSet);
	bool AnimCam_IsLockedToCharAnimTimeScale();
	void AnimCam_SetLockedToCharAnimTimeScale(bool locked);
	void AnimCam_SetLooping(bool bLooping);
	bool AnimCam_IsAnyPlaying();
	void AnimCam_Stop();
	void FX_ScreenShake(int type, float duration, float strength, float radius, float fallOff);
	bool GrowingBound_Enable(bool bEnable, int boundSet, float growSpeed);
	void AHO_StopAlignment();
	void AddCombatBoundToWorld();
	bool ClearLabel();
	void CurSequence_SetCategory(unsigned int category, bool bAdd, int slot);
	bool Home(int ticks, int degreesPerSecond, int offsetAngle, float distance, float maxMove, int priority);
	void IMS_ClearIMS(); bool IMS_Use(int idIMS, const char* attachment); void IMS_ClearPath();
	void IMS_Interrupt();
	void Inventory_FadeDown(float time);
	void StopLayeredSequence(int slot, int tweenOutTicks);
	void CancelHoming(int target);
	void Phys_EnableDeathCollision(bool enabled);
	void IMS_Interrupt(int mode);
	void AI_Enable(bool bEnabled);
	void AI_Offer_Dodge(const char* key, int index, bool bActivate);
	int Anim_GetTick(int slot);
	void CharEventManager_OverrideSequence(const char* sequenceName, int slot);
	void Coll_ReEnableOffensive();
	bool HackFunctionToStopCharEventSound(const char* soundName);
	void IMS_Change(const char* StateName, const char* TypeName, bool bSurpressTriggers);
	bool IMS_IsUsingIMS(int CharID);
	void IMS_NotifyCharacterTrans(const char* SequenceName);
	void IMS_SwitchState(const char* StateName, const char* AttachmentName, bool bSurpressTriggers);
	void IMS_Activate();
	void IMS_Deactivate();
	void IMS_StopStateSounds();
	void IMS_StopAttachmentSounds();
	void IMS_StopLinkedMeshSounds();
	void IMS_StopChangeStateSounds();
	void IMS_StopAllSounds();
	void IMS_StopStateFX();
	void IMS_StopAttachmentFX();
	void IMS_StopLinkedMeshFX();
	void IMS_StopChangeStateFX();
	void IMS_StopAllFX();
	void IMS_StopStateChunks();
	void IMS_StopAttachmentChunks();
	void IMS_StopLinkedMeshChunks();
	void IMS_StopChangeStateChunks();
	void IMS_StopAllChunks();
	void IMS_FinishIMS();
	void IMS_StopAllScrollingUVs();
	void IMS_ResetAllUVs();
	void IMS_SetScrollingUVRate(float xRate, float yRate, int channel);
	void IMS_SetScrollingUV(float x, float y, int channel);
	void IMS_EnablePhysics(bool bEnable);
	bool InFallingDeath();
	void DisableDialogue(bool bDisable);
	bool Phys_IsActive();
	bool IsPlayingDieDialog();
	bool Inventory_ContainsID(const int PickupId);
	void Immunity(int powerLevel, float immuneDamagePercent, float immuneMomentumPercent, const char* pScript, bool bPlayReaction, int options);
	void ShiftAttackPowerLevel(int shift, bool bPermanent);
	void ShiftDefensePowerLevel(int shift, bool bPermanent);
	void ShiftDefenseBlockPowerLevel(int shift, bool bPermanent);
	void ShiftAttackBlockPowerLevel(int shift, bool bPermanent);
	bool InTargetFOV(float angleRange, int facing, bool bUseHeadAlignment);
	int Inventory_GetPickupID(int target);
	bool IsMap(const char* name);
	float Phys_ScaleMyGravity(float scale);
	void Phys_SetCharacterCollision(bool bState);
	void PlayLayeredSequence(short seqIndex, int boneGroup, int tweenTicks, int tweenOutTicks, int startTick, float tweenAnimSpeed, bool allowTransToSelf);
	bool Player_Controlled();
	bool Rotate_FacePlayer(float degreesPerSecond, int priority, float offsetAngle);
	bool SetLabel(const char* label);
	void SnapFriction();
	void StopRumble(const char* name);
	float Stun_GetCurrent();
	float TargetHealth_GetPoints(int optionalID);
	bool Target_DistanceWithin(float rThreshold, int TargetId);
	bool Target_ForceUpdate(int id);
	bool gbCommand_WasOn(int cmd, int lBackTicks, int lLow, int lHigh);
	int giCommand_On(unsigned int ulCommand, unsigned int ulBackTicks);
	int giCommand_OnUnfiltered(unsigned int ulCommand, unsigned int ulBackTicks);
	bool gbCommand_WasOnUnfiltered(int cmd, int lBackTicks, int lLow, int lHigh);
	float grCommand_Amount(unsigned int ulCommand, unsigned int ulBackTicks);
	void Trans(short seqIndex, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf);
	bool AI_FriendlyInWayOfTarget(int targetID, float fAngleThreshold);
	int GetID();
	bool BoundInWorld(int boundHandle) const;
	float Phys_GetGravityScale();
	bool Phys_EnableEnvironCollisions(bool enabled);
	void SetLinearDamping(float damping);
	float GetLinearDamping() const;
	void OverrideCharacterBoundRadius(float radius);
	int CreateBoundToAttachmentCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsAttachmentName, const TVector& offset);
	int CreateBoundToBoneCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsBoneName, const TVector& offset);
	int CreateBoundToOffsetCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TVector& offset);
	int CreateBoundToAttachmentCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset);
	int CreateBoundToBoneCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset);
	int CreateBoundToOffsetCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset);
	int CreateCharacterProxyBoundCylinderByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset);
	int CreateCharacterProxyBoundCylinderByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset);
	int CreateBoundToAttachmentCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset);
	int CreateBoundToOffsetCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset);
	int CreateCharacterProxyBoundCapsuleByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset);
	int CreateCharacterProxyBoundCapsuleByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset);
	void SetBoundIsUpdating(int boundHandle, bool bUpdating);
	void DestroyBound(int boundHandle);
	bool BoundUpdating(int boundHandle) const;
	bool BoundExists(int boundHandle) const;
	EBoundType GetBoundType(int boundHandle) const;
	float GetBoundRadius(int boundHandle) const;
	float GetBoundHeight(int boundHandle) const;
	TVector GetBoundEndPoint1(int boundHandle) const;
	TVector GetBoundEndPoint2(int boundHandle) const;
	bool CharacterHasCombatBounds() const;
	int GetNumberOfBoundsInWorld() const;
	void SetCombatBoundsEnabled(bool enable);
	void SetCharacterBoundsEnabled(bool enable);
	void OffsetCharacterProxy(const TVector& offset, float timeToOffset);
	void UpdateBoundOffset(int boundHandle, const TVector& offset);
	void RemoveCharacterBoundFromWorld();
	void AddCharacterBoundToWorld();
	void CharacterBound_Scale(float scaleRadius, float scaleHeight);
	void RenderBound_SetUpsideDown();
	void CharacterBound_SetRadius(float Radius);
	TVector CharacterBound_GetEndPoint1();
	TVector CharacterBound_GetEndPoint2();
	void CombatBound_SetRadius(float Radius);
	void CombatBound_ResetParams();
	TVector CombatBound_GetEndPoint1();
	TVector CombatBound_GetEndPoint2();
	bool GrowingBound_IsActive(int boundSet);
	void AI_ClearCurrentTransList();
	int Target_GetID();
	void UpdateCharacters();
	int GetCharacterTarget(bool indexNext); int GetStalkTarget(bool indexNext);
	int GetTargetLeft(int excludeTarget);
	int GetTargetRight(int excludeTarget);
	void ForceTransParameters(int forceTween, int forceSkip, float forceAnimSpeed);
	int Target_GetLastReactionPowerLevel(int optionalID); int Target_Sequence_GetTick(int optionalID, int slot);
	bool Target_IsInCameraFrustum(int target);
	const TVector& GetCharacterPosition(int iOptionalID);
	TMatrix4 GetCharacterMatrix(int iOptionalID);
	void GetOffsetLocalPos(TVector& vDestination, const TMatrix4& matOrigin, float rOffsetAngle, const TVector& vOffsetPos);
	int Coll_GetCollisionsThisSequence(int characterID);
	float DistToGround(bool bTraceDebug, int* pOptionalID);
	void Target_ExecuteScript(const TIDString& script, int delayTicks);
	void ExecuteScript(const TIDString& ScriptName, int delayTicks);
	void SetLastReactionPowerLevel(int powerlevel);
	bool Target_CurState(const char* name);
	void LayerRule(int layerID, const char* pAnimName, int boneGroup, float speed, int startFrame, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory);
	void Coll_CapsuleScale(int capIndex, float relativeRadius, float relativeLength);
	void Coll_EnableDefensive(int capIndex, bool enabled);
	void Inventory_PlayAnimation(const char* anim, int pickupID, float fTweenTime, int skipTicks, bool loop, float speed);
	void PlayRumble(const char* name, float time, float fadeUpTime, float fadeDownTime, bool bLoop, float range);
	bool Rotate_FaceTarget(int idToFace, float degreesPerSecond, int priority, float offsetAngle);
	bool TargetInFOV(float angleRange, int facing, bool bUseHeadAlignment, int iOptionalTargetID);
	bool Target_DistanceBeyond(float rThreshold, int TargetId);
	void Target_SetTarget(int id);
	int AI_GetCharClass();
	bool Target_CurSequence_Named(const char* name, int optionalID);
	void Damage_Kill();
	bool IsNextSequence(TSequence* seqPtr) { return NextSequence_Get() == seqPtr; }
	bool IsNextSequence(short seqIndex) { return NextSequence_Get() == GetSeqPtr(seqIndex); } // FUNCTION: SHH 0x10a095d0
	void ResetIntendedFacingDir();
	bool Anim_Translate(bool enabled, bool yOnly, bool RotationOnly);
	void IMS_MeshAnimation(const char* MeshAnimationName, bool bPlayBackward, int skip, int lowFrame, int highFrame, float speed, float tween, bool bSyncToCharacter, bool bLoopingIfNotSynced);
	void Inventory_CapsuleScale(float scaleRadius, float scaleLength);
	void Inventory_EnableOffensive(bool enabled, bool bAllowSelfDamage);
	void Phys_EnableMomentumDistance(bool horiz, bool vert, int ticks, float power, float scale);
	void Phys_SetWorldCollision(bool bState, bool bPositionInValidSpace);
	int PlayDialogLine(const char* pType, const char* pTag, bool bForce, bool bPlayDuringCine, const char* pConditionOverride);
	bool Target_Trans(const char* sequenceName, int tween, int skip, bool bTargetMustTargetUs, int optionalTargetID, float tweenAnimSpeed, bool allowTransToSelf, int slot);
	void TriggerCamera(const char* CameraName, bool bUntriggerAllOthers, bool bSmoothTransition);
	void IMS_SetInterruptionMode(int mode);
	void Inventory_FadeUp(float time);
	void Phys_AddVeloc(float x, float y, float z);
	void Phys_DisableMomentum();
	void Phys_Nudge(float x, float y, float z);
	const TVector& Phys_GetVelocity();
	bool Phys_RestoreCollisions();
	bool Phys_TurnOffAllCollisions();
	void RemoveCombatBoundFromWorld();
	void ResetCamera(float resetTime); void SetCameraLocked(bool bCameraLocked);
	void SetStickToGround(bool enabled);
	void PhysRagdoll_BoneGroupStart(int bonegroup, int ragdollTicks, int drivetoanimTicks);
	void PhysRagdoll_BoneGroupStop(int bonegroup, int drivetoanimTicks);
	void SetupNPoseBlendRatios(float x, float y);
	void Setup5AnimRatio(float x, float y);
	void Setup4AnimBlend(float movex, float movey, float& lastx, float& lasty, float innerRadius, float elapsed, float smoothness);
	float Test5AnimBlend(const TVector& targetLoc, float xRange, float yRange, const TVector& sourceloc, float xBias, float* xResult, float* yResult);
	float Test5AnimBlendLookDir(const TVector& lookDir, float xRange, float yRange, float xBias, float* xResult, float* yResult);
	void SetAnimTranslationOnlyScalingFactor(float factor);
	void Stun_Change(float amount);
	void UpdateBlendRatio(int slot, float weight);
	int GetNumStates() const { return m_states.Length(); } TScriptState* GetState(int index) const { return m_states.At(index); } int FindState(int score) const { for (int i = 0; i < m_states.Length(); i++) { if (m_states[i]->GetScore() == score) return i; } return -1; }
	TScriptState* GetCurrentState() const { return m_currentState == -1 ? 0 : m_states[m_currentState]; }
	void FacialAnimation_Setup(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head);
	void FacialAnimation_SetupHeadTracking(const char* SightJoint, const char* HeadJoint, const char* LeftShoulder, const char* RightShoulder);
private:
public:
	void RegisterBoneGroup(int slot, const char* boneGroup);
	bool AI_Trans(bool inputCondition, short seqIndex, int tween, int skip);
	bool AI_Trans(bool inputCondition, short seqIndex, int tween, int skip, int target, float bias);
	bool AI_Trans(bool inputCondition, short seqIndex, int tween, int skip, int targetable, const TIDString& pPreferredTargetBone, float bias, float tweenAnimSpeed, bool testStraightPath);
private:
public:
	bool Health_Critical();
	float Health_GetCriticalPoints();
	void Health_SetCritical(float critical);
	void Health_InitialSetup(float health);
	void Health_InitialSetup(float health, float max);
	float Health_GetPercentage();
	float Health_GetPoints();
	float Health_GetMax();
	void Health_SetAmount(float amount);
	void Health_RestorePoints(float amount);
	void Health_RestorePercentage(float amount);
	void Health_SetRegenRate(float);
	virtual void Weapon_ReloadAmmo(bool bUnlimited);
	virtual bool Weapon_FireReady();
	virtual bool Weapon_HasAmmo();
	virtual bool Weapon_IsNewWeapon();
	struct ReplicatedControls
	{
		bool lc;
		bool rc;
		bool uc;
		bool dc;
		float ctrlX;
		float ctrlZ;
		float ctrlAngle;
		float ctrlSpeed;
		float ctrlCameraX;
		float ctrlCameraY;
		float ctrlCameraSpeed;
		float ctrlCameraAngle;
		float ctrlAveSpeed;
	};
	float turnSpeed;
	float turnPercent;
	float animControlSpeed;
	float impactSpeed;
	bool bOnSolidGround;
	bool bOnSlopingGround;
	bool isStunned;
	bool isDead;
	float damageScale;
	int stalkTarget;
	int fallingMode;
	bool bCharacterTarget;
	bool dpad;
	int iSkipTicks;
	int wallSplat;
	short imsReturnSeq;
	scripting::TScriptCharacter::ReplicatedControls replicatedControls;
	// Retail derived constructors place their first member at offset 0xB00.
	unsigned char unkAFC[4];
	virtual void InitLocals();
	bool GetVariable(const TIDString& varName, int& nValue);
	bool SetVariable(const TIDString& varName, int nValue);
	bool GetVariable(const TIDString& varName, bool& bValue);
	bool SetVariable(const TIDString& varName, bool bValue);
	bool GetVariable(const TIDString& varName, float& fValue);
	bool SetVariable(const TIDString& varName, float fValue);
	bool GetVariable(const TIDString& varName, TString& sValue);
	bool SetVariable(const TIDString& varName, const TString& sValue);
	float GetElapsed();
	bool Player_InGodMode();
	int GetPlayerID(); int GetTargetingBoneIndex(int targetID); const TVector& GetBonePosByIndex(short boneIndex, int targetID); bool IsCharacterInFrustum(int id); int GetBoneIndex(const char* name, int targetID);
	int giRawRandom();
	bool ObjectValid(int id);
	bool InThreat();
	int Self();
	void StopDialogLine(int Thread, bool bImmediatelyStopAudio);
	bool SoundPlayOnce(const char* name);
	void SoundPreCache(const char* name); bool FX_PreCache(const TIDString& fxId);
	bool SoundIsPlaying(GSound* pSound);
	void SoundStop(GSound* pSound);
	void SoundRelease(GSound* pSound);
	void EnableFootstepsHACK();
	void DisableFootstepsHACK();
	void SetGlobalPitch(float factor);
	int GrowingBound_Create(float extraRadius, float extraHeight, int numBounds, float YOffset);
	int GrowingBound_Create(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset);
	int AI_ExecuteInterpretedScript(const char* szScript);
	void AI_TriggerBestHint(int id1, int id2, const TVector& vAvoidPos, int* pOptionalCharacter);
	bool AI_AtHint();
	bool AI_GetNavMessage(const TVector& position, const TVector& destination, float& urgency);
	bool AI_Controlled();
	bool AI_IsGloballyDisabled(); bool AI_IsDodgeActive();
	void AI_NotifyActionComplete();
	bool AI_IsDisabled();
	int AI_GetAggressionLevelIndex();
	int AI_GetCurrentActionID(int optionalID);
	int AI_GetCurrentGoalID(int optionalID);
	EAIHintType AI_GetCurrentHintType();
	bool AI_DisableDefaultAnim(); void AI_ResetGuardVars();
	bool Mesh_Named(const char* name);
	bool IsExecutingGoto();
	bool Interact_FindNextNearby();
	void Inventory_PreCacheWeapon(const char* weaponName);
	void FX_AttachStripAttachment(unsigned int& fx, const char* stripName, const TIDString& attachmentName, const char* bindingName);
	void FX_AttachStripBone(unsigned int& fx, const char* stripName, const TIDString& boneName, const char* bindingName);
	void SetGameSpeed(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks);
	bool gbCommand_IsHeld(int cmd, int heldTicks);
	bool gbCommand_WasTapped(int cmd, int backTicks);
	void FX_ScreenShake_directional(float duration, float strength, float radius, float fallOff, const TVector& characterRelativeDirectionalBias, const TVector& characterRelativeDirectionalMagnitude);
	void FX_Destroy(unsigned int& fx); void FX_PushScreenLightBloom(float r, float g, float b, bool applyFullScreenBlooming, bool applyHighScaleBlooming, bool applyLuminosityCutoff, float luminosityCutoff, float tweenTime, float lifetime); void FX_PopScreenLightBloom(float tweenTime);
	void FX_SetProgram(unsigned int& fx, int programIndex, float value); void FX_ScreenMotionBlur(float mag, bool instant); void FX_ScreenFocusBlur(float mag, bool instant);
private:
	void FX_ScreenShake_common(float duration, float strength, float radius, float fallOff, bool useDirectionalBias, const TVector& characterRelativeDirectionalBias, const TVector& characterRelativeDirectionalMagnitude);
public:	bool AI_CanMoveInDirectionWorld(const TVector& vDirWorld, float fDist);
	const char* Nav_ParentType();
	bool Nav_IsSlipping();
	bool Nav_HitWall();
	void Coll_HomingTarget(int capIndex, bool enabled);
	const TVector& Nav_HitWallNormal();
	const TVector& Nav_SlipDirNormal();
	float Nav_HitWallAngle();
	void WallSplat_DefineRule(scripting::TSequence* sequence, int tween, int skip, bool bUpperBody, bool bLowerBody, float angle, float fov, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory, float minVelocity, int m_fallMode, bool bTempRule, const char* pScript);
	void WallSplat_RemoveRule(scripting::TSequence* seq);
	bool FX_SpawnTransient(unsigned int& fx, const TIDString& fxId);
	bool FX_SpawnOwned(unsigned int& fx, const TIDString& fxId);
	void StartUsingCharacterRelativeControls();
	void StopUsingCharacterRelativeControls();
	bool IsUsingCharacterRelativeControls();
	float AI_GetElapsed();
	const TMatrix4& AI_GetCharMtx(int* pOptionalID);
	void ScriptDebug_Sphere(const TVector& vPos, float fRadius, const TRGBA& rgbColor);
	void ScriptDebug_Tube(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor);
	void ScriptDebug_Line(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor);
	void ScriptDebug_Barbell(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbFrom, const TRGBA& rgbTo, const TRGBA& rgbLine);
	void Wounds_KillAll(int CharID);
	void BindTriggerObjectToSequence(int objectID, scripting::TSequence* seq, int triggerAnimTick, int unTriggerAnimTick, bool triggerOnEnter, bool unTriggerOnExit);
	bool GetVariable(const TIDString& varName, int eVarType, void* pDest);
	bool SetVariable(const TIDString& varName, int eVarType, const void* pDest);
	void AI_TriggerBestHint(int* ids, int count, const TVector& vAvoidPos, int* pOptionalCharacter);
	int AI_GetCurrentHint();
	GSound* SoundCache(const char* name, int optionalID);
	ICharacter* GetOwner() const { return m_owner; }
	scripting::TSequence* NextSequence_Get();
	bool CurSequence_MatchOverrideClass(short index);
	bool NextSequence_MatchOverrideClass(short index);
	bool Target_Dead(int id);
	int GetLastReactionPowerLevel();
	void GetPositionOfTarget(int id, TVector* vec);
	void Rotate_TowardsFacing(const TVector& facing, float speed, bool forceLeftTurn, bool forceRightTurn);
	int Target_Get();
	bool IsLayeredSequencePlaying(int slot, bool bIgnoreTweeningOut, short optionalSequenceMatchIndex); bool IsLayeredSeqPtrPlaying(int slot, bool bIgnoreTweeningOut, TSequence* seqPtrMatchIndex);
	bool Target_FindProspects();
	bool Target_FindCharacterProspects();
	void Grapple_GrabTarget(int target, bool bKeepAtSameHeight, bool bDontAllowAttakerMovement, bool bSetMinimumY);
	void Grapple_FlipAttackerAndDefender();
	float Target_Angle(int optionalTarget);
	float Target_Distance(int TargetId, float dx, float dy, float dz);
	void AnimCam_FillInPathSetBasedOnQuadrant(TAnimatedCameraPotentialPathSet& pathSet, float blendIn, float blendOut, bool bMoveWhileBlending, TINTERPTYPE interpType);
	int AnimCam_Play(const TAnimatedCameraPotentialPathSet& pathSet);
	int AnimCam_PlayLast();
	int AnimCam_PlayPath(int animCamHandle, int path, float blendInSecs, float blendOutSecs, bool bMoveWhileTweening, TINTERPTYPE interpType);
	void FX_SendEvent(unsigned int& fx, EParticleEventMsg event);
	void FX_AttachAttachment(unsigned int& fx, int objectId, const TIDString& attachmentName);
	void FX_AttachBone(unsigned int& fx, const TIDString& boneName, bool boneOrientation, int relativeChar);
	void FX_SetOffset(unsigned int& fx, float offsetX, float offsetY, float offsetZ, float yaw, float pitch, float roll, int axis);
	bool FX_CreateDecal(const char* templateName, const TAttachmentInfo& srcInfo, TXYZ, float);
	void SendTriggerEvent(int index, bool untrigger);
	void SendMessageToCamera(int MessageId, TScriptMessage* pMessage);
	void SendMessageFromEnemyToCamera(int MessageId, TScriptMessage* pMessage);
	bool IsCameraActive(const char* CameraName);
	void UnTriggerCamera(const char* CameraName);
	void PushCamera(const char* CameraName);
	void PopCamera();
	void ScriptOnHit(const TIDString& pString, int optionalTarget);
	void Death_Begin(int delayTicks); void Death_Play(int delayTicks);
	void Stun_ChangeTarget(float amount, int optionalTargetID);
	void Damage_Target(float amount, int optionalType, int optionalID);
	const TVector& IntendedFacingDir();
	void Command_IgnoreUntilReleased(unsigned int Command);
	bool Command_FirstPressed(unsigned int Command);
	void UpdateInput(int backticks);
	void CalculateInput(int backticks);
	bool Item_AttachToOwner(const char* itemName);
	int Inventory_GetObjectIDOfPickup(int target);
	void Inventory_Delete(const char* name);
	void Inventory_Pack(int pickupID, bool dropIfCannotPack);
	bool Weapon_IsAnythingHeld(int target);
	TIDString IMS_TypeName();
	TIDString IMS_StateName();
	TIDString IMS_AttachmentName();
	bool IMS_IsProfile(const char* profileName);
	void Phys_SetVeloc(float x, float y, float z);
	void SetFriction(float friction);
	float DistToGroundOffset(float rTraceOffsetAngle, float rTraceOffsetDist, float rTraceTopY, float rTraceBottomY, bool bTraceDebug, int* pOptionalID);
	bool IsOnGround();
	float Coll_GetCapsuleRadius(int capIndex);
	float Coll_GetCapsuleLength(int capIndex);
	void Coll_CapsuleScaleReset(int capIndex);
	void Coll_CapsuleScaleResetAll();
	int Projectile(unsigned int ulTemplate, const TProjectileInfo& origin, const TProjectileInfo& target, int lFXType);
	int CreateBoundToBoneCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset);
	void CombatBound_SetEnabled(bool enable);
	void AI_NotifySound(int eStimType, float volume, bool bTrackNoisemaker, int* pOptionalID, TVector* pOptionalLocation, bool bRequireLOS);
	void AI_Log(const TString& str);
	TAIBrain& AI_GetBrain(); TAIAttributes& AI_GetAttributes();
	int AI_GetTargetCharClass();
	int AI_GetDestinationHint();
	void AI_GetPositionOfTarget(TVector& position);
	bool AI_GetFacingDirWorld(TVector& dir, float* pfTurnAngleDeg);
	bool AI_GetMovementDirection(TVector& dir);
	void AI_GetFacingToObjectByID(int id, TVector& facing);
	void AI_GetAngleToTarget(float& angleDegs);
	bool AI_CanMoveInDirectionCharRel(const TVector& vDirCharRel, float fDist);
	bool SlotIsTweening(int slot);
	bool SlotIsTweeningOut(int slot);
	bool IsCameraLocked();
	bool IsLDCamera();
	bool ProcessUse(bool bInput, int& iResult, int& iItemID, float& rDist, bool bOnlyCheck, float rMaxDist, bool bIgnoreLOS);
	bool AI_CanIBeATarget();
	void AI_SetCanBeATarget(bool canBeATarget);
	void AI_Accept_Dodge();
	int AI_GetObjectIDByName(const TIDString& name);
	void SetCharOpenLevel(int openness);
	void AI_OfferDialog(char* szType);
	void AI_Counter_Offer(const char* key, bool bActivate, float overrideCounterRuleChance);
	bool IMS_IsCharacterDisabled();
	void IMS_EnableCharacter(bool bEnable);
	void IMS_ScriptOverride(bool bEnable);
	int Mesh_Index();
	bool IsCinePlaying();
	void EatButtonInput(int buttonToEat);
	void SetRumbleDirect(float motor1, float motor2);
	int giCommand_Off(unsigned int ulCommand, unsigned int ulBackTicks);
	void Command_FlushStream();
	const TVector& grCharFacingDir(int* pOptionalID);
	void SetIntendedFacingDir(const TVector& v);
	void Stun_SetDamageMultiplier(float multi);
	void Stun_SetBlockDamagePercent(float percent);
	float Stun_GetMaximum();
	void Stun_SetRegenRate(float regen);
	float Stun_GetPercent();
	void Stun_Setup(float fCurStun, float fMaxStun);
	void SetUnlimitedAmmo(bool unlimited);
	bool TargetInInfoBound(int target, int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName);
	bool HasTriggerSequence();
	void VariableListen(const TIDString& varName, const TIDString& scriptName);
	int Weapon_GetEquipType(int weaponIdx);
	bool FullAmmoCheatOn();
	int GetTargetID();
	bool IsFirstTickPass(float* pTotalTimeElapsed);
	float TimeSinceLostEnemy();
	bool Command_MouseMovingLeft();
	bool Command_MouseMovingRight();
	void L_CtrlToChar(const TVector& vCtrl, TVector& vChar);
	void L_CharToCtrl(const TVector& vChar, TVector& vCtrl);
	float grCtrlToChar_X(float x, float z);
	float grCtrlToChar_Z(float x, float z);
	float grCharToCtrl_X(float x, float z);
	float grCharToCtrl_Z(float x, float z);
	int giCommand_Taps(unsigned int ulCommand, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd);
	int giCommand_Taps(int Command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset);
	int giStick_Taps(float Angle, float AngleSlop, int HoldTicks, int MaxHoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset);
	bool giStick_Taps(int TapAmount, float Angle, float AngleSlop, int HoldTicks, int MaxHoldTicks, int ReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset);
	void Phys_RemoveController(int PhysicsControllerID);
	bool Phys_IsControllerActive(int PhysicsControllerID);
	int Phys_GetControllerType();
	void Projectile_PreCache(int templateId);
	void Projectile_Delete(int ProjectileId);
	bool IsSupported();
	bool Inventory_Contains(const char* pName);
	short GetDefaultSeqIndex(scripting::TSequence* seqPtr) const;
	bool Weapon_IsAbleToReload(); bool Fire(int style); bool Fire(int group, int mode, int style);
	bool Weapon_HasMeleeComponent();
	bool Weapon_HasRangedComponent();
	bool Inventory_UseItem();
	bool Inventory_UsePackedItem(int iPickupID);
	bool Condition(int type);
	bool Weapon_HasRangedComponent(int weaponID);
	bool Weapon_HasMeleeComponent(int weaponID);
	bool Inventory_IsHeldWeaponUpgraded(int target);
	bool Inventory_Visible();
	void Inventory_PackObject(int objectID);
	IObject* Interact_GetObject();
	IPickup* Interact_GetPickup();
	ITriggerActivate* Interact_GetTriggerActivate();
	bool Weapon_GetMaxAmmo(const char* weaponName, int& clipSize, int& maxAmmoUnloaded);
	bool Weapon_GetCurrentAmmo(const char* weaponName, int& ammoInClip, int& ammoLeft);
	void Inventory_Drop(bool dropAll, int pickupID, bool overrideCanDrop);
	bool Weapon_Upgrade(const char* source, const char* upgrade);
	bool AI_SafeToShoot();
	int AI_GetNumSquadMembers();
	bool AI_IsSquadLeader();
	bool AI_IsRunningToCover();
	int AI_GetBestKnownEnemy();
	bool AI_StraightPathExistsTo(const TVector& vWorldPos, const TVector* pOptionalFrom);
	void AI_Counter_Offer_Group(const char* key, bool bActive, float Radius, bool check360, int coolDownTicks, float overrideCounterRuleChance);
	void AI_TriggerHint(int id, int pOptionalCharacter);
	void AI_GetSquadPartnerID(int iPartnerIndex, int& nPartnerID);
	bool AI_GetSquadLeaderInfo(int* id, int* charClass);
	bool AI_GetPositionOfObjectByID(int id, TVector& position);
	void AI_AddSquadConfidence(float change);
	void AI_MultSquadConfidence(float change);
	TVector AI_GetTargetAimPosition();
	void AI_GetFacingToAimPosition(TVector& facing);
	bool AI_ShouldAttack(int id, bool bAlsoCheckTheirStance);
	void AI_DirCharRelToWorld(TVector& dir);
	float AI_GetAngleBetweenFacings(const TVector& facing1, const TVector& facing2);
	bool Target_DistanceBetween(float rMinThreshold, float rMaxThreshold, int TargetId);
	TVector ConvertAngleToFacing(float angle);
	bool CinematicMode();
	float Target_DistanceSquared(int TargetId, float dx, float dy, float dz);
	bool InPlayerFOV(float angleRange, int facing, bool bUseHeadAlignment);
	void GetFeetPositionOfTarget(int id, TVector* vec);
	void L_SetupHomingFromAttack(THoming& homing, int idTarget, const TAttackEntry* pInfo, int boneIndex);
	bool L_Target_IsInRange(const TVector& targetPos, float angleCenter, float angleRange, float distance, bool useHeadDirection);
	TVector GetOffsetWorldPos(float xOffset, float yOffset, float zOffset);
	void FX_Scale(unsigned int& fx, float scale);
	void FX_AttachMesh(unsigned int& fx, int objectId, const TIDString& meshName);
	void FX_KillParticles(unsigned int& fx);
	void StripFX_PreCache(const char* texture);
	void StripFX_Trigger(int stripID);
	void StripFX_UnTrigger(int stripID);
	void StripFX_ShiftColor(int stripID, float a, float r, float g, float b, float time);
	bool Target_IsDeathInitiated();
	bool Target_Health_Critical();
	void SendMessageToCharacter(TScriptMessage* pMessage);
	void SendMessageToPhysics(TScriptMessage* pMessage);
	TIDString IMS_MeshName();
	bool Init();
	bool ExecuteTransition(short seqIndex, int tweenTicks, int skipTicks, int slot, int defaultTweenOutLength, float tweenAnimSpeed, bool calledFromNetCode, bool allowTransToSelf);
	bool ExecuteTransition(scripting::TSequence* seq, int tweenTicks, int skipTicks, int slot, int defaultTweenOutLength, float tweenAnimSpeed, bool calledFromNetCode, bool allowTransToSelf);
	void RestoreRemappedSequence(short seqIndex);
	bool AnimCam_IsPathObscured(int handle, int path, float rayLength0to1);
	int AnimCam_GetNumPaths(int handle);
	void Anim_SetTargetSpeed(int target, float speed, int slot);
	void SetFootstepState(const char* state);
	bool IsHeadTracking();
	bool IsHeadTrackingOutOfAngleRange();
	void Mesh_Scale(float scaleFactor, int ticksToInterp);
	void Mesh_HideMaterial(const char* name);
	void Mesh_ShowMaterial(const char* name);
	int IMS_GetEquipEventPickupID();
	void IMS_Ghost(bool bEnable);
	bool Mesh_RenderLink(const TIDString& name);
	bool IMS_IsInGrappleOfCharacterInIMS(TIDString& idsIMSTypeName);
	void CharEventManager_OverrideAnimation(const char* animName, int slot);
	void CharEventManager_OverrideSequenceAndAnimation(const char* sequenceName, const char* animName, int slot);
	float Stun_GetTargetCurrent();
	void RotateFacing(float rDegrees);
	void Mesh_Hide(const char* name);
	void Mesh_Show(const char* name);
	float TargetHealth_GetPercentage();
	void Stun_SetTargetDamageMultiplier(float multi, int optionalTargetID);
	float VectorWorldFacingAngle(const TVector& v);
	bool UseTrigger();
	void L_SetupHomingFromInteraction(THoming& out, const TGCharInteraction* pRec);
	void AddHomingBone(TIDString boneID);
	float Target_GetVertDistanceToTarget(int targetId);
	bool Target_CurSequence_IsSeqIndex(short seqIndex, int optionalID);
	bool MoveSafe(float x, float z, bool bCheckGround);
	void TransByName(const char* name, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf);
	bool IMS_ReadyToUse(int& idIMS, bool& bAutoStarting, bool& bAlign, float& HorizontalDistToIMS, float& AngleToIMS, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailedSeq, float FullSpeedDist, float FullSpeedAngle);
	bool IMS_AttemptNav(int idIMS, bool& bAutoStarting, bool& bAlign, float& HorizontalDistToIMS, float& AngleToIMS, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailSequence, float FullSpeedDist, float FullSpeedAngle);
	float IntendedFacingDirAngle();
	float WorldFacingAngle();
	void Debug_DisplayTrace(TVector& vPoint1, TVector& vPoint2, const TRGB rgbPoint1, const TRGB rgbPoint2, const TRGB rgbLine);
	bool Target_IsInFOV(float fov, int target);
	float AngleDifference(float a, float b);
	void IMS_LinkedMeshAnimation(const char* MountName, bool bPlayBackward);
	void GetFacingToTarget(int id, TVector* pDir);
	void RumbleConstant(float rMagnitude, unsigned int ulDuration, float rAttackLevel, unsigned int ulAttackTime, float rFadeLevel, unsigned int ulFadeTime);
	void RumbleRamp(float rStart, float rEnd, unsigned int ulDuration, unsigned int ulSamplePeriod);
	void RumblePeriodic(unsigned int ulType, float rMagnitude, unsigned int ulDuration, unsigned int ulPeriod, float rAttackLevel, unsigned int ulAttackTime, float rFadeLevel, unsigned int ulFadeTime);
	bool AI_IsMovementOverriden();
	bool AI_HintTasksComplete();
	bool AI_IsPausedAtHint();
	bool AI_Counter_Valid();
	bool AI_EnRouteToCover();
	void AI_Declare_Branch(scripting::TSequence* pSequence, float weight);
	float Target_GetDist(int target);
	void Teleport(const TVector& vPosWorld);
	const TVector& GetBonePos(TIDString boneID);
	const TVector& grCtrlFacingDir_CharRel(float X, float Z);
	const TVector& grCtrlFacingDir_CamRel(float X, float Z);
	const TVector& grCtrlFacingDir(float X, float Z);
	const TVector& grCtrlFacingDir2(float X, float Y, float Z);
	void RotateIntendedFacingDir(float radians);
	float grFacingAngle(const TVector& facing);
	float SmoothInput(float input, float desiredInput, float& velocity, float smoothing, float maxSpeed);
	void Phys_ScaleVeloc(float x, float y, float z);
	void IMS_GhostLinkedMesh(const char* MountName, bool bGhost);
	void ConvertStickInputToCamRel(float& rNavX, float& rNavZ);
	void Target_Set(int target);
	int AcquireTarget(float distance, float angle, int direction, bool UseHeadDirection, int ignoreID, float verticalDist, bool includeFriendlyTargets);
	TMatrix4 GetBoneMat(TIDString boneID);
	TVector GetOffsetBonePos(TIDString boneID, float xOffset, float yOffset, float zOffset);
	bool L_Target_IsOnGround(const TGTargetProspect* pProspect);
	void UpdateGrappleTargetBlendRatio(int slot, float weight);
	bool L_Target_IsInRange(const TVector& targetPos, float distMin, float distMax, float vertMin, float vertMax, int targetable);
	TVector Target_DirLocal(int optionalTarget);
	bool Target_Behind(float angleRange, int optionalTarget);
	int AnimCam_PlayBestPathBasedOnQuadrant(int animCamHandle, float blendInSecs, float blendOutSecs, bool bMoveWhileTweening, TINTERPTYPE interpType);
	float Setup2PoseBlend(const TVector& targetLoc, float& lastAimY, float maxChange, float yRange, const TVector& sourceLoc, float weight);
	float Setup2PoseBlend(const TVector& targetLoc, float& lastAimY, float maxChange, float yRange, TIDString boneID, float weight);
	float Test5AnimBlend(const TVector& targetLoc, float xRange, float yRange, TIDString boneID, float xBias, float* xResult, float* yResult);
	const TIDString& AI_GetAggressionLevel();
	const TIDString& AI_GetInterestPointType();
	void AI_PressRightStickWorld(const TVector& dir, float magnitude, bool noBackwards);
	void AI_PressRightStickLocal(const TVector& dir, float magnitude, bool noBackwards);
	void AI_DirWorldToCharRel(TVector& dir);
	bool AI_ForceFightOwner();
	void AI_NotifyDisengageHint();
	bool AI_GetDestinationHintFacing(TVector& hintFacing);
	void AI_Counter_Rule(const char* key, short counterAttack, float chanceUse);
	void AI_GetTurnSpeedRange(float& fMin, float& fMax);
	int AI_GetNumEnemiesInRange(float range);
	bool AI_AllowAttackMovement();
	bool AI_HasPartner(float fWithinRadius, int* pID);
	float AngleBetween2d(const TVector& A, const TVector& B);
	float grCtrl_X(int backtick);
	float grCtrl_Z(int backtick);
	float grCtrl_CameraX(int backtick);
	float grCtrl_CameraZ(int backtick);
	float grCtrl_Speed(int backtick);
	float grCtrl_CameraSpeed(int backtick);
	float grCharToCtrl_Angle(float x, float z);
	bool AntiHoming(float level);
	int AI_GetBuddyTransID(float direction, float angle, float distance);
	bool Target_IsInRange(float angleCenter, float angleRange, float distMin, float distMax, float vertMin, float vertMax); bool L_Target_IsInAngle(const TVector& targetDir, float angleCenter, float angleRange); bool L_Target_IsFacing(ICharacter* pChar, const TVector& targetPos, const TVector& targetFacing, float angleCenter, float angleRange); bool L_Target_IsInIntendedAngle(ICharacter* pChar, const TVector& targetPos, float angleCenter, float angleRange); void TeleportRelativeToTarget(int id, const TVector& vRelative); int GetSeemlessTweenFrame(int animFrame, scripting::TSequence* from, scripting::TSequence* to); void Inventory_Add(const char* name, bool bHold, int count, bool bDrop); bool Weapon_UpgradeClipSize(const char* weaponName, int newClipSize); bool Weapon_AddAmmo(int amount, const char* weaponName); bool Mesh_RenderUnlink(const TIDString& name); bool Mesh_SetAlpha(float targetAlpha, int ticksToInterpolate); bool Mesh_SetDiffuse(float r, float g, float b, int ticksToInterpolate);
private:
	void FindDefaultSequence();
	void GatherMySequences(TArray<scripting::TSequence *>& sequences);
public:
	static int GetCurrentlyEvaluatingSlot() { return s_currentSlot; }
	scripting::TStyle* GetRemappedSequence(short seqIndex) { return m_remappedAnims.At(seqIndex); }
	float GetLengthModSpeed() { return m_lengthModSpeed; } void SetLengthModSpeed(float s) { m_lengthModSpeed = s; }
	const TArray<scripting::TSequenceMapping>& GetMySequences() const { return m_mySequences; }
	scripting::TScrSequenceInstanceData* GetSequenceData(short index) const { return &m_seqData[index]; } // scriptcharacter.h:288
	TIDString Weapon_GetName(int idx);
	TIDString Weapon_TargetGetName(int target, int idx);
	void InitSequencePoseBlendViewMappers(); void RemapSequence(short seqIndex, const char* names); short GetOverriddenSeqIndex(scripting::TSequence* seqPtr) const; TResource<HavokAnimationAPI::THavokAnimData> FindAnimationByName(const char* name) const; void HandleWound(EAICharClass attackerCharacterClass, TIDString weaponName, unsigned int hitLocation, TIDString damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int powerLevel); TAIEvents& AI_GetEvents(); bool Inventory_GrabPickup(int intendedPickupID, bool PlayDialog, bool UseSecondary); scripting::TSequence* Interact_GetSequence(); bool AI_GetCoverInfo(TAICoverWallInfo& coverInfo); float DistToWall(float rTraceAngle, float rTraceHeight, float rTraceDist, bool bTraceDebug, int* pOptionalID); bool CheckForLedgeFace(float rTraceAngle, float rTraceHeight, float rTraceDist, bool bTraceDebug); bool Nav_IsBlocked(const TVector& v, bool bFirst); float Setup5AnimBlend(const TVector& targetLoc, float& lastAimX, float& lastAimY, float maxChange, float xRange, float yRange, TIDString boneID, float elapsed, float xBias, float weight); float Setup5AnimBlendLookDir(const TVector& lookDir, float& lastAimX, float& lastAimY, float maxChange, float xRange, float yRange, float elapsed, float xBias, float weight); bool ForceTarget_Enemy(); void SetLayerRule(int layerID, bool bStatus); bool Rotate_FaceTargetNowWithMaxRotation_tm(int idToFace, float degreesPerSecond, float maxRotation, int priority, float offsetAngle); bool L_CheckAttack(struct TAITrans& trans, ICharacter* pChar, const struct TAttackEntry* pInfo, const struct TGTargetProspect* pProspect, float fMinDist, float fMaxDist, const TIDString& idsAnim, int iFlags);
protected:
	int DefineStickyCapsule(const char* name, float radius, float offset_x, float offset_y, float offset_z, float minTimeToLock, float maxTimeToLock, float minLockDist, float maxLockDist, bool precisionOnly); void DefineStickyHierarchy(const char* name, unsigned int direction, int targetIndex);
};
} // namespace scripting
struct TAISquad;
namespace scripting { TAISquad* AI_GetSquad(TScriptCharacter* pChar); }
#endif
