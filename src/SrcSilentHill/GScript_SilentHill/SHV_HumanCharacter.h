#ifndef SHV_HUMANCHARACTER_H
#define SHV_HUMANCHARACTER_H

#include "SHV_BaseCharacter.h"
#include "SHV_HumanHeadTracking.h"
#include "SHV_HumanRecordPlayerIMS.h"
#include "SHV_HumanInventory.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
struct TAIBrain;
struct TIDString;
struct GSound;
struct char_script_Human : public char_script_BaseCharacter
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Human", sizeof("char_script_Human"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } // FUNCTION: SHH 0x108d26b0
	typedef char_script_BaseCharacter Parent;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } // FUNCTION: SHH 0x108d26e0
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } // FUNCTION: SHH 0x108d2760
	static const char* GetRTTIName();
	virtual const char* GetTypeName() { return "char_script_Human"; } // FUNCTION: SHH 0x108d2790
	static const char_script_Human* CheckRTTI();
	typedef char_script_BaseCharacter parent;
	char_script_Human(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x108cfc50
	virtual const char* GetScriptName() const { return "Human"; } // FUNCTION: SHH 0x108d27b0
	virtual void GetHierarchyNames(TArray<char const *>& names) { names.Add("Human"); names.Add("BaseCharacter"); names.Add("base"); } // FUNCTION: SHH 0x108d27d0
	virtual void PreCache();
	virtual void SetupClassInfo();
	virtual void InitClassInfo();
	virtual void InitScript();
	virtual void InitInLevel();
	virtual void StartFX();
	virtual void StopFX();
	virtual void TickScript(float elapsed);
	virtual void ExecuteCommonMoves(float elapsed);
	virtual bool IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun);
	virtual void HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted);
	virtual bool CheckActionPreconditions(EAIActionType action, TAIBrain& Brain);
	virtual void DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void AddStates();
	HeadTrackingVariables HV;
	RecordPlayerVariables RV;
	HumanInventoryVariables IV;
	float lastAimX;
	float lastAimZ;
	ScriptTimer tPitchResetTimer;
	ScriptTimer tPitchRestoreTimer;
	bool bInteract_Pickup;
	bool bInteract_Investigation;
	bool bInteract_IMS;
	bool bInteract_Trigger;
	bool bInteract_DropTemporary;
	bool bIMS_BridgeFail_1;
	bool bIMS_BridgeFail_2;
	bool bIMS_BridgeFail_3;
	bool bIMS_BridgeSucceed_1;
	bool bIMS_BridgeSucceed_2;
	bool bIMS_BridgeSucceed_3;
	bool bIMS_StruggleDoor_Success;
	int iIMS_ButtonTapCounter;
	bool bIMS_DoorShoveOpen;
	bool bIMS_ActionReleased;
	bool bIMS_ForceDoubleTap;
	bool bIMS_RunningWhileEngaged;
	bool bAllowBlockingDuckTest;
	bool bSawIdleFXStarted;
	bool bSawMotorIsOn;
	bool bSawCollisionWasOn;
	bool bSawInHeavyAttack;
	bool bSawIdleSoundOn;
	bool bSawHeavySoundOn;
	bool bHumanCharIsCurtis;
	ScriptTimer tSawSoundFXTimer;
	ScriptTimer unk12C4; // The PC constructor initializes an additional timer here.
	int iSawMotorFXTimer;
	float rSawMotorStamina;
	float rHumanGrapplePowerPool;
	float rIntendedGrappleSpeed;
	ScriptTimer tTicksUntilNextSeqEvent;
	ScriptTimer tTicksUntilSmogPwrCountsDown;
	unsigned int fxFallingLeaves;
	unsigned int fxGroundAttackDust;
	unsigned int fxSawEngineSmoke;
	unsigned int fxSawEngineIdle;
	unsigned int fxSawEngineSpark;
	GSound* sfxElleAngry01;
	GSound* sfxElleAngry02;
	GSound* sfxElleAngry03;
	GSound* sfxShotgunReload;
	GSound* sfxSentinelStruggleLoop;
	GSound* sfxSentinelSolvedEnter;
	GSound* sfxDoorUnlock;
	GSound* sfxSawStart;
	GSound* sfxSawIdleLoop;
	GSound* sfxSawThrustLoop;
	GSound* sfxSawFleshLoop;
	GSound* sfxSawSlash;
	GSound* sfxSawStall;
	GSound* sfxAlexBreath_Run;
	GSound* sfxAlexBreath_Walk;
	GSound* sfxEquip_Knife;
	GSound* sfxEquip_Pipe;
	GSound* sfxEquip_Axe;
	GSound* sfxEquip_Saw;
	GSound* sfxEquip_Pistol;
	GSound* sfxEquip_Shotgun;
	GSound* sfxEquip_Rifle;
	GSound* sfxEquip_Laser;
	GSound* sfxEquip_PistolUpg;
	GSound* sfxEquip_ShotgunUpg;
	GSound* sfxEquip_RifleUpg;
	GSound* sfxFleshWall_Idle;
	GSound* sfxBrick_Struggle;
	GSound* sfxSewer_Door_CrankF;
	GSound* sfxSewer_Door_CrankB;
	GSound* sfxSewer_Door_Open;
	GSound* sfxSewer_Door_Close;
	GSound* sfxLair_Gate_Open;
	GSound* sfxLair_Gate_Close;
	GSound* sfxUseSerum;
	GSound* sfxUseHealth;
	bool bTrackingTarget;
	TVector vMeleeAimPos;
	TVector vMeleeAimOldPos;
	int iMeleeAimTimerMax;
	ScriptTimer tMeleeAimTimer;
	int BossTargetBoneOne;
	int BossTargetBoneTwo;
	int BossTargetBoneThree;
	int BossTargetBoneFour;
	int BossTargetBoneFive;
	int BossTargetBoneSix;
	int BossTargetBoneSeven;
	int BossTargetBoneEight;
	int BossTargetBoneNine;
	int BossTargetBoneTen;
	float rAimDirection;
	float rLastAIFootstepTrigger;
	bool bLightAttack;
	bool bHeavyAttack;
	bool bFinisherAttack;
	bool bAnyAttack;
	bool bDefense;
	bool bStickUp;
	bool bStickDown;
	bool bStickLeft;
	bool bStickRight;
	bool bStickNeutral;
	bool bDodgeBeingOffered;
	bool bImmunityOn;
	unsigned int fxAlexShoulder;
	unsigned int fxAlexNeck;
	unsigned int fxBloodGushKnifeSmall;
	unsigned int fxBloodGushKnifeLarge;
	unsigned int fxBloodGushFinisher;
	unsigned int fxBloodGushNeck;
	unsigned int fxBloodGushLarge;
	unsigned int fxBloodGushLargeB;
	unsigned int fxIMSFleshWallIn;
	unsigned int fxIMSFleshWallCut;
	unsigned int fxIMSFleshWallOut;
	unsigned int fxBodyFallDust;
	unsigned int fxDodgeRollDust;
	unsigned int fxWallImpactSpark;
	unsigned int fxSawGrappleBlood;
	int iGrappleTimer;
	int iKickCounter;
	int iGetHealth;
	bool bDucking;
	ScriptTimer tFireDelayTimer;
	ScriptTimer tFireHoldTimer;
	int iShotCounter;
	bool bUsingHurtNav;
	bool bUsingAutoDodge;
	ScriptTimer tCoughTimer;
	bool bDisablePackEquipAnims;
	bool bForceDodgeCamOff;
	bool bLockFlashlightAlexRel;
	bool bGetUp_InputInvalid;
	float rGetUp_AnimSpeed;
	bool bActionDoubleTap;
	ScriptTimer tActionTapTimer;
	bool bMelee_OfferAttack;
	ScriptTimer tMelee_AttackTimer;
	ScriptTimer tAlly_RegenerationTimer;
	int iNearBoneNum;
	ScriptTimer tTargetBoneTimer;
	bool bDoFastAimBlend;
	TVector vMy_LastPos;
	TVector vTarget_LastPos;
	TArray<int> dTargetBoneList;
	float fPrevVertInput;
	float fVertStickVelocity;
	int swarmAttachID;
	int swarmID;
	int precisionGunBound;
	int precisionRifleBound;
	int humanGrowingBoundSet;
	bool bIdleOnly;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dbind_hips;
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightLeg;
	int m_capsule_Dbind_rightFoot;
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftLeg;
	int m_capsule_Dbind_leftFoot;
	int m_capsule_Dbind_spine3;
	int m_capsule_Dbind_neck1;
	int m_capsule_Dbind_leftArm;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_leftHand;
	int m_capsule_Dbind_rightArm;
	int m_capsule_Dbind_rightForearm;
	int m_capsule_Dbind_rightHand;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Bounds_Update();
	void Head_UpdateTracking();
	void UpdateSmokeReaction();
	void IMS_LadderSpeedScaler(const float rBonusSpeedMax);
	virtual void IMS_HandleAttachAttempt();
	virtual bool Nav_HurtStateNeeded();
	virtual bool Nav_DefenseValid();
	void Nav_DodgeRollControl();
	void Ally_RegenerateHealth();
	void Melee_StoreInput();
	void Melee_UpdateAttackDelay();
	bool Melee_AttackValid();
	bool Melee_DefenseValid();
	bool Melee_IsMoveUnlocked(int iWeaponType, int iMove);
	virtual void Melee_OfferAttacks();
	virtual void Melee_OfferGroundAttacks();
	virtual void Melee_OfferFinishers() {} // FUNCTION: SHH 0x108d3db0
	virtual void Melee_OfferDefenses();
	void Melee_DefenseRotateScaled(bool bDodgeRoll);
	void Melee_DefenseOfferAttacks(int iWindowStart, int iWindowEnd, int iImmunityLevel);
	void Melee_DefenseOfferEarlyExit(int iExitOverride);
	void Melee_DefenseHandleExit();
	bool Melee_ValidatePerfectDefense(int iDir1, int iDir2, int iDir3, int iDir4, bool bStalkNeeded);
	bool Melee_ValidateCharacterDefense();
	bool Melee_ValidatePipeOrderDefense();
	bool Melee_IsDodgeDirectionPerfect(int iTestDirection);
	int Melee_SelectDodgeDirection();
	void Melee_SelectTargetBone(TVector& vSourcePos, TVector& vTargetPos, bool bAllowAnyBone);
	void Melee_UpdateAimBlend();
	void Melee_ResetAimBlendData();
	void Melee_HandleSawMotor();
	void Melee_HandleGetUpSpeed();
	void Melee_HandleGetUpSpeedVsSiam();
	void Ranged_Reset();
	void Ranged_UpdateAimBlend();
	bool Ranged_UpdateAIInput(TAIBrain& Brain);
	bool Ranged_ProcessControls();
	void Ranged_UpdateAutomaticFireRate();
	void Ranged_UpdateReticule();
	void Ranged_UpdateAccuracy();
	void Ranged_IncrementInaccuracy(int& rAccuracyMod, int iIncrement);
	void Ranged_CalculateStickInaccuracyMod(float& rAccuracyMod, float rStickSpeed);
	bool Ranged_IsTryingToFire();
	bool Ranged_IsTryingToReload();
	bool Ranged_Fire();
	void Ranged_FireWithPlayerEffects();
	void Ranged_Reload();
	bool Ranged_HandleWeaponFire();
	void Ranged_HandleShotgunFire(float rCenterSpread, float rWildSpread);
	bool Ranged_HandleAutomaticFire();
	void Interact_ProcessAction();
	bool Interact_DetermineActionType();
	bool Interact_IsActionTypeSet();
	void Interact_ResetActionTypes();
	void Interact_DetectActionDoubleTap();
	bool Interact_ValidateStatusAndInput();
	void Interact_CheckReachForPickup();
	void Interact_EquipPickupFromWorld();
	bool Item_CanEquipSelected();
	void Item_EquipSelected(bool bPlayAnimation);
	void Item_UnequipSelected(bool bPlayAnimation);
	void Item_ProcessControls();
	void Item_UpdateEquipmentStatus();
	void Item_UpdateWeaponState();
	virtual void Item_UpdateTarget();
	void Item_ProcessEquipControls();
	void Item_SwitchEquipTypeImmediate(int iPickupID);
	void Item_SwitchEquipType(bool bPlayAnimation);
	void Item_PlayEquipSFX();
	void Item_SwitchToMelee();
	void Item_SwitchToRanged();
	void Item_SwitchToBareHands();
	void Item_UpdateWeaponOverrides(int iTweenFrames);
	bool Item_IsEquipping();
	bool Item_IsPacking();
	bool Item_IsAiming();
	bool Item_IsFiring();
	bool Item_IsReloading();
	bool Item_IsAnythingInHand();
	bool Item_IsSelectedInHand();
	bool Item_Is1HTempSelected();
	bool Item_Is2HTempSelected();
	bool Item_IsTempSelected() { return Item_Is1HTempSelected() || Item_Is2HTempSelected(); }
	bool Item_Is1HMeleeInHand();
	bool Item_Is2HMeleeInHand();
	virtual bool Item_IsMeleeInHand() { return Item_Is1HMeleeInHand() || Item_Is2HMeleeInHand(); } // FUNCTION: SHH 0x108d3dc0
	bool Item_Is1HTempInHand();
	bool Item_Is2HTempInHand();
	bool Item_IsTempInHand() { return Item_Is1HTempInHand() || Item_Is2HTempInHand(); }
	bool Item_Is1HRangedInHand();
	bool Item_Is2HRangedInHand();
	virtual bool Item_IsRangedInHand() { return Item_Is1HRangedInHand() || Item_Is2HRangedInHand(); } // FUNCTION: SHH 0x108d3e10
	virtual bool Item_IsWeaponInHand(int iWeaponType, int iTarget);
	bool Item_IsShotgunInHand();
	bool Item_IsFullAutoInHand();
	void Valve_TurnStruggle();
	void Valve_TurnStruggleReverse();
	void PlayBreathingSounds();
	virtual void InitCharacterSpecific() {} // FUNCTION: SHH 0x108d3e60
	virtual void Flashlight_Suspend() {} // FUNCTION: SHH 0x108d3e70
	virtual void Flashlight_Release() {} // FUNCTION: SHH 0x108d3e80
	virtual void Flashlight_SetTargetToPrecision() {} // FUNCTION: SHH 0x108d3e90
	virtual void Flashlight_SetSourceAndTargetToDefault() {} // FUNCTION: SHH 0x108d3ea0
	virtual void Flashlight_EnableParticleFogHighlighting(bool b, float f) {} // FUNCTION: SHH 0x108d3eb0
	static bool m_unDeadStripped;
};

#endif
