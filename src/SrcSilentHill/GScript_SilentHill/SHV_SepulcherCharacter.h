#ifndef SHV_SEPULCHERCHARACTER_H
#define SHV_SEPULCHERCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct GSound;
struct char_script_Sepulcher : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Sepulcher, char_script_Nightmare) // FUNCTION: SHH 0x10a69e20 // FUNCTION: SHH 0x10a69e50 // FUNCTION: SHH 0x10a69ed0 // FUNCTION: SHH 0x10a69f00
	typedef char_script_Nightmare parent;
	char_script_Sepulcher(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10a69d50
	virtual const char* GetScriptName() const { return "Sepulcher"; } // FUNCTION: SHH 0x10a69f20
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10a69f40
	{
		names.Add("Sepulcher"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	ScriptTimer tAttackTimer;
	ScriptTimer tMeatSackHitTimer;
	ScriptTimer tCollapseTimer;
	bool bIsSuspended;
	int nNumSacksLeft;
	bool bHitWithPunch;
	bool bHitWhileArmStuck;
	bool bCameraMessageSent;
	bool bIsFinishable;
	int nHitsWhileStunned;
	int headBound;
	int tailBound;
	int lUpperArmBound;
	int rArmBound;
	int lArmBound;
	int rHandBound;
	int lHandBound;
	unsigned int fxSepulDustFall;
	GSound* sfxSepulVocal01;
	GSound* sfxSepulVocal06;
	GSound* sfxSepulVocal16;
	GSound* sfxSepulVocal18;
	GSound* sfxSepulVocal20;
	GSound* sfxSepulStunLoop;
	GSound* sfxSepulStunTail;
	GSound* sfxSepulcherGlass;
	int GA_SP_GrappleLift_CAM;
	int GA_SP_GrappleStruggleLoop_CAM;
	int GA_SP_GrappleFinisher_CAM;
	int GA_SP_GrappleRelease_CAM;
	virtual void InitLocals() // FUNCTION: SHH 0x10a69fc0
	{
		parent::InitLocals();
		tAttackTimer = 0;
		tMeatSackHitTimer = 0;
		tCollapseTimer = 0;
		bIsSuspended = true;
		nNumSacksLeft = 4;
		bHitWithPunch = false;
		bHitWhileArmStuck = false;
		bCameraMessageSent = false;
		bIsFinishable = false;
		nHitsWhileStunned = 0;
		headBound = 0;
		tailBound = 0;
		lUpperArmBound = 0;
		rArmBound = 0;
		lArmBound = 0;
		fxSepulDustFall = 0;
		sfxSepulVocal01 = 0;
		sfxSepulVocal06 = 0;
		sfxSepulVocal16 = 0;
		sfxSepulVocal18 = 0;
		sfxSepulVocal20 = 0;
		sfxSepulStunLoop = 0;
		sfxSepulStunTail = 0;
		sfxSepulcherGlass = 0;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_neck;
	int m_capsule_Dbind_thigh;
	int m_capsule_Dbind_knee;
	int m_capsule_Dbind_tail_1;
	int m_capsule_Dbind_tail_2;
	int m_capsule_Dbind_spine;
	int m_capsule_Dbind_spine2;
	int m_capsule_Dbind_leftArm;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_leftForearmRoll1;
	int m_capsule_Dbind_leftHand;
	int m_capsule_Dbind_leftHandIndex1;
	int m_capsule_Dbind_rightArm;
	int m_capsule_Dbind_rightForearm;
	int m_capsule_Dbind_rightForearmRoll1;
	int m_capsule_Dbind_rightHand;
	int m_capsule_Dbind_rightHandIndex1;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void HandleSepulRotation();
	static bool m_unDeadStripped;
};

#endif
