#ifndef SHV_LURKERCHARACTER_H
#define SHV_LURKERCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct GSound;
struct TString;
struct char_script_Lurker : public char_script_Nightmare
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Lurker", sizeof("char_script_Lurker"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Lurker* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_Lurker(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x109b08b0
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
	GSound* sfxWaterSplash;
	GSound* sfxLurkerVocal02;
	GSound* sfxLurkerVocal04;
	GSound* sfxLurkerVocal07;
	GSound* sfxLurkerAttack3;
	unsigned int fxWaterSplash;
	unsigned int fxDecapFount;
	unsigned int fxDustCloud;
	unsigned int fxDrool;
	ScriptTimer tAttackTimer;
	ScriptTimer tLeapTimer;
	ScriptTimer tHeadlessTimer;
	ScriptTimer tBoundIncreaseTimer;
	float rBrainDistToEnemy;
	bool bEnemyReached;
	bool bLurkerTurning;
	bool bLurkerAmbient;
	bool bLurkerMidCrawlCycle;
	bool bLurkerStealthing;
	bool bNeedToBeRunning;
	bool bLurkerHeadless;
	bool bCanFakeDeath;
	bool bDeathFaked;
	bool bShouldTaunt;
	int iTicksSinceLastEmerge;
	int iTicksSpentTargetMoving;
	int iTicksSpentTargetStopped;
	int iPrevHealthLevel;
	int iLongestHealthRun;
	int iTicksSinceLastHealthDrop;
	int iTicksDead;
	TVector vEnemyLastPosition;
	TVector vEnemyCurrPosition;
	TVector vLastKnownPosition;
	short sIdleDown;
	short sFakeDeath;
	short sCrawl;
	short sCrawl_V2;
	short sScurry;
	short sSlither;
	short sTurnLDown;
	short sTurnRDown;
	short sTurnL180;
	short sTurnR180;
	short sTurnL180Down;
	short sTurnR180Down;
	int m_onGroundLurker;
	int m_onGroundLurkerWorld;
	int m_lurkerLeapBoundSmall;
	int m_lurkerLeapBoundMedium;
	int m_lurkerLeapBoundLarge;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dbind_head;
	int m_capsule_Dbind_spine3;
	int m_capsule_Dbind_hips;
	int m_capsule_DcenterUpLeg;
	int m_capsule_DcenterLeg;
	int m_capsule_DcenterFoot;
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
	void UpdateLurkerFacing(float fDegsToFacing);
	void LurkerTauntAttempt();
	bool LurkerFakeDeath();
	short SelectLurkerAmbientSequence();
	short RandomLurkerCrawlSequence();
	bool LurkerSplashEffect(TString, TString, bool);
	void LurkerPlayNavSound();
	static bool m_unDeadStripped;
};

#endif
