// ScriptMoveConditions.h -- the move-condition names of the reaction and attack tables, as their flag values.
#ifndef SCRIPTMOVECONDITIONS_H
#define SCRIPTMOVECONDITIONS_H
#include "VariableOperationNames.h"
#include "../../Slayer/Standard/StdMem_Helper.h"



















































































// Returns the flag for the name of a move condition, as written in the reaction, attack and dodge tables, or 0
// for an unknown name. The names from INAIR on use the same flags as earlier ones, for example INAIR and
// STUN_INSTANT.
inline unsigned int MoveCondition_Get(const char* pName) // FUNCTION: SHH 0x106fd100
{
	if (StrICmp(pName, "CRITICAL") == 0) return 0x1;


	if (StrICmp(pName, "STUN_INSTANT") == 0) return 0x1000;
	if (StrICmp(pName, "DEATH_HEALTH") == 0) return 0x2000;
	if (StrICmp(pName, "LEFTLEG_HURT") == 0) return 0x4000;
	if (StrICmp(pName, "RIGHTLEG_HURT") == 0) return 0x8000;
	if (StrICmp(pName, "INCAPACITATED_CRITICAL") == 0) return 0x10000;
	if (StrICmp(pName, "AMMOL_CRITICAL") == 0) return 0x20000;
	if (StrICmp(pName, "AMMOM_CRITICAL") == 0) return 0x40000;
	if (StrICmp(pName, "AMMOH_CRITICAL") == 0) return 0x80000;
	if (StrICmp(pName, "UNWOUNDED") == 0) return 0x100000;
	if (StrICmp(pName, "PRECISION_MODE") == 0) return 0x200000;
	if (StrICmp(pName, "BLOCK_1HAND") == 0) return 0x400000;
	if (StrICmp(pName, "BLOCK_2HAND") == 0) return 0x800000;
	if (StrICmp(pName, "INCAPACITATED") == 0) return 0x1000000;
	if (StrICmp(pName, "WALLHUG") == 0) return 0x2000000;
	if (StrICmp(pName, "WALLHUGSHORTWALL") == 0) return 0x4000000;
	if (StrICmp(pName, "IMS_REACTION") == 0) return 0x8000000;
	if (StrICmp(pName, "IMS_ISUSING") == 0) return 0x10000000;
	if (StrICmp(pName, "SOLO") == 0) return 0x20000000;


	if (StrICmp(pName, "INAIR") == 0) return 0x1000;
	if (StrICmp(pName, "IS_RUNNING") == 0) return 0x2000;
	if (StrICmp(pName, "BB_ISBIPED") == 0) return 0x4000;
	if (StrICmp(pName, "BB_ISWALLCHARGE") == 0) return 0x8000;
	if (StrICmp(pName, "BB_ISONCEILING") == 0) return 0x10000;
	if (StrICmp(pName, "LEFTLEG_HIT") == 0) return 0x20000;
	if (StrICmp(pName, "RIGHTLEG_HIT") == 0) return 0x40000;
	if (StrICmp(pName, "WOULDKILL") == 0) return 0x80000;
	if (StrICmp(pName, "PLAYSTUNREACT") == 0) return 0x100000;
	if (StrICmp(pName, "ARMORED") == 0) return 0x200000;
	if (StrICmp(pName, "AMN_ISHF") == 0) return 0x400000;
	if (StrICmp(pName, "AMN_NEARDEATH") == 0) return 0x800000;
	if (StrICmp(pName, "BB_LEGSBROKE") == 0) return 0x1000000;
	if (StrICmp(pName, "WOULDSTUN") == 0) return 0x2000000;

	return 0;
}

#endif
