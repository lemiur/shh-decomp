#ifndef AIATTRIBUTES_H
#define AIATTRIBUTES_H

#include "AIConfidence.h"
#include "AIEnumValues.h"
#include "AIMovementControllerBase.h"
#include "IInstancePtr.hpp"
#include "StdIDString.hpp"
#include "StdString.h"

struct ICharacter;
struct IAIHintRegion;
struct TAIDB_AttributeSetRecord;
struct TScriptDef;
struct TInstRenderData;

struct TAIAttributes
{
	struct TAIAttributes_Data
	{
		TAIAttributes_Data(); // aiattributes.cpp:113
		~TAIAttributes_Data(); // aiattributes.cpp:123
		bool m_bAlwaysSeeEnemy;
		TIDString m_attributeSetName;
		TIDString m_defaultAggressionLevel;
		float m_fDefaultConfidence;
		float m_fSightRadius;
		float m_fAlertSightRadius;
		float m_fHintSenseDist_Cover;
		float m_fHintSenseDist_InterestPoints;
		float m_fHintSenseDist_Other;
		float m_fUpdateRate;
		unsigned int m_eCharClass;
		TArray<EAIStance> m_dCharacterStances;
		TArray<EAISensorType> m_dDefaultSensors;
		float m_fEnemyRecoveryTime;
		bool m_bCanJoinSquads;
		bool m_bCanLeadSquads;
		float m_fBlockProbability;
		int m_nBlockMinCount;
		int m_nBlockMaxCount;
		float m_fGuardErosionTime;
		float m_fGuardResetIncrementTime;
		float m_fGuardErosionTimeCap;
		TIDString m_guardSequence;
		int m_nHitCountBeforeBlowbackMin;
		int m_nHitCountBeforeBlowbackMax;
		TIDString m_blowbackSequence;
		float m_fOuterAttackZoneRadius;
		float m_fInnerAttackZoneRadius;
		float m_fOuterWaitRadius;
		float m_fInnerWaitRadius;
		bool m_bCanAttackRanged;
		float m_fEncroachmentAggression;
		float m_fBlockRange;
		float m_fMinDistForRangedAttacks;
		float m_fTargetRecentlyVisibleTime;
		float m_fCarefulFriendlyShootAngle;
		float m_fStalkMotionChangeTimeMin;
		float m_fStalkMotionChangeTimeMax;
		float m_fStalkIdlePercentage;
		float m_fStalkAttackIdlePercentage;
		bool m_bCarefulWithRangedAttacks;
		float m_fSuppressionTime;
		bool m_bCanBeSuppressed;
		float m_fInitialAttackDelay;
		float m_fInitialAlpha;
		float m_fInitialBeta;
		float m_fInitialGamma;
		float m_fVerticalDisregardDistance;
		float m_fAccuracy;
		float m_fHearingRadius;
		float m_fSightFOV;
		float m_fSightVerticalFOV;
		float m_fMinBlockerWeight;
		float m_fSplineGen_TanOffsetInchesPerFootPerSecond;
		float m_fSplineGen_MaxTanDistance;
		float m_fSplineGen_EndTangentLengthFraction;
		float m_fSplineGen_StartTangentLengthFraction;
		float m_fSplineNav_DotCompareForTBoost;
		float m_fSplineNav_TBoostBySampleFactor;
		float m_fSplineNav_SampleSizeInchesPerFoot;
		float m_fNav_NoSplineTurnSpeedMin;
		float m_fNav_NoSplineTurnSpeedMax;
		float m_fNav_WithSplineTurnSpeedMin;
		float m_fNav_WithSplineTurnSpeedMax;
		float m_fNav_IMSInteractDotCompare;
		float m_fNav_CharAvoidanceDotCompare;
		unsigned int m_nNav_StringPullIterations;
		bool m_bNav_UseSplines;
		float m_fNav_AllowSplineElapsedMax;
		float m_fRetreatCombatTime;
		bool m_bAllowRetreatRangeAttacks;
		float m_fMinEncroachment;
		float m_fMinGroundEncroachment;
		bool m_bCanBlockWithWeapon;
		bool m_bBreakFromContainmentAfterCombat;
		bool m_bAttacksRequireWalkable;
		unsigned int m_optimizeFlags;
		float m_fAttackBias_Kill;
		TArray<IInstancePtr<ICharacter> > m_dPreferredEnemies;
		IInstancePtr<IAIHintRegion> m_pContainToRegion;
		TEventConfidenceEffectList m_dEventConfidenceEffectList;
		TMovementControllerEntryList m_dMovementControllers;
		bool m_bAutoDecayAwareness;
		float m_fAwarenessDecayTimeAlert;
		float m_fAwarenessDecayTimeSuspicious;
	}; // sizeof 0x1FC
	TAIAttributes::TAIAttributes_Data m_Data;
	TAIAttributes(); // aiattributes.cpp:145
	virtual ~TAIAttributes(); // aiattributes.cpp:151
	virtual bool SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord); // aiattributes.cpp:164
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // aiattributes.cpp:193
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList, ICharacter* pChar); // aiattributes.cpp:294
	void LoadSet(const char* attribSetName); // aiattributes.cpp:259
	bool Get_AlwaysSeeEnemy() { return m_Data.m_bAlwaysSeeEnemy; } // aiattributes.h:188
	void Set_AlwaysSeeEnemy(bool alwaysSee) { m_Data.m_bAlwaysSeeEnemy = alwaysSee; } // aiattributes.h:189
	const TArray<EAISensorType>& GetDefaultSensorList() { return m_Data.m_dDefaultSensors; } // aiattributes.h:195
	const TString& Get_GoalSetName() { return m_goalSetName; } // aiattributes.h:197
	const TString& Get_ActionSetName() { return m_actionSetName; } // aiattributes.h:198
	const TString& Get_TargetActionSetName() { return m_targetActionSetName; } // aiattributes.h:199
	const TString& Get_ActivitySetName() { return m_activitySetName; } // aiattributes.h:200
	void Set_GoalSetName(const char* goalSetName) { m_goalSetName = goalSetName; } // aiattributes.h:202
	void Set_ActionSetName(const char* actionSetName) { m_actionSetName = actionSetName; } // aiattributes.h:203
	void Set_TargetActionSetName(const char* actionSetName) { m_targetActionSetName = actionSetName; } // aiattributes.h:204
	void Set_ActivitySetName(const char* activitySetName) { m_activitySetName = activitySetName; } // aiattributes.h:205
	int Get_AttributeSetID() { return m_nCharacterSetHash; } // aiattributes.h:207
	float Get_InitialAlpha() { return m_Data.m_fInitialAlpha; } // aiattributes.h:209
	void Set_InitialAlpha(float);
	float Get_InitialBeta() { return m_Data.m_fInitialBeta; } // aiattributes.h:211
	void Set_InitialBeta(float);
	float Get_InitialGamma() { return m_Data.m_fInitialGamma; } // aiattributes.h:213
	void Set_InitialGamma(float);
	float Get_VerticalDisregardDistance() { return m_Data.m_fVerticalDisregardDistance; } // aiattributes.h:216
	void Set_VerticalDisregardDistance(float fVal) { m_Data.m_fVerticalDisregardDistance = fVal; } // aiattributes.h:217
	const TIDString& Get_DefaultAggressionLevel() { return m_Data.m_defaultAggressionLevel; } // aiattributes.h:223
	void Set_DefaultAggressionLevel(TIDString&);
	float Get_DefaultConfidence() { return m_Data.m_fDefaultConfidence; } // aiattributes.h:226
	void Set_DefaultConfidence(float);
	float Get_SightRadius() { return m_Data.m_fSightRadius; } // aiattributes.h:233
	void Set_SightRadius(float fSightRadius) { m_Data.m_fSightRadius = fSightRadius; } // aiattributes.h:234
	float Get_HearingRadius() { return m_Data.m_fHearingRadius; } // aiattributes.h:236
	void Set_HearingRadius(float fRadius) { m_Data.m_fHearingRadius = fRadius; } // aiattributes.h:237
	float Get_SenseUpdateRate() { return m_Data.m_fUpdateRate; } // aiattributes.h:239
	void Set_SenseUpdateRate(float);
	float Get_TargetRecentlyVisibleTime() { return m_Data.m_fTargetRecentlyVisibleTime; } // aiattributes.h:242
	void Set_TargetRecentlyVisibleTime(float);
	float Get_CarefulFriendlyShootAngle() { return m_Data.m_fCarefulFriendlyShootAngle; } // aiattributes.h:245
	void Set_CarefulFriendlyShootAngle(float);
	bool Get_CarefulWithRangedAttacks() { return m_Data.m_bCarefulWithRangedAttacks; } // aiattributes.h:248
	void Set_CarefulWithRangedAttacks(bool);
	float Get_SightFOV() const { return m_Data.m_fSightFOV; } // aiattributes.h:251
	void Set_SightFOV(float);
	float Get_SightFOVVertical() const { return m_Data.m_fSightVerticalFOV; } // aiattributes.h:253
	void Set_SightFOVVertical(float);
	float Get_HintSenseDistance_Other() { return m_Data.m_fHintSenseDist_Other; } // aiattributes.h:256
	void Set_HintSenseDistance_Other(float);
	float Get_HintSenseDistance_Cover() { return m_Data.m_fHintSenseDist_Cover; } // aiattributes.h:258
	void Set_HintSenseDistance_Cover(float);
	float Get_HintSenseDistance_InterestPoints() { return m_Data.m_fHintSenseDist_InterestPoints; } // aiattributes.h:260
	void Set_HintSenseDistance_InterestPoints(float);
	bool Get_AutoDecayAwareness() { return m_Data.m_bAutoDecayAwareness; } // aiattributes.h:263
	float Get_AwarenessDecayTimeWhenAlert() { return m_Data.m_fAwarenessDecayTimeAlert; } // aiattributes.h:264
	float Get_AwarenessDecayTimeWhenSuspicious() { return m_Data.m_fAwarenessDecayTimeSuspicious; } // aiattributes.h:265
	float Get_OuterAttackZoneRadius() { return m_Data.m_fOuterAttackZoneRadius; } // aiattributes.h:271
	void Set_OuterAttackZoneRadius(float fRadius) { m_Data.m_fOuterAttackZoneRadius = fRadius; } // aiattributes.h:272
	float Get_InnerAttackZoneRadius() { return m_Data.m_fInnerAttackZoneRadius; } // aiattributes.h:273
	void Set_InnerAttackZoneRadius(float fRadius) { m_Data.m_fInnerAttackZoneRadius = fRadius; } // aiattributes.h:274
	float Get_OuterWaitRadius() { return m_Data.m_fOuterWaitRadius; } // aiattributes.h:275
	void Set_OuterWaitRadius(float);
	float Get_InnerWaitRadius() { return m_Data.m_fInnerWaitRadius; } // aiattributes.h:277
	void Set_InnerWaitRadius(float);
	bool Get_CanAttackRanged() { return m_Data.m_bCanAttackRanged; } // aiattributes.h:280
	void Set_CanAttackRanged(bool);
	float Get_EncroachmentAggression() { return m_Data.m_fEncroachmentAggression; } // aiattributes.h:283
	void Set_EncroachmentAggression(float);
	float Get_SuppressionTime() { return m_Data.m_fSuppressionTime; } // aiattributes.h:286
	void Set_SuppressionTime(float);
	bool Get_CanBeSuppressed() { return m_Data.m_bCanBeSuppressed; } // aiattributes.h:289
	void Set_CanBeSuppressed(bool);
	bool Get_BreakFromRegionAfterCombat() { return m_Data.m_bBreakFromContainmentAfterCombat; } // aiattributes.h:292
	void Set_BreakFromRegionAfterCombat(bool);
	bool Get_AttacksRequireWalkable() { return m_Data.m_bAttacksRequireWalkable; } // aiattributes.h:295
	void Set_AttacksRequireWalkable(bool);
	float Get_StalkMotionChangeTimeMin() { return m_Data.m_fStalkMotionChangeTimeMin; } // aiattributes.h:298
	void Set_StalkMotionChangeTimeMin(float);
	float Get_StalkMotionChangeTimeMax() { return m_Data.m_fStalkMotionChangeTimeMax; } // aiattributes.h:301
	void Set_StalkMotionChangeTimeMax(float);
	float Get_StalkIdlePercentage() { return m_Data.m_fStalkIdlePercentage; } // aiattributes.h:304
	void Set_StalkIdlePercentage(float fPercent) { m_Data.m_fStalkIdlePercentage = fPercent; } // aiattributes.h:305
	float Get_StalkAttackIdlePercentage() { return m_Data.m_fStalkAttackIdlePercentage; } // aiattributes.h:307
	void Set_StalkAttackIdlePercentage(float);
	float Get_BlockProbability() { return m_Data.m_fBlockProbability; } // aiattributes.h:315
	void Set_BlockProbability(float);
	int Get_BlockMinCount() { return m_Data.m_nBlockMinCount; } // aiattributes.h:318
	void Set_BlockMinCount(int);
	int Get_BlockMaxCount() { return m_Data.m_nBlockMaxCount; } // aiattributes.h:321
	void Set_BlockMaxCount(int);
	float Get_GuardErosionTime() { return m_Data.m_fGuardErosionTime; } // aiattributes.h:324
	void Set_GuardErosionTime(float);
	float Get_GuardResetIncrementTime() { return m_Data.m_fGuardResetIncrementTime; } // aiattributes.h:327
	void Set_GuardResetIncrementTime(float);
	float Get_GuardErosionTimeCap() { return m_Data.m_fGuardErosionTimeCap; } // aiattributes.h:330
	void Set_GuardErosionTimeCap(float);
	TIDString& Get_GuardSequence() { return m_Data.m_guardSequence; } // aiattributes.h:333
	void Set_GuardSequence(const TIDString&);
	float Get_HitCountBeforeBlowbackMin() { return (float)m_Data.m_nHitCountBeforeBlowbackMin; } // aiattributes.h:336
	void Set_HitCountBeforeBlowbackMin(int);
	float Get_HitCountBeforeBlowbackMax() { return (float)m_Data.m_nHitCountBeforeBlowbackMax; } // aiattributes.h:339
	void Set_HitCountBeforeBlowbackMax(int);
	TIDString& Get_BlowbackSequence() { return m_Data.m_blowbackSequence; } // aiattributes.h:342
	void Set_BlowbackSequence(const TIDString&);
	float Get_BlockRange() { return m_Data.m_fBlockRange; } // aiattributes.h:345
	void Set_BlockRange(float);
	float Get_MinDistForRangedAttacks(); // aiattributes.h:348
	void Set_MinDistForRangedAttacks(float);
	float Get_Accuracy() { return m_Data.m_fAccuracy; } // aiattributes.h:351
	void Set_Accuracy(float fAccuracy) { m_Data.m_fAccuracy = fAccuracy; } // aiattributes.h:352
	float Get_SplineGen_TanOffsetInchesPerFootPerSecond() { return m_Data.m_fSplineGen_TanOffsetInchesPerFootPerSecond; } // aiattributes.h:358
	void Set_SplineGen_TanOffsetInchesPerFootPerSecond(float);
	float Get_SplineGen_MaxTanDistance() { return m_Data.m_fSplineGen_MaxTanDistance; } // aiattributes.h:360
	void Set_SplineGen_MaxTanDistance(float);
	float Get_SplineGen_EndTangentLengthFraction() { return m_Data.m_fSplineGen_EndTangentLengthFraction; } // aiattributes.h:362
	void Set_SplineGen_EndTangentLengthFraction(float);
	float Get_SplineGen_StartTangentLengthFraction() { return m_Data.m_fSplineGen_StartTangentLengthFraction; } // aiattributes.h:364
	void Set_SplineGen_StartTangentLengthFraction(float);
	float Get_SplineNav_DotCompareForTBoost() { return m_Data.m_fSplineNav_DotCompareForTBoost; } // aiattributes.h:367
	void Set_SplineNav_DotCompareForTBoost(float);
	float Get_SplineNav_TBoostBySampleFactor() { return m_Data.m_fSplineNav_TBoostBySampleFactor; } // aiattributes.h:369
	void Set_SplineNav_TBoostBySampleFactor(float);
	float Get_SplineNav_SampleSizeInchesPerFoot() { return m_Data.m_fSplineNav_SampleSizeInchesPerFoot; } // aiattributes.h:371
	void Set_SplineNav_SampleSizeInchesPerFoot(float);
	float Get_Nav_NoSplineTurnSpeedMin() { return m_Data.m_fNav_NoSplineTurnSpeedMin; } // aiattributes.h:374
	void Set_Nav_NoSplineTurnSpeedMin(float);
	float Get_Nav_NoSplineTurnSpeedMax() { return m_Data.m_fNav_NoSplineTurnSpeedMax; } // aiattributes.h:376
	void Set_Nav_NoSplineTurnSpeedMax(float);
	float Get_Nav_WithSplineTurnSpeedMin() { return m_Data.m_fNav_WithSplineTurnSpeedMin; } // aiattributes.h:378
	void Set_Nav_WithSplineTurnSpeedMin(float);
	float Get_Nav_WithSplineTurnSpeedMax() { return m_Data.m_fNav_WithSplineTurnSpeedMax; } // aiattributes.h:380
	void Set_Nav_WithSplineTurnSpeedMax(float);
	float Get_Nav_IMSInteractDotCompare() { return m_Data.m_fNav_IMSInteractDotCompare; } // aiattributes.h:382
	void Set_Nav_IMSInteractDotCompare(float);
	float Get_Nav_CharAvoidanceDotCompare() { return m_Data.m_fNav_CharAvoidanceDotCompare; } // aiattributes.h:384
	void Set_Nav_CharAvoidanceDotCompare(float);
	unsigned int Get_Nav_StringPullIterations() { return m_Data.m_nNav_StringPullIterations; } // aiattributes.h:386
	void Set_Nav_StringPullIterations(unsigned int);
	bool Get_Nav_UseSplines() { return m_Data.m_bNav_UseSplines; } // aiattributes.h:388
	void Set_Nav_UseSplines(bool bUse) { m_Data.m_bNav_UseSplines = bUse; } // aiattributes.h:389
	float Get_Nav_AllowSplineElapsedMax() { return m_Data.m_fNav_AllowSplineElapsedMax; } // aiattributes.h:390
	void Set_Nav_AllowSplineElapsedMax(float);
	float Get_MinBlockerWeight() { return m_Data.m_fMinBlockerWeight; } // aiattributes.h:393
	void Set_MinBlockerWeight(float);
	bool Get_CanJoinSquads() { return m_Data.m_bCanJoinSquads; } // aiattributes.h:400
	void Set_CanJoinSquads(bool);
	bool Get_CanLeadSquads() { return m_Data.m_bCanLeadSquads; } // aiattributes.h:403
	void Set_CanLeadSquads(bool);
	EAICharClass Get_CharClass() { return static_cast<EAICharClass>(m_Data.m_eCharClass); } // aiattributes.h:406
	void Set_CharClass(EAICharClass);
	virtual EAIStance Get_CharacterStance(EAICharClass) = 0;
	virtual void Set_CharacterStance(EAICharClass, EAIStance) = 0;
	unsigned int Get_OptimizeFlags() { return m_Data.m_optimizeFlags; } // aiattributes.h:416
	void Set_OptimizeFlags(unsigned int);
	float Get_RetreatCombatTime();
	void Set_RetreatCombatTime(float);
	bool Get_AllowRetreatRangeAttacks() { return m_Data.m_bAllowRetreatRangeAttacks; } // aiattributes.h:422
	void Set_AllowRetreatRangeAttacks(bool);
	bool Get_CanBlockWithWeapon();
	void Set_CanBlockWithWeapon(bool);
	float Get_EnemyRecoveryTime() { return m_Data.m_fEnemyRecoveryTime; } // aiattributes.h:428
	void Set_EnemyRecoveryTime(float);
	float Get_BiasBoost_Kill() { return m_Data.m_fAttackBias_Kill; } // aiattributes.h:431
	void Set_BiasBoost_Kill(float);
	float Get_InitialAttackDelay() { return m_Data.m_fInitialAttackDelay; } // aiattributes.h:434
	void Set_InitialAttackDelay(float);
	const TEventConfidenceEffectList& Get_EventConfidenceEffect() { return m_Data.m_dEventConfidenceEffectList; } // aiattributes.h:437
	const TMovementControllerEntryList& Get_MovementControllers() { return m_Data.m_dMovementControllers; } // aiattributes.h:438
	virtual bool GoalInSet(EAIGoalType) = 0;
	virtual void AddGoal(EAIGoalType) = 0;
	virtual void RemoveGoal(EAIGoalType) = 0;
	virtual float Get_GoalRelevance(EAIGoalType) = 0;
	virtual bool HasNoActivities() = 0;
	virtual bool ActivityInSet(EAIActivityType) = 0;
	virtual void AddActivity(EAIActivityType) = 0;
	virtual void RemoveActivity(EAIActivityType) = 0;
	virtual bool ActionInSet(EAIActionType) = 0;
	virtual void AddAction(EAIActionType) = 0;
	virtual void RemoveAction(EAIActionType) = 0;
protected:
	TString m_goalSetName;
	TString m_actionSetName;
	TString m_targetActionSetName;
	TString m_activitySetName;
	int m_nCharacterSetHash;
	TString m_tickFunctionName;
public:
	TAIAttributes::TAIAttributes_Data* GetData();
	const TString& GetTickFunctionName();
}; // sizeof 0x218
inline float TAIAttributes::Get_MinDistForRangedAttacks() { return m_Data.m_fMinDistForRangedAttacks; }
#endif
