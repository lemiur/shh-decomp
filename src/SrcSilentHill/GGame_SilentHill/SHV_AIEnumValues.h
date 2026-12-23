// The Xbox 360 build's line tables show the AI_Allocate functions expanding this file inside their switches, one line
// per type, in enum order. The macro names are ours.
#if defined(AI_ALLOC_ACTION)
	AI_ALLOC_ACTION(DestroyBreakables)
	AI_ALLOC_ACTION(Follow)
	AI_ALLOC_ACTION(DodgeStrafe)
	AI_ALLOC_ACTION(EvadeBackpedal)
	AI_ALLOC_ACTION(GotoEnemyVisiblePosition)
	AI_ALLOC_ACTION(RushPosition)
	AI_ALLOC_ACTION(GotoRetreatPosition)
	AI_ALLOC_ACTION(NeedlerCeilingJump)
#elif defined(AI_ALLOC_GOAL)
	AI_ALLOC_GOAL(DestroyBreakable)
	AI_ALLOC_GOAL(Follow)
	AI_ALLOC_GOAL(DodgeGunfire)
#elif defined(AI_ALLOC_SENSOR)
	AI_ALLOC_SENSOR(Breakables)
	AI_ALLOC_SENSOR(PartnerPosition)
	AI_ALLOC_SENSOR(NurseHearDisturbance)
	AI_ALLOC_SENSOR(NurseSeeCharacter)
	AI_ALLOC_SENSOR(ApproachingCharacter)
	AI_ALLOC_SENSOR(EnemyVisiblePosition)
	AI_ALLOC_SENSOR(SafeFirePosition)
	AI_ALLOC_SENSOR(Lights)
	AI_ALLOC_SENSOR(NeedlerFleshSack)
	AI_ALLOC_SENSOR(PartnerIsInCombat)
	AI_ALLOC_SENSOR(NeedlerRetreatPosition)
#elif !defined(SHV_AIENUMVALUES_H)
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

enum EAIGoalTypeSHV
{
	GOALTYPE__Head = 23,
	GOALTYPE_DestroyBreakable = 24,
	GOALTYPE_Follow = 25,
	GOALTYPE_DodgeGunfire = 26,
	GOALTYPE_MAX_SHV = 27,
};

enum EAISensorTypeSHV
{
	SENSORTYPE__Head = 17,
	SENSORTYPE_Breakables = 18,
	SENSORTYPE_PartnerPosition = 19,
	SENSORTYPE_NurseHearDisturbance = 20,
	SENSORTYPE_NurseSeeCharacter = 21,
	SENSORTYPE_ApproachingCharacter = 22,
	SENSORTYPE_EnemyVisiblePosition = 23,
	SENSORTYPE_SafeFirePosition = 24,
	SENSORTYPE_Lights = 25,
	SENSORTYPE_NeedlerFleshSack = 26,
	SENSORTYPE_PartnerIsInCombat = 27,
	SENSORTYPE_NeedlerRetreatPosition = 28,
	SENSORTYPE_MAX_SHV = 29,
};

enum EAIStimTypeSHV
{
	STIMTYPE_MeleeImpactSound = 8192,
};

#endif
