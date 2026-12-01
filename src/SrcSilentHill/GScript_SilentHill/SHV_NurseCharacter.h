#ifndef SHV_NURSECHARACTER_H
#define SHV_NURSECHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct char_script_Nurse : public char_script_Nightmare
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("char_script_Nurse", sizeof("char_script_Nurse"), 0); }
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef char_script_Nightmare Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const char_script_Nurse* CheckRTTI();
	typedef char_script_Nightmare parent;
	char_script_Nurse(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10a212f0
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
	static int iRandomPose;
	static int iRandomCooldown;
	static int iRandomWalk;
	int iOnGroundTimer;
	int iChargeTimer;
	unsigned int fxBodyFall;
	unsigned int fxBloodyAxe;
	int iSoundVar;
	int iGetHealth;
	ScriptTimer tBoundDelayTimer;
	ScriptTimer tAnimSpeedTimer;
	float rBrainDistToEnemy;
	float rTargetLastHeardTime;
	float rTwitchTimer;
	bool bIdleInLight;
	bool bCooldown;
	bool bCooldownPose;
	bool bDisturbanceReached;
	bool bPoseSelected;
	bool bPose1;
	bool bPose2;
	bool bPose3;
	bool bPose4;
	bool bPose5;
	bool bStartupPose;
	bool bLeftLegHit;
	bool bRightLegHit;
	bool bIdleSelected;
	bool bNurseM13;
	unsigned int fxBloodSpurt;
	int ePreviousAlertness;
	int bodyBound;
	int NurseCombatBound;
	int nurseGrowingR4BoundSet;
	int iBerserkerWalkHit;
	virtual void InitLocals();
	virtual void InitCollision();
	int m_capsule_Dbind_hips;
	int m_capsule_Dbind_leftupleg;
	int m_capsule_Dbind_leftleg;
	int m_capsule_Dbind_rightupleg;
	int m_capsule_Dbind_rightleg;
	int m_capsule_Dbind_spine2;
	int m_capsule_Dbind_leftarm;
	int m_capsule_Dbind_leftforearm;
	int m_capsule_Dbind_rightarm;
	int m_capsule_Dbind_rightforearm;
	int m_capsule_Dbind_head;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	virtual void Nav_SelectWalkSequence(short& sTargetSequence, int& iStartFrame, int& iBlendFrames);
	virtual void Nav_SelectIdleSequence(short& sTargetSequence, int& iStartFrame, int& iBlendFrames);
	bool Nurse_Idle_SelectTurnSequence(short& sequence);
	virtual bool Idle_SelectCooldown(short& sequence, int& iStartFrame, int& iBlendFrames);
	virtual bool Idle_SelectStartupPose(short& sequence);
	virtual bool Idle_SelectTwitch();
	virtual bool Idle_SelectAlert();
	bool Stalk_UpdateAIInput(TAIBrain& Brain);
	virtual void Stalk_UpdateState();
	void Random_BuddyTrans();
	static bool m_unDeadStripped;
};

#endif
