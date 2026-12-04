#ifndef SHV_NIGHTMARECHARACTER_H
#define SHV_NIGHTMARECHARACTER_H

#include "SHV_BaseCharacter.h"
#include "AutoGenCharSeq.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct char_script_Nightmare : public char_script_BaseCharacter
{
	SCRIPT_RTTI_DECLARE(char_script_Nightmare, char_script_BaseCharacter) // FUNCTION: SHH 0x10942e00 // FUNCTION: SHH 0x10942e30 // FUNCTION: SHH 0x10942eb0 // FUNCTION: SHH 0x10942ee0
	typedef char_script_BaseCharacter parent;
	char_script_Nightmare(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Nightmare"; } // FUNCTION: SHH 0x10942f00
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10942f20
	{
		names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bIsUsingGoto;
	bool bNMareInTurnSeq;
	float fTargetTint;
	virtual void InitLocals() // FUNCTION: SHH 0x10942f80
	{
		parent::InitLocals();
		bIsUsingGoto = false;
		bNMareInTurnSeq = false;
		fTargetTint = 1.0f;
		bCharacterIsNightmare = true;
		sIdle = sq_idx_Nightmare_Idle;
		sOmni_Walk = sq_idx_Nightmare_Omni_Walk;
		sOmni_Run = sq_idx_Nightmare_Omni_Run;
		sTurnL = sq_idx_Nightmare_TurnL;
		sTurnR = sq_idx_Nightmare_TurnR;
		sOmni_Stalk = sq_idx_Nightmare_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Nightmare_TurnL_Stalk;
		sTurnR_Stalk = sq_idx_Nightmare_TurnR_Stalk;
	}
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
