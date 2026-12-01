#ifndef SHV_ASPHYXIACHARACTER_H
#define SHV_ASPHYXIACHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct char_script_Asphyxia : public char_script_Nightmare
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Asphyxia", sizeof("char_script_Asphyxia"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Asphyxia* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_Asphyxia(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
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
	float fTurnOffset;
	int CAM_Asph_Strug;
	int CAM_Asph_StrugP2;
	int CAM_Asph_Strug_Lose;
	int CAM_Asph_Strug_Win;
	int iSuccessfulDodges;
	int iFaceHits;
	int iTotalFaceHits;
	bool bTaunt;
	bool bStageMelee;
	bool bStageScream;
	bool bScreamHit;
	bool bUppercutHit;
	bool bShootProjectile;
	int hitsWhileInStun;
	int hitsToTail;
	int iAttackDelay;
	unsigned int fxAsphAttackEvent;
	unsigned int fxAsphScreamEvent;
	int m_WBoundHandle;
	int TailCapsuleHandle;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_DleftUpLeg;
	int m_capsule_DleftLeg;
	int m_capsule_DrightUpLeg;
	int m_capsule_DrightLeg;
	int m_capsule_DleftForearm_B;
	int m_capsule_DrightForearm_B;
	int m_capsule_Dspine5;
	int m_capsule_DleftForearm_A;
	int m_capsule_Dneck1;
	int m_capsule_DrightForearm_A;
	int m_capsule_DtailSpine3;
	int m_capsule_DtailSpine9;
	int m_capsule_DtailSpine14;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
