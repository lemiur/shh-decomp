#ifndef SHV_SHERIFFCHARACTER_H
#define SHV_SHERIFFCHARACTER_H

#include "SHV_HumanCharacter.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIBrain.h"

struct TTypeInfoPrim;
namespace scripting{ struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct char_script_Sheriff : public char_script_Human
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Sheriff", sizeof("char_script_Sheriff"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Human Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Sheriff* CheckRTTI();
	typedef char_script_Human parent;
	char_script_Sheriff(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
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
	virtual void InitLocals();
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
	bool m_bFacePlayerWithoutTarget;
};

#endif
