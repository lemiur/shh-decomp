#ifndef SHV_AxeHeadCHARACTER_H
#define SHV_AxeHeadCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct char_script_AxeHead : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_AxeHead, char_script_Nightmare) // FUNCTION: SHH 0x10992ff0 // FUNCTION: SHH 0x10993020 // FUNCTION: SHH 0x109930a0 // FUNCTION: SHH 0x109930d0
	typedef char_script_Nightmare parent;
	char_script_AxeHead(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10992f20
	virtual const char* GetScriptName() const { return "AxeHead"; } // FUNCTION: SHH 0x109930f0
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10993110
	{
		
names.Add("AxeHead"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	ScriptTimer tTauntTimer;
	ScriptTimer tConsecTimeSpentReacting;
	ScriptTimer tBufferForRecentReaction;
	int iOnGroundTimer;
	int iChargeTimer;
	unsigned int fxBodyFall;
	unsigned int fxBloodyAxe;
	GSound* sfxSlurp;
	GSound* sfxBreathLong;
	int iSoundVar;
	int iGetHealth;
	float rBrainDistToEnemy;
	virtual void InitLocals() // FUNCTION: SHH 0x10993190
	{
		parent::InitLocals();
		tTauntTimer = 0x7fffffff;
		tConsecTimeSpentReacting = 0;
		tBufferForRecentReaction = 0;
		rCylinderRadius = 1.5f;
		rCylinderHeight = 1.2f;
		sfxSlurp = 0;
		sfxBreathLong = 0;
		sIdle = sq_idx_AxeHead_Idle;
		sOmni_Walk = sq_idx_AxeHead_Omni_Walk;
		sOmni_Run = sq_idx_AxeHead_Omni_Run;
		sTurnL = sq_idx_AxeHead_TurnL;
		sTurnR = sq_idx_AxeHead_TurnR;
		sOmni_Stalk = sq_idx_AxeHead_Omni_Stalk;
		sTurnL_Stalk = sq_idx_AxeHead_TurnL_Stalk;
		sTurnR_Stalk = sq_idx_AxeHead_TurnR_Stalk;
		sDeath = sq_idx_AxeHead_Death_FallBackward;
		sStun = sq_idx_AxeHead_Stunned;
		iChargeTimer = 0;
		iOnGroundTimer = 0;
		iSoundVar = 0;
		rBrainDistToEnemy = 1.0e38f;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_righthand;
	int m_capsule_Dbind_rightarm;
	int m_capsule_Dbind_rightforearm;
	int m_capsule_Dbind_rightforearm1;
	int m_capsule_Dbind_lefthand;
	int m_capsule_Dbind_leftarm;
	int m_capsule_Dbind_leftforearm;
	int m_capsule_Dbind_leftaxe2;
	int m_capsule_Dbind_rightaxe2;
	int m_capsule_Dbind_head;
	int m_capsule_Dbind_spine3;
	int m_capsule_Dbind_hips;
	int m_capsule_Dbind_rightupleg;
	int m_capsule_Dbind_rightleg;
	int m_capsule_Dbind_rightfoot;
	int m_capsule_Dbind_leftupleg;
	int m_capsule_Dbind_leftleg;
	int m_capsule_Dbind_leftfoot;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Bounds_Update();
	virtual bool Nav_SelectWalkSequence(short& sequence);
	static bool m_unDeadStripped;
};

#endif
