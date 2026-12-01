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
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Needler", sizeof("char_script_Needler"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Needler* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_Needler(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x109f91d0
	virtual const char* GetScriptName() const;
	virtual void GetHierarchyNames(TArray<char const *>& names);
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
	virtual void InitLocals();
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
