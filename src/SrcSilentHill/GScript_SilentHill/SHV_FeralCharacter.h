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
	SCRIPT_RTTI_DECLARE(char_script_Feral, char_script_Nightmare) // FUNCTION: SHH 0x10963090 // FUNCTION: SHH 0x109630c0 // FUNCTION: SHH 0x10963140 // FUNCTION: SHH 0x10963170
	typedef char_script_Nightmare parent;
	char_script_Feral(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH 0x10962fc0
	virtual const char* GetScriptName() const { return "Feral"; } // FUNCTION: SHH 0x10963190
	virtual void GetHierarchyNames(TArray<char const *>& names) // FUNCTION: SHH 0x109631b0
	{
		
names.Add("Feral"); names.Add("Nightmare"); names.Add("BaseCharacter"); names.Add("base");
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
	virtual void InitLocals() // FUNCTION: SHH 0x10963230
	{
		parent::InitLocals();
		combatBound = -1;
		combatBoundStalk = -1;
		combatBoundGrapple = -1;
		worldBound = -1;
		nFinisherCameraPath = 0;
		iStalkQuadrant = 0;
		tQuadrantTimer = 0;
		rCylinderRadius = 3.0f;
		rCylinderHeight = 1.5f;
		iSoundVar = 0;
		iRandomGrapple = 0;
		tHeadShakeTimer = 0;
		bHeadShakeOn = false;
		fxFeralDrool = 0;
		sDeath = sq_idx_Feral_DefaultDeath;
		Walk_Anim_Start_Frame = 0;
		Walk_Anim_Speed_Min = 1.0f;
		Walk_Anim_Speed_Max = 1.0f;
		Walk_Accel_Inc = 0.05f;
		Walk_Decel_Inc = 0.01f;
		Run_Anim_Start_Frame = 12;
		Run_Anim_Speed_Min = 1.0f;
		Run_Anim_Speed_Max = 1.0f;
		Run_Accel_Inc = 0.025f;
		Run_Decel_Inc = 0.01f;
		Stalk_Anim_Start_Frame = 0;
		Stalk_Anim_Speed_Min = 1.0f;
		Stalk_Anim_Speed_Max = 1.0f;
		Stalk_Accel_Inc = 0.05f;
		Stalk_Decel_Inc = 0.05f;
		Turn_AnimSpeed_Min = 1.0f;
		Turn_AnimSpeed_Max = 1.5f;
		TurnStartFrame = 0;
		TurnBlendFrames = 10;
		iFXPinataCounter = -1;
		bRetreating = false;
		bWasRetreating = false;
		bStalkLeft = false;
		bStalkRight = false;
		tBoundUpdateTimer = 10;
		bSideStalking = false;
		vCharBound_TopPoint = TVector(0.0f, 0.0f, 0.0f);
		vCharBound_BottomPoint = TVector(0.0f, 0.0f, 0.0f);
		vCombatBound_TopPoint = TVector(0.0f, 0.0f, 0.0f);
		vCombatBound_BottomPoint = TVector(0.0f, 0.0f, 0.0f);
		rDistanceToTarget = 1e+38f;
		bInTransition = false;
		bInTurn = false;
		bCylinderScaled = false;
		bInGotoStalk = false;
		sfxFeralSprint = 0;
		sfxFeralRun = 0;
		sfxFeralWalk = 0;
	}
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
