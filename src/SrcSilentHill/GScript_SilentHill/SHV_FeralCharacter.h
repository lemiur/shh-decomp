#ifndef SHV_FERALCHARACTER_H
#define SHV_FERALCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct GSound;
struct char_script_Feral : public char_script_Nightmare
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Feral", sizeof("char_script_Feral"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Feral* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_Feral(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10962fc0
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
	bool bHeadShakeOn;
	bool bRetreating;
	bool bWasRetreating;
	bool bStalkLeft;
	bool bStalkRight;
	bool bSideStalking;
	bool bInTransition;
	bool bInTurn;
	bool bCylinderScaled;
	int iSoundVar;
	int iRandomGrapple;
	int iRandomStalk;
	int iStalkQuadrant;
	int nFinisherCameraPath;
	int TurnStartFrame;
	int TurnBlendFrames;
	int iFXPinataCounter;
	unsigned int fxBodyFall;
	unsigned int fxFeralDrool;
	float rDistanceToTarget;
	ScriptTimer tQuadrantTimer;
	ScriptTimer tHeadShakeTimer;
	ScriptTimer tBoundUpdateTimer;
	TVector vCharBound_TopPoint;
	TVector vCharBound_BottomPoint;
	TVector vCombatBound_TopPoint;
	TVector vCombatBound_BottomPoint;
	TVector vLastKnownPosition;
	bool bInGotoStalk;
	int combatBound;
	int combatBoundStalk;
	int combatBoundGrapple;
	int worldBound;
	GSound* sfxFeralSprint;
	GSound* sfxFeralRun;
	GSound* sfxFeralWalk;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dhips;
	int m_capsule_DLeftUpLeg;
	int m_capsule_DLeftLeg;
	int m_capsule_DLeftFoot;
	int m_capsule_DRightUpLeg;
	int m_capsule_DRightLeg;
	int m_capsule_DRightFoot;
	int m_capsule_Dspine1;
	int m_capsule_Dspine4;
	int m_capsule_DLeftArm;
	int m_capsule_DLeftForeArm;
	int m_capsule_DRightArm;
	int m_capsule_DRightForeArm;
	int m_capsule_Dhead;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Bounds_Update();
	void Bounds_SetEndPoints(bool bPerpendicular);
	virtual void Stalk_UpdateState();
	void Action_UpdateAttackAIInput(int iStalkMode, TVector& vRetreatDir);
	static bool m_unDeadStripped;
};

#endif
