#ifndef AIBRAIN_H
#define AIBRAIN_H

#include "StdMathVector.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "StdColor.h"
#include "StdDynArray.h"
#include "AIEnumValues.h"
#include "AIWorkingMemory.h"
#include "AIHintDefines.h"
#include "IInstancePtr.hpp"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"
#include "StdAssert.h"

enum EAIAggressionLevel
{
	AGGRESSION_INVALID = -1,
};

enum EAISeqStatus
{
	SEQSTATUS_INVALID = -1,
	SEQSTATUS_Unset = 0,
	SEQSTATUS_Set = 1,
	SEQSTATUS_MAX_CORE = 2,
};

enum EAIAttackQuadrant
{
	QUADRANT_INVALID = -1,
	QUADRANT_None = -1,
	QUADRANT_Front = 0,
	QUADRANT_Front_Right = 1,
	QUADRANT_Front_Left = 2,
	QUADRANT_Left_Forward = 3,
	QUADRANT_Right_Forward = 4,
	QUADRANT_Left = 5,
	QUADRANT_Right = 6,
	QUADRANT_Left_Backward = 7,
	QUADRANT_Right_Backward = 8,
	QUADRANT_Back_Left = 9,
	QUADRANT_Back_Right = 10,
	QUADRANT_Back = 11,
	QUADRANT_Count = 12,
};

enum EAITargetType
{
	TARGET_None = 0,
	TARGET_Character = 1,
	TARGET_Disturbance = 2,
	TARGET_Object = 4,
};

enum EAIFaceType
{
	FACETYPE_None = 0,
	FACETYPE_Object = 1,
	FACETYPE_HintFacing = 2,
	FACETYPE_Dir = 3,
	FACETYPE_Pos = 4,
};

enum EAINavStatus
{
	NAV_Unset = 0,
	NAV_Set = 1,
	NAV_Failed = 2,
	NAV_Complete = 3,
	NAV_Count = 4,
};

enum EAINavMode
{
	NAVMODE_None = 0,
	NAVMODE_Direct = 1,
	NAVMODE_Path = 2,
	NAVMODE_Count = 3,
};

struct TAI;
struct TAIPlan;
struct TAIGoalBase;
struct IAIHint;
struct TIDString;
struct IContainmentRegion;
struct IPatrolPath;
struct TAIActionBase;

struct TAIBrain
{
	TAIBrain();
	virtual ~TAIBrain();
	void Initialize(TAI* pAI);
	void Set_Confidence(float fConfidence) // FUNCTION: SHH 0x10a01240
	{
		m_fConfidence = fConfidence;
		m_fConfidence = MClamp(m_fConfidence, 0.0f, 200.0f);
	}
	void Add_Confidence(float fChange)
	{
		m_fConfidence += fChange;
		m_fConfidence = MClamp(m_fConfidence, 0.0f, 200.0f);
	}
	void Mult_Confidence(float fMult) { m_fConfidence *= fMult; m_fConfidence = MClamp(m_fConfidence, 0.0f, 200.0f); }
	void Set_InvalidateTarget(bool bInvalidateTarget) { m_bInvalidateTarget = bInvalidateTarget; }
	TIDString Get_AggressionLevelName();
	int Get_ScriptedHint() const { return m_nScriptedHint; }
	EAIAwareness Get_Awareness() const { return m_eAwareness; }
	void Set_Awareness(EAIAwareness eAwareness) { m_eAwareness = eAwareness; }
	void Set_SelectTarget(bool bSelect) { m_bSelectTarget = bSelect; }
	void Set_SelectAction(bool bSelect) { m_bSelectAction = bSelect; }
	void Set_InvalidatePlan(bool bInvalidate) { m_bInvalidatePlan = bInvalidate; }
	void Set_InvalidatePath(bool bInvalidate) { m_bInvalidatePath = bInvalidate; } bool Get_InvalidatePath() const { return m_bInvalidatePath; }
	float Get_AlphaDrive() const { return m_fAlphaDrive; }
	float Get_BetaDrive() const { return m_fBetaDrive; }
	float Get_GammaDrive() const { return m_fGammaDrive; }
	void Set_AlphaDrive(float fDrive) { m_fAlphaDrive = fDrive; }
	void Set_BetaDrive(float fDrive) { m_fBetaDrive = fDrive; }
	void Set_GammaDrive(float fDrive) { m_fGammaDrive = fDrive; }
	void Set_CurrentPlanStep(int iStep) { m_iCurrentPlanStep = iStep; }
	void Set_AlarmLevel(unsigned int nAlarmLevel) { m_nAlarmLevel = nAlarmLevel; }
	IContainmentRegion* Get_ContainmentRegion() const { return m_pContainmentRegion; }
	bool Get_HeadTrackTarget() const { return m_bHeadTracking; }
	void Set_HeadTrackTarget(bool bHeadTracking) { m_bHeadTracking = bHeadTracking; }
	unsigned int Get_TargetObject() const { return m_hTargetObject; }
	void Set_TargetObject(unsigned int hObject) { m_hTargetObject = hObject; }
	unsigned int Get_PreviousTargetObject() const { return m_hPreviousTargetObject; }
	const TVector& Get_TargetPosition() const { return m_vTargetPos; }
	float Get_DistanceToEnemy() const { return m_fDistanceToEnemy; } float Get_LastAttackTimeMelee() const { return m_fLastAttackTimeMelee; } float Get_LastTimeAttacked() const { return m_fLastTimeAttacked; } float Get_TargetFirstThreatSeenTime() const { return m_fTargetFirstThreatSeenTime; } void Set_TargetFirstThreatSeenTime(float fTime) { m_fTargetFirstThreatSeenTime = fTime; }
	bool Get_IsBlocking() const { return m_bIsBlocking; } unsigned int Get_MeleeTargetStatusFlags() const { return m_meleeTargetFlags; }
	void Set_IsBlocking(bool bBlocking) { m_bIsBlocking = bBlocking; } void Set_LastAttackTimeMelee(float fTime) { m_fLastAttackTimeMelee = fTime; }
	unsigned int Get_FaceObject() const { return m_hFaceObject; }
	void Set_FaceObject(unsigned int hObject) { m_hFaceObject = hObject; }
	void Set_FaceType(EAIFaceType eFaceType) { m_eFaceType = eFaceType; }
	EAIFaceType Get_FaceType() const { return m_eFaceType; } const TVector& Get_FacePos() const { return m_vFacePos; } const TVector& Get_FaceDir() const { return m_vFaceDir; }
	float Get_LastActionUpdateTime() const { return m_fLastActionUpdateTime; }
	void Set_LastActionUpdateTime(float fTime) { m_fLastActionUpdateTime = fTime; }
	float Get_LastActionChangeTime() const { return m_fLastActionChangeTime; }
	void Set_LastActionChangeTime(float fTime) { m_fLastActionChangeTime = fTime; }
	float Get_OptimizationDelayFactor() const { return m_fOptimizationDelayFactor; }
	void Set_OptimizationDelayFactor(float fFactor) { m_fOptimizationDelayFactor = fFactor; }
	float Get_TargetLastVisibleTime() const { return m_fTargetLastVisibleTime; } void Set_TargetLastVisibleTime(float fTime) { m_fTargetLastVisibleTime = fTime; }
	const TVector& Get_TargetLastVisiblePosition() const { return m_vTargetLastVisiblePosition; } void Set_TargetLastVisiblePosition(TVector& vPos) { m_vTargetLastVisiblePosition = vPos; }
	bool Get_OverrideAnims() const { return m_bOverrideAnims; } void Set_OverrideAnims(bool bOverride) { m_bOverrideAnims = bOverride; }
	EAIMemoryFactTaskStatus Get_TaskStatus() const { return m_eTaskStatus; }
	void Set_TaskStatus(EAIMemoryFactTaskStatus eTaskStatus) { m_eTaskStatus = eTaskStatus; }
	float Get_Confidence() const { return m_fConfidence; } float Get_LastTimeSuppressed() const { return m_fLastTimeSuppressed; }
	EAIAggressionLevel Get_AggressionLevel() { return m_eAggressionLevel; }
	void Set_AggressionLevel(EAIAggressionLevel eAggression) { m_eAggressionLevel = eAggression; }
	TAIPlan* Get_CurrentPlan() const { return m_pCurrentPlan; }
	void Set_CurrentPlan(TAIPlan* pPlan) { m_pCurrentPlan = pPlan; }
	TAIGoalBase* Get_CurrentGoal() const { return m_pCurrentGoal; }
	void Set_CurrentGoal(TAIGoalBase* pGoal) { m_pCurrentGoal = pGoal; }
	float Get_LastPlanTime() const { return m_fLastPlanTime; }
	void Set_LastPlanTime(float fTime) { m_fLastPlanTime = fTime; } void Set_DisallowBrawlOwnerUntil(float fTime) { m_fDisallowBrawlOwnerUntil = fTime; } float Get_DisallowBrawlOwnerUntil() const { return m_fDisallowBrawlOwnerUntil; }
	EAISeqStatus Get_SequenceStatus() const { return m_eSeqStatus; }
	void Set_SequenceStatus(EAISeqStatus eSeqStatus) { m_eSeqStatus = eSeqStatus; }
	const TVector& Get_DestPos() const { return m_vDest; }
	const TVector& Get_MoveDir() const { return m_vMoveDir; }
	EAIMoveUrgency Get_MoveUrgency() const { return m_eMoveUrgency; }
	EAINavStatus Get_NavStatus() const { return m_eNavStatus; }
	void Set_NavStatus(EAINavStatus eNavStatus) { m_eNavStatus = eNavStatus; }
	void Set_AdvancePath(bool bAdvance) { m_bAdvancePath = bAdvance; } bool Get_AdvancePath() const { return m_bAdvancePath; } void Set_DistanceToDest(float fDist) { m_fDistanceToDest = fDist; }
	void Set_NavMode(EAINavMode eNavMode) { m_eNavMode = eNavMode; } EAINavMode Get_NavMode() const { return m_eNavMode; } float Get_DestDistanceThreshold() const { return m_fDestDistanceThreshold; } bool Get_DestIsDynamic() const { return m_bDestIsDynamic; } float Get_DynamicRepathThreshold() const { return m_fDynamicRepathThreshold; }
	const TNMFaceLocater& Get_NavMeshFace() const { return m_navMeshFace; }
	void Set_NavMeshFace(const TNMFaceLocater& face) { m_navMeshFace = face; }
	EAIPathType Get_PathType() const { return m_ePathType; }
	void Set_PathType(EAIPathType ePathType) { m_ePathType = ePathType; }
	const THintUsageResponse& Get_HintUsageInfo() const { return m_hintUsageInfo; }
	void Set_HintUsageInfo(THintUsageResponse& info) { m_hintUsageInfo = info; }
	void ResetHintUsageInfo() { m_hintUsageInfo.Reset(); }
	void Set_Leader(unsigned int hLeader) { m_hLeader = hLeader; }
	void Set_PrimaryPartner(unsigned int hPartner) { m_hPrimaryPartner = hPartner; }
	void Set_CanAttackMelee(bool bCanAttack) { m_bCanAttackMelee = bCanAttack; } bool Get_IsHostile() const { return m_bIsHostile; } void Set_MeleeTargetStatusFlags(unsigned int flags) { m_meleeTargetFlags = flags; } bool Get_SensesOn() const { return m_bSensesOn; } unsigned int Get_ActivitySetID() const { return m_nActivitySetID; }
	static void Script_Setup();
	bool Get_TargetVisibleRecently() const { return m_bTargetVisibleRecently; } void Set_TargetVisibleRecently(bool bVisible) { m_bTargetVisibleRecently = bVisible; }
	bool Get_TargetVisibleFromWeapon() const { return m_bTargetVisibleFromWeapon; }
	struct TDebugLine
	{
		TRGB color; /* +0x000 */
		TVector v1; /* +0x010 */
		TVector v2; /* +0x020 */
		void Set(TRGB, TVector&, TVector&);
	}; // sizeof 0x30
	bool Get_CanAttackRanged() const { return m_bCanAttackRanged; }
	TArray<TAIBrain::TDebugLine> dDebugLines; /* +0x010 */
	virtual void OnMapUnload();
	void Set_ContainmentRegion(IContainmentRegion* pRegion) { m_pContainmentRegion = pRegion; }
protected: friend struct TAIGoalPatrol;
	TAI* m_pAI; /* +0x030 */
	TAIGoalBase* m_pGoalBase; /* +0x034 */
	int m_iDestNode; /* +0x038 */
	float m_fLastActionChangeTime; /* +0x03C */
	float m_fLastGoalRelevanceCalcTime; /* +0x040 */
	float m_fLastSensorUpdateTime; /* +0x044 */
	float m_fLastEvaluationTime; /* +0x048 */
	float m_fLastStickPressTime; /* +0x04C */
	float m_fLastStateChangeTime; /* +0x050 */
	float m_fLastActionUpdateTime; /* +0x054 */
	float m_fOptimizationDelayFactor; /* +0x058 */
	float m_fElapsedTargetAimingAtMe; /* +0x05C */
	EAIAwareness m_eAwareness; /* +0x060 */
	EAIMemoryFactTaskStatus m_eTaskStatus; /* +0x064 */
	EAIAggressionLevel m_eAggressionLevel; /* +0x068 */
	float m_fConfidence; /* +0x06C */
	bool m_bSensesOn; /* +0x070 */
	bool m_bInvalidatePath; /* +0x071 */
	bool m_bInvalidateTarget; /* +0x072 */
	bool m_bSelectTarget; /* +0x073 */
	bool m_bSelectAction; /* +0x074 */
	bool m_bInvalidatePlan; /* +0x075 */
	bool m_bDestIsDynamic; /* +0x076 */
	unsigned int m_dwTargetTrackFlags; /* +0x078 */
	unsigned int m_nAlarmLevel; /* +0x07C */
	bool m_bAdvancePath; /* +0x080 */
	bool m_bHeadTracking; /* +0x081 */
	bool m_bIsHostile; /* +0x082 */
	TVector m_vDest; /* +0x090 */
	unsigned int m_hDestObject; /* +0x0A0 */
	TVector m_vFacePos; /* +0x0B0 */
	TVector m_vFaceDir; /* +0x0C0 */
	unsigned int m_hFaceObject; /* +0x0D0 */
	EAIFaceType m_eFaceType; /* +0x0D4 */
	EAINavStatus m_eNavStatus; /* +0x0D8 */
	EAIMoveUrgency m_eMoveUrgency; /* +0x0DC */
	EAINavMode m_eNavMode; /* +0x0E0 */
	TNMFaceLocater m_navMeshFace; /* +0x0E4 */
	TVector m_vMoveDir; /* +0x0F0 */
	float m_fMovementRigidity; /* +0x100 */
	bool m_bSlideToFinalDest; /* +0x104 */
	IInstancePtr<IAIHint> m_pDestHint; /* +0x108 */
	unsigned int m_hTargetObject; /* +0x10C */
	unsigned int m_hPreviousTargetObject; /* +0x110 */
	unsigned int m_hScriptedTargetObject; /* +0x114 */
	TVector m_vTargetPos; /* +0x120 */
	TVector m_vTargetLostPos; /* +0x130 */
	float m_fTargetLostTime; /* +0x140 */
	unsigned int m_nShotsFiredAtTarget; /* +0x144 */
	EAITargetType m_eTargetType; /* +0x148 */
	float m_fTargetChangeTime; /* +0x14C */
	float m_fTargetPosUpdateTime; /* +0x150 */
	float m_fTargetFirstThreatTime; /* +0x154 */
	float m_fTargetFirstThreatSeenTime; /* +0x158 */
	bool m_bTargetVisibleFromEye; /* +0x15C */
	bool m_bTargetVisibleFromWeapon; /* +0x15D */
	float m_fTargetLastVisibleTime; /* +0x160 */
	TVector m_vTargetLastVisiblePosition; /* +0x170 */
	float m_fTargetVisibilityConfidence; /* +0x180 */
	float m_fTargetAudibilityConfidence; /* +0x184 */
	unsigned int m_nBodiesSpotted; /* +0x188 */
	float m_fDistanceToEnemy; /* +0x18C */
	bool m_bTargetIsWalkable; /* +0x190 */
	bool m_bTargetInContainmentRegion; /* +0x191 */
	float m_fGuardErosionTimer; /* +0x194 */
	int m_nHitsBlocked; /* +0x198 */
	int m_nHitCountBeforeBlocking; /* +0x19C */
	int m_nBlockCount; /* +0x1A0 */
	int m_nHitCountBeforeBlowback; /* +0x1A4 */
	unsigned int m_nEnemyAttacksBlocked; /* +0x1A8 */
	float m_fEnemyRecoverTime; /* +0x1AC */
	float m_fEnemyAttackSpeed; /* +0x1B0 */
	unsigned int m_attackFlags; /* +0x1B4 */
	unsigned int m_nEnemyBlockedUs; /* +0x1B8 */
	bool m_bIsBlocking; /* +0x1BC */
	bool m_bCanAttackMelee; /* +0x1BD */
	bool m_bCanAttackRanged; /* +0x1BE */
	unsigned int m_meleeTargetFlags; /* +0x1C0 */
	float m_fLastAttackTimeRanged; /* +0x1C4 */
	float m_fLastAttackTimeMelee; /* +0x1C8 */
	bool m_bTargetVisibleRecently; /* +0x1CC */
	float m_fLastTimeAttacked; /* +0x1D0 */
	float m_fLastTimeSuppressed; /* +0x1D4 */
	float m_fDisallowBrawlOwnerUntil; /* +0x1D8 */
	EAIStalkMode m_eStalkMode; /* +0x1DC */
	EAIStalkMode m_ePreferredStalkDirection; /* +0x1E0 */
	int m_AttackZones[12]; /* +0x1E4 */
	bool m_bUseStalkRelative; /* +0x214 */
	bool m_bIgnoreAttackQuadrant; /* +0x215 */
	EAIAttackQuadrant m_ePreferredQuadrant; /* +0x218 */
	float m_fHintUseTime; /* +0x21C */
	IContainmentRegion* m_pContainmentRegion; /* +0x220 */
	IInstancePtr<IPatrolPath> m_pPatrolPath; /* +0x224 */
	int m_nScriptedHint; /* +0x228 */
	THintUsageResponse m_hintUsageInfo; /* +0x230 */
	float m_fDistanceToDest; /* +0x260 */
	bool m_bOverrideAnims; /* +0x264 */
	bool m_bPlanningDisabled; /* +0x265 */
	TAIPlan* m_pCurrentPlan; /* +0x268 */
	int m_iCurrentPlanStep; /* +0x26C */
	TAIActionBase* m_pCurrentAction; /* +0x270 */
	TAIGoalBase* m_pCurrentGoal; /* +0x274 */
	float m_fLastPlanTime; /* +0x278 */
	unsigned int m_nNumPlansBuilt; /* +0x27C */
	float m_fDynamicRepathThreshold; /* +0x280 */
	float m_fDestDistanceThreshold; /* +0x284 */
	EAISeqStatus m_eSeqStatus; /* +0x288 */
	EAIPathType m_ePathType; /* +0x28C */
	unsigned int m_hPrimaryPartner; /* +0x290 */
	unsigned int m_hDestPartner; /* +0x294 */
	unsigned int m_hLeader; /* +0x298 */
	float m_fAlphaDrive; /* +0x29C */
	float m_fBetaDrive; /* +0x2A0 */
	float m_fGammaDrive; /* +0x2A4 */
	float m_fLastFireTime; /* +0x2A8 */
	unsigned int m_nTotalShotsFired; /* +0x2AC */
	unsigned int m_nActionSetID; /* +0x2B0 */
	unsigned int m_nTargetSelectionActionSetID; /* +0x2B4 */
	unsigned int m_nGoalSetID; /* +0x2B8 */
	unsigned int m_nActivitySetID; /* +0x2BC */
public:
	void Set_MovementUrgency(EAIMoveUrgency eUrgency) { m_eMoveUrgency = eUrgency; }
	void Set_DestIsDynamic(bool bDestIsDynamic) { m_bDestIsDynamic = bDestIsDynamic; }
	void Set_DestinationHint(IAIHint* pHint) { m_pDestHint = pHint; }
	void Set_DynamicRepathThreshold(float fThreshold) { m_fDynamicRepathThreshold = fThreshold; }
	void Set_DestDistanceThreshold(float fThreshold) { m_fDestDistanceThreshold = fThreshold; }
	EAITargetType Get_TargetType() const { return m_eTargetType; }
	void Set_StalkMode(EAIStalkMode eStalkMode) { m_eStalkMode = eStalkMode; }
	void Set_AttackZoneTarget(EAIAttackQuadrant quadrant, int target) { m_AttackZones[quadrant] = target; }
	bool Get_TargetVisibleFromEye() const { return m_bTargetVisibleFromEye; }
	EAIStalkMode Get_StalkMode() const { return m_eStalkMode; }

	void Set_ScriptedTargetObject(unsigned int hObject) { m_hScriptedTargetObject = hObject; }
	void Set_ScriptedHint(int nHint) { m_nScriptedHint = nHint; }
	IAIHint* Get_DestinationHint() const { return m_pDestHint.GetPtr(); }
	void Set_LastAttackTimeRanged(float fTime) { m_fLastAttackTimeRanged = fTime; }
	void Set_SlideToFinalDest(bool bSlide) { m_bSlideToFinalDest = bSlide; }
	unsigned int Get_ScriptedTargetObject() const { return m_hScriptedTargetObject; }
	bool Get_TargetIsWalkable() const { return m_bTargetIsWalkable; }
	bool Get_CanAttackMelee() const { return m_bCanAttackMelee; }
	void Set_IgnoreQuadrantToAttack(bool bIgnore) { m_bIgnoreAttackQuadrant = bIgnore; }
	const TVector& Get_MovementDir() const { return m_vMoveDir; }
	unsigned int Get_PrimaryPartner() const { return m_hPrimaryPartner; }
	float Get_DistanceToDest() const { return m_fDistanceToDest; }
	float Get_LastHintUseTime() const { return m_fHintUseTime; } void Set_LastHintUseTime(float fTime) { m_fHintUseTime = fTime; }
	void Set_GuardErosionTimer(float time) { m_fGuardErosionTimer = time; } void Increment_GuardErosionTimer(float time) { m_fGuardErosionTimer += time; }
	void Set_HitsBlocked(int hits) { m_nHitsBlocked = hits; } void Increment_HitsBlocked(int hits = 1) { m_nHitsBlocked += hits; }
	void Set_HitCountBeforeBlocking(int count) { m_nHitCountBeforeBlocking = count; }
	void Set_BlockCount(int count) { m_nBlockCount = count; } void Increment_BlockCount(int count = 1) { m_nBlockCount += count; }
	void Set_HitCountBeforeBlowback(int count) { m_nHitCountBeforeBlowback = count; }
	void Set_LastStickPressTime(float fTime) { m_fLastStickPressTime = fTime; }
	void Set_LastSensorUpdateTime(float fTime) { m_fLastSensorUpdateTime = fTime; } float Get_LastStickPressTime() const { return m_fLastStickPressTime; } float Get_LastSensorUpdateTime() const { return m_fLastSensorUpdateTime; } float Get_MovementRigidity() const { return m_fMovementRigidity; }
	bool Get_TargetInContainmentRegion() const { return m_bTargetInContainmentRegion; }
	int Get_AttackZoneTarget(EAIAttackQuadrant quadrant) const { return m_AttackZones[quadrant]; }
	float Get_GuardErosionTimer() const { return m_fGuardErosionTimer; }
	int Get_HitsBlocked() const { return m_nHitsBlocked; }
	int Get_HitCountBeforeBlocking() const { return m_nHitCountBeforeBlocking; }
	int Get_BlockCount() const { return m_nBlockCount; }
	int Get_HitCountBeforeBlowback() const { return m_nHitCountBeforeBlowback; }
	void Set_PreviousTargetObject(unsigned int hObject) { m_hPreviousTargetObject = hObject; }
	void Set_TargetType(EAITargetType eTargetType) { m_eTargetType = eTargetType; }
	void Set_TargetPosUpdateTime(float fUpdateTime) { m_fTargetPosUpdateTime = fUpdateTime; }
	void Set_TargetVisibleFromEye(bool bVisible) { m_bTargetVisibleFromEye = bVisible; }
	void Set_TargetVisibilityConfidence(float fConfidence) { m_fTargetVisibilityConfidence = fConfidence; }
	void Set_TargetVisibleFromWeapon(bool bVisible) { m_bTargetVisibleFromWeapon = bVisible; }
	void Set_TargetIsWalkable(bool bWalkable) { m_bTargetIsWalkable = bWalkable; }
	void Set_DistanceToEnemy(float fDistance) { m_fDistanceToEnemy = fDistance; }
	unsigned int Get_TargetSelectionActionSetID() const { return m_nTargetSelectionActionSetID; }
	unsigned int Get_TargetTrackFlags() const { return m_dwTargetTrackFlags; }
	void Set_TargetPosition(const TVector& vPos) { m_vTargetPos = vPos; }
	bool Get_InvalidateTarget() const { return m_bInvalidateTarget; }
	bool Get_SelectTarget() const { return m_bSelectTarget; }
	float Get_TargetChangeTime() const { return m_fTargetChangeTime; }
	void Set_TargetChangeTime(float fTargetChangeTime) { m_fTargetChangeTime = fTargetChangeTime; } float Get_TargetFirstThreatTime() const { return m_fTargetFirstThreatTime; } void Set_TargetFirstThreatTime(float fTime) { m_fTargetFirstThreatTime = fTime; }
	void Set_ShotsFiredAtTarget(unsigned int nFired) { m_nShotsFiredAtTarget = nFired; } float Get_LastFireTime() const { return m_fLastFireTime; } void Set_LastFireTime(float fTime) { m_fLastFireTime = fTime; }
	void Set_MovementDir(const TVector& vDir) { m_vMoveDir = vDir; }
	float Get_TargetVisibilityConfidence() const { return m_fTargetVisibilityConfidence; }
	float Get_TargetAudibilityConfidence() const { return m_fTargetAudibilityConfidence; } void Set_TargetAudibilityConfidence(float fConfidence) { m_fTargetAudibilityConfidence = fConfidence; }
	void Set_TargetTrackFlags(unsigned int dwTargetTrackFlags) { m_dwTargetTrackFlags = dwTargetTrackFlags; }
	void Set_TargetLostPosition(const TVector& vLostPos) { m_vTargetLostPos = vLostPos; }
	void Set_TargetLostTime(float fLostTime) { m_fTargetLostTime = fLostTime; }
	void Set_LastTimeAttacked(float fTime) { m_fLastTimeAttacked = fTime; }
	unsigned int Get_Leader() const { return m_hLeader; }
	void Set_LastTimeSuppressed(float fTime) { m_fLastTimeSuppressed = fTime; }
	void Set_TargetInContainmentRegion(bool bInRegion) { m_bTargetInContainmentRegion = bInRegion; }
	float Get_ElapsedTargetAimingAtMe() const { return m_fElapsedTargetAimingAtMe; }
	void Set_ElapsedTargetAimingAtMe(float fElapased) { m_fElapsedTargetAimingAtMe = fElapased; }
	EAIAttackQuadrant Get_PreferredStalkQuadrant() const { return m_ePreferredQuadrant; }
	bool Get_IgnoreQuadrantToAttack() const { return m_bIgnoreAttackQuadrant; }
	bool Get_PlanningDisabled() const { return m_bPlanningDisabled; }
	bool Get_SelectAction() const { return m_bSelectAction; }
	bool Get_InvalidatePlan() const { return m_bInvalidatePlan; }
	void Set_LastGoalRelevanceCalcTime(float fTime) { m_fLastGoalRelevanceCalcTime = fTime; }
	void Set_LastEvaluationTime(float fTime) { m_fLastEvaluationTime = fTime; } void Set_DestPos(const TVector& vDest) { ASSERTMSG(vDest.ValidNumbers(), "Destination is invalid!"); m_vDest = vDest; } // FUNCTION: SHH 0x106d6dd0
	void Set_GoalSetID(unsigned int nGoalSetID) { m_nGoalSetID = nGoalSetID; }
	void Set_ActionSetID(unsigned int nActionSetID) { m_nActionSetID = nActionSetID; }
	void Set_TargetSelectionActionSetID(unsigned int nActionSetID) { m_nTargetSelectionActionSetID = nActionSetID; }
	void Set_ActivitySetID(unsigned int nActivitySetID) { m_nActivitySetID = nActivitySetID; }
	void Set_MovementRigidity(float fRigidity) { m_fMovementRigidity = fRigidity; } void Set_EnemyAttacksBlocked(unsigned int n) { m_nEnemyAttacksBlocked = n; } void Set_EnemyRecoverTime(float fTime) { m_fEnemyRecoverTime = fTime; } float Get_EnemyRecoverTime() const { return m_fEnemyRecoverTime; } void Inc_EnemyBlockedUs() { m_nEnemyBlockedUs++; }
	void Set_PatrolPath(IPatrolPath* pPath);
	void Set_PreferredStalkDirection(EAIStalkMode eMode) { m_ePreferredStalkDirection = eMode; } EAIStalkMode Get_PreferredStalkDirection() const { return m_ePreferredStalkDirection; }
}; // sizeof 0x2C0













#endif
