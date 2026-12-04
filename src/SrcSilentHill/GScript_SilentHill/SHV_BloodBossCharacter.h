#ifndef SHV_BLOODBOSSCHARACTER_H
#define SHV_BLOODBOSSCHARACTER_H

#include "SHV_NightmareCharacter.h"

struct TTypeInfoPrim;
namespace scripting { struct TScriptCharacterDef; }
template <class T> struct TArray;
struct TAIBrain;
struct TIDString;
struct TVector;
struct GSound;
struct char_script_BloodBoss : public char_script_Nightmare
{
	SCRIPT_RTTI_DECLARE(char_script_BloodBoss, char_script_Nightmare) // FUNCTION: SHH 0x10943100 // FUNCTION: SHH 0x10943130 // FUNCTION: SHH 0x109431b0 // FUNCTION: SHH 0x109431e0
	typedef char_script_Nightmare parent;
	char_script_BloodBoss(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {}
	virtual const char* GetScriptName() const { return "BloodBoss"; } // FUNCTION: SHH 0x10943200
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x10943220
	{
		
names.Add("BloodBoss"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	bool bIsBiped;
	float rMaxHealth;
	float rQuadHealthStart;
	int m_BiGroundWBoundHandle;
	int m_QuadGroundWBoundHandle;
	int m_QuadCeilingWBoundHandle;
	int m_BiNormCBoundHandle;
	int m_BiStunnedCBoundHandle;
	int m_BiLeftLegCBoundHandle;
	int m_BiRightLegCBoundHandle;
	int m_QuadGroundCBoundHandle;
	int m_QuadStunnedCBoundHandle;
	float rStartStunTime;
	bool bStunDone;
	bool bStayStunned;
	float rHealthBiStunOne;
	float rHealthBiStunTwo;
	bool bBiStunOnePast;
	bool bBiStunTwoPast;
	bool bBiEnteredStunOne;
	int iBiStunBackHits;
	int iBiArmBrokeCtrStunEnter;
	int iBiRLLegHits;
	int iBiLLLegHits;
	int iBiRULegHits;
	int iBiLULegHits;
	int iBiRLArmHits;
	int iBiLLArmHits;
	int iBiRUArmHits;
	int iBiLUArmHits;
	bool BiBodyPartsBroken[9];
	float rChestFDmgCtr;
	bool bChestFBroke;
	float rHealthQuadStunOne;
	float rHealthQuadStunTwo;
	bool bQuadStunOnePast;
	bool bQuadStunTwoPast;
	float rQuadFinalStunHealth;
	float rStartStalkTime;
	bool bBBDoingTurn;
	bool bOnCeiling;
	int iCurIBoundID;
	bool bClimbWall;
	float rWallCimbTimer;
	float rUseHintStartTimer;
	bool bForceTaunt;
	int iQuadHopAttack;
	float rOverheadAtkStart;
	unsigned int fxDustFall;
	unsigned int fxGroundPound;
	unsigned int fxMouthBloodDrip;
	float rBloodDripFXLastSpawn;
	float rBloodDripFXNextSpawnTime;
	GSound* sfxCeilingBloodDrip;
	GSound* sfxStruggleGrunt;
	GSound* sfxBipedIdleToWalk1;
	GSound* sfxBipedIdleToWalk2;
	GSound* sfxBipedTurn1;
	GSound* sfxBipedTurn2;
	int Bi_TransToStunShowBack_CAM;
	int GA_ALX_Pipe_BiPry_Into_CAM;
	int GA_ALX_Pipe_BiPry_Fail_CAM;
	int GA_ALX_Pipe_QuadHeartStab_CAM;
	int GA_BB_StruggleInto_CAM;
	int GA_BB_OnTopStruggle_CAM;
	int GA_BB_StruggleFail_CAM;
	int GA_BB_StruggleSuc_CAM;
	bool bFirstTickHappened;
	bool bCamResetAlready;
	virtual void InitLocals() // STUB: SHH 0x109432a0
	{
		parent::InitLocals();
		bIsBiped = true;
		rMaxHealth = 1000.0f;
		rQuadHealthStart = (float)(rMaxHealth / 2.0);
		rStartStunTime = 0.0f;
		bStunDone = false;
		bStayStunned = false;
		rHealthBiStunOne = (float)(rMaxHealth - ((rMaxHealth - rQuadHealthStart) / 2.0));
		rHealthBiStunTwo = rQuadHealthStart;
		bBiStunTwoPast = false;
		bBiStunOnePast = false;
		bBiEnteredStunOne = false;
		iBiStunBackHits = 0;
		iBiArmBrokeCtrStunEnter = 0;
		iBiLULegHits = 0;
		iBiRULegHits = 0;
		iBiLLLegHits = 0;
		iBiRLLegHits = 0;
		iBiLUArmHits = 0;
		iBiRUArmHits = 0;
		iBiLLArmHits = 0;
		iBiRLArmHits = 0;
		for (int i = 0; i < 9; i++)
			BiBodyPartsBroken[i] = false;
		rChestFDmgCtr = 0.0f;
		bChestFBroke = false;
		rHealthQuadStunOne = (float)(rQuadHealthStart - 100.0);
		rHealthQuadStunTwo = (float)(rHealthQuadStunOne - 100.0);
		bQuadStunTwoPast = false;
		bQuadStunOnePast = false;
		rQuadFinalStunHealth = (float)(rHealthQuadStunTwo - 100.0);
		rStartStalkTime = 0.0f;
		bBBDoingTurn = false;
		bOnCeiling = false;
		bClimbWall = false;
		rWallCimbTimer = 0.0f;
		rUseHintStartTimer = 0.0f;
		bForceTaunt = false;
		iQuadHopAttack = 0;
		rOverheadAtkStart = 0.0f;
		rBloodDripFXLastSpawn = 0.0f;
		rBloodDripFXNextSpawnTime = 0.0f;
		bFirstTickHappened = false;
		bCamResetAlready = false;
		rCylinderRadius = 3.7f;
		rCylinderHeight = 2.0f;
		sIdle = sq_idx_BloodBoss_Bi_Idle;
		sOmni_Walk = sq_idx_BloodBoss_Bi_WalkF;
		sIdle_ToStalk = sq_idx_BloodBoss_Bi_IdleToWalk_L;
		sTurnL = sq_idx_BloodBoss_Bi_TurnL90;
		sTurnR = sq_idx_BloodBoss_Bi_TurnR90;
		sDeath = sq_idx_BloodBoss_Bi_Taunt;
	}
	virtual void InitCollision();
	int m_capsule_Dbind_spine1;
	int m_capsule_Dbind_hips;
	int m_capsule_Dbind_leftUpLeg;
	int m_capsule_Dbind_leftleg;
	int m_capsule_Dbind_rightUpLeg;
	int m_capsule_Dbind_rightleg;
	int m_capsule_Dbind_leftArm;
	int m_capsule_Dbind_leftForearm;
	int m_capsule_Dbind_leftHand;
	int m_capsule_Dbind_neck;
	int m_capsule_Dbind_head;
	int m_capsule_Dbind_jaw;
	int m_capsule_Dbind_rightArm;
	int m_capsule_Dbind_rightForearm;
	int m_capsule_Dbind_rightHand;
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	void SwitchToBBQuadStance();
	void BBQuadSetLevelSide();
	void UpdateBBFacing();
	void BBQuadStrafeBehavior();
	void SetQuadOnCeiling(bool bSetToCeiling);
	void TriggerAppropriateGoto();
	void SetBBTargetBone();
	int GetBBTargBoneSet();
	void UpdateBBAmbientFX();
	static bool m_unDeadStripped;
};

#endif
