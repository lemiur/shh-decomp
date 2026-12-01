#ifndef SHV_PYRAMIDHEADCHARACTER_H
#define SHV_PYRAMIDHEADCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct char_script_PyramidHead : public char_script_Nightmare
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_PyramidHead", sizeof("char_script_PyramidHead"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_PyramidHead* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_PyramidHead(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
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
	bool bPyramidHeadJog;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightLeg;
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftLeg;
	int m_capsule_Dbind_spine2;
	int m_capsule_Dbind_neck1;
	int m_capsule_Dbind_leftArm;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_leftHand;
	int m_capsule_Dbind_rightArm;
	int m_capsule_Dbind_rightForearm;
	int m_capsule_Dbind_rightHand;
	int m_capsule_Dbind_sword;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
