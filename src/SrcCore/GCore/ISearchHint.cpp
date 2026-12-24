#include "ISearchHint.h"
#include "InstanceManager.h"
#include <math.h>
#include "TInstRenderData.h"
#include "StdMem_Track.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AI.h"
#include "VariableOperationNames.h"








INSTANCE_IMPLEMENT(ISearchHint, IAIHint) // FUNCTION: SHH 0x106d2ad0 // FUNCTION: SHH 0x106d2ae0 // FUNCTION: SHH 0x106d2af0 // FUNCTION: SHH 0x106d2b00 // FUNCTION: SHH 0x106d2b10














const double DEGREES_TO_RADIANS = 0.01745329238474369;




// Starts as a search point whose direction characters obey. By default the target must have been out of sight
// for 5 seconds if the AI is in cover, or for 1 second if not, and be within 240 units of the hint.
ISearchHint::ISearchHint() : m_fLostTargetFOV(0.0f), m_fLostTargetFOVDot(0.0f), m_fTargetLostTimeCovered(5.0f), m_fTargetLostTimeExposed(1.0f), m_fMinTravelDistance(48.0f), m_fMinDistanceFromTarget(0.0f), m_fMaxDistanceFromTarget(240.0f) // FUNCTION: SHH 0x106d2b50
{
	m_eHintType = HINTTYPE_Search;
	m_bObeyFacing = true;
}
// Nothing to release beyond the members.
ISearchHint::~ISearchHint() // FUNCTION: SHH 0x106d2c10
{

}








// Precomputes the cosine of half the field of view, which IsTacticallyValid compares with.
bool ISearchHint::Init() // FUNCTION: SHH 0x106d2c30
{
	if (!Parent::Init())

		return false;


	if (m_fLostTargetFOV > 0.0)

		m_fLostTargetFOVDot = cosf(float(m_fLostTargetFOV * DEGREES_TO_RADIANS * 0.5));


	return true;
}








// Adds nothing to what every hint does on arrival.
void ISearchHint::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106d2cb0
{
	Parent::HandleArrival(pAI);
}








// Adds nothing to what every hint does at the end of its use.
void ISearchHint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106d2cd0
{
	Parent::HandleUseComplete(pAI);
}





// Returns true if this is a good place to search for a target that has been out of sight long enough. The hint
// must lie less than 90 degrees off the target's direction, not too close to the AI, not too far from the
// target and, if a field of view is set, face the place where the target was last seen. "Min. Distance From
// Target" is not used; the travel distance takes its place.
bool ISearchHint::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106d2cf0
{



	if (!Parent::IsTacticallyValid(pAI, pRequest, pResponse, TACTICS_Standard))
	{
		return false;
	}

	const TVector& vHintPos = GetHintUsePosition(pAI);




	if (!pAI->GetBrain()->Get_TargetObject() && pAI->GetBrain()->Get_TargetLastVisibleTime() > 0.0)
	{
		return false;
	}



	if (m_fLostTargetFOV > 0.0)
	{
		TVector vDirToLostPos = (pAI->GetBrain()->Get_TargetLastVisiblePosition() - GetHintUsePosition(pAI)).Normal();
		if ((vDirToLostPos ^ Facing()) < m_fLostTargetFOVDot)
		{
			return false;
		}
	}

	float fTargetInvisibleTime = TAITools::GetElapsedTime() - pAI->GetBrain()->Get_TargetLastVisibleTime();
	IAIHint* pCurrentHint = pAI->GetCurrentHint(true);




	float fRequiredLostTime = pCurrentHint && pCurrentHint->IsCombatHint() ? m_fTargetLostTimeCovered : m_fTargetLostTimeExposed;

	if (fRequiredLostTime > 0.0 && fTargetInvisibleTime < fRequiredLostTime)
	{
		return false;

	}





	TVector vMeToHint = vHintPos - pAI->GetPosition();
	TVector vToTarget = pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition();

	if ((vMeToHint ^ vToTarget) < 0.4)
	{
		return false;
	}



	float fDistFromSearchHintSq = vMeToHint.LengthSquared();
	if (fDistFromSearchHintSq < m_fMinTravelDistance * m_fMinTravelDistance)
	{
		return false;
	}



	TVector vHintToTarget = vHintPos - pAI->GetBrain()->Get_TargetPosition();
	float fHintToTargetSq = vHintToTarget.LengthSquared();
	// Retail uses the travel minimum for the target distance as well.
	if (fHintToTargetSq < m_fMinTravelDistance * m_fMinTravelDistance || fHintToTargetSq > m_fMaxDistanceFromTarget * m_fMaxDistanceFromTarget)
	{
		return false;
	}

	return true;
}







// Exposes the limits for using the hint: field of view, distances to the target and to the AI, and how long the
// target must have been out of sight in cover and in the open.
void ISearchHint::Prop_Serialize() // FUNCTION: SHH 0x106d3050
{
	Parent::Prop_Serialize();



	GetClassScriptDef()->Prop_AddFlt("Target FOV", m_fLostTargetFOV, 0, 0.0f, FLT_MAX)->SetHelpText("If non-zero, the last known target position must be within this FOV, based on the hint's facing.")->nSlayEdPropType = 2;


	GetClassScriptDef()->Prop_AddFlt("Min. Distance From Target", m_fMinDistanceFromTarget, 0, 0.0f, FLT_MAX)->SetHelpText("If the hint's range to the last known target position is LESS than this value, the hint is ignored.");


	GetClassScriptDef()->Prop_AddFlt("Max. Distance From Target", m_fMaxDistanceFromTarget, 0, 0.0f, FLT_MAX)->SetHelpText("If the hint's range to the last known target position is GREATER than this value, the hint is ignored.");


	GetClassScriptDef()->Prop_AddFlt("Target Lost Time When Exposed", m_fTargetLostTimeExposed, 0, 0.0f, FLT_MAX)->SetHelpText("If non-zero, and the AI is NOT IN cover, the target must have been out of sight for at least this amount of time before this search hint is valid.");


	GetClassScriptDef()->Prop_AddFlt("Target Lost Time When Covered", m_fTargetLostTimeCovered, 0, 0.0f, FLT_MAX)->SetHelpText("If non-zero, and the AI is IN cover, the target must have been out of sight for at least this amount of time before this search hint is valid.");


	GetClassScriptDef()->Prop_AddFlt("Min. Travel Distance", m_fMinTravelDistance, 0, 0.0f, FLT_MAX)->SetHelpText("If non-zero, the AI will not select this search hint if he's already within this radius of it.");
}
// Also shows the hint's direction if it has a field of view but characters need not obey its facing.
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
