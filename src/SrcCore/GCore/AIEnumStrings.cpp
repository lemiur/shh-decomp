#include <exception>
#include "AIEnumStrings.h"
#include "AIEnumValues.h"


// How many hint types, stimulus types and cover flags the core engine defines. The names below must match these
// counts.
enum
{
    HINTTYPEBASE_MAX_CORE = 12,
    STIMTYPE_COUNT_CORE = 13,
    COVERFLAGBASE_MAX_CORE = 8,
};

#define _AI_NAME_ARRAY_LENGTH(names) (sizeof(names) / sizeof((names)[0]) - 1)

// GLOBAL: SHH 0x118e5d68
// GLOBAL: SHH 0x118e5bf4
const char* s_stateStatusNames[] =
{
	"Ready",
	"NotReady",
	"Complete",
	"Failed",
	0,
};

// GLOBAL: SHH 0x118e5c08
const char* s_worldStatePropertyKeyNames[] =
{
	"AtNode",
	"AtNodeType",
	"UsingNode",
	"AtTargetPos",
	"DisturbanceExists",
	"Idling",
	"ReactedToWorldStateEvent",
	"SurveyedArea",
	"TargetIsAimingAtMe",
	"TargetIsLookingAtMe",
	"TargetIsDead",
	"TargetIsSuppressed",
	"WeaponArmed",
	"WeaponLoaded",
	"TargetFound",
	"AtObjectPos",
	"ObjectUsed",
	"ObjectDestroyed",
	"CoverStatus",
	"AmbushedEnemy",
	0,
};

// GLOBAL: SHH 0x118e5c5c
const char* s_ambushEventNames[] =
{
	"Attack",
	0,
};

// GLOBAL: SHH 0x118e5c64
const char* s_stanceNames[] =
{
	"Like",
	"Neutral",
	"Hate",
	0,
};

// GLOBAL: SHH 0x118e5c74
const char* s_seqStatusNames[] =
{
	"Unset",
	"Set",
	0,
};

// GLOBAL: SHH 0x118e5c80
const char* s_pathTypeNames[] =
{
	"Standard",
	"PenalizeUnsafe",
	"DenyUnsafe",
	"Straight",
	0,
};

// GLOBAL: SHH 0x118e5c94
const char* s_hintTypeNames[] =
{
	"InterestPoint",
	"CoverPoint",
	"CharacterGoto",
	"GenericRegion",
	"CoverRegion",
	"ContainmentRegion",
	"AmbushPoint",
	"FleeToRegion",
	"PatrolNode",
	"InfoBound",
	"Search",
	"AttackOpportunity",
	0,
};

// GLOBAL: SHH 0x118e5cc8
const char* s_coverFlagNames[] =
{
	"Left",
	"Right",
	"Over",
	"MoveLeft",
	"MoveRight",
	"NoWallhug",
	"Standing",
	"AutoDetermineFlags",
	0,
};

// GLOBAL: SHH 0x118e5cec
const char* s_coverFlagDescriptions[] =
{
	"Peek/Pop out left",
	"Peek/Pop out right",
	"Peek/Pop over",
	"Move left while covered (cover regions only)",
	"Move right while covered (cover regions only)",
	"Characters should not engage wallhug at this cover hint",
	"This is high cover.  Characters should stand while at this hint",
	"Determine cover flag settings automatically during initialization.  All other flags will be ignored.  This should ONLY be used for simple cover, such as behind boxes or on wall edges.",
	0,
};

// GLOBAL: SHH 0x118e5d10
const char* s_attackQuadrantNames[] =
{
	"Front",
	"Front_Right",
	"Front_Left",
	"Left_Forward",
	"Right_Forward",
	"Left",
	"Right",
	"Left_Backward",
	"Right_Backward",
	"Back_Left",
	"Back_Right",
	"Back",
	0,
};

// GLOBAL: SHH 0x118e5d44
const char* s_awarenessNames[] =
{
	"None",
	"Relaxed",
	"Suspicious",
	"Alert",
	0,
};

// GLOBAL: SHH 0x118e5d58
const char* s_activityTypeNames[] =
{
	"CoverNow",
	"Brawl",
	"OrderlySearch",
	0,
};

const char* s_actionTypeNames[] =
{
	"Idle",
	"Attack",
	"ArmWeapon",
	"RushEnemy",
	"AttackMelee",
	"AttackMeleeWait",
	"GotoHint",
	"UseHint",
	"StalkEnemy",
	"LoadWeapon",
	"CoverIn",
	"CoverOut",
	"CoverInSuppressed",
	"FindSquadTarget",
	"Search",
	"SearchFromCover",
	"UseCoverPoint",
	"UseInterestPoint",
	"UseCharacterGoto",
	"UseCoverRegion",
	"UseAmbushPoint",
	"UseContainmentRegion",
	"UsePatrolNode",
	"UseFleeToRegion",
	"GotoCoverPoint",
	"GotoInterestPoint",
	"GotoCharacterGoto",
	"GotoCoverRegion",
	"GotoAmbushPoint",
	"GotoContainmentRegion",
	"GotoPatrolNode",
	"GotoFleeToRegion",
	"LoadWeaponCovered",
	"AttackExposed",
	"AttackFromCover",
	"MoveInCoverRegion",
	"MoveInCoverRegionRight",
	"MoveInCoverRegionLeft",
	"PeekFromHint",
	"PeekFromHintCoverPoint",
	"PeekFromHintAmbushPoint",
	"LookAtDisturbance",
	"GotoDisturbance",
	"GotoObject",
	"UseObject",
	"PickupWeapon",
	"ApproachEnemy",
	"ObeyMoveOrder",
	"AttackObject",
	"FaceTarget",
	"TargetSquadEnemy",
	"TargetCharacter",
	"TargetDisturbance",
	"TargetScripted",
	0,
};

// GLOBAL: SHH 0x118e5e44
const char* s_stateNames[] =
{
	"Goto",
	"Sequence",
	"UseHint",
	"Stalk",
	0,
};

// GLOBAL: SHH 0x118e5e58
const char* s_goalTypeNames[] =
{
	"Idle",
	"KillEnemy",
	"SatisfyInterest",
	"UseHint",
	"UseHintCoverPoint",
	"UseHintCoverRegion",
	"UseHintCharacterGoto",
	"UseHintInterestPoint",
	"UseHintAmbushPoint",
	"UseHintContainmentRegion",
	"EscapeDanger",
	"SearchForLostTarget",
	"Reload",
	"SuppressWhileExposed",
	"Investigate",
	"ReacquireTarget",
	"Ambush",
	"ReactToWeaponDrawn",
	"Flee",
	"Patrol",
	"AcquireWeapon",
	"Cover",
	"ObeyMoveOrder",
	"AttackOpportunity",
	0,
};

// GLOBAL: SHH 0x118e5ebc
const char* s_senseTypesNames[] =
{
	"Visual",
	"AudioMinor",
	"AudioMajor",
	"Tactile",
	0,
};

// GLOBAL: SHH 0x118e5ed0
const char* s_sensorTypeNames[] =
{
	"Damage",
	"LostTarget",
	"SeeCharacter",
	"InterestPoint",
	"MeleeTargetStatus",
	"CoverPoint",
	"Suppressed",
	"CoverRegion",
	"FleeToRegion",
	"TargetInContainmentRegion",
	"TargetWeaponDrawn",
	"TargetIsAimingAtMe",
	"HearCharacter",
	"HearDisturbance",
	"NearbyWeapons",
	"InfoBounds",
	"SquadAggression",
	"AttackOpportunities",
	0,
};

// GLOBAL: SHH 0x118e5f1c
const char* s_stimulusTypesNames[] =
{
	"CharacterVisible",
	"WeaponFireSound",
	"FootstepSoundWalk",
	"FootstepSoundRun",
	"DisturbanceSound",
	"DisturbanceVisible",
	"ProjectileVisible",
	"DamageBullet",
	"DamageExplode",
	"DamageMelee",
	"WeaponItem",
	"ObjectImpactSound",
	"AlarmSound",
	0,
};

// GLOBAL: SHH 0x118e5f54
const char* s_navStatusNames[] =
{
	"Unset",
	"Set",
	"Failed",
	"Complete",
	0,
};

// GLOBAL: SHH 0x118e5f68
const char* s_navModeNames[] =
{
	"None",
	"Direct",
	"Path",
	0,
};

// GLOBAL: SHH 0x118e5f78
const char* s_pathResultNames[] =
{
	"PathFound",
	"PathNotFound",
	0,
};

// GLOBAL: SHH 0x118e5f84
const char* s_movementControllerNames[] =
{
	"AvoidCharacters",
	"IMSInteract",
	0,
};

// GLOBAL: SHH 0x11a9d438
const char* s_charClassNames[] =
{
	0,
};


















#include "AIBrain.h"
#include "AIStateBase.h"
#include "AIPathKnowledgeMgr.h"
#include "StdAssert.h"

// Asserts for most of the AI enumerations that their size matches the length of their array of names.
void _AI_DEBUG_ValidateSizes() // FUNCTION: SHH 0x105e4e40
{
	ASSERTMSG(ACTIONTYPE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_actionTypeNames), "Actions enumeration and actions name array are out of sync!");
	ASSERTMSG(GOALTYPE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_goalTypeNames), "Goals enumeration and goal name array are out of sync!");
	ASSERTMSG(AWARE_Count == _AI_NAME_ARRAY_LENGTH(s_awarenessNames), "Awareness enumeration and awareness name array are out of sync!");
	ASSERTMSG(SENSORTYPE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_sensorTypeNames), "Sensors enumeration and sensor name array are out of sync!");
	ASSERTMSG(STATESTATUS_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_stateStatusNames), "State status enumeration and state status name array are out of sync!");
	ASSERTMSG(STATE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_stateNames), "State enumeration and state name array are out of sync!");
	ASSERTMSG(HINTTYPEBASE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_hintTypeNames), "Hint type enumeration and hint type name array are out of sync!");
	ASSERTMSG(STIMTYPE_COUNT_CORE == _AI_NAME_ARRAY_LENGTH(s_stimulusTypesNames), "Stimulus type enumeration and stimulus type name array are out of sync!");
	ASSERTMSG(NAV_Count == _AI_NAME_ARRAY_LENGTH(s_navStatusNames), "NavStatus enumeration and NavStatus name array are out of sync!");
	ASSERTMSG(NAVMODE_Count == _AI_NAME_ARRAY_LENGTH(s_navModeNames), "NavMode enumeration and NavMode name array are out of sync!");
	ASSERTMSG(PATHTYPE_Count == _AI_NAME_ARRAY_LENGTH(s_pathTypeNames), "Path type enumeration and path type name array are out of sync!");
	ASSERTMSG(PATHRESULT_Count == _AI_NAME_ARRAY_LENGTH(s_pathResultNames), "Path result enumeration and path result name array are out of sync!");
	ASSERTMSG(STANCE_COUNT == _AI_NAME_ARRAY_LENGTH(s_stanceNames), "Stance enumeration and stance name array are out of sync!");
	ASSERTMSG(CHARCLASS_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_charClassNames), "Character class enumeration and character class array are out of sync!");
	ASSERTMSG(COVERFLAGBASE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_coverFlagNames), "Cover flag names enumeration and cover flag names array are out of sync!");
	ASSERTMSG(COVERFLAGBASE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_coverFlagDescriptions), "Cover flag names enumeration and cover flag descriptions array are out of sync!");
	ASSERTMSG(ACTIVITYTYPE_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_activityTypeNames), "Activity type enumeration and activity type array are out of sync!");
	ASSERTMSG(QUADRANT_Count == _AI_NAME_ARRAY_LENGTH(s_attackQuadrantNames), "Attack quadrant enumeration and attack quadrant array are out of sync!");
	ASSERTMSG(MOVEMENTCONTROLLER_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_movementControllerNames), "Movement controller enumeration and array are out of sync!");
}

#undef _AI_NAME_ARRAY_LENGTH
