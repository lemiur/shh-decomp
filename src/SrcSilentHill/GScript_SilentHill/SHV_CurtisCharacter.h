#ifndef SHV_CurtisCHARACTER_H
#define SHV_CurtisCHARACTER_H

#include "SHV_HumanCharacter.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIBrain.h"

struct char_script_Curtis : public char_script_Human
{
	SCRIPT_RTTI_DECLARE(char_script_Curtis, char_script_Human) // FUNCTION: SHH 0x108fea30 // FUNCTION: SHH 0x108fea60 // FUNCTION: SHH 0x108feae0 // FUNCTION: SHH 0x108feb10
	typedef char_script_Human parent;
	char_script_Curtis(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Curtis"; } // FUNCTION: SHH 0x108feb30
	virtual void GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x108feb50
	{
		names.Add("Curtis"); names.Add("Human"); names.Add("BaseCharacter"); names.Add("base");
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
	int iPrevTauntType;
	ScriptTimer tTauntCooldown;
	virtual void InitLocals();
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
