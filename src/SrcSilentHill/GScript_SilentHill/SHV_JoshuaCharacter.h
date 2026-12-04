#ifndef SHV_JoshuaCHARACTER_H
#define SHV_JoshuaCHARACTER_H

#include "SHV_HumanCharacter.h"

struct char_script_Joshua : public char_script_Human
{
	SCRIPT_RTTI_DECLARE(char_script_Joshua, char_script_Human) // FUNCTION: SHH 0x10920c00 // FUNCTION: SHH 0x10920c30 // FUNCTION: SHH 0x10920cb0 // FUNCTION: SHH 0x10920ce0
	typedef char_script_Human parent;
	char_script_Joshua(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Joshua"; } // FUNCTION: SHH 0x10920d00
	virtual void GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x10920d20
	{
		names.Add("Joshua"); names.Add("Human"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bInTurn;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dbind_hips;
	int m_capsule_Dbind_rightarm;
	int m_capsule_Dbind_leftarm;
	int m_capsule_Dbind_spine;
	int m_capsule_Dbind_rightleg;
	int m_capsule_Dbind_leftleg;
	int m_capsule_Dbind_head;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
