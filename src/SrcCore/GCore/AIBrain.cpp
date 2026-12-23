#include "AIBrain.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "AITarget.h"
#include "IPatrolPath.h"
#include <float.h>




























// Starts as a relaxed, hostile AI with its senses on and with no target, destination, plan, goal or containment
// region. Every attack zone starts empty.
TAIBrain::TAIBrain() // FUNCTION: SHH 0x105f49d0
	: m_pAI(0)
	, m_iDestNode(0)
	, m_fLastActionChangeTime(0.0f)
	, m_fLastEvaluationTime(0.0f)
	, m_fLastStickPressTime(0.0f)
	, m_fLastActionUpdateTime(0.0f)
	, m_fOptimizationDelayFactor(1.0f)
	, m_fElapsedTargetAimingAtMe(0.0f)
	, m_eAwareness(AWARE_Relaxed)
	, m_eTaskStatus(TASKSTATUS_Unset)
	, m_bSensesOn(true)
	, m_bInvalidatePath(false)
	, m_bInvalidateTarget(false)
	, m_bSelectTarget(true)
	, m_bSelectAction(true)
	, m_bInvalidatePlan(false)
	, m_bDestIsDynamic(false)
	, m_dwTargetTrackFlags(TGTTRACK_Normal)
	, m_nAlarmLevel(0)
	, m_bAdvancePath(false)
	, m_bHeadTracking(false)
	, m_bIsHostile(true)
	, m_vDest(0.0f, 0.0f, 0.0f)
	, m_hDestObject(0)
	, m_vFacePos(0.0f, 0.0f, 0.0f)
	, m_vFaceDir(0.0f, 0.0f, 0.0f)
	, m_hFaceObject(0)
	, m_eFaceType(FACETYPE_None)
	, m_eNavStatus(NAV_Unset)
	, m_eMoveUrgency(MOVEURGENCY_None)
	, m_eNavMode(NAVMODE_None)
	, m_fMovementRigidity(5.0f)
	, m_bSlideToFinalDest(false)
	, m_pDestHint(0)
	, m_hTargetObject(0)
	, m_hPreviousTargetObject(0)
	, m_hScriptedTargetObject(0)
	, m_vTargetPos(0.0f, 0.0f, 0.0f)
	, m_vTargetLostPos(0.0f, 0.0f, 0.0f)
	, m_fTargetLostTime(0.0f)
	, m_nShotsFiredAtTarget(0)
	, m_eTargetType(TARGET_None)
	, m_fTargetChangeTime(0.0f)
	, m_fTargetPosUpdateTime(0.0f)
	, m_fTargetFirstThreatTime(0.0f)
	, m_fTargetFirstThreatSeenTime(0.0f)
	, m_bTargetVisibleFromEye(false)
	, m_bTargetVisibleFromWeapon(false)
	, m_fTargetLastVisibleTime(0.0f)
	, m_vTargetLastVisiblePosition(0.0f, 0.0f, 0.0f)
	, m_fTargetVisibilityConfidence(0.0f)
	, m_fTargetAudibilityConfidence(0.0f)
	, m_nBodiesSpotted(0)
	, m_fDistanceToEnemy(FLT_MAX)
	, m_bTargetIsWalkable(false)
	, m_bTargetInContainmentRegion(false)
	, m_fGuardErosionTimer(0.0f)
	, m_nHitsBlocked(0)
	, m_nHitCountBeforeBlocking(0)
	, m_nBlockCount(0)
	, m_nHitCountBeforeBlowback(0)
	, m_nEnemyAttacksBlocked(0)
	, m_fEnemyRecoverTime(0.0f)
	, m_fEnemyAttackSpeed(0.0f)
	, m_attackFlags(0)
	, m_nEnemyBlockedUs(0)
	, m_bIsBlocking(false)
	, m_bCanAttackMelee(false)
	, m_bCanAttackRanged(true)
	, m_meleeTargetFlags(0)
	, m_fLastAttackTimeRanged(0.0f)
	, m_fLastAttackTimeMelee(0.0f)
	, m_bTargetVisibleRecently(false)
	, m_fLastTimeAttacked(0.0f)
	, m_fLastTimeSuppressed(0.0f)
	, m_fDisallowBrawlOwnerUntil(0.0f)
	, m_eStalkMode(STALK_None)
	, m_ePreferredStalkDirection(STALK_None)
	, m_bUseStalkRelative(false)
	, m_bIgnoreAttackQuadrant(true)
	, m_ePreferredQuadrant(QUADRANT_None)
	, m_fHintUseTime(0.0f)
	, m_pContainmentRegion(0)
	, m_pPatrolPath(0)
	, m_nScriptedHint(0)
	, m_fDistanceToDest(FLT_MAX)
	, m_bOverrideAnims(false)
	, m_bPlanningDisabled(false)
	, m_pCurrentPlan(0)
	, m_iCurrentPlanStep(-1)
	, m_pCurrentAction(0)
	, m_pCurrentGoal(0)
	, m_fLastPlanTime(0.0f)
	, m_nNumPlansBuilt(0)
	, m_fDynamicRepathThreshold(120.0f)
	, m_fDestDistanceThreshold(0.0f)
	, m_eSeqStatus(SEQSTATUS_Unset)
	, m_ePathType(PATHTYPE_Standard)
	, m_hPrimaryPartner(0)
	, m_hDestPartner(0)
	, m_hLeader(0)
	, m_fAlphaDrive(0.0f)
	, m_fBetaDrive(0.0f)
	, m_fGammaDrive(0.0f)
	, m_fLastFireTime(0.0f)
	, m_nTotalShotsFired(0)
	, m_nActionSetID(-1)
	, m_nTargetSelectionActionSetID(-1)
	, m_nGoalSetID(-1)
	, m_nActivitySetID(-1)
{


	for (int i = 0; i < QUADRANT_Count; ++i)
		m_AttackZones[i] = 0;
}
// Nothing to release beyond the members.
TAIBrain::~TAIBrain() // FUNCTION: SHH 0x105f5170
{

}








// Remembers the AI that this brain belongs to.
void TAIBrain::Initialize(TAI* pAI) // FUNCTION: SHH 0x105f51a0
{
	m_pAI = pAI;
}







// Returns the name of the current aggression level from the AI constants, or an empty name if the level is not
// in that list.
TIDString TAIBrain::Get_AggressionLevelName() // FUNCTION: SHH 0x105f51c0
{
	TAIDB_ConstantsRecord* pConstants = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	ASSERT(pConstants);

	for (unsigned int iAggr = 0; iAggr < (unsigned int)pConstants->m_dAggressionLevels.Length(); ++iAggr)
	{
		if (iAggr == m_eAggressionLevel)
		{
			return pConstants->m_dAggressionLevels[iAggr];
		}
	}


	static TIDString EmptyString = TIDStringLiteral("");

	return EmptyString;
}







// Forgets the target, hint, containment region, patrol path, plan, action and goal, since they may point into
// the map that is being unloaded.
void TAIBrain::OnMapUnload() // FUNCTION: SHH 0x105f5310
{

	m_pDestHint = 0;
	m_hTargetObject = 0;
	m_hPreviousTargetObject = 0;
	m_hScriptedTargetObject = 0;
	m_eTargetType = TARGET_None;
	m_bTargetIsWalkable = false;
	m_fHintUseTime = 0.0f;
	m_pContainmentRegion = 0;
	m_pPatrolPath = 0;
	m_nScriptedHint = 0;
	m_pCurrentPlan = 0;
	m_pCurrentAction = 0;
	m_pCurrentGoal = 0;




}







// Does nothing: the brain has no script functions to register.
void TAIBrain::Script_Setup() // FUNCTION: SHH 0x105f5430
{




































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105f56d0 ??_GTAIBrain@@UAEPAXI@Z


// FUNCTION: SHH 0x105f5710 ??0?$TArray@UTDebugLine@TAIBrain@@@@QAE@XZ

// FUNCTION: SHH 0x105f5790 ??1?$TArray@UTDebugLine@TAIBrain@@@@UAE@XZ

// FUNCTION: SHH 0x105f58a0 ?OnHeapSwitch@?$TArray@UTDebugLine@TAIBrain@@@@UAEXXZ

// FUNCTION: SHH 0x105f58e0 ?OnHeapReset@?$TArray@UTDebugLine@TAIBrain@@@@UAEXXZ

// FUNCTION: SHH 0x105f59c0 ??_E?$TArray@UTDebugLine@TAIBrain@@@@UAEPAXI@Z
