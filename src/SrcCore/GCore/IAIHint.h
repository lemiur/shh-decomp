#ifndef IAIHINT_H
#define IAIHINT_H

#include <float.h>
#include "GObjects/IEntity.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "../../Slayer/Standard/TProperty.h"
#include "AIEnumValues.h"
#include "AIConditions.h"
#include "GObjects/ITriggerSequence.h"

struct TScriptDef;
struct TAIHintDependencyInfo {
	// vfptr /* +0x000 */, 2-slot vtable
	virtual void Prop_Serialize(TScriptDef* pScriptDef) {} // vtbl slot 0, iaihint.h:54
	virtual void UpdateProperties() {} // vtbl slot 1, iaihint.h:55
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
		TAIHintDependencyInfo_PlaySequence() : m_ePlayMode(0) {} // iaihint.h:92
		TSequenceController m_seqController; /* +0x004 */
		unsigned int m_ePlayMode; /* +0x018 */
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, iaihint.cpp:1242
		virtual void UpdateProperties(); // override, iaihint.cpp:1270
	}; // sizeof 0x1C
	struct TAIHintDependencyInfo_Pause : public TAIHintDependencyInfo /* +0x0 */, public TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Pause> /* +0x4 */ {
		TAIHintDependencyInfo_Pause() : m_fPauseTimeMin(0.0f), m_fPauseTimeMax(0.0f) {} // iaihint.h:106
		float m_fPauseTimeMin; /* +0x004 */
		float m_fPauseTimeMax; /* +0x008 */
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, iaihint.cpp:1248
	}; // sizeof 0xC
	struct TAIHintDependencyInfo_Interact : public TAIHintDependencyInfo /* +0x0 */, public TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Interact> /* +0x4 */ {
		TAIHintDependencyInfo_Interact()
			: m_pInteractiveMesh(0)
			, m_pPreviousMesh(0)
			, m_fShiftOnZAfterIMSUse(0.0f)
			, m_bCancelTaskOnFailure(false)
			, m_bForceAlignToHint(false)
		{} // iaihint.h:118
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

struct TAI;
struct TDriveVariables {
	float m_fAlphaDelta; /* +0x000 */
	float m_fBetaDelta; /* +0x004 */
	float m_fGammaDelta; /* +0x008 */
	float m_fAlphaChangeRate; /* +0x00C */
	float m_fBetaChangeRate; /* +0x010 */
	float m_fGammaChangeRate; /* +0x014 */
	float m_fAlphaMinimum; /* +0x018 */
	float m_fBetaMinimum; /* +0x01C */
	float m_fGammaMinimum; /* +0x020 */
	float m_fAlphaMaximum; /* +0x024 */
	float m_fBetaMaximum; /* +0x028 */
	float m_fGammaMaximum; /* +0x02C */
	float m_fAlphaInstant; /* +0x030 */
	float m_fBetaInstant; /* +0x034 */
	float m_fGammaInstant; /* +0x038 */
	TDriveVariables()
		: m_fAlphaDelta(0.0f), m_fBetaDelta(0.0f), m_fGammaDelta(0.0f)
		, m_fAlphaChangeRate(0.0f), m_fBetaChangeRate(0.0f), m_fGammaChangeRate(0.0f)
		, m_fAlphaMinimum(0.0f), m_fBetaMinimum(0.0f), m_fGammaMinimum(0.0f)
		, m_fAlphaMaximum(FLT_MAX), m_fBetaMaximum(FLT_MAX), m_fGammaMaximum(FLT_MAX)
		, m_fAlphaInstant(0.0f), m_fBetaInstant(0.0f), m_fGammaInstant(0.0f)
	{} // iaihint.h:191
	void Prop_Serialize(TScriptDef* pScriptDef); // iaihint.cpp:1320
	bool VariableConditionsMet(TAI* pAI); // iaihint.cpp:1344
	void UpdateVariables_Complete(TAI* pAI); // iaihint.cpp:1371
	void UpdateVariables_Tick(TAI* pAI, float fElapsed); // iaihint.cpp:1418
	bool SatisfiesVariables(TAI* pAI); // iaihint.cpp:1444
	bool DisatisfiesVariables(TAI* pAI); // iaihint.cpp:1470
	bool ShouldTick(); // iaihint.cpp:1492
}; // sizeof 0x3C

struct TGTickParams;
struct TVector;
struct THintUsageRequest;
struct THintUsageResponse;
struct TArchive;
struct ICharacter;
struct TInstRenderData;
struct IObject;

enum EAITacticsStrictnessLevel {
	TACTICS_None = 0,
	TACTICS_Standard = 1,
	TACTICS_Strict = 2,
};









// Member offsets in the comments are PC (X360 + 0x10 from IInstance).
struct IAIHint : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IAIHint, IEntity, false) // iaihint.h:212
	IAIHint(); // iaihint.cpp:85
	virtual ~IAIHint(); // override, iaihint.cpp:89
	virtual bool Init(); // override, iaihint.cpp:103
	virtual void InitInLevel(); // override, iaihint.cpp:153
	virtual bool ClaimHint(TAI* pAI); // vtbl slot 149, iaihint.cpp:475
	virtual void UnclaimHint(TAI* pAI); // vtbl slot 150, iaihint.cpp:494
	virtual bool IsClaimedBy(TAI* pAI); // vtbl slot 151, iaihint.cpp:461
	virtual void HandleArrival(TAI* pAI); // vtbl slot 152, iaihint.cpp:367
	virtual void HandleDeparture(TAI* pAI); // vtbl slot 153, iaihint.cpp:514
	virtual void HandleUseBegin(TAI* pAI); // vtbl slot 154, iaihint.cpp:395
	virtual void HandleUseComplete(TAI* pAI); // vtbl slot 155, iaihint.cpp:400
	virtual bool CanHintMove() { return true; } // vtbl slot 156, iaihint.h:229 // FUNCTION: SHH 0x106b4230
	virtual void Tick(const TGTickParams& params); // override, iaihint.cpp:128
	virtual void RenderDebug(); // vtbl slot 157, iaihint.cpp:925
	virtual const TVector& GetHintUsePosition(TAI* pAI); // vtbl slot 158, iaihint.cpp:448
	virtual IAIHint* SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically) { return 0; } // vtbl slot 159, iaihint.h:239 // FUNCTION: SHH 0x106b4240
	bool VariableConditionsMet(TAI* pAI); // iaihint.cpp:557
	bool SatisfiesVariables(TAI* pAI); // iaihint.cpp:580
	bool DisatisfiesVariables(TAI* pAI); // iaihint.cpp:585
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness); // vtbl slot 160, iaihint.cpp:241
	virtual bool GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response); // vtbl slot 161, iaihint.cpp:347
	virtual void Trigger(); // override, iaihint.cpp:956
	virtual void UnTrigger(); // override, iaihint.cpp:1004
	virtual void TriggerCharacter(ICharacter* pCharacter); // vtbl slot 162, iaihint.cpp:984
	virtual void UnTriggerCharacter(ICharacter* pCharacter); // vtbl slot 163, iaihint.cpp:1025
	const TVector& Facing() const; // iaihint.cpp:227
	virtual bool ValidForCharacter(ICharacter* pCharacter); // vtbl slot 164, iaihint.cpp:599
	bool IsCombatHint(); // iaihint.cpp:1157
	bool RequiresArmedWeapon() const { return m_bRequiresArmedWeapon; } // iaihint.h:262
	bool MustObeyFacing() const { return m_bObeyFacing; } // iaihint.h:263
	bool OneAtATime() const { return m_bOneAtATime; } // iaihint.h:264
	bool AllCharactersAllowed() const { return m_bAllCharacters; } // iaihint.h:265
	float GetOffset() const { return m_fOffset; } // iaihint.h:266
	EAIHintType GetHintType() const { return m_eHintType; } // iaihint.h:267
	EAIMoveUrgency GetMoveUrgency() const { return (EAIMoveUrgency)m_eUrgency; } // iaihint.h:268
	bool CanAttackDuringTask() const { return (m_taskFlags & TASKFLAG_AllowAttacking) != 0; } // iaihint.h:269
	bool AllowFormationsDuringTask() const { return (m_taskFlags & TASKFLAG_DisallowFormation) == 0; } // iaihint.h:270
	bool CancelIfAttacked() const { return (m_taskFlags & TASKFLAG_CancelIfAttacked) != 0; } // iaihint.h:271
	bool CancelIfEnemySpotted() const { return (m_taskFlags & TASKFLAG_CancelIfEnemySpotted) != 0; } // iaihint.h:272
	bool CancelIfEnemyDetected() const { return (m_taskFlags & TASKFLAG_CancelIfEnemyDetected) != 0; } // iaihint.h:273
	bool CancelIfSquadMemberDies() const { return (m_taskFlags & TASKFLAG_CancelIfSquadMemberDies) != 0; } // iaihint.h:274
	bool CancelIfEnemyHeard() const { return (m_taskFlags & TASKFLAG_CancelIfEnemyHeard) != 0; } // iaihint.h:275
	bool CanUseAutonomously() const { return m_bUseAutonomously; } // iaihint.h:276
	const TArray<TAIHintDependency>& GetDependencies() { return m_dDependencies; } // iaihint.h:278
	bool IsEnabled() { return m_bEnabled; } // iaihint.h:280
	void Enable(bool bEnabled) { m_bEnabled = bEnabled; } // iaihint.h:281
	static bool IsPointTacticallyValid(const IAIHint* pHint, float fSafetyRadius, float fHintFOV, TAI* pAI, const TVector& vPos, EAITacticsStrictnessLevel eStrictness); // iaihint.cpp:1051
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override on PC, iaihint.cpp:873
	virtual const char* SlayEd_QueryDrawSpriteID(); // override on PC, iaihint.cpp:911
	virtual void SlayEd_Init(); // override on PC, iaihint.cpp:807
	virtual void SlayEd_Select(bool bSelected); // override on PC, iaihint.cpp:814
	virtual void SerializeProperties(TArchive& aArchive); // override, iaihint.cpp:711
	virtual void Prop_Serialize(); // override, iaihint.cpp:716
	virtual void Script_Setup(); // override, iaihint.cpp:780
	virtual bool IsExportable() const { return true; } // override on PC // FUNCTION: SHH 0x106b4260
	void SlayEdRefresh(); // iaihint.cpp:822
protected:
	bool VerifyLiveObjects(); // iaihint.cpp:297
	bool ValidForClass(EAICharClass eClass); // iaihint.cpp:691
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
	enum EHintTaskFlags {
		TASKFLAG_None = 0,
		TASKFLAG_AllowAttacking = 1,
		TASKFLAG_CancelIfAttacked = 2,
		TASKFLAG_CancelIfEnemyDetected = 4,
		TASKFLAG_CancelIfEnemySpotted = 8,
		TASKFLAG_CancelIfEnemyHeard = 16,
		TASKFLAG_CancelIfSquadMemberDies = 32,
		TASKFLAG_DisallowFormation = 64,
	}; // sizeof 0x4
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
	// The PDB lists this struct under protected. Its explicit instantiations of TProperty_GroupList and TArray name it
	// from file scope, which VC8 rejects for a protected name, so it is public here (the bytes do not record access).
	struct TLiveObjectData {
		TLiveObjectData() : m_pLiveObject(0), m_fMinHealth(1.0f) {} // iaihint.h:356
		IInstancePtr<IMesh> m_pLiveObject; /* +0x000 */
		float m_fMinHealth; /* +0x004 */
		void Prop_Serialize(TScriptDef* pScriptDef); // iaihint.cpp:766
	}; // sizeof 0x8
protected:
	TArray<IAIHint::TLiveObjectData> m_dLiveObjects; /* +0x368 */
}; // sizeof 0x390 (X360: 0x380)

#endif
