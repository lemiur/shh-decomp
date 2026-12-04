#ifndef SHV_SwarmCHARACTER_H
#define SHV_SwarmCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct char_script_Swarm : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Swarm, char_script_Nightmare) // FUNCTION: SHH 0x109c9df0 // FUNCTION: SHH 0x109c9e20 // FUNCTION: SHH 0x109c9ea0 // FUNCTION: SHH 0x109c9ed0
	typedef char_script_Nightmare parent;
	char_script_Swarm(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x109c9d50
	virtual const char* GetScriptName() const { return "Swarm"; } // FUNCTION: SHH 0x109c9ef0
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x109c9f10
	{
		names.Add("Swarm"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	ScriptTimer fTimeInFlight;
	int nFlashlightAvoids;
	unsigned int fxMouthBlood;
	int nAttachID;
	float fHoverX;
	float fHoverY;
	int nHoverDir;
	ScriptTimer tAttackDelay;
	int nSwarmTargetableStatus;
	bool bIsFlyer;
	bool bWasAttached;
	unsigned int fxSWARMATTACH;
	unsigned int fxSWARMSUCK;
	unsigned int fxSWARMDETACH;
	unsigned int fxSWARMIMPACT;
	virtual void InitLocals() // FUNCTION: SHH 0x109c9f90
	{
		parent::InitLocals();
		sDeath = sq_idx_Swarm_Death;
		Run_Anim_Speed_Max = 1.5f;
		fTimeInFlight = 0.0f;
		nFlashlightAvoids = giRandom(2, 4);
		fxMouthBlood = 0;
		nAttachID = -1;
		tAttackDelay = 0;
		fHoverY = 0.0f;
		fHoverX = 0.0f;
		nHoverDir = 1;
		nSwarmTargetableStatus = 1;
		bIsFlyer = true;
		bWasAttached = false;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_neck;
	int m_capsule_Dbind_spine;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Bounds_Update();
	void Swarm_Death_UpdateState();
	static bool m_unDeadStripped;
};

#endif
