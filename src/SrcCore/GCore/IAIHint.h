#ifndef IAIHINT_H
#define IAIHINT_H

#include "IEntity.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "TProperty.h"
#include "AIEnumValues.h"
#include "AIConditions.h"
#include "ITriggerSequence.h"

struct TScriptDef;
struct TAIHintDependencyInfo {
	// vfptr /* +0x000 */, 2-slot vtable
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, iaihint.h:54
	virtual void UpdateProperties(); // vtbl slot 1, iaihint.h:55
}; // sizeof 0x4

struct IInteractiveMesh;
struct IMesh;

struct TAIHintDependency : public TControllerInterface<enum EAIHintDependencyType,TAIHintDependencyInfo> /* +0x4 */ {
	// vfptr /* +0x000 */, 3-slot vtable
	TAIHintDependency(); // iaihint.cpp:1175
	virtual ~TAIHintDependency(); // vtbl slot 0, iaihint.cpp:1180
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 1, iaihint.cpp:1185
	virtual void UpdateProperties(); // vtbl slot 2, iaihint.cpp:1232
	void SetTrait(EAIHintDependencyType eTrait); // iaihint.cpp:1215
	TArray<TAIConditionProps> m_dConditions; /* +0x00C */
	static void SerializeControllers(TScriptDef* pScriptDef); // iaihint.cpp:1198
	struct TAIHintDependencyInfo_PlaySequence : public TAIHintDependencyInfo /* +0x0 */, public TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_PlaySequence> /* +0x4 */ {
		TAIHintDependencyInfo_PlaySequence(); // iaihint.h:92
		TSequenceController m_seqController; /* +0x004 */
		unsigned int m_ePlayMode; /* +0x018 */
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, iaihint.cpp:1242
		virtual void UpdateProperties(); // override, iaihint.cpp:1270
	}; // sizeof 0x1C
	struct TAIHintDependencyInfo_Pause : public TAIHintDependencyInfo /* +0x0 */, public TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Pause> /* +0x4 */ {
		TAIHintDependencyInfo_Pause(); // iaihint.h:106
		float m_fPauseTimeMin; /* +0x004 */
		float m_fPauseTimeMax; /* +0x008 */
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, iaihint.cpp:1248
	}; // sizeof 0xC
	struct TAIHintDependencyInfo_Interact : public TAIHintDependencyInfo /* +0x0 */, public TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Interact> /* +0x4 */ {
		TAIHintDependencyInfo_Interact(); // iaihint.h:118
		IInstancePtr<IInteractiveMesh> m_pInteractiveMesh; /* +0x004 */
		IInstancePtr<IInteractiveMesh> m_pPreviousMesh; /* +0x008 */
		float m_fShiftOnZAfterIMSUse; /* +0x00C */
		TIDString m_successState; /* +0x010 */
		TIDString m_failureState; /* +0x01C */
		bool m_bCancelTaskOnFailure; /* +0x028 */
		bool m_bForceAlignToHint; /* +0x029 */
		TArray<TIDString> m_dStates; /* +0x02C */
		virtual void UpdateProperties(); // override, iaihint.cpp:1276
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, iaihint.cpp:1254
		void UpdateStates(); // iaihint.cpp:1294
	}; // sizeof 0x4C
}; // sizeof 0x2C

struct TAIHintDependency;
struct TAI;
struct TGTickParams;
struct TVector;
struct THintUsageRequest;
struct THintUsageResponse;
struct TArchive;
struct ICharacter;

enum EAITacticsStrictnessLevel {
	TACTICS_None = 0,
	TACTICS_Standard = 1,
	TACTICS_Strict = 2,
};

struct TDriveVariables
{
	float m_fAlphaDelta;
	float m_fBetaDelta;
	float m_fGammaDelta;
	float m_fAlphaChangeRate;
	float m_fBetaChangeRate;
	float m_fGammaChangeRate;
	float m_fAlphaMinimum;
	float m_fBetaMinimum;
	float m_fGammaMinimum;
	float m_fAlphaMaximum;
	float m_fBetaMaximum;
	float m_fGammaMaximum;
	float m_fAlphaInstant;
	float m_fBetaInstant;
	float m_fGammaInstant;

	TDriveVariables();
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool VariableConditionsMet(TAI* pAI);
	void UpdateVariables_Complete(TAI* pAI);
	void UpdateVariables_Tick(TAI* pAI, float fElapsed);
	bool SatisfiesVariables(TAI* pAI);
	bool DisatisfiesVariables(TAI* pAI);
	bool ShouldTick();
};

struct IAIHint : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IAIHint, IEntity, true) // iaihint.h:212
	IAIHint(); // iaihint.cpp:85
	virtual ~IAIHint(); // override, iaihint.cpp:89
	virtual bool Init(); // override, iaihint.cpp:103
	virtual void InitInLevel(); // override, iaihint.cpp:153
	virtual bool ClaimHint(TAI* pAI); // vtbl slot 130, iaihint.cpp:475
	virtual void UnclaimHint(TAI* pAI); // vtbl slot 131, iaihint.cpp:494
	virtual bool IsClaimedBy(TAI* pAI); // vtbl slot 132, iaihint.cpp:461
	virtual void HandleArrival(TAI* pAI); // vtbl slot 133, iaihint.cpp:367
	virtual void HandleDeparture(TAI* pAI); // vtbl slot 134, iaihint.cpp:514
	virtual void HandleUseBegin(TAI* pAI); // vtbl slot 135, iaihint.cpp:395
	virtual void HandleUseComplete(TAI* pAI); // vtbl slot 136, iaihint.cpp:400
	virtual bool CanHintMove(); // vtbl slot 137, iaihint.h:229
	virtual void Tick(const TGTickParams& params); // override, iaihint.cpp:128
	virtual void RenderDebug(); // vtbl slot 138, iaihint.cpp:925
	virtual const TVector& GetHintUsePosition(TAI* pAI); // vtbl slot 139, iaihint.cpp:448
	virtual IAIHint* SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically); // vtbl slot 140, iaihint.h:239
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness); // vtbl slot 141, iaihint.cpp:241
	virtual bool GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response); // vtbl slot 142, iaihint.cpp:347
	virtual void Trigger(); // override, iaihint.cpp:956
	virtual void UnTrigger(); // override, iaihint.cpp:1004
	virtual void TriggerCharacter(ICharacter* pCharacter); // vtbl slot 143, iaihint.cpp:984
	virtual void UnTriggerCharacter(ICharacter* pCharacter); // vtbl slot 144, iaihint.cpp:1025
	virtual bool ValidForCharacter(ICharacter* pCharacter); // vtbl slot 145, iaihint.cpp:599
	bool IsCombatHint();
	EAIHintType GetHintType() const { return m_eHintType; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void SlayEd_Init();
	virtual void SlayEd_Select(bool bSelected);
	virtual bool IsExportable() const;
	virtual void SerializeProperties(TArchive& aArchive); // override, iaihint.cpp:711
	virtual void Prop_Serialize(); // override, iaihint.cpp:716
	virtual void Script_Setup(); // override, iaihint.cpp:780
protected:
	TArray<TAIHintDependency> m_dDependencies; /* +0x220 */
	TArray<TAIConditionProps> m_dConditions; /* +0x240 */
	bool m_bAlignToGround; /* +0x260 */
	bool m_bEnabled; /* +0x261 */
	EAIHintType m_eHintType; /* +0x264 */
	float m_fOffset; /* +0x268 */
	bool m_bAllCharacters; /* +0x26C */
	bool m_bOneAtATime; /* +0x26D */
	bool m_bObeyFacing; /* +0x26E */
	bool m_bRequiresArmedWeapon; /* +0x26F */
	bool m_bUseAutonomously; /* +0x270 */
	unsigned int m_eUrgency; /* +0x274 */
	enum EHintTaskFlags
	{
		TASKFLAG_None = 0,
		TASKFLAG_AllowAttacking = 1,
		TASKFLAG_CancelIfAttacked = 2,
		TASKFLAG_CancelIfEnemyDetected = 4,
		TASKFLAG_CancelIfEnemySpotted = 8,
		TASKFLAG_CancelIfEnemyHeard = 16,
		TASKFLAG_CancelIfSquadMemberDies = 32,
		TASKFLAG_DisallowFormation = 64
	};
	unsigned int m_taskFlags; /* +0x278 */
	TArray<IInstancePtr<ICharacter> > m_dTaskCharacters; /* +0x27C */
	TArray<IInstancePtr<IObject> > m_dTriggerOnComplete; /* +0x29C */
	TArray<IInstancePtr<IObject> > m_dTriggerOnArrival; /* +0x2BC */
	bool m_bTriggerOnce; /* +0x2DC */
	bool m_bTriggered; /* +0x2DD */
	TArray<IInstancePtr<ICharacter> > m_dAllowCharacters; /* +0x2E0 */
	TArray<unsigned int> m_dCharactersUsingNode; /* +0x300 */
	TDriveVariables m_driveVars; /* +0x320 */
	float m_fProhibitTimeAfterCompletionAll; /* +0x35C */
	float m_fProhibitTimeAfterCompletionMe; /* +0x360 */
	float m_fDisabledUntil; /* +0x364 */
public:
	struct TLiveObjectData {
		TLiveObjectData() : m_pLiveObject(0), m_fMinHealth(1.0f) {} // iaihint.h:356
		IInstancePtr<IMesh> m_pLiveObject; /* +0x000 */
		float m_fMinHealth; /* +0x004 */
		void Prop_Serialize(TScriptDef* pScriptDef); // iaihint.cpp:766
	}; // sizeof 0x8
protected:
	TArray<TLiveObjectData> m_dLiveObjects; /* +0x368 */
}; // sizeof 0x390 (X360: 0x380)

#endif
