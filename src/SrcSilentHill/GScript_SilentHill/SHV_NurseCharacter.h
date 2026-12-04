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
	SCRIPT_RTTI_DECLARE(char_script_Nurse, char_script_Nightmare) // FUNCTION: SHH 0x10a21390 // FUNCTION: SHH 0x10a213c0 // FUNCTION: SHH 0x10a21440 // FUNCTION: SHH 0x10a21470
	typedef char_script_Nightmare parent;
	char_script_Nurse(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10a212f0
	virtual const char* GetScriptName() const { return "Nurse"; } // FUNCTION: SHH 0x10a21490
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10a214b0
	{
		
names.Add("Nurse"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	virtual void InitLocals() // FUNCTION: SHH 0x10a21530
	{
		parent::InitLocals();
		rCylinderRadius = 1.5f;
		rCylinderHeight = 1.2f;
		Walk_Anim_Speed_Min = 1.0f;
		Walk_Anim_Speed_Max = 1.3f;
		Turn_AnimSpeed_Min = 0.8f;
		Turn_AnimSpeed_Max = 1.2f;
		sOmni_Walk = sq_idx_Nurse_Omni_Walk;
		sOmni_Run = sq_idx_Nurse_Omni_Run;
		sTurnL = sq_idx_Nurse_TurnL;
		sTurnR = sq_idx_Nurse_TurnR;
		sOmni_Stalk = sq_idx_Nurse_Omni_Stalk;
		sDeath = sq_idx_Nurse_Death;
		iChargeTimer = 0;
		iOnGroundTimer = 0;
		iSoundVar = 0;
		tBoundDelayTimer = 0;
		tAnimSpeedTimer = 0;
		rBrainDistToEnemy = 1e+38f;
		rTargetLastHeardTime = 0.0f;
		rTwitchTimer = 0.0f;
		bIdleInLight = false;
		bCooldown = false;
		bCooldownPose = false;
		bDisturbanceReached = false;
		bPoseSelected = false;
		bPose1 = false;
		bPose2 = false;
		bPose3 = false;
		bPose4 = false;
		bPose5 = false;
		bStartupPose = true;
		bRightLegHit = false;
		bLeftLegHit = false;
		bIdleSelected = false;
		bNurseM13 = false;
		ePreviousAlertness = 0;
		bodyBound = 0;
		NurseCombatBound = -1;
		nurseGrowingR4BoundSet = -1;
		iBerserkerWalkHit = 0;
	}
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
