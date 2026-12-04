#ifndef SHV_AMNIONCHARACTER_H
#define SHV_AMNIONCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct char_script_Amnion : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_Amnion, char_script_Nightmare) // FUNCTION: SHH 0x10a8def0 // FUNCTION: SHH 0x10a8df20 // FUNCTION: SHH 0x10a8dfa0 // FUNCTION: SHH 0x10a8dfd0
	typedef char_script_Nightmare parent;
	char_script_Amnion(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "Amnion"; } // FUNCTION: SHH 0x10a8dff0
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10a8e010
	{
		names.Add("Amnion"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bAmnIsHF;
	float rHFHealthStart;
	float rBFHealthStart;
	float rHealthDeltaBigR;
	float rHealthDoBigReaction;
	bool bDoHFImpale;
	bool bDoBFImpale;
	bool bHFImpaleHit;
	bool bBFImpaleHit;
	int iHFArmorBrokenCtr;
	int iBFArmorBrokenCtr;
	bool bAmnDoingTurn;
	TVector vOriginalFacing;
	float rTurnAmount;
	float rMult;
	float rStartStunTime;
	float rBFStuckMinHealth;
	bool bAmnNearDeath;
	bool bAmnMouthDroolOn;
	float rAcidDripFXLastSpawn;
	float rAcidDripFXNextSpawnTime;
	bool bProjImmune;
	float rProjHitTimer;
	int iProjHitCtr;
	bool bAllowAcidProjectile;
	float rAcidSpitTimer;
	bool bFirstAcidProjFired;
	float rBFImpaleHappenedTimer;
	float rBFThrowHappenedTimer;
	float rAttackTimer;
	bool bFirstTickHappened;
	bool bDoBFSmashOnly;
	float rDoBFSmashOnlyTimer;
	short sIdle_ToStalkB;
	int m_HFFrontLULeg;
	int m_HFFrontLDLeg;
	int m_HFFrontRULeg;
	int m_HFFrontRDLeg;
	int m_HFMidLULeg;
	int m_HFMidLDLeg;
	int m_HFMidRULeg;
	int m_HFMidRDLeg;
	int m_HFBackLULeg;
	int m_HFBackLDLeg;
	int m_HFBackRULeg;
	int m_HFBackRDLeg;
	int m_WBoundHandle;
	int m_BodyBound;
	int m_OriginBound;
	unsigned int fxAmnFootDust;
	unsigned int fxAmnHFClearOutDust;
	unsigned int fxAmnHFAcidTell;
	unsigned int fxAmnHFAcid;
	unsigned int fxAmnMouthDrool;
	int GA_AMN_BFThrow_CAM;
	virtual void InitLocals() // FUNCTION: SHH 0x10a8e090
	{
		parent::InitLocals();
		bAmnIsHF = true;
		rHFHealthStart = 510.0f;
		rBFHealthStart = 350.0f;
		rHealthDeltaBigR = (float)((rHFHealthStart - rBFHealthStart) / 3.0);
		rHealthDoBigReaction = rHFHealthStart - rHealthDeltaBigR;
		bDoHFImpale = false;
		bDoBFImpale = false;
		bHFImpaleHit = false;
		bBFImpaleHit = false;
		iHFArmorBrokenCtr = 0;
		iBFArmorBrokenCtr = 0;
		bAmnDoingTurn = false;
		rTurnAmount = 0.0f;
		rMult = 0.0f;
		rStartStunTime = 0.0f;
		rBFStuckMinHealth = 0.0f;
		bAmnNearDeath = false;
		bAmnMouthDroolOn = false;
		rAcidDripFXNextSpawnTime = 0.0f;
		rAcidDripFXLastSpawn = 0.0f;
		bProjImmune = false;
		rProjHitTimer = 0.0f;
		iProjHitCtr = 0;
		bAllowAcidProjectile = false;
		rAcidSpitTimer = 0.0f;
		bFirstAcidProjFired = false;
		rBFImpaleHappenedTimer = 0.0f;
		rBFThrowHappenedTimer = 0.0f;
		rAttackTimer = 0.0f;
		bFirstTickHappened = false;
		bDoBFSmashOnly = false;
		rDoBFSmashOnlyTimer = 0.0f;
		sIdle = sq_idx_Amnion_HF_Idle;
		sIdle_ToStalkB = sq_idx_Amnion_HF_IdleToWalkB;
		sIdle_ToStalk = sq_idx_Amnion_HF_IdleToWalkF;
		sOmni_NavB = sq_idx_Amnion_HF_WalkB;
		sOmni_NavF = sq_idx_Amnion_HF_WalkF;
		sTurnL = sq_idx_Amnion_HF_TurnL90;
		sTurnR = sq_idx_Amnion_HF_TurnR90;
		sDeath = sq_idx_Amnion_BF_Taunt;
		iSuperArmorValue = 1500;
	}
	virtual void InitCollision();
	int m_capsule_Dhead;
	int m_capsule_DupperChair;
	int m_capsule_Dspine;
	int m_capsule_Dspine2;
	int m_capsule_DleftTopHand;
	int m_capsule_DleftTopForearm2;
	int m_capsule_DleftTopForearm1;
	int m_capsule_DleftTopArm;
	int m_capsule_DleftCenterHand;
	int m_capsule_DleftCenterForearm2;
	int m_capsule_DleftCenterForearm1;
	int m_capsule_DleftCenterArm;
	int m_capsule_DleftBottomHand;
	int m_capsule_DleftBottomForearm2;
	int m_capsule_DleftBottomForearm1;
	int m_capsule_DleftBottomArm;
	int m_capsule_DleftLeg;
	int m_capsule_DleftUpLeg;
	int m_capsule_DrightTopHand;
	int m_capsule_DrightTopForearm2;
	int m_capsule_DrightTopForearm1;
	int m_capsule_DrightTopArm;
	int m_capsule_DrightCenterHand;
	int m_capsule_DrightCenterForearm2;
	int m_capsule_DrightCenterForearm1;
	int m_capsule_DrightCenterArm;
	int m_capsule_DrightBottomHand;
	int m_capsule_DrightBottomForearm2;
	int m_capsule_DrightBottomForearm1;
	int m_capsule_DrightBottomArm;
	int m_capsule_DrightLeg;
	int m_capsule_DrightUpLeg;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void SwitchToAmnBellyForward();
	bool UpdateAmnionFacing();
	void CheckForLegArmorBreakThrough();
	void UpdateAmnionAmbientFX();
	static bool m_unDeadStripped;
};

#endif
