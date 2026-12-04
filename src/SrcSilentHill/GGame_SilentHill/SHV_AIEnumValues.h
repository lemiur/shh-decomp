#ifndef SHV_AIENUMVALUES_H
#define SHV_AIENUMVALUES_H

enum EAICharClassSHV
{
	CHARCLASS_Default = 0,
	CHARCLASS_Alex = 1,
	CHARCLASS_Elle = 2,
	CHARCLASS_Sheriff = 3,
	CHARCLASS_Doctor = 4,
	CHARCLASS_Curtis = 5,
	CHARCLASS_Joshua = 6,
	CHARCLASS_Adam = 7,
	CHARCLASS_Mayor = 8,
	CHARCLASS_Judge = 9,
	CHARCLASS_Lillian = 10,
	CHARCLASS_Order = 11,
	CHARCLASS_Feral = 12,
	CHARCLASS_AxeHead = 13,
	CHARCLASS_Lurker = 14,
	CHARCLASS_Swarm = 15,
	CHARCLASS_Smog = 16,
	CHARCLASS_Needler = 17,
	CHARCLASS_Nurse = 18,
	CHARCLASS_Siam = 19,
	CHARCLASS_PyramidHead = 20,
	CHARCLASS_Sepulcher = 21,
	CHARCLASS_Meatsack = 22,
	CHARCLASS_BloodBoss = 23,
	CHARCLASS_Asphyxia = 24,
	CHARCLASS_Amnion = 25,
	CHARCLASS_MAX_SHV = 26,
};

enum EAIActionSHV
{
	ACTIONTYPE__Head = 53,
	ACTIONTYPE_DestroyBreakables = 54,
	ACTIONTYPE_Follow = 55,
	ACTIONTYPE_DodgeStrafe = 56,
	ACTIONTYPE_EvadeBackpedal = 57,
	ACTIONTYPE_GotoEnemyVisiblePosition = 58,
	ACTIONTYPE_RushPosition = 59,
	ACTIONTYPE_GotoRetreatPosition = 60,
	ACTIONTYPE_NeedlerCeilingJump = 61,
	ACTIONTYPE_MAX_SHV = 62,
};

enum EAIWorldStatePropKeySHV
{
	WSK_BreakableDestroyed = 20,
	WSK_AtRetreatPosition = 21,
	WSK_MAX_SHV = 22,
};

enum EAIMovementControllerSHV
{
	MOVEMENTCONTROLLER__Head = 1,
	MOVEMENTCONTROLLER_FormationScript = 2,
	MOVEMENTCONTROLLER_Melee = 3,
	MOVEMENTCONTROLLER_MAX_SHV = 4,
}; // sizeof 0x4

enum EAIMemoryFactKnowledgeSHV
{
	KNOWLEDGE_Breakable = 24,
	KNOWLEDGE_EnvironmentalLight = 25,
	KNOWLEDGE_FlashLight = 26,
	KNOWLEDGE_MAX_SHV = 27,
};

#endif
