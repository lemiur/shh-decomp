#ifndef SHV_MeatsackCHARACTER_H
#define SHV_MeatsackCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct char_script_Meatsack : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Meatsack, char_script_Nightmare) // FUNCTION: SHH 0x10abee50 // FUNCTION: SHH 0x10abee80 // FUNCTION: SHH 0x10abef00 // FUNCTION: SHH 0x10abef30
	typedef char_script_Nightmare parent;
	char_script_Meatsack(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Meatsack"; } // FUNCTION: SHH 0x10abef50
	virtual void GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x10abef70
	{
		names.Add("Meatsack"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	int characterBound;
	int combatBound;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dmeetbag_root;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
