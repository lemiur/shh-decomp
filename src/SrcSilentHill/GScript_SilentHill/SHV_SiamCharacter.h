#ifndef SHV_SiamCHARACTER_H
#define SHV_SiamCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct char_script_Siam : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Siam, char_script_Nightmare) // FUNCTION: SHH 0x10a436f0 // FUNCTION: SHH 0x10a43720 // FUNCTION: SHH 0x10a437a0 // FUNCTION: SHH 0x10a437d0
	typedef char_script_Nightmare parent;
	char_script_Siam(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10a43620
	virtual const char* GetScriptName() const { return "Siam"; } // FUNCTION: SHH 0x10a437f0
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10a43810
	{
		
names.Add("Siam"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bRetreatingToResetArmor;
	bool bTauntToResetArmor;
	bool bIsSiamDoingTurn;
	bool bUseHitReactVariant;
	bool bTurnAttackIsArmored;
	bool bLowStanceIsArmored;
	int iTimePassedSinceDeath;
	float rDegToPlayerFacing;
	float rDegToRetreatFacing;
	float rDestAngleDelta;
	ScriptTimer tSiamRetreatTime;
	ScriptTimer tSiamChargingTime;
	ScriptTimer tSiamRecentReaction;
	unsigned int fxSiamArmImpact1;
	unsigned int fxSiamArmImpact2;
	int m_basicBoundHandle;
	int m_combatBoundHandle;
	int m_leftArmBoundHandle;
	int m_rightArmBoundHandle;
	virtual void InitLocals() // FUNCTION: SHH 0x10a43890
	{
		parent::InitLocals();
		bRetreatingToResetArmor = false;
		bTauntToResetArmor = false;
		bIsSiamDoingTurn = false;
		bUseHitReactVariant = false;
		bTurnAttackIsArmored = false;
		bLowStanceIsArmored = false;
		iTimePassedSinceDeath = 0;
		rDegToPlayerFacing = 0.0f;
		rDegToRetreatFacing = 0.0f;
		rDestAngleDelta = 0.0f;
		tSiamRetreatTime = 120;
		tSiamChargingTime = 0;
		tSiamRecentReaction = 0;
		m_basicBoundHandle = -1;
		m_combatBoundHandle = -1;
		m_leftArmBoundHandle = -1;
		m_rightArmBoundHandle = -1;
		Run_Anim_Speed_Min = 1.0f;
		Run_Anim_Speed_Max = 1.0f;
		iSuperArmorValue = 1000;
		tTimeUntilArmorRestored = 250;
		bCharacterIsNightmare = true;
		sIdle = sq_idx_SAM_Idle;
		sOmni_Walk = sq_idx_SAM_WalkF;
		sOmni_Run = sq_idx_SAM_RunF;
		sTurnL = sq_idx_SAM_TurnL_90;
		sTurnR = sq_idx_SAM_TurnR_90;
		sIdle_ToStalk = sq_idx_SAM_Omni_IdleToStalk;
		sOmni_Stalk = sq_idx_SAM_Omni_Stalk;
		sTurnL_Stalk = sq_idx_SAM_TurnL_90;
		sTurnR_Stalk = sq_idx_SAM_TurnR_90;
		sStun = sq_idx_SAM_StunLoop;
		sDeath = sq_idx_SAM_Death;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftLeg;
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightLeg;
	int m_capsule_Dbind_spine3;
	int m_capsule_Dbind_femLeftForearm;
	int m_capsule_Dbind_femSpine2;
	int m_capsule_Dbind_femLeftUpLeg;
	int m_capsule_Dbind_femLeftLeg;
	int m_capsule_Dbind_femRightUpLeg;
	int m_capsule_Dbind_femRightLeg;
	int m_capsule_Dbind_leftArmRoll1;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_jaw;
	int m_capsule_Dbind_rightArmRoll1;
	int m_capsule_Dbind_rightForearm;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void UpdateSiamFacing();
	void PlayerSiamFacingUpdate();
	static bool m_unDeadStripped;
};

#endif
