#include "ICoverHint.h"
#include "GObjects/InstanceManager.h"
#include "StdMathBound.h"
#include "GObjects/AI.h"
#include "AIWorldState.h"































INSTANCE_IMPLEMENT(ICoverHint, IAIHint) // FUNCTION: SHH 0x106c15e0 // FUNCTION: SHH 0x106c15f0 // FUNCTION: SHH 0x106c1600 // FUNCTION: SHH 0x106c1610 // FUNCTION: SHH 0x106c1620 // Script registration and instance size await matching.





















ICoverHint::ICoverHint() // FUNCTION: SHH 0x106c1660 // Default values and derived layout await byte verification.
	: m_fAfterUseAvoidForTime(0.0f), m_fSafetyRadius(144.0f), m_fFOV(120.0f),
	  m_coverFlags(COVERFLAG_Over), m_bAllowStanding(false), m_fLastVisTestTime(0.0f),
	  m_hLastVisTestCharacter(0), m_bLastVisTestResult(false), m_fWidth(45.0f), m_bAllowAsFlank(true)
{
	m_eHintType = HINTTYPE_CoverPoint;
	m_eUrgency = MOVEURGENCY_Run;
	m_fOffset = 12.0f;
	m_bObeyFacing = true;

	if (m_bAllowStanding)
		m_coverFlags |= COVERFLAG_Standing;
}

ICoverHint::~ICoverHint() // FUNCTION: SHH 0x106c1770 // The derived vtable and base destructor call await matching.
{
}

bool ICoverHint::Init() // FUNCTION: SHH 0x106c1790 // The base Init call awaits matching.
{
	return IAIHint::Init();
}

void ICoverHint::InitInLevel() // FUNCTION: SHH 0x106c17b0
{
	Parent::InitInLevel();



	if (m_coverFlags & COVERFLAG_AutoDetermineFlags)
		CalculateCoverFlags();





	if (!m_coverFlags)
	{
		m_bUseAutonomously = false;

		Warning(WARNING_LevelDesign, TString("Cover point %d has no cover flags specified, and will not be considered for cover.", GetID()));
	}
}


void ICoverHint::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106c18c0
{
	Parent::HandleArrival(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_Uncovered);
}

void ICoverHint::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106c1900
{
	Parent::HandleDeparture(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_None);
	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);
}

void ICoverHint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c1970
{
	Parent::HandleUseComplete(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, id);
	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_Covered);
}









































void ICoverHint::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x106c1c20 // Retail's empty override awaits matching.
{








}










































































































































































































































































































































































































































void ICoverHint::GetRenderBox(TBoundBox& box) // FUNCTION: SHH 0x106c3320 // The aligned vector temporaries await matching.
{
	float fHeight = (m_coverFlags & COVERFLAG_Standing) ? 80.0f : 32.0f;


	TVector vMin(static_cast<float>(-m_fWidth * 0.5), 0.0f, 24.0f);
	TVector vMax(static_cast<float>(m_fWidth * 0.5), fHeight, 28.0f);
	box.AddPoint(vMin);
	box.AddPoint(vMax);
}






























const char* ICoverHint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c3730 // The sprite string referent awaits matching.
{
	return "Cover";
}



// STUB: SHH 0x106c19e0 ?Prop_Serialize@ICoverHint@@UAEXXZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c1c30 ?IsTacticallyValid@ICoverHint@@UAE_NPAUTAI@@PBUTHintUsageRequest@@PAUTHintUsageResponse@@W4EAITacticsStrictnessLevel@@@Z // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c26f0 ?GetUsageParams@ICoverHint@@UAE_NPAUTAI@@ABUTHintUsageRequest@@AAUTHintUsageResponse@@@Z // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c2820 ?CalculateCoverFlags@ICoverHint@@IAEXXZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c2c40 ?GetFavoredDirection@ICoverHint@@IAEXPAUTAI@@PBUTHintUsageRequest@@PBUTHintUsageResponse@@AA_N33@Z // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c2e30 ?RenderDebug@ICoverHint@@UAEXXZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c3420 ?SlayEd_QueryDrawInfo@ICoverHint@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4030 ??_EICoverHint@@UAEPAXI@Z // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c4070 ?GetTypeInfo@TInstRenderDataFOV@@UBE?AUTTypeInfoPrim@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c40a0 ?IsTypeOf@TInstRenderDataFOV@@UBE_NUTTypeInfoPrim@@@Z // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c4120 ?GetParentTypeInfo@TInstRenderDataFOV@@UBE?AUTTypeInfoPrim@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c4150 ?GetTypeName@TInstRenderDataFOV@@UAEPBDXZ // The hint behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x106c4170 ??_GTInstRenderDataFOV@@UAEPAXI@Z // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c41b0 ?CreateInstance@?$TScriptDefTemplate@UICoverHint@@@@UAEPAUIInstance@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4330 ?GetTypeInfo@?$TScriptDefTemplate@UICoverHint@@@@UAE?AUTTypeInfoPrim@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4360 ?CreateDefaultInstance@?$TScriptDefTemplate@UICoverHint@@@@MAEPAUIInstance@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4500 ??_E?$TScriptDefTemplate@UICoverHint@@@@UAEPAXI@Z // The hint behavior, property bindings or generated body needs retail verification.
