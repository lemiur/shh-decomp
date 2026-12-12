#include "AIAttributes.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "AIXML.h"
#include "AIEnumValues.h"
#include "AIMovementControllerBase.h"
#include "AIConfidence.h"
#include "IInstancePtr.hpp"
#include "GObjects/InstanceManager.h"
#include "GObjects/TInstRenderData.h"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdSequenceOptimizers.hpp"
#include "StdSimple.h"
#include "StdAssert.h"
#include <float.h>

TAIAttributes::TAIAttributes_Data::TAIAttributes_Data() // FUNCTION: SHH 0x105edff0
	: m_bAlwaysSeeEnemy(false),
	  m_fDefaultConfidence(0.0f),
	  m_fSightRadius(0.0f),
	  m_fAlertSightRadius(0.0f),
	  m_fHintSenseDist_Cover(1000.0f),
	  m_fHintSenseDist_InterestPoints(1000.0f),
	  m_fHintSenseDist_Other(1000.0f),
	  m_fUpdateRate(0.0f),
	  m_eCharClass((unsigned int)CHARCLASS_INVALID),
	  m_fEnemyRecoveryTime(0.0f),
	  m_bCanJoinSquads(false),
	  m_bCanLeadSquads(false),
	  m_fBlockProbability(0.0f),
	  m_nBlockMinCount(0),
	  m_nBlockMaxCount(0),
	  m_fGuardErosionTime(0.0f),
	  m_fGuardResetIncrementTime(0.0f),
	  m_fGuardErosionTimeCap(0.0f),
	  m_nHitCountBeforeBlowbackMin(0),
	  m_nHitCountBeforeBlowbackMax(0),
	  m_fOuterAttackZoneRadius(100.0f),
	  m_fInnerAttackZoneRadius(80.0f),
	  m_fOuterWaitRadius(220.0f),
	  m_fInnerWaitRadius(150.0f),
	  m_bCanAttackRanged(true),
	  m_fEncroachmentAggression(0.5f),
	  m_fBlockRange(0.0f),
	  m_fMinDistForRangedAttacks(250.0f),
	  m_fTargetRecentlyVisibleTime(10.0f),
	  m_fCarefulFriendlyShootAngle(15.0f),
	  m_fStalkMotionChangeTimeMin(0.5f),
	  m_fStalkMotionChangeTimeMax(1.5f),
	  m_fStalkIdlePercentage(0.3f),
	  m_fStalkAttackIdlePercentage(0.3f),
	  m_bCarefulWithRangedAttacks(false),
	  m_fSuppressionTime(5.0f),
	  m_bCanBeSuppressed(true),
	  m_fInitialAttackDelay(0.0f),
	  m_fInitialAlpha(0.0f),
	  m_fInitialBeta(0.0f),
	  m_fInitialGamma(0.0f),
	  m_fVerticalDisregardDistance(36.0f),
	  m_fAccuracy(0.0f),
	  m_fHearingRadius(1500.0f),
	  m_fSightFOV(180.0f),
	  m_fSightVerticalFOV(180.0f),
	  m_fMinBlockerWeight(20.0f),
	  m_fSplineGen_TanOffsetInchesPerFootPerSecond(3.0f),
	  m_fSplineGen_MaxTanDistance(80.0f),
	  m_fSplineGen_EndTangentLengthFraction(0.2f),
	  m_fSplineGen_StartTangentLengthFraction(0.0f),
	  m_fSplineNav_DotCompareForTBoost(0.5f),
	  m_fSplineNav_TBoostBySampleFactor(2.0f),
	  m_fSplineNav_SampleSizeInchesPerFoot(1.5f),
	  m_fNav_NoSplineTurnSpeedMin(80.0f),
	  m_fNav_NoSplineTurnSpeedMax(500.0f),
	  m_fNav_WithSplineTurnSpeedMin(200.0f),
	  m_fNav_WithSplineTurnSpeedMax(1000.0f),
	  m_fNav_IMSInteractDotCompare(0.7f),
	  m_nNav_StringPullIterations(2),
	  m_bNav_UseSplines(true),
	  m_fNav_AllowSplineElapsedMax(0.06f),
	  m_fRetreatCombatTime(0.0f),
	  m_bAllowRetreatRangeAttacks(false),
	  m_fMinEncroachment(0.0f),
	  m_fMinGroundEncroachment(0.0f),
	  m_bCanBlockWithWeapon(false),
	  m_bBreakFromContainmentAfterCombat(false),
	  m_bAttacksRequireWalkable(true),
	  m_optimizeFlags(0),
	  m_fAttackBias_Kill(2.0f),
	  m_pContainToRegion(0),
	  m_bAutoDecayAwareness(false),
	  m_fAwarenessDecayTimeAlert(0.0f),
	  m_fAwarenessDecayTimeSuspicious(0.0f)

















{


	for (int iChar = 0; iChar < TAITools::GetNumCharacterClasses(); iChar++)
	{
		m_dCharacterStances.Add(STANCE_Neutral);
	}
}

TAIAttributes::TAIAttributes_Data::~TAIAttributes_Data() // FUNCTION: SHH 0x105ee600
{

}


















TAIAttributes::TAIAttributes() : m_nCharacterSetHash(0) // FUNCTION: SHH 0x105ee700
{

	m_tickFunctionName = "Tick";
}

TAIAttributes::~TAIAttributes() // FUNCTION: SHH 0x105ee7d0
{

}









bool TAIAttributes::SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord) // FUNCTION: SHH 0x105ee880
{
	if (!pRecord)
	{
		Warning(WARNING_Programming, "TAIAttributes::SynchToAttribRecord(): Invalid attribute record (NULL).");
	}


	if (pRecord)
	{



		m_Data = pRecord->attributeData;

		return true;
	}


	return false;
}










void TAIAttributes::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105ee930
{





	pScriptDef->Prop_AddFlt("Sight Radius", m_Data.m_fSightRadius, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect visual stimuli.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Hint Range - Cover", m_Data.m_fHintSenseDist_Cover, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect COVER hints.");
	pScriptDef->Prop_AddFlt("Hint Range - Interest Points", m_Data.m_fHintSenseDist_InterestPoints, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect Interest Points.");
	pScriptDef->Prop_AddFlt("Hint Range - Other", m_Data.m_fHintSenseDist_Other, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect hints.");
	pScriptDef->Prop_AddFlt("Update Rate", m_Data.m_fUpdateRate, 0, 0.0f, 1.0e38f)->SetHelpText("How often we ticks.");
	pScriptDef->Prop_AddFlt("Target-Recently-Visible Time.", m_Data.m_fTargetRecentlyVisibleTime, 0, 0.0f, 1.0e38f)->SetHelpText("Affects search and reacquire actions.  When the target is invisible for this amount of time, they're no longer considered 'recently' visible.");
	pScriptDef->Prop_AddFlt("Accuracy", m_Data.m_fAccuracy, 0, 0.0f, 1.0f)->SetHelpText("Accuracy factor for throwing / shooting.");
	pScriptDef->Prop_AddFlt("Min Ranged Distance", m_Data.m_fMinDistForRangedAttacks, 0, 0.0f, 1.0e38f)->SetHelpText("Within this distance to the target, AIs won't consider ranged attacks.");
	pScriptDef->Prop_AddFlt("Sight FOV", m_Data.m_fSightFOV, 0, 0.0f, 1.0e38f)->SetHelpText("Our field-of-view.");
	pScriptDef->Prop_AddFlt("Sight Vertical FOV", m_Data.m_fSightVerticalFOV, 0, 0.0f, 1.0e38f)->SetHelpText("Our vertical field-of-view.");
	pScriptDef->Prop_AddFlt("Hearing Radius", m_Data.m_fHearingRadius, 0, 0.0f, 1.0e38f)->SetHelpText("Our maximum hearing distance.");
	pScriptDef->Prop_AddBool("Can Join Squads", m_Data.m_bCanJoinSquads, 0)->SetHelpText("Whether or not the AI can join squads.");
	pScriptDef->Prop_AddBool("Can Lead Squads", m_Data.m_bCanLeadSquads, 0)->SetHelpText("Whether or not the AI can lead squads.");
	pScriptDef->Prop_AddFlt("Shoot Safety Angle", m_Data.m_fCarefulFriendlyShootAngle, 0, -1.0e38f, 1.0e38f)->SetHelpText("If a friendly is within this angle, we won't shoot.");
	pScriptDef->Prop_AddFlt("Initial Confidence", m_Data.m_fDefaultConfidence, 0, 0.0f, 200.0f)->SetHelpText("Starting confidence level for this character.");
	pScriptDef->Prop_AddBool("Can Attack Ranged", m_Data.m_bCanAttackRanged, 0)->SetHelpText("If FALSE, character cannot use ranged weapons.");

	pScriptDef->Prop_AddFlt("Min Blocker Weight", m_Data.m_fMinBlockerWeight, 0, 0.0f, 1.0e38f)->SetHelpText("Dynamic navmesh blockers lighter than this will be ignored during navigation.");
	pScriptDef->Prop_AddBool("Auto Decay Awareness", m_Data.m_bAutoDecayAwareness, 0)->SetHelpText("If TRUE, our alertness level with automatically decay when targets are no longer visible.");
	pScriptDef->Prop_AddFlt("Awareness Decay Time - Alert", m_Data.m_fAwarenessDecayTimeAlert, 0, -1.0e38f, 1.0e38f)->SetHelpText("Once this much time (in seconds) passes since the last time we saw a hostile target, we'll drop from Alert to Suspicious.");

	pScriptDef->Prop_AddFlt("Awareness Decay Time - Suspicious", m_Data.m_fAwarenessDecayTimeSuspicious, 0, -1.0e38f, 1.0e38f)->SetHelpText("Once this much time (in seconds) passes since the last time we saw a hostile target, we'll drop from Suspicious to Relaxed.");
	pScriptDef->Prop_AddFlt("Initial Alpha", m_Data.m_fInitialAlpha, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Alpha Drive\" value for the character.");
	pScriptDef->Prop_AddFlt("Initial Beta", m_Data.m_fInitialBeta, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Beta Drive\" value for the character.");

	pScriptDef->Prop_AddFlt("Initial Gamma", m_Data.m_fInitialGamma, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Gamma Drive\" value for the character.");


	pScriptDef->Prop_AddStr("Tick Script Function", m_tickFunctionName, 0)->SetHelpText("The name of the script function within the AI namespace to execute each tick.");


	pScriptDef->Prop_AddBool("Always See Enemy", m_Data.m_bAlwaysSeeEnemy, 0)->SetHelpText("If TRUE, character can see the enemy through walls, collision, etc.");
	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	ASSERT(pConstantsDB);
	if (pConstantsDB->m_dAggressionLevels.Length() > 0)
	{
		pScriptDef->Prop_AddDrpIDStr("Initial Aggression Level", m_Data.m_defaultAggressionLevel, 0, pConstantsDB->m_dAggressionLevels)->SetHelpText("Change the default aggression level for this character.");
	}


	pScriptDef->Prop_AddBool("No contain after Combat", m_Data.m_bBreakFromContainmentAfterCombat, 0)->SetHelpText("Ignore cover regions after engaging in combat.");
	pScriptDef->Prop_AddFlg_Begin_("Flags", m_Data.m_optimizeFlags, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddFlgBit("Ignore Block Speed Open", m_Data.m_optimizeFlags, 0, 1);

	pScriptDef->Prop_AddFlg_End();


}










void TAIAttributes::LoadSet(const char* attribSetName) // FUNCTION: SHH 0x105eef90
{


	TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(attribSetName);
	if (!pRecord)
	{

		ASSERTMSG(0, TString("TAIAttributes::LoadSet(): Failed to load attribute set \"%s\".  If the associated XML file exists, you may need to run AssetScan.", attribSetName));
		return;
	}



	if (!m_actionSetName.Length() && !m_goalSetName.Length())
	{

		ASSERTMSG(0, "TAIAttributes::LoadSet(): The character's Action and Goal sets must be specified before the attribute set.");
	}


	SynchToAttribRecord(pRecord);



	m_nCharacterSetHash = TAITools::GetStringHash(attribSetName);
}









void TAIAttributes::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICharacter* pChar) // FUNCTION: SHH 0x105ef140
{
	TInstRenderDataSphere* pSightSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_Data.m_fSightRadius);
	pSightSphere->m_nFilter = RENDER_BOUND;
	pSightSphere->m_bUseOverrideColor = true;
	pSightSphere->m_rgbColor.Set(0.0f, 0.0f, 1.0f);
	dList.Add(pSightSphere);

	TInstRenderDataSphere* pHearingSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_Data.m_fHearingRadius);
	pHearingSphere->m_nFilter = RENDER_BOUND;
	pHearingSphere->m_bUseOverrideColor = true;
	pHearingSphere->m_rgbColor.Set(0.0f, 1.0f, 0.0f);
	dList.Add(pHearingSphere);
}

// FUNCTION: SHH 0x105ef920 ??1TEventConfidenceEffectList@@QAE@XZ
// FUNCTION: SHH 0x105ef940 ??1TMovementControllerEntryList@@QAE@XZ
// FUNCTION: SHH 0x105ef960 ??_ETAIAttributes@@UAEPAXI@Z
// FUNCTION: SHH 0x105ef9a0 ??4TAIAttributes_Data@TAIAttributes@@QAEAAU01@ABU01@@Z

// FUNCTION: SHH 0x105f11d0 ??1?$IInstancePtr@UIAIHintRegion@@@@QAE@XZ
template IInstancePtr<IAIHintRegion>::~IInstancePtr();

// FUNCTION: SHH 0x105f2780 ??1?$TArray@UTXMLCustomField@@@@UAE@XZ
template TArray<TXMLCustomField>::~TArray();
// FUNCTION: SHH 0x105f28a0 ?OnHeapSwitch@?$TArray@UTXMLCustomField@@@@UAEXXZ
template void TArray<TXMLCustomField>::OnHeapSwitch();
// FUNCTION: SHH 0x105f28e0 ?OnHeapReset@?$TArray@UTXMLCustomField@@@@UAEXXZ
template void TArray<TXMLCustomField>::OnHeapReset();
// FUNCTION: SHH 0x105f2c00 ?Clear@?$TArray@UTXMLCustomField@@@@QAEXXZ
template void TArray<TXMLCustomField>::Clear();
// FUNCTION: SHH 0x105f2cb0 ?Add@?$TArray@UTXMLCustomField@@@@QAEXABU1@@Z
template void TArray<TXMLCustomField>::Add(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2ea0 ??0?$TArray@UTXMLCustomField@@@@QAE@ABU0@@Z
template TArray<TXMLCustomField>::TArray(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2f70 ??4?$TArray@UTXMLCustomField@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLCustomField>& TArray<TXMLCustomField>::operator=(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f3050 ?Add@?$TArray@UTXMLCustomField@@@@QAEHABUTXMLCustomField@@@Z
template int TArray<TXMLCustomField>::Add(TXMLCustomField const&);
// FUNCTION: SHH 0x105f3390 ?Expand@?$TArray@UTXMLCustomField@@@@AAEXH@Z
template void TArray<TXMLCustomField>::Expand(int);
// FUNCTION: SHH 0x105f3430 ?MoveToNewBuffer@?$TArray@UTXMLCustomField@@@@AAEXXZ
template void TArray<TXMLCustomField>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f34b0 ??$Add@PBUTXMLCustomField@@@?$TArray@UTXMLCustomField@@@@QAEXPBUTXMLCustomField@@0@Z
template void TArray<TXMLCustomField>::Add<TXMLCustomField const*>(TXMLCustomField const*, TXMLCustomField const*);
// FUNCTION: SHH 0x105f3c40 ??0?$TArray@UTXMLCustomField@@@@QAE@XZ
template TArray<TXMLCustomField>::TArray();
// FUNCTION: SHH 0x105f3fd0 ?Reset@?$TArray@UTXMLCustomField@@@@QAEXXZ
template void TArray<TXMLCustomField>::Reset();
// FUNCTION: SHH 0x105f40b0 ?Erase@?$TArray@UTXMLCustomField@@@@QAEXPAUTXMLCustomField@@0@Z
template void TArray<TXMLCustomField>::Erase(TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f41d0 ?SetAllocLength@?$TArray@UTXMLCustomField@@@@QAEXH@Z
template void TArray<TXMLCustomField>::SetAllocLength(int);
// FUNCTION: SHH 0x105f4330 ?Allocate@?$TArray@UTXMLCustomField@@@@CAPAUTXMLCustomField@@H@Z
template TXMLCustomField* TArray<TXMLCustomField>::Allocate(int);

// FUNCTION: SHH 0x105f29d0 ??_E?$TArray@UTXMLCustomField@@@@UAEPAXI@Z

// FUNCTION: SHH 0x105f0130 ??0?$TArray@UTEventConfidenceEffect@@@@QAE@XZ
template TArray<TEventConfidenceEffect>::TArray();
// FUNCTION: SHH 0x105f01b0 ??1?$TArray@UTEventConfidenceEffect@@@@UAE@XZ
template TArray<TEventConfidenceEffect>::~TArray();
// FUNCTION: SHH 0x105f02b0 ??4?$TArray@UTEventConfidenceEffect@@@@QAEAAU0@ABU0@@Z
template TArray<TEventConfidenceEffect>& TArray<TEventConfidenceEffect>::operator=(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f0390 ?OnHeapSwitch@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ
template void TArray<TEventConfidenceEffect>::OnHeapSwitch();
// FUNCTION: SHH 0x105f03d0 ?OnHeapReset@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ
template void TArray<TEventConfidenceEffect>::OnHeapReset();
// FUNCTION: SHH 0x105f12e0 ?Reset@?$TArray@UTEventConfidenceEffect@@@@QAEXXZ
template void TArray<TEventConfidenceEffect>::Reset();
// FUNCTION: SHH 0x105f13a0 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEXABU1@@Z
template void TArray<TEventConfidenceEffect>::Add(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f1430 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEHABUTEventConfidenceEffect@@@Z
template int TArray<TEventConfidenceEffect>::Add(TEventConfidenceEffect const&);
// FUNCTION: SHH 0x105f1680 ?Erase@?$TArray@UTEventConfidenceEffect@@@@QAEXPAUTEventConfidenceEffect@@0@Z
template void TArray<TEventConfidenceEffect>::Erase(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f1770 ??$Destroy@PAUTEventConfidenceEffect@@@opt@@YAXPAUTEventConfidenceEffect@@0@Z
template void opt::Destroy<TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f2d40 ?Expand@?$TArray@UTEventConfidenceEffect@@@@AAEXH@Z
template void TArray<TEventConfidenceEffect>::Expand(int);
// FUNCTION: SHH 0x105f2de0 ?MoveToNewBuffer@?$TArray@UTEventConfidenceEffect@@@@AAEXXZ
template void TArray<TEventConfidenceEffect>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f2e60 ??$Add@PBUTEventConfidenceEffect@@@?$TArray@UTEventConfidenceEffect@@@@QAEXPBUTEventConfidenceEffect@@0@Z
template void TArray<TEventConfidenceEffect>::Add<TEventConfidenceEffect const*>(TEventConfidenceEffect const*, TEventConfidenceEffect const*);
// FUNCTION: SHH 0x105f3d50 ?SetAllocLength@?$TArray@UTEventConfidenceEffect@@@@QAEXH@Z
template void TArray<TEventConfidenceEffect>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3ec0 ?Allocate@?$TArray@UTEventConfidenceEffect@@@@CAPAUTEventConfidenceEffect@@H@Z
template TEventConfidenceEffect* TArray<TEventConfidenceEffect>::Allocate(int);

// FUNCTION: SHH 0x105f11e0 ??_G?$TArray@UTEventConfidenceEffect@@@@UAEPAXI@Z

// FUNCTION: SHH 0x105f04a0 ??0?$TArray@UTMovementControllerEntry@@@@QAE@XZ
template TArray<TMovementControllerEntry>::TArray();
// FUNCTION: SHH 0x105f0520 ??1?$TArray@UTMovementControllerEntry@@@@UAE@XZ
template TArray<TMovementControllerEntry>::~TArray();
// FUNCTION: SHH 0x105f0620 ??4?$TArray@UTMovementControllerEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TMovementControllerEntry>& TArray<TMovementControllerEntry>::operator=(TArray<TMovementControllerEntry> const&);
// FUNCTION: SHH 0x105f0700 ?OnHeapSwitch@?$TArray@UTMovementControllerEntry@@@@UAEXXZ
template void TArray<TMovementControllerEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0740 ?OnHeapReset@?$TArray@UTMovementControllerEntry@@@@UAEXXZ
template void TArray<TMovementControllerEntry>::OnHeapReset();
// FUNCTION: SHH 0x105f1220 ??_E?$TArray@UTMovementControllerEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f1820 ?Reset@?$TArray@UTMovementControllerEntry@@@@QAEXXZ
template void TArray<TMovementControllerEntry>::Reset();
// FUNCTION: SHH 0x105f18e0 ?Add@?$TArray@UTMovementControllerEntry@@@@QAEXABU1@@Z
template void TArray<TMovementControllerEntry>::Add(TArray<TMovementControllerEntry> const&);
// FUNCTION: SHH 0x105f1970 ?Add@?$TArray@UTMovementControllerEntry@@@@QAEHABUTMovementControllerEntry@@@Z
template int TArray<TMovementControllerEntry>::Add(TMovementControllerEntry const&);
// FUNCTION: SHH 0x105f1bd0 ?Erase@?$TArray@UTMovementControllerEntry@@@@QAEXPAUTMovementControllerEntry@@0@Z
template void TArray<TMovementControllerEntry>::Erase(TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f1ce0 ??$Destroy@PAUTMovementControllerEntry@@@opt@@YAXPAUTMovementControllerEntry@@0@Z
template void opt::Destroy<TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f34f0 ?Expand@?$TArray@UTMovementControllerEntry@@@@AAEXH@Z
template void TArray<TMovementControllerEntry>::Expand(int);
// FUNCTION: SHH 0x105f3590 ?MoveToNewBuffer@?$TArray@UTMovementControllerEntry@@@@AAEXXZ
template void TArray<TMovementControllerEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3610 ??$Add@PBUTMovementControllerEntry@@@?$TArray@UTMovementControllerEntry@@@@QAEXPBUTMovementControllerEntry@@0@Z
template void TArray<TMovementControllerEntry>::Add<TMovementControllerEntry const*>(TMovementControllerEntry const*, TMovementControllerEntry const*);
// STUB: SHH 0x105f4440 ?SetAllocLength@?$TArray@UTMovementControllerEntry@@@@QAEXH@Z // The array-growth body still reserves 28 additional stack bytes. // X360 _d 742/746 calls UninitializedCopy and Move; the TMovementControllerEntry copy ctor, dtor, operator=, MoveOpt and UninitializedCopy instances all match, so the 28 bytes are nested-trial reservations inside the declined Move/UninitializedCopy trials
template void TArray<TMovementControllerEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x105f45b0 ?Allocate@?$TArray@UTMovementControllerEntry@@@@CAPAUTMovementControllerEntry@@H@Z
template TMovementControllerEntry* TArray<TMovementControllerEntry>::Allocate(int);

// FUNCTION: SHH 0x105f0810 ??0?$TArray@W4EAIStance@@@@QAE@XZ
template TArray<EAIStance>::TArray();
// FUNCTION: SHH 0x105f0890 ??1?$TArray@W4EAIStance@@@@UAE@XZ
template TArray<EAIStance>::~TArray();
// FUNCTION: SHH 0x105f09a0 ??4?$TArray@W4EAIStance@@@@QAEAAU0@ABU0@@Z
template TArray<EAIStance>& TArray<EAIStance>::operator=(TArray<EAIStance> const&);
// FUNCTION: SHH 0x105f0a80 ?OnHeapSwitch@?$TArray@W4EAIStance@@@@UAEXXZ
template void TArray<EAIStance>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0ac0 ?OnHeapReset@?$TArray@W4EAIStance@@@@UAEXXZ
template void TArray<EAIStance>::OnHeapReset();
// FUNCTION: SHH 0x105f0ba0 ?Add@?$TArray@W4EAIStance@@@@QAEHABW4EAIStance@@@Z
template int TArray<EAIStance>::Add(EAIStance const&);
// FUNCTION: SHH 0x105f1260 ??_G?$TArray@W4EAIStance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f1d40 ?Reset@?$TArray@W4EAIStance@@@@QAEXXZ
template void TArray<EAIStance>::Reset();
// FUNCTION: SHH 0x105f1e10 ?Add@?$TArray@W4EAIStance@@@@QAEXABU1@@Z
template void TArray<EAIStance>::Add(TArray<EAIStance> const&);
// FUNCTION: SHH 0x105f1ea0 ?Erase@?$TArray@W4EAIStance@@@@QAEXPAW4EAIStance@@0@Z
template void TArray<EAIStance>::Erase(EAIStance*, EAIStance*);
// FUNCTION: SHH 0x105f1fa0 ?Expand@?$TArray@W4EAIStance@@@@AAEXH@Z
template void TArray<EAIStance>::Expand(int);
// FUNCTION: SHH 0x105f2040 ?MoveToNewBuffer@?$TArray@W4EAIStance@@@@AAEXXZ
template void TArray<EAIStance>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3650 ?SetAllocLength@?$TArray@W4EAIStance@@@@QAEXH@Z
template void TArray<EAIStance>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3870 ?Allocate@?$TArray@W4EAIStance@@@@CAPAW4EAIStance@@H@Z
template EAIStance* TArray<EAIStance>::Allocate(int);
// FUNCTION: SHH 0x105f38c0 ??$Add@PBW4EAIStance@@@?$TArray@W4EAIStance@@@@QAEXPBW4EAIStance@@0@Z
template void TArray<EAIStance>::Add<EAIStance const*>(EAIStance const*, EAIStance const*);

// FUNCTION: SHH 0x105f0cf0 ??0?$TArray@W4EAISensorType@@@@QAE@XZ
template TArray<EAISensorType>::TArray();
// FUNCTION: SHH 0x105f0d70 ??1?$TArray@W4EAISensorType@@@@UAE@XZ
template TArray<EAISensorType>::~TArray();
// FUNCTION: SHH 0x105f0e80 ??4?$TArray@W4EAISensorType@@@@QAEAAU0@ABU0@@Z
template TArray<EAISensorType>& TArray<EAISensorType>::operator=(TArray<EAISensorType> const&);
// FUNCTION: SHH 0x105f0f60 ?OnHeapSwitch@?$TArray@W4EAISensorType@@@@UAEXXZ
template void TArray<EAISensorType>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0fa0 ?OnHeapReset@?$TArray@W4EAISensorType@@@@UAEXXZ
template void TArray<EAISensorType>::OnHeapReset();
// FUNCTION: SHH 0x105f1080 ?Add@?$TArray@W4EAISensorType@@@@QAEHABW4EAISensorType@@@Z
template int TArray<EAISensorType>::Add(EAISensorType const&);
// FUNCTION: SHH 0x105f12a0 ??_G?$TArray@W4EAISensorType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f2110 ?Reset@?$TArray@W4EAISensorType@@@@QAEXXZ
template void TArray<EAISensorType>::Reset();
// FUNCTION: SHH 0x105f21e0 ?Add@?$TArray@W4EAISensorType@@@@QAEXABU1@@Z
template void TArray<EAISensorType>::Add(TArray<EAISensorType> const&);
// FUNCTION: SHH 0x105f2270 ?Erase@?$TArray@W4EAISensorType@@@@QAEXPAW4EAISensorType@@0@Z
template void TArray<EAISensorType>::Erase(EAISensorType*, EAISensorType*);
// FUNCTION: SHH 0x105f2370 ?Expand@?$TArray@W4EAISensorType@@@@AAEXH@Z
template void TArray<EAISensorType>::Expand(int);
// FUNCTION: SHH 0x105f2410 ?MoveToNewBuffer@?$TArray@W4EAISensorType@@@@AAEXXZ
template void TArray<EAISensorType>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3900 ?SetAllocLength@?$TArray@W4EAISensorType@@@@QAEXH@Z
template void TArray<EAISensorType>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3b20 ?Allocate@?$TArray@W4EAISensorType@@@@CAPAW4EAISensorType@@H@Z
template EAISensorType* TArray<EAISensorType>::Allocate(int);
// FUNCTION: SHH 0x105f3b70 ??$Add@PBW4EAISensorType@@@?$TArray@W4EAISensorType@@@@QAEXPBW4EAISensorType@@0@Z
template void TArray<EAISensorType>::Add<EAISensorType const*>(EAISensorType const*, EAISensorType const*);

// FUNCTION: SHH 0x105f2ba0 ??4?$TMap@IUTXMLCustomField@@@@QAEAAU0@ABU0@@Z
template TMap<unsigned int, TXMLCustomField>& TMap<unsigned int, TXMLCustomField>::operator=(TMap<unsigned int, TXMLCustomField> const&);
// FUNCTION: SHH 0x105f3bb0 ??0?$TMap@IUTXMLCustomField@@@@QAE@ABU0@@Z
template TMap<unsigned int, TXMLCustomField>::TMap(TMap<unsigned int, TXMLCustomField> const&);

// FUNCTION: SHH 0x105f3f10 ??$UninitializedCopy@PAUTEventConfidenceEffect@@PAU1@@opt@@YAXPAUTEventConfidenceEffect@@00@Z
template void opt::UninitializedCopy<TEventConfidenceEffect*, TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f4380 ??$UninitializedCopy@PAUTXMLCustomField@@PAU1@@opt@@YAXPAUTXMLCustomField@@00@Z
template void opt::UninitializedCopy<TXMLCustomField*, TXMLCustomField*>(TXMLCustomField*, TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f4600 ??$UninitializedCopy@PAUTMovementControllerEntry@@PAU1@@opt@@YAXPAUTMovementControllerEntry@@00@Z
template void opt::UninitializedCopy<TMovementControllerEntry*, TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f4750 ??$Move@PAUTXMLCustomField@@PAU1@@opt@@YAXPAUTXMLCustomField@@00@Z
template void opt::Move<TXMLCustomField*, TXMLCustomField*>(TXMLCustomField*, TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f4820 ??$MoveOpt@PAUTEventConfidenceEffect@@PAU1@@detail@opt@@YAXPAUTEventConfidenceEffect@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TEventConfidenceEffect*, TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*, TEventConfidenceEffect*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x105f4910 ??$MoveOpt@PAUTMovementControllerEntry@@PAU1@@detail@opt@@YAXPAUTMovementControllerEntry@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TMovementControllerEntry*, TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*, TMovementControllerEntry*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x105f1610 ??1TEventConfidenceEffect@@QAE@XZ
// FUNCTION: SHH 0x105f2700 ??1TXMLCustomFieldContainer@@QAE@XZ
// FUNCTION: SHH 0x105f2a10 ??1TMovementControllerEntry@@QAE@XZ
// FUNCTION: SHH 0x105f3240 ??1TXMLCustomField@@QAE@XZ
// FUNCTION: SHH 0x105f3cc0 ??_GTXMLCustomField@@QAEPAXI@Z

// Compiler-generated in this object (no PDB lines):
// FUNCTION: SHH 0x105f24e0 ??0TEventConfidenceEffect@@QAE@ABU0@@Z
// FUNCTION: SHH 0x105f2590 ??4TEventConfidenceEffect@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x105f25f0 ??0TMovementControllerEntry@@QAE@ABU0@@Z
// FUNCTION: SHH 0x105f2ae0 ??4TMovementControllerEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x105f32b0 ??0TXMLCustomField@@QAE@ABU0@@Z
// FUNCTION: SHH 0x105f46c0 ??4TXMLCustomField@@QAEAAU0@ABU0@@Z
