#ifndef AIWORKINGMEMORY_H
#define AIWORKINGMEMORY_H

#include "AIDebug.h"
#include "AIEnumValues.h"
#include "IAIHint.h"
#include "AIWorldState.h"
#include "AIStimulusMgr.h"
#include "StdMathVector.h"
#include "StdDynArray.h"
#include "StdPool.h"
#include "../GScriptCore/Scripting.h"

enum EAIMemoryFactTaskStatus
{
	TASKSTATUS_Unset = 0,
	TASKSTATUS_Set = 1,
	TASKSTATUS_Done = 2,
};

enum EAIMemoryFactType
{
	FACT_INVALID = 0,
	FACT_Character = 1,
	FACT_Damage = 2,
	FACT_Danger = 3,
	FACT_Desire = 4,
	FACT_Disturbance = 5,
	FACT_Hint = 6,
	FACT_Object = 7,
	FACT_Pathinfo = 8,
	FACT_Task = 9,
	FACT_Knowledge = 10,
	FACT_MAX_CORE = 11,
}; // sizeof 0x4

enum EAIMemoryFactDesire
{
	DESIRE_INVALID = 0,
	DESIRE_Cover = 1,
	DESIRE_FallBack = 2,
	DESIRE_Flee = 3,
	DESIRE_Move = 4,
	DESIRE_HoldPosition = 5,
	DESIRE_ObtainBetterWeapon = 6,
	DESIRE_Retreat = 7,
	DESIRE_Search = 8,
	DESIRE_Reload = 9,
	DESIRE_Hide = 10,
	DESIRE_AskForAssistance = 11,
	DESIRE_Dodge = 12,
	DESIRE_MAX_CORE = 13,
}; // sizeof 0x4

enum EAIMemoryFactTask
{
	TASK_INVALID = 0,
	TASK_Advance = 1,
	TASK_Alert = 2,
	TASK_Ambush = 3,
	TASK_Hint = 4,
	TASK_UseHint = 5,
	TASK_Cover = 6,
	TASK_Follow = 7,
	TASK_Goto = 8,
	TASK_Hide = 9,
	TASK_Patrol = 10,
	TASK_LeadCharacter = 11,
	TASK_LeadSearch = 12,
	TASK_PickupWeapon = 13,
	TASK_Search = 14,
	TASK_SuppressionFire = 15,
	TASK_ExchangeWeapon = 16,
	TASK_MAX_CORE = 17,
}; // sizeof 0x4

enum EAIMemoryFactFlag
{
	FLAG_None = 0,
	FLAG_Scripted = 1,
	FLAG_NoAttack = 2,
}; // sizeof 0x4

enum EAIMemoryFactKnowledge
{
	KNOWLEDGE_INVALID = 0,
	KNOWLEDGE_AvoidNode = 1,
	KNOWLEDGE_BlockedPath = 2,
	KNOWLEDGE_BlockedDestination = 3,
	KNOWLEDGE_DamagedAtNode = 4,
	KNOWLEDGE_DoorBlocked = 5,
	KNOWLEDGE_DoorJammed = 6,
	KNOWLEDGE_EnemyKnowsPosition = 7,
	KNOWLEDGE_FirstDangerTime = 8,
	KNOWLEDGE_Limping = 9,
	KNOWLEDGE_NextGrenadeTime = 10,
	KNOWLEDGE_NextRetreatTime = 11,
	KNOWLEDGE_NextSuppressTime = 12,
	KNOWLEDGE_Retreating = 13,
	KNOWLEDGE_Suppressing = 14,
	KNOWLEDGE_StalkPosition = 15,
	KNOWLEDGE_Touch = 16,
	KNOWLEDGE_WaitForBlockedPath = 17,
	KNOWLEDGE_WeaponItem = 18,
	KNOWLEDGE_WeaponBroke = 19,
	KNOWLEDGE_WitnessStimulus = 20,
	KNOWLEDGE_SquadTarget = 21,
	KNOWLEDGE_StalkTarget = 22,
	KNOWLEDGE_SquadMemberDeath = 23,
	KNOWLEDGE_MAX_CORE = 24,
}; // sizeof 0x4

enum EAIAmbushEventType
{
	AMBUSHEVENT_INVALID = -1,
	AMBUSHEVENT_Attack = 0,
	AMBUSHEVENT_MAX_CORE = 1,
}; // sizeof 0x4

struct TAIWMFactData_Stimulus
{
	EAIStimulusType m_eStimulusType; /* +0x000 */
	unsigned int m_stimulusID; /* +0x004 */
	float m_stimulationDecreaseTime; /* +0x008 */
}; // sizeof 0xC

struct TAIWMFactData_Damage
{
	EAIDamageType m_eDamageType; /* +0x000 */
	float m_damageAmount; /* +0x004 */
	TVector m_damageDir; /* +0x010 */
}; // sizeof 0x20

struct TAIWMFact : public TAIObjectBase
{
	enum EAIFactMask
	{
		FACTMASK_INVALID = -1,
		FACTMASK_FactID = 0,
		FACTMASK_FactType = 1,
		FACTMASK_FactFlags = 2,
		FACTMASK_SourceObject = 3,
		FACTMASK_TargetObject = 4,
		FACTMASK_NodeType = 5,
		FACTMASK_HintType = 6,
		FACTMASK_DesireType = 7,
		FACTMASK_TaskType = 8,
		FACTMASK_KnowledgeType = 9,
		FACTMASK_Stimulus = 10,
		FACTMASK_Damage = 11,
		FACTMASK_Index = 12,
		FACTMASK_Position = 13,
		FACTMASK_Direction = 14,
		FACTMASK_Radius = 15,
		FACTMASK_Time = 16,
		FACTMASK_DangerType = 17,
		FACTMASK_AmbushEventType = 18,
		FACTMASK_Count = 19,
	}; // sizeof 0x4
	TAIWMFact();
	virtual ~TAIWMFact();
	void Save();
	void Load();
	void MarkForDeletion();
	bool IsDeleted() { return m_isDeleted; }
	bool MatchesQuery(const TAIWMFact& factQuery);
	float GetConfidence(TAIWMFact::EAIFactMask eFactMask) const;
	void SetConfidence(TAIWMFact::EAIFactMask eFactMask, float confidence);
	void SetFactType(EAIMemoryFactType eFactType, float confidence);
	void SetFactID(unsigned int eFactID, float confidence);
	void SetFactFlags(unsigned int factFlags, float confidence);
	void SetSourceObject(unsigned int hSourceObject, float confidence);
	void SetTargetObject(unsigned int hTargetObject, float confidence);
	void SetHintType(EAIHintType eHintType, float confidence);
	void SetNodeType(EAINodeType eNodeType, float confidence);
	void SetAmbushEventType(EAIAmbushEventType eAmbushType, float confidence);
	void SetDesireType(EAIMemoryFactDesire eDesireType, float confidence);
	void SetTaskType(EAIMemoryFactTask eTaskType, float confidence);
	void SetKnowledgeType(EAIMemoryFactKnowledge eKnowledgeType, float confidence);
	void SetDangerType(EAIDangerType eDangerType, float confidence);
	void SetStimulus(EAIStimulusType eStimulusType, unsigned int stimulusID, float confidence);
	void SetDamage(EAIDamageType eDamageType, float fDamageAmount, const TVector& vDamageDir, float confidence);
	void SetIndex(int index, float confidence);
	void SetPos(const TVector& pos, float confidence);
	void SetDir(const TVector& dir, float confidence);
	void SetRadius(float radius, float confidence);
	void SetTime(double time, float confidence);
	void SetStimulationDecreaseTime(double time);
	float GetStimulationDecreaseTime() const { return m_factStimulus.m_stimulationDecreaseTime; }
	EAIMemoryFactType GetFactType() const;
	unsigned int GetFactID() const;
	unsigned int GetFactFlags() const;
	unsigned int GetSourceObject() const;
	unsigned int GetTargetObject() const;
	EAINodeType GetNodeType() const;
	EAIHintType GetHintType() const;
	EAIMemoryFactDesire GetDesireType() const;
	EAIMemoryFactTask GetTaskType() const;
	EAIMemoryFactKnowledge GetKnowledgeType() const;
	EAIDangerType GetDangerType() const;
	EAIAmbushEventType GetAmbushEventType() const;
	void GetStimulus(EAIStimulusType* pStimulusType, unsigned int* pStimulusID) const;
	void GetDamage(EAIDamageType* pDamageType, float* pDamageAmount, TVector* pDamageDir) const;
	int GetIndex() const;
	const TVector& GetPos() const;
	const TVector& GetDir() const;
	float GetRadius() const;
	double GetTime() const;
	bool IsSet(TAIWMFact::EAIFactMask eFactMask) const { return m_bitsFactMask.IsSet(eFactMask); }
	void SetUpdateTime(double updateTime) { m_updateTime = updateTime; }
	double GetUpdateTime() const { return m_updateTime; }
private:
	EAIMemoryFactType m_eFactType; /* +0x004 */
	unsigned int m_factID; /* +0x008 */
	unsigned int m_factFlags; /* +0x00C */
	unsigned int m_hSourceObject; /* +0x010 */
	unsigned int m_hTargetObject; /* +0x014 */
	EAINodeType m_eNodeType; /* +0x018 */
	EAIHintType m_eHintType; /* +0x01C */
	EAIMemoryFactDesire m_eDesireType; /* +0x020 */
	EAIMemoryFactTask m_eTaskType; /* +0x024 */
	EAIMemoryFactKnowledge m_eKnowledgeType; /* +0x028 */
	EAIDangerType m_eDangerType; /* +0x02C */
	EAIAmbushEventType m_eAmbushEventType; /* +0x030 */
	TAIWMFactData_Stimulus m_factStimulus; /* +0x034 */
	TAIWMFactData_Damage m_factDamage; /* +0x040 */
	int m_index; /* +0x060 */
	TVector m_pos; /* +0x070 */
	TVector m_dir; /* +0x080 */
	float m_radius; /* +0x090 */
	double m_time; /* +0x098 */
	float m_confidences[19]; /* +0x0A0 */
	TBitField<19> m_bitsFactMask; /* +0x0EC */
	double m_updateTime; /* +0x0F0 */
	bool m_isDeleted; /* +0x0F8 */
}; // sizeof 0x100

struct TAI;
struct IAIHint; struct TAIHintFilterSpecifier { bool (*m_pCallback)(TAI*, IAIHint*, void*, float, float&); void* m_pData; };

struct TAIWorkingMemory : public TAIObjectBase
{
	TAIWorkingMemory();
	virtual ~TAIWorkingMemory();
	void Save();
	void Load();
	void ResetWorkingMemory();
	TAIWMFact* CreateWMFact(EAIMemoryFactType eFactType);
	void ClearWMFact(TAIWMFact* pFactRemove);
	void ClearWMFact(const TAIWMFact& factQuery);
	void ClearWMFacts(const TAIWMFact& factQuery);
	void CollectGarbage();
	TAIWMFact* FindWMFact(const TAIWMFact& factQuery);
	int CountMatches(const TAIWMFact& factQuery) const;
	TAIWMFact* FindFactHintMax(TAI* pAI, EAIHintType eHintType, unsigned int hExclude, EAITacticsStrictnessLevel eStrictness, TAIHintFilterSpecifier* pHintFilter);
	TAIWMFact* FindFactHintTask(TAI* pAI, unsigned int hHintSpecifier);
	TAIWMFact* FindFactDisturbanceMax();
	TAIWMFact* FindFactCharacterMax(TAI* pAI, bool bEnemiesOnly, bool bFriendliesOnly);
	TAIWMFact* FindFactCharacterNearest(TAI* pAI, const TVector& vPos, bool bEnemiesOnly, bool bFriendliesOnly);
	TAIWMFact* FindFactCharacterEnemy(TAI* pAI);
	void FindWMFacts(const TAIWMFact& factQuery, TArray<TAIWMFact*>& dList);
	const TArray<unsigned int>& GetCachedEnemies(TAI* pAI);
	const TArray<unsigned int>& GetCachedFriendlies(TAI* pAI);
	void DirtyCachedCharacters();
	const TArray<TAIWMFact*>& GetFactList() const { return *m_pdWMFacts; }
	void CollectFactsUnupdated(EAIMemoryFactType eFactType, TArray<TAIWMFact*>* pOutFactList, double fComparisonTime);
protected:
	void EventFactCreated(TAIWMFact* pFact);
	void EventFactDeleted(TAIWMFact* pFact);
	void UpdateCachedCharacters(TAI* pAI);
	const TArray<TAIWMFact*>* m_pdWMFacts; /* +0x004 */
	TArray<TAIWMFact*> m_dWMFacts; /* +0x008 */
	unsigned int m_nextUnusedFactID; /* +0x028 */
	bool m_bGarbageExists; /* +0x02C */
	bool m_bCharFactsDirty; /* +0x02D */
	TArray<unsigned int> m_dCachedEnemies; /* +0x030 */
	TArray<unsigned int> m_dCachedFriendlies; /* +0x050 */
	TSimplePool<TAIWMFact> m_factPool; /* +0x070 */
}; // sizeof 0x90

#endif
