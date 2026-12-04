#include "SHV_AIEnumStringsSHV.h"

// GLOBAL: SHH 0x118faec8
const char* s_shvStimTypeNames[] = { "MeleeImpactSound", 0 };

// GLOBAL: SHH 0x118faed0
const char* s_shvGoalNames[] = { "DestroyBreakable", "Follow", "DodgeGunfire", 0 };

// GLOBAL: SHH 0x118faee0
const char* s_shvActionNames[] =
{
	"DestroyBreakables", "Follow", "DodgeStrafe", "EvadeBackpedal",
	"GotoEnemyVisiblePosition", "RushPosition", "GotoRetreatPosition", "NeedlerCeilingJump", 0
};

// GLOBAL: SHH 0x118faf04
const char* s_shvSensorNames[] =
{
	"Breakables", "PartnerPosition", "NurseHearDisturbance", "NurseSeeCharacter",
	"ApproachingCharacter", "EnemyVisiblePosition", "SafeFirePosition", "Lights",
	"NeedlerFleshSack", "PartnerIsInCombat", "NeedlerRetreatPosition", 0
};

// GLOBAL: SHH 0x118faf34
const char* s_shvMovementControllerNames[] = { "FormationScript", "Melee", 0 };
