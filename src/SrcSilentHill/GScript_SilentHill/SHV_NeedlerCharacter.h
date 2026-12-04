#ifndef SHV_NEEDLERCHARACTER_H
#define SHV_NEEDLERCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TVector;
struct GSound;
struct char_script_Needler : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Needler, char_script_Nightmare) // FUNCTION: SHH 0x109f9350 // FUNCTION: SHH 0x109f9380 // FUNCTION: SHH 0x109f9400 // FUNCTION: SHH 0x109f9430
	typedef char_script_Nightmare parent;
	char_script_Needler(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x109f91d0
	virtual const char* GetScriptName() const { return "Needler"; } // FUNCTION: SHH 0x109f9450
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x109f9470
	{
		
names.Add("Needler"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bCeilingNavIntended;
	bool bIsUsingCeilingNav;
	bool bIsUsingElevatorNav;
	bool bIsNDLDoingTurn;
	bool bIsNDLRetreating;
	bool bToggleCeilingBounds;
	bool bAllowCeilingBoundToggle;
	bool bNDLSwitchBetwStunSeqs;
	bool bCharBoundInitialized;
	bool bIsInvertedOnIMSFinish;
	bool bInvertedGravityDebug;
	bool bInTransToCeilingSeq;
	bool bReadyForCeilingTaunt;
	bool bNeedlerStartedOnCeiling;
	int iNDLRandAltStunSeqMult;
	float rDistanceToCeiling;
	float rNDLDistanceToGround;
	ScriptTimer tNDLAltStunSeqTimer;
	ScriptTimer tBoundUpdateTimer;
	ScriptTimer tCeilingFXTimer;
	GSound* sfxNDLVocal07;
	GSound* sfxNDLVocal14;
	GSound* sfxNDLVocal16;
	unsigned int fxNDLBodyImpact;
	unsigned int fxNDLCeilDustFall;
	unsigned int fxNDLSurfaceImpact;
	TIDString sCurrentAttachmentPoint;
	int m_onCeilingBoundHandle;
	int m_onGroundBoundHandle;
	int m_onFallingBoundHandle;
	int m_leftBladeBoundHandle;
	int m_rightBladeBoundHandle;
	virtual void InitLocals() // FUNCTION: SHH 0x109f94f0
	{
		parent::InitLocals();
		bCeilingNavIntended = false;
		bIsUsingCeilingNav = false;
		bIsUsingElevatorNav = false;
		bIsNDLDoingTurn = false;
		bIsNDLRetreating = false;
		bToggleCeilingBounds = false;
		bAllowCeilingBoundToggle = false;
		bNDLSwitchBetwStunSeqs = false;
		bCharBoundInitialized = false;
		bIsInvertedOnIMSFinish = false;
		bInvertedGravityDebug = false;
		bInTransToCeilingSeq = false;
		bReadyForCeilingTaunt = false;
		bNeedlerStartedOnCeiling = false;
		iNDLRandAltStunSeqMult = 0;
		rDistanceToCeiling = 0.0f;
		rNDLDistanceToGround = -999.0f;
		tNDLAltStunSeqTimer = 0;
		tBoundUpdateTimer = 10;
		tCeilingFXTimer = 300;
		sfxNDLVocal07 = 0;
		sfxNDLVocal14 = 0;
		sfxNDLVocal16 = 0;
		m_onCeilingBoundHandle = -1;
		m_onGroundBoundHandle = -1;
		m_onFallingBoundHandle = -1;
		m_leftBladeBoundHandle = -1;
		m_rightBladeBoundHandle = -1;
		Walk_Anim_Speed_Min = 0.75f;
		Walk_Anim_Speed_Max = 1.0f;
		Run_Anim_Speed_Min = 0.5f;
		Run_Anim_Speed_Max = 0.7f;
		bCharacterIsNightmare = true;
		bUseImmunityDuringIMS = true;
		sIdle = sq_idx_Needler_Idle;
		sOmni_Walk = sq_idx_Needler_WalkF;
		sOmni_Run = sq_idx_Needler_RunF;
		sTurnL = sq_idx_Needler_TurnL;
		sTurnR = sq_idx_Needler_TurnR;
		sOmni_Stalk = sq_idx_Needler_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Needler_TurnL;
		sTurnR_Stalk = sq_idx_Needler_TurnR;
		sDeath = sq_idx_NDL_Death;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftLeg;
	int m_capsule_Dbind_leftFoot;
	int m_capsule_Dbind_leftBlade;
	int m_capsule_Dbind_head;
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightLeg;
	int m_capsule_Dbind_rightFoot;
	int m_capsule_Dbind_rightBlade;
	int m_capsule_Dbind_spine2;
	int m_capsule_Dbind_leftArm;
	int m_capsule_Dbind_leftHand;
	int m_capsule_Dbind_rightArm;
	int m_capsule_Dbind_rightHand;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Bounds_Update();
	void Bounds_SetEndPoints(bool bInvertedYValue);
	void HandleNeedlerNavSeqs();
	void TauntFromCeiling();
	bool Nav_IsOnCeiling();
	bool Nav_PrefersCeiling();
	void Nav_JumpToCeiling();
	void Nav_DropFromCeiling();
	bool Nav_HandleCeilingTransition();
	void UpdateNeedlerFacing();
	static bool m_unDeadStripped;
};

#endif
