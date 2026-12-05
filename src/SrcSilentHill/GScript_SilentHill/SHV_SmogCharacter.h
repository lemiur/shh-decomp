#ifndef SHV_SmogCHARACTER_H
#define SHV_SmogCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct char_script_Smog : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Smog, char_script_Nightmare) // FUNCTION: SHH 0x109dc4c0 // FUNCTION: SHH 0x109dc4f0 // FUNCTION: SHH 0x109dc570 // FUNCTION: SHH 0x109dc5a0
	typedef char_script_Nightmare parent;
	char_script_Smog(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x109dc370
	virtual const char* GetScriptName() const { return "Smog"; } // FUNCTION: SHH 0x109dc5c0
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x109dc5e0
	{
		
names.Add("Smog"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	ScriptTimer tSmogSpewTimer;
	ScriptTimer tSmogBellowTimer;
	ScriptTimer tSmokeDamageTimer;
	ScriptTimer tSmokeResidualTimer;
	ScriptTimer tSmokeDeathShutoffTimer;
	ScriptTimer tTargetIsCloseRange;
	unsigned int fxSmog_Suck;
	unsigned int fxSmog_Bellow;
	unsigned int fxSmog_Cloud;
	unsigned int fxSmog_Spew;
	unsigned int fxSmog_Burst;
	bool bSmokeSpewOn;
	bool bSmokeCloudOn;
	bool bSmokeBurstOn;
	bool bLungsExposed;
	float rAimDirection;
	float rSmogCurrentTurnSpeed;
	float rPoseParamsInput;
	bool bTest_DisableSmogEffects;
	bool bTest_DisableSmogAreaDamage;
	int iDeathLayerLoops;
	int m_basicBoundHandle;
	int m_headBoundHandle;
	virtual void InitLocals() // FUNCTION: SHH 0x109dc660
	{
		parent::InitLocals();
		tSmogSpewTimer = 0;
		tSmogBellowTimer = 0;
		tSmokeDamageTimer = 0;
		tSmokeResidualTimer = 0;
		tSmokeDeathShutoffTimer = 400;
		tTargetIsCloseRange = 0;
		sIdle = sq_idx_Smog_Idle_Base1;
		sTurnL = sq_idx_Smog_TurnL;
		sTurnR = sq_idx_Smog_TurnR;
		sStun = sq_idx_Smog_Stunned;
		sDeath = sq_idx_Smog_Death_FallBack;
		bSmokeSpewOn = false;
		bSmokeCloudOn = false;
		bSmokeBurstOn = true;
		bLungsExposed = false;
		rAimDirection = 0.0f;
		rSmogCurrentTurnSpeed = 0.0f;
		rPoseParamsInput = 0.0f;
		bTest_DisableSmogEffects = false;
		bTest_DisableSmogAreaDamage = true;
		iDeathLayerLoops = -1;
		m_basicBoundHandle = -1;
		m_headBoundHandle = -1;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftLeg;
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightLeg;
	int m_capsule_Dbind_spine;
	int m_capsule_Dbind_leftLRib1;
	int m_capsule_Dbind_leftMRib1;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_LLungPivot;
	int m_capsule_Dbind_LLung;
	int m_capsule_Dbind_rightLRib1;
	int m_capsule_Dbind_rightMRib1;
	int m_capsule_Dbind_rightForearm;
	int m_capsule_Dbind_RLungPivot;
	int m_capsule_Dbind_RLung;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void Action_UpdateFaceTarget(TAIBrain& Brain);
	virtual void Bounds_Update();
	short Nav_GetRandom_Idle(bool bFast);
	short Nav_GetRandom_Walk(bool bFast);
	void Anim_UpdateBlisters();
	void Effects_UpdateSmokeCloud();
	virtual bool Damage_AreaEffect(float rAmount, float rRadius);
	static bool m_unDeadStripped;
};

#endif
