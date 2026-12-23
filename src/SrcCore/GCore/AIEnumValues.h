// The Xbox 360 build's line tables show the AI_Allocate functions expanding this file inside their switches, one line
// per type, in enum order. The macro names are ours.
#if defined(AI_ALLOC_ACTION)
	AI_ALLOC_ACTION(Idle)
	AI_ALLOC_ACTION(Attack)
	AI_ALLOC_ACTION(ArmWeapon)
	AI_ALLOC_ACTION(RushEnemy)
	AI_ALLOC_ACTION(AttackMelee)
	AI_ALLOC_ACTION(AttackMeleeWait)
	AI_ALLOC_ACTION(GotoHint)
	AI_ALLOC_ACTION(UseHint)
	AI_ALLOC_ACTION(StalkEnemy)
	AI_ALLOC_ACTION(LoadWeapon)
	AI_ALLOC_ACTION(CoverIn)
	AI_ALLOC_ACTION(CoverOut)
	AI_ALLOC_ACTION(CoverInSuppressed)
	AI_ALLOC_ACTION(FindSquadTarget)
	AI_ALLOC_ACTION(Search)
	AI_ALLOC_ACTION(SearchFromCover)
	AI_ALLOC_ACTION(LoadWeaponCovered)
	AI_ALLOC_ACTION(AttackExposed)
	AI_ALLOC_ACTION(AttackFromCover)
	AI_ALLOC_ACTION(MoveInCoverRegion)
	AI_ALLOC_ACTION(PeekFromHint)
	AI_ALLOC_ACTION(LookAtDisturbance)
	AI_ALLOC_ACTION(GotoDisturbance)
	AI_ALLOC_ACTION(GotoObject)
	AI_ALLOC_ACTION(UseObject)
	AI_ALLOC_ACTION(ApproachEnemy)
	AI_ALLOC_ACTION(ObeyMoveOrder)
	AI_ALLOC_ACTION(AttackObject)
	AI_ALLOC_ACTION(FaceTarget)
	AI_ALLOC_ACTION(TargetSquadEnemy)
	AI_ALLOC_ACTION(TargetCharacter)
	AI_ALLOC_ACTION(TargetDisturbance)
	AI_ALLOC_ACTION(TargetScripted)
#elif defined(AI_ALLOC_GOAL)
	AI_ALLOC_GOAL(Idle)
	AI_ALLOC_GOAL(KillEnemy)
	AI_ALLOC_GOAL(SatisfyInterest)
	AI_ALLOC_GOAL(UseHint)
	AI_ALLOC_GOAL(EscapeDanger)
	AI_ALLOC_GOAL(SearchForLostTarget)
	AI_ALLOC_GOAL(Reload)
	AI_ALLOC_GOAL(SuppressWhileExposed)
	AI_ALLOC_GOAL(Investigate)
	AI_ALLOC_GOAL(ReacquireTarget)
	AI_ALLOC_GOAL(Ambush)
	AI_ALLOC_GOAL(ReactToWeaponDrawn)
	AI_ALLOC_GOAL(Flee)
	AI_ALLOC_GOAL(Patrol)
	AI_ALLOC_GOAL(AcquireWeapon)
	AI_ALLOC_GOAL(Cover)
	AI_ALLOC_GOAL(ObeyMoveOrder)
	AI_ALLOC_GOAL(AttackOpportunity)
#elif defined(AI_ALLOC_SENSOR)
	AI_ALLOC_SENSOR(Damage)
	AI_ALLOC_SENSOR(LostTarget)
	AI_ALLOC_SENSOR(SeeCharacter)
	AI_ALLOC_SENSOR(InterestPoint)
	AI_ALLOC_SENSOR(MeleeTargetStatus)
	AI_ALLOC_SENSOR(CoverPoint)
	AI_ALLOC_SENSOR(Suppressed)
	AI_ALLOC_SENSOR(CoverRegion)
	AI_ALLOC_SENSOR(FleeToRegion)
	AI_ALLOC_SENSOR(TargetInContainmentRegion)
	AI_ALLOC_SENSOR(TargetWeaponDrawn)
	AI_ALLOC_SENSOR(TargetIsAimingAtMe)
	AI_ALLOC_SENSOR(HearCharacter)
	AI_ALLOC_SENSOR(HearDisturbance)
	AI_ALLOC_SENSOR(NearbyWeapons)
	AI_ALLOC_SENSOR(InfoBounds)
	AI_ALLOC_SENSOR(SquadAggression)
	AI_ALLOC_SENSOR(AttackOpportunities)
#elif !defined(AIENUMVALUES_H)
#define AIENUMVALUES_H

enum EAIActionType {
	ACTIONTYPE_INVALID = -1,
	ACTIONTYPE_Idle = 0,
	ACTIONTYPE_Attack = 1,
	ACTIONTYPE_ArmWeapon = 2,
	ACTIONTYPE_RushEnemy = 3,
	ACTIONTYPE_AttackMelee = 4,
	ACTIONTYPE_AttackMeleeWait = 5,
	ACTIONTYPE_GotoHint = 6,
	ACTIONTYPE_UseHint = 7,
	ACTIONTYPE_StalkEnemy = 8,
	ACTIONTYPE_LoadWeapon = 9,
	ACTIONTYPE_CoverIn = 10,
	ACTIONTYPE_CoverOut = 11,
	ACTIONTYPE_CoverInSuppressed = 12,
	ACTIONTYPE_FindSquadTarget = 13,
	ACTIONTYPE_Search = 14,
	ACTIONTYPE_SearchFromCover = 15,
	ACTIONTYPE_UseCoverPoint = 16,
	ACTIONTYPE_UseInterestPoint = 17,
	ACTIONTYPE_UseCharacterGoto = 18,
	ACTIONTYPE_UseCoverRegion = 19,
	ACTIONTYPE_UseAmbushPoint = 20,
	ACTIONTYPE_UseContainmentRegion = 21,
	ACTIONTYPE_UsePatrolNode = 22,
	ACTIONTYPE_UseFleeToRegion = 23,
	ACTIONTYPE_GotoCoverPoint = 24,
	ACTIONTYPE_GotoInterestPoint = 25,
	ACTIONTYPE_GotoCharacterGoto = 26,
	ACTIONTYPE_GotoCoverRegion = 27,
	ACTIONTYPE_GotoAmbushPoint = 28,
	ACTIONTYPE_GotoContainmentRegion = 29,
	ACTIONTYPE_GotoPatrolNode = 30,
	ACTIONTYPE_GotoFleeToRegion = 31,
	ACTIONTYPE_LoadWeaponCovered = 32,
	ACTIONTYPE_AttackExposed = 33,
	ACTIONTYPE_AttackFromCover = 34,
	ACTIONTYPE_MoveInCoverRegion = 35,
	ACTIONTYPE_MoveInCoverRegionRight = 36,
	ACTIONTYPE_MoveInCoverRegionLeft = 37,
	ACTIONTYPE_PeekFromHint = 38,
	ACTIONTYPE_PeekFromHintCoverPoint = 39,
	ACTIONTYPE_PeekFromHintAmbushPoint = 40,
	ACTIONTYPE_LookAtDisturbance = 41,
	ACTIONTYPE_GotoDisturbance = 42,
	ACTIONTYPE_GotoObject = 43,
	ACTIONTYPE_UseObject = 44,
	ACTIONTYPE_PickupWeapon = 45,
	ACTIONTYPE_ApproachEnemy = 46,
	ACTIONTYPE_ObeyMoveOrder = 47,
	ACTIONTYPE_AttackObject = 48,
	ACTIONTYPE_FaceTarget = 49,
	ACTIONTYPE_TargetSquadEnemy = 50,
	ACTIONTYPE_TargetCharacter = 51,
	ACTIONTYPE_TargetDisturbance = 52,
	ACTIONTYPE_TargetScripted = 53,
	ACTIONTYPE_MAX_CORE = 54,
}; // sizeof 0x4

enum EAIGoalType {
	GOALTYPE_INVALID = -1,
	GOALTYPE_Idle = 0,
	GOALTYPE_KillEnemy = 1,
	GOALTYPE_SatisfyInterest = 2,
	GOALTYPE_UseHint = 3,
	GOALTYPE_UseHintCoverPoint = 4,
	GOALTYPE_UseHintCoverRegion = 5,
	GOALTYPE_UseHintCharacterGoto = 6,
	GOALTYPE_UseHintInterestPoint = 7,
	GOALTYPE_UseHintAmbushPoint = 8,
	GOALTYPE_UseHintContainmentRegion = 9,
	GOALTYPE_EscapeDanger = 10,
	GOALTYPE_SearchForLostTarget = 11,
	GOALTYPE_Reload = 12,
	GOALTYPE_SuppressWhileExposed = 13,
	GOALTYPE_Investigate = 14,
	GOALTYPE_ReacquireTarget = 15,
	GOALTYPE_Ambush = 16,
	GOALTYPE_ReactToWeaponDrawn = 17,
	GOALTYPE_Flee = 18,
	GOALTYPE_Patrol = 19,
	GOALTYPE_AcquireWeapon = 20,
	GOALTYPE_Cover = 21,
	GOALTYPE_ObeyMoveOrder = 22,
	GOALTYPE_AttackOpportunity = 23,
	GOALTYPE_MAX_CORE = 24,
}; // sizeof 0x4

enum EAISensorType {
	SENSORTYPE_INVALID = -1,
	SENSORTYPE_Damage = 0,
	SENSORTYPE_LostTarget = 1,
	SENSORTYPE_SeeCharacter = 2,
	SENSORTYPE_InterestPoint = 3,
	SENSORTYPE_MeleeTargetStatus = 4,
	SENSORTYPE_CoverPoint = 5,
	SENSORTYPE_Suppressed = 6,
	SENSORTYPE_CoverRegion = 7,
	SENSORTYPE_FleeToRegion = 8,
	SENSORTYPE_TargetInContainmentRegion = 9,
	SENSORTYPE_TargetWeaponDrawn = 10,
	SENSORTYPE_TargetIsAimingAtMe = 11,
	SENSORTYPE_HearCharacter = 12,
	SENSORTYPE_HearDisturbance = 13,
	SENSORTYPE_NearbyWeapons = 14,
	SENSORTYPE_InfoBounds = 15,
	SENSORTYPE_SquadAggression = 16,
	SENSORTYPE_AttackOpportunities = 17,
	SENSORTYPE_MAX_CORE = 18,
}; // sizeof 0x4

enum EAICharClass {
	CHARCLASS_INVALID = -1,
	CHARCLASS_MAX_CORE = 0,
}; // sizeof 0x4

enum EAIState {
	STATE_INVALID = -1,
	STATE_Goto = 0,
	STATE_Sequence = 1,
	STATE_UseHint = 2,
	STATE_Stalk = 3,
	STATE_MAX_CORE = 4,
}; // sizeof 0x4

enum EAIActivityType {
	ACTIVITYTYPE_INVALID = -1,
	ACTIVITYTYPE_CoverNow = 0,
	ACTIVITYTYPE_Brawl = 1,
	ACTIVITYTYPE_OrderlySearch = 2,
	ACTIVITYTYPE_MAX_CORE = 3,
}; // sizeof 0x4


enum EAIMovementController {
	MOVEMENTCONTROLLER_INVALID = -1,
	MOVEMENTCONTROLLER_AvoidCharacters = 0,
	MOVEMENTCONTROLLER_IMSInteract = 1,
	MOVEMENTCONTROLLER_MAX_CORE = 2,
}; // sizeof 0x4

enum EAIStimulusType {
	STIMTYPE_INVALID = -1,
	STIMTYPE_CharacterVisible = 1,
	STIMTYPE_WeaponFireSound = 2,
	STIMTYPE_FootstepSoundWalk = 4,
	STIMTYPE_FootstepSoundRun = 8,
	STIMTYPE_DisturbanceSound = 16,
	STIMTYPE_DisturbanceVisible = 32,
	STIMTYPE_ProjectileVisible = 64,
	STIMTYPE_DamageBullet = 128,
	STIMTYPE_DamageExplode = 256,
	STIMTYPE_DamageMelee = 512,
	STIMTYPE_WeaponItem = 1024,
	STIMTYPE_ObjectImpactSound = 2048,
	STIMTYPE_AlarmSound = 4096,
}; // sizeof 0x4

enum EAIStance
{
	STANCE_INVALID = -1,
	STANCE_Like = 0,
	STANCE_Neutral,
	STANCE_Hate,
	STANCE_COUNT
};

enum EAIMovementControllerBehavior
{
	CONTROLLERBEHAVIOR_INVALID = -1,
	CONTROLLERBEHAVIOR_Post = 0,
	CONTROLLERBEHAVIOR_Bypass
};

enum EAIStalkMode {
	STALK_None = 0,
	STALK_Left = 1,
	STALK_Right = 2,
	STALK_Approach = 3,
	STALK_Retreat = 4,
	STALK_Idle = 5,
};

enum EAIAwareness
{
	AWARE_INVALID = -1,
	AWARE_None = 0,
	AWARE_Relaxed = 1,
	AWARE_Suspicious = 2,
	AWARE_Alert = 3,
	AWARE_Count = 4,
}; // sizeof 0x4

enum EAIHintType
{
	HINTTYPE_INVALID = 0,
	HINTTYPE_InterestPoint = 1,
	HINTTYPE_CoverPoint = 2,
	HINTTYPE_CharacterGoto = 4,
	HINTTYPE_GenericRegion = 8,
	HINTTYPE_CoverRegion = 16,
	HINTTYPE_ContainmentRegion = 32,
	HINTTYPE_AmbushPoint = 64,
	HINTTYPE_FleeToRegion = 128,
	HINTTYPE_PatrolNode = 256,
	HINTTYPE_InfoBound = 512,
	HINTTYPE_Search = 1024,
	HINTTYPE_AttackOpportunity = 2048,
}; // sizeof 0x4

enum EAISenseType
{
	SENSETYPE_INVALID = 0,
	SENSETYPE_Visual = 1,
	SENSETYPE_AudioMinor = 2,
	SENSETYPE_AudioMajor = 4,
	SENSETYPE_Tactile = 8,
	SENSETYPE_All = -1,
}; // sizeof 0x4

enum EAIConditionType {
	AICONDITION_INVALID = -1,
	AICONDITION_Bool = 0,
	AICONDITION_Float = 1,
}; // sizeof 0x4

enum EAIConditionControllerType {
	AICONDITIONCONTROLLER_INVALID = -1,
	AICONDITIONCONTROLLER_Bool = 0,
	AICONDITIONCONTROLLER_Float = 1,
	AICONDITIONCONTROLLER_Var = 2,
}; // sizeof 0x4

enum EAIConditionArgType {
	AICONDITIONARGTYPE_INVALID = 0,
	AICONDITIONARGTYPE_Bool = 1,
	AICONDITIONARGTYPE_Float = 2,
	AICONDITIONARGTYPE_Int = 3,
	AICONDITIONARGTYPE_String = 4,
	AICONDITIONARGTYPE_InstPtr = 5,
}; // sizeof 0x4

enum EAITriggerType {
	AITRIGGER_INVALID = -1,
	AITRIGGER_Standard = 0,
	AITRIGGER_Ghosting = 1,
	AITRIGGER_UpdateVariable = 2,
	AITRIGGER_Command = 3,
	AITRIGGER_Confidence = 4,
	AITRIGGER_HintList = 5,
}; // sizeof 0x4

enum EAIHintDependencyType {
	HINTDEP_None = 0,
	HINTDEP_PlaySequence = 1,
	HINTDEP_Pause = 2,
	HINTDEP_Interact = 3,
}; // sizeof 0x4

enum EAIPathType
{
	PATHTYPE_INVALID = -1,
	PATHTYPE_Standard = 0,
	PATHTYPE_PenalizeUnsafe = 1,
	PATHTYPE_DenyUnsafe = 2,
	PATHTYPE_Straight = 3,
	PATHTYPE_Count = 4,
}; // sizeof 0x4

enum EAICoverFlag {
	COVERFLAG_INVALID = 0,
	COVERFLAG_Left = 1,
	COVERFLAG_Right = 2,
	COVERFLAG_Over = 4,
	COVERFLAG_MoveLeft = 8,
	COVERFLAG_MoveRight = 16,
	COVERFLAG_NoWallhug = 32,
	COVERFLAG_Standing = 64,
	COVERFLAG_AutoDetermineFlags = 128,
	COVERFLAG_ALL = -1,
}; // sizeof 0x4

enum EAIMoveUrgency
{
	MOVEURGENCY_Stopped = 0,
	MOVEURGENCY_None = 1,
	MOVEURGENCY_FastWalk = 2,
	MOVEURGENCY_Jog = 3,
	MOVEURGENCY_Run = 4,
};

enum EAIScriptEvent
{
	SE_ActionStart = 0,
	SE_ActionEnd = 1,
	SE_ActionTick = 2,
	SE_ActionInterrupted = 3,
};

#endif
