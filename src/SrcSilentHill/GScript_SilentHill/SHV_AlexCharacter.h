#ifndef SHV_ALEXCHARACTER_H
#define SHV_ALEXCHARACTER_H

#include "SHV_HumanCharacter.h"
#include "SHV_HumanFlashlight.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct GSound;
struct IAlex;
struct TMatrix4;
struct char_script_Alex : public char_script_Human
{
	SCRIPT_RTTI_DECLARE(char_script_Alex, char_script_Human) // FUNCTION: SHH 0x108d4230 // FUNCTION: SHH 0x108d4260 // FUNCTION: SHH 0x108d42e0 // FUNCTION: SHH 0x108d4310
	typedef char_script_Human parent;
	char_script_Alex(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // STUB: SHH 0x108cfb20 // Inline ScriptTimer(int) adds 12 here but expands AlexFlashlightVariables (577 vs 373). Parenthesized TicksToTime keeps those calls but loses 12 here and in Construct. Check nested TimeToTicks trial.
	virtual const char* GetScriptName() const { return "Alex"; } // FUNCTION: SHH 0x108d4330
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x108d4350
	{
		
names.Add("Alex"); names.Add("Human"); names.Add("BaseCharacter"); names.Add("base");
	}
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
	AlexFlashlightVariables FV;
	int Knife_Heavy;
	int Knife_Combo;
	int Knife_Stun;
	int Knife_Finisher;
	int Knife_Defense;
	int Knife_PerfectDefense;
	int Knife_CounterAttack;
	int Knife_CounterStun;
	int Knife_InstantFinisher;
	int Pipe_Heavy;
	int Pipe_Combo;
	int Pipe_Stun;
	int Pipe_Finisher;
	int Pipe_Defense;
	int Pipe_PerfectDefense;
	int Pipe_CounterAttack;
	int Pipe_CounterStun;
	int Pipe_InstantFinisher;
	int Axe_Heavy;
	int Axe_Combo;
	int Axe_Stun;
	int Axe_Finisher;
	int Axe_Defense;
	int Axe_PerfectDefense;
	int Axe_CounterAttack;
	int Axe_CounterStun;
	int Axe_InstantFinisher;
	int Saw_Heavy;
	int Saw_Combo;
	int Saw_Stun;
	int Saw_Finisher;
	int Saw_Defense;
	int Saw_PerfectDefense;
	int Saw_CounterAttack;
	int Saw_CounterStun;
	int Saw_InstantFinisher;
	int IntendedFacing;
	int TargetDebug;
	int FlashDebug;
	int WallHitDebug;
	int BumpDebug;
	int BumpPollRate;
	int TutorialActive;
	int ControlScheme;
	int iForcedPushBack;
	bool bFirstTimeLosing;
	bool bFirstTimeWinning;
	bool bGurneyIdleStartedOnce;
	int iCameraEnvironment;
	const char* sCam_Idle;
	const char* sCam_Walk;
	const char* sCam_Run;
	bool bDucking;
	float rLastAIFootstepTrigger;
	const char* sInvestigation_HeldItem;
	int iInvestigation_SavedPickupID;
	ScriptTimer tExitInvestigationTimer;
	bool bUseSepulCam;
	bool bSepulCamOn;
	bool bNavCameraOn;
	bool bPrecisionCameraOn;
	bool bAnimatingButtonTriggered;
	bool bRStick_WasHeld;
	int iCameraState;
	ScriptTimer tInitialPitchResetTimer;
	bool bIsIntialPitchReset;
	float rScarletPryTime;
	bool bQuickSelect_RotationOff;
	bool bCombatWheel_Disabled;
	unsigned char elevatorBrokenFlags;
	bool bCamHasSnapped;
	TVector4 vPrevCFacing;
	bool bLStickLeftLast;
	bool bLStickRightLast;
	ScriptTimer tSwarmAttachmentTimer;
	GSound* sfxRadioSwitch;
	bool unk16F0; // PC-only: cleared by InitLocals, not in the X360 build
	bool unk16F1; // PC-only: cleared by InitLocals, not in the X360 build
	GSound* sfxTortureChairDrilling;
	GSound* sfxTortureChairStanding;
	unsigned int fxLegBlood;
	virtual void InitLocals() // FUNCTION: SHH 0x108d43d0
	{
		parent::InitLocals();
		FV.Init(this);
		Knife_Heavy = -1; Knife_Combo = -1; Knife_Stun = -1; Knife_Finisher = -1; Knife_Defense = -1;
		Knife_PerfectDefense = -1; Knife_CounterAttack = -1; Knife_CounterStun = -1; Knife_InstantFinisher = -1;
		Pipe_Heavy = -1; Pipe_Combo = -1; Pipe_Stun = -1; Pipe_Finisher = -1; Pipe_Defense = -1;
		Pipe_PerfectDefense = -1; Pipe_CounterAttack = -1; Pipe_CounterStun = -1; Pipe_InstantFinisher = -1;
		Axe_Heavy = -1; Axe_Combo = -1; Axe_Stun = -1; Axe_Finisher = -1; Axe_Defense = -1;
		Axe_PerfectDefense = -1; Axe_CounterAttack = -1; Axe_CounterStun = -1; Axe_InstantFinisher = -1;
		Saw_Heavy = -1; Saw_Combo = -1; Saw_Stun = -1; Saw_Finisher = -1; Saw_Defense = -1;
		Saw_PerfectDefense = -1; Saw_CounterAttack = -1; Saw_CounterStun = -1; Saw_InstantFinisher = -1;
		iForcedPushBack = 0;
		IntendedFacing = 0;
		TargetDebug = 0;
		FlashDebug = 0;
		WallHitDebug = 0;
		BumpDebug = 0;
		BumpPollRate = 0;
		TutorialActive = 0;
		ControlScheme = 0;
		bCharacterIsAlex = true;
		bUseSepulCam = false;
		bSepulCamOn = false;
		bNavCameraOn = false;
		bPrecisionCameraOn = false;
		bAnimatingButtonTriggered = false;
		bRStick_WasHeld = false;
		iCameraEnvironment = 0;
		iCameraState = 0;
		tInitialPitchResetTimer = 10;
		bIsIntialPitchReset = false;
		rScarletPryTime = 0.0f;
		sCam_Idle = "Idle";
		sCam_Walk = "Walk";
		sCam_Run = "Run";
		sInvestigation_HeldItem = "";
		tExitInvestigationTimer = 0;
		bDucking = false;
		rLastAIFootstepTrigger = 0.0f;
		bDucking = false;
		rLastAIFootstepTrigger = 0.0f;
		bQuickSelect_RotationOff = false;
		bCombatWheel_Disabled = false;
		elevatorBrokenFlags = 0;
		bLStickLeftLast = false;
		bLStickRightLast = false;
		Walk_Stick_Max = 0.9f;
		bFirstTimeLosing = true;
		bFirstTimeWinning = true;
		bGurneyIdleStartedOnce = false;
		tSwarmAttachmentTimer = 0;
		sfxRadioSwitch = 0;
		unk16F0 = false;
		unk16F1 = false;
		sfxTortureChairDrilling = 0;
		sfxTortureChairStanding = 0;
	}
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void Unlockable_OverrideStatus(bool& bUnlockableFlag, int& iDebugFlag);
	void Camera_UpdateMode();
	void Camera_UpdateRotationLock();
	void AnimCam_StopFinisherCam();
	virtual void Item_UpdateTarget();
	void Mesh_UpdateHiddenStatus();
	bool ScriptReactToNavigationResults();
	bool SetNavigationTestsFromScriptRequests();
	virtual void Melee_OfferAttacks();
	virtual void Melee_OfferFinishers();
	virtual void Melee_OfferDefenses();
	virtual void OnMapUnload();
	void SetupHealth();
	void RecoverFromDeath();
	void CallbackTest();
private:
	IAlex* m_pAlex;
	struct TFlashLightDefaults
	{
		TString sourceJointName;
		TVector sourceOffset;
		TVector targetOffset;
		TVector targetCameraOffset;
		TVector precisionTargetOffset;
		float fDistToTarget;
	};
	char_script_Alex::TFlashLightDefaults m_FlashlightDefaults;
public:
	virtual void InitCharacterSpecific();
	bool IsSwarmInTargetList();
	bool IsAsphyxiaInTargetList();
	bool IsSepulcherInTargetList();
	bool IsBloodBossInTargetList();
	bool IsAmnionInTargetList();
	virtual void PreCacheLevelSpecific();
	virtual void InitLevelSpecific();
	int GetAlexCostumeIndex();
	void Flashlight_Init();
	virtual void Flashlight_Suspend();
	virtual void Flashlight_Release();
	void Flashlight_Enable(bool bEnable);
	void Flashlight_SetColor(float rRed, float rGreen, float rBlue);
	void Flashlight_SetFOV(float rNewFOV);
	void Flashlight_SetOffset(float, float, float);
	void Flashlight_EnableFlicker(bool bEnable);
	void Flashlight_EnableDebug(bool bEnable);
	virtual void Flashlight_SetSourceAndTargetToDefault();
	virtual void Flashlight_SetTargetToPrecision();
	virtual void Flashlight_SetTargetPrecision();
	virtual void Flashlight_SetTargetToLookAt();
	void Flashlight_SetLightTargetLocation(TVector& pos);
	void Flashlight_SetLightOriginMatrix(TMatrix4& mat);
	virtual void Flashlight_EnableParticleFogHighlighting(bool enabled, float interpTime);
	void Flashlight_LockRelativeToChar();
	void Flashlight_UnlockRelativeToChar();
	void Flashlight_TargetLockRelativeToEnemyJoint_Interp(int CharID, int nJointID);
	void Flashlight_TargetLockRelativeToEnemyJoint_NoInterp(int CharID, int nJointID);
	void Flashlight_LockoutCinematicOverride(bool bLockout);
	bool Flashlight_IsOn();
	void Flashlight_Snap();
	void Flashlight_Log(char* message);
	void InvestigationCamera_SetFOV(float fov, float filterRatio);
	void Inventory_Restore();
	void InventoryItem_Restore(const TString& sWeaponName);
	void PreCacheSecondaryModel(const char* modelName);
	void LoadSecondaryModel(const char* modelName);
	void SwapForSecondaryModel();
	bool IsUsingSecondaryModel();
	void PreCacheTertiaryModel(const char* modelName);
	void LoadTertiaryModel(const char* modelName);
	void SwapForTertiaryModel();
	bool IsUsingTertiaryModel();
	bool IsRadioVisible(); bool IsFlashLightVisible(); void SetPlayerDied(); void Flashlight_SetTargetBoneFacing();
	static bool m_unDeadStripped;
};

#endif
