#ifndef AI_H
#define AI_H

#include "StdMathPlane.h"
#include "StdIDString.hpp"
#include "StdString.h"
#include "StdDynArray.h"
#include "../AIEnumValues.h"
#include "../AIWorkingMemory.h"
#include "../AIBrain.h"
#include "../AITools.h"
#include "GameCharState.h"

struct ICharacter;
struct TScriptDef;
struct IAIHint;
struct TAISquad;
struct TAINavigationMgr_NavMesh;
struct TAIEvents;
struct TAIDialogMgr;
struct TAIPathKnowledgeMgr;
struct TAIWeaponMgr;
struct TAIAttackMgr;
struct TAITarget;
struct TAIMovement;
struct TAIAttributes;
struct TAIWorkingMemory;
struct TAIBrain;
struct TAISensorMgr;
struct TAIGoalMgr;
struct TAIWorldState;
struct TAIPlan;
struct TAIStimulusRecord;
struct TAIStateBase;
struct TVector;
struct IEntity;
struct IPatrolPath;
namespace scripting { struct TSequence; struct TScriptCharacter; }
struct TAttackInfo;
struct IObject;
struct TDodgeEntry;
struct TEventParams_TakeDamage;
template <int N0> struct TBitField;

struct TAI
{
	friend struct TAIAttackMgr; friend struct scripting::TScriptCharacter; friend struct TConsoleDebugDisplayAIInfo;

	void TickGoap(float fElapsed);
	void UpdateNavMeshPoly();
	void InitInLevel();
	void OnMapUnload();
	virtual void CreateObjects();
	virtual void DestroyObjects();
	virtual bool InitObjects();
	virtual void InitData();
	void CleanupLevelData();
	void UpdateConfidence(float fElapsed);
	void UpdateOrientationPlane();
	virtual void PostInitValidate(ICharacter* pCharacter);
	void DetermineOptimizationDelayFactor();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	static void Script_Setup();
	bool HintUsageInProgress();
	void ClearControls();
	IAIHint* GetCurrentHint(bool bMustBeUsing);
	TAISquad* GetCurrentSquad();
	TAINavigationMgr_NavMesh* GetNavigation() const { return m_pNavigationMgr; }

	TAIDialogMgr* GetDialogMgr() const { return m_pDialogMgr; }
	TAIPathKnowledgeMgr* GetPathKnowledgeMgr() const { return m_pPathKnowledgeMgr; }
	TAIWeaponMgr* GetWeaponMgr() const { return m_pWeaponMgr; }
	TAIAttackMgr* GetAttackMgr() const { return m_pAttackMgr; }
	TAITarget* GetTarget() const { return m_pTarget; }
	TAIMovement* GetMovement() const { return m_pMovement; }
	TAIAttributes* GetAttributes() const { return m_pAttributes; }
	TAIWorkingMemory* GetWorkingMemory() const { return m_pWorkingMemory; }
	TAIBrain* GetBrain() const { return m_pBrain; }
	TAISensorMgr* GetSensorMgr() const { return m_pSensorMgr; }
	TAIGoalMgr* GetGoalMgr() const { return m_pGoalMgr; }
	TAIWorldState* GetWorldState() const { return m_pWorldState; }
	TAIPlan* GetPlan() const { return m_pBrain->Get_CurrentPlan(); }
	void SetSenseFlags(unsigned int flags) { m_nSenseFlags = flags; }
	unsigned int GetSenseFlags() const { return m_nSenseFlags; }
	const TPlane& GetOrientationPlane() const { return m_orientationPlane; }
	void SetPlan(TAIPlan* pPlan);
	unsigned int GetHOBJECT() { return TAITools::GetAIObjectID(this); }
	float GetSenseUpdateRate() { return m_fSenseUpdateRate; }
	float GetNextSenseUpdate() { return m_fNextSenseUpdate; }
	void SetNextSenseUpdate(float fTime) { m_fNextSenseUpdate = fTime; }
	ICharacter* GetCurrentEnemy();
	ICharacter* GetLastEnemy();
	void UpdateSensingMembers();
	bool IsSensing();
	bool GetDoneProcessingStimuli();
	void SetDoneProcessingStimuli(bool bDone);
	void ClearProcessedStimuli();
	bool ProcessStimulus(TAIStimulusRecord* pRecord);
	bool CanUseCover();
	void UpdateStalkTarget(unsigned int hTarget);
	int GetRayCastCount();
	void ClearRayCastCount();
	void IncrementRayCastCount();
	bool HandleSenseRecord(TAIStimulusRecord* pStimRecord, unsigned int nCycle);
	void HandleSenses(unsigned int nCycle);
	void ClearState(EAIState eState);
	void SetState(EAIState eState);
	void LayerState(EAIState eState);
	TAIStateBase* GetActiveState(EAIState eState) const;
	bool FindState(EAIState eState) const;
	bool NameState(EAIState eState, TIDString);
	TIDString GetStateName(EAIState eState);
	TAIStateBase* AllocateState(EAIState eState);
	void DestroyState(TAIStateBase* pState);
	void FlushStates();
	const TVector& GetPosition();
	const TVector& GetSensingPosition();
	virtual float GetSightRange() const;
	virtual float GetHearingRange() const;
	virtual void ProcOrder_UseHint(EAIHintType eHintType, EAIMemoryFactTask eTaskType, bool bForceSquadTarget, EAIMemoryFactFlag eTaskFlags, unsigned int nHintSpecifier);
	virtual void ProcOrder_GotoEntity(IEntity* pEntity, EAINodeType eNodeType, bool bScripted);
	virtual void ProcOrder_Patrol(IPatrolPath* pPatrolPath, bool bScripted);
	virtual void ProcOrder_ClearTasks();
	void GetTargetProspects(unsigned int nGCharType, TArray<unsigned int>& dList);
	bool m_bHandledDeath; /* +0x010 */
	TArray<TVector> m_debugLines; /* +0x014 */
protected:
	TPlane m_orientationPlane; /* +0x040 */
	TAIAttributes* m_pAttributes; /* +0x050 */
	TAIEvents* m_pEvents; /* +0x054 */
	TAIDialogMgr* m_pDialogMgr; /* +0x058 */
	TAIPathKnowledgeMgr* m_pPathKnowledgeMgr; /* +0x05C */
	TAIWeaponMgr* m_pWeaponMgr; /* +0x060 */
	TAIAttackMgr* m_pAttackMgr; /* +0x064 */
	TAITarget* m_pTarget; /* +0x068 */
	TAIMovement* m_pMovement; /* +0x06C */
	TAIWorkingMemory* m_pWorkingMemory; /* +0x070 */
	TAIBrain* m_pBrain; /* +0x074 */
	TAISensorMgr* m_pSensorMgr; /* +0x078 */
	TAIWorldState* m_pWorldState; /* +0x07C */
	TAIGoalMgr* m_pGoalMgr; /* +0x080 */
	TAINavigationMgr_NavMesh* m_pNavigationMgr; /* +0x084 */
	TArray<TIDString> m_dStateNames; /* +0x088 */
	TArray<TAIStateBase*> m_dActiveStates; /* +0x0A8 */
	TArray<TAIStateBase*> m_dInactiveStates; /* +0x0C8 */
	unsigned int m_nSenseFlags; /* +0x0E8 */
	float m_fSenseUpdateRate; /* +0x0EC */
	float m_fNextSenseUpdate; /* +0x0F0 */
	bool m_bRegistered; /* +0x0F4 */
	bool m_bExecutingGoto; /* +0x0F5 */
public:
	static TVector m_vTestFrom;
	static TVector m_vTestTo;
	TAI();
	~TAI();
	virtual void Tick(float deltaTime);
	virtual bool Initialize(ICharacter* pCharacter);
	bool Enabled() const { return !m_bDisabled; }
	void Enable(bool bEnabled);
	unsigned int GetCollisionFlags(bool bIncludeObjects) const;
	ICharacter* GetCharacter() const { return m_pCharacter; }
	TAIEvents* GetEvents() const { ASSERT(m_pEvents); return m_pEvents; }
	ICharacter* m_pCharacter; /* +0x0F8 */
	bool IsWalkable(const TVector& target, const TVector* pOptionalSource, bool bWalkTo, float clampMax);
protected:
	float m_elapsed; /* +0x0FC */
	bool m_bDisabled; /* +0x100 */
	const scripting::TSequence* m_pLastSequence; /* +0x104 */
public:
	bool Blocking() const;
	bool IsOverriddenSequence(const char* sequence, float* chance);
protected:
	bool GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info);
	bool IsEnemyDown() const;
public:
	struct SequenceWithChance
	{
		TString sequence; /* +0x000 */
		float chance; /* +0x004 */
	}; // sizeof 0x8
protected:
	TArray<TAI::SequenceWithChance> overrideSequences; /* +0x108 */
public:
	virtual bool Targets(const ICharacter* pTarget, bool bIgnoreState) const;
	bool ExecutingGoto(IObject* pGotoPt) const;
	bool OfferCounter(ICharacter* pFromCharacter, const char* key, bool bActivate, int coolDownTicks, float chanceToCounterOverride);
protected:
	void UpdateCounterStatus(float deltaTime);
	void ClearCounterStatus();
	TArray<TAICounterRule> m_dCounterRule; /* +0x128 */
	int m_counterCharacterID; /* +0x148 */
	TString m_counterKey; /* +0x14C */
	scripting::TSequence* m_pCounterSequence; /* +0x150 */
	TArray<int> m_dCounterRuleIndex; /* +0x154 */
	int m_coolDownTicks; /* +0x174 */
	bool m_bPlanningCounter; /* +0x178 */
	bool m_bCurrentlyCountering; /* +0x179 */
public:
	bool OfferDodge(ICharacter* pFromCharacter, const char* key, bool bActivate, int index);
	void AcceptCurrentDodge();
	bool IsCurrentDodge() { return m_pCurrentDodge != 0; } bool IsDodgeActive() const { return m_pCurrentDodge != 0 && m_dDefensePending > -1; }
	void ClearDodgeStatus();
protected:
	void GenerateDodgeList(TArray<TDodgeEntry*>& dEntries, const TIDString& key);
	bool ValidateDodgeEntry(TDodgeEntry* pEntry);
	void TickDodgeScripts();
	void AttemptAIDodge(int index);
	int m_dodgeCharacterID; /* +0x17C */
	TIDString m_dodgeKey; /* +0x180 */
	scripting::TSequence* m_pEnemySrcSequence; /* +0x18C */
	TArray<TDodgeEntry*> m_dEntries; /* +0x190 */
	int m_dDefensePending; /* +0x1B0 */
	TDodgeEntry* m_pCurrentDodge; /* +0x1B4 */
public:
	void ModifyAccuracy(float& accuracy);
	float ControlX() const { return m_controlX; }
	float ControlZ() const { return m_controlZ; }
	float RightStickX() const { return m_controlSecX; }
	float RightStickZ() const { return m_controlSecZ; }
	bool IsButton(int button) const;
	void PressButton(int button);
	void PressMovement(float x, float z, float speed);
	void PressMovement(const TVector& v, float speed);
	void PressMovementSecondary(float x, float z, float speed);
	void PressMovementSecondary(const TVector& v, float speed);
	void PressStickSecondary(float x, float z);
	void PressStick(float x, float z);
protected:
	float m_controlSecX; /* +0x1B8 */
	float m_controlSecZ; /* +0x1BC */
	float m_controlX; /* +0x1C0 */
	float m_controlZ; /* +0x1C4 */
	// PC: 93 (0x5d in TAI::ClearControls; places m_pSpecialLaunchTarget at +0x228, sizeof 0x230); X360: 77.
	bool m_buttonState[93]; /* +0x1C8 */
public:
	void Event_UnGhost();
	void Event_Delete();
	void Event_Teleport();
	void Event_TakeDamage(TEventParams_TakeDamage& params);
	void InformEnteringSequence(const scripting::TSequence* pSequence);
protected:
	void DebugGetInfo(TArray<TString>& dList);
public:
	ICharacter* Enemy() const;
	ICharacter* LastEnemy() const;
	bool IsMoveSafe(const TVector& target, bool bCheckGround, float radiusOfCheck) const;
protected:
	bool IsEnemySequenceCat(const TBitField<96>& seq) const;
	bool IsEnemySequenceCat(unsigned int seq) const;
	bool IsEnemySequenceCat(unsigned int seq, unsigned int seq2) const;
	bool IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3) const;
	bool IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4) const;
public:
	void SetLaunchTarget(IObject* pTarget) { m_pSpecialLaunchTarget = pTarget; }
	IObject* GetLaunchTarget() { return m_pSpecialLaunchTarget; }
protected:
	IObject* m_pSpecialLaunchTarget; /* +0x218 */
}; // sizeof 0x220

#endif
