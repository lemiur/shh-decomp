#include "ISearchHint.h"
#include "InstanceManager.h"
#include <math.h>
#include "TInstRenderData.h"
#include "StdMem_Track.h"












INSTANCE_IMPLEMENT(ISearchHint, IAIHint) // FUNCTION: SHH 0x106d2ad0 // FUNCTION: SHH 0x106d2ae0 // FUNCTION: SHH 0x106d2af0 // FUNCTION: SHH 0x106d2b00 // FUNCTION: SHH 0x106d2b10














const double DEGREES_TO_RADIANS = 0.01745329238474369;






ISearchHint::ISearchHint() : m_fLostTargetFOV(0.0f), m_fLostTargetFOVDot(0.0f), m_fTargetLostTimeCovered(5.0f), m_fTargetLostTimeExposed(1.0f), m_fMinTravelDistance(48.0f), m_fMinDistanceFromTarget(0.0f), m_fMaxDistanceFromTarget(240.0f) // FUNCTION: SHH 0x106d2b50
{
	m_eHintType = HINTTYPE_Search;
	m_bObeyFacing = true;
}

ISearchHint::~ISearchHint() // FUNCTION: SHH 0x106d2c10
{

}









bool ISearchHint::Init() // FUNCTION: SHH 0x106d2c30
{
	if (!Parent::Init())

		return false;


	if (m_fLostTargetFOV > 0.0)

		m_fLostTargetFOVDot = cosf(float(m_fLostTargetFOV * DEGREES_TO_RADIANS * 0.5));


	return true;
}









void ISearchHint::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106d2cb0
{
	Parent::HandleArrival(pAI);
}









void ISearchHint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106d2cd0
{
	Parent::HandleUseComplete(pAI);
}









bool ISearchHint::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // STUB: SHH 0x106d2cf0 // Needs the distance, visibility and lost-target checks.
{



	// Needs the distance, visibility and lost-target checks.





































































	return false;
}









void ISearchHint::Prop_Serialize() // STUB: SHH 0x106d3050 // Needs the search hint property bindings.
{
	// Needs the search hint property bindings.



















}

void ISearchHint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d3200
{
	Parent::SlayEd_QueryDrawInfo(dList);



	if (!m_bObeyFacing && m_fLostTargetFOV > 0.0)
	{
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));

	}


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d3660 ??_GISearchHint@@UAEPAXI@Z
// FUNCTION: SHH 0x106d36a0 ?CreateInstance@?$TScriptDefTemplate@UISearchHint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d3820 ?GetTypeInfo@?$TScriptDefTemplate@UISearchHint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106d3850 ?CreateDefaultInstance@?$TScriptDefTemplate@UISearchHint@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d39f0 ??_E?$TScriptDefTemplate@UISearchHint@@@@UAEPAXI@Z
