#ifndef SHV_JudgeCHARACTER_H
#define SHV_JudgeCHARACTER_H

#include "SHV_HumanCharacter.h"

struct char_script_Judge : public char_script_Human
{


	typedef char_script_Human parent;









































































	// These methods come from the generated script declaration.
	SCRIPT_RTTI_DECLARE(char_script_Judge, char_script_Human) // FUNCTION: SHH 0x109287d0 // FUNCTION: SHH 0x10928800 // FUNCTION: SHH 0x10928880 // FUNCTION: SHH 0x109288b0
	char_script_Judge(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Judge"; } // FUNCTION: SHH 0x109288d0
	virtual void GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x109288f0
	{
		names.Add("Judge"); names.Add("Human"); names.Add("BaseCharacter"); names.Add("base");
	}
	virtual void InitLocals() { parent::InitLocals(); } // FUNCTION: SHH 0x10928970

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
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
