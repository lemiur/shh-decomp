#include "IFleeToRegion.h"
#include "GObjects/InstanceManager.h"
#include "AIHintDefines.h"






















INSTANCE_IMPLEMENT(IFleeToRegion, IAIHintRegion) // FUNCTION: SHH 0x106c4550 // FUNCTION: SHH 0x106c4560 // FUNCTION: SHH 0x106c4570 // FUNCTION: SHH 0x106c4580 // FUNCTION: SHH 0x106c4590






IFleeToRegion::IFleeToRegion() // FUNCTION: SHH 0x106c45d0
{
	m_eHintType = HINTTYPE_FleeToRegion;
	m_eUrgency = MOVEURGENCY_Run;
	m_fOffset = 8.0f;
	m_fWidth = 60.0f;
	m_fHeight = 36.0f;
	m_fDepth = 60.0f;
	m_bObeyFacing = true;

}

IFleeToRegion::~IFleeToRegion() // FUNCTION: SHH 0x106c4660
{

}






bool IFleeToRegion::Init() // FUNCTION: SHH 0x106c4680
{
	if (!Parent::Init())
		return false;
	return true;



}







void IFleeToRegion::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106c46a0
{
	Parent::HandleArrival(pAI);
}







void IFleeToRegion::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106c46c0
{
	Parent::HandleDeparture(pAI);
}






void IFleeToRegion::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c46e0
{
	Parent::HandleUseComplete(pAI);
}







void IFleeToRegion::Prop_Serialize() // FUNCTION: SHH 0x106c4700
{
	Parent::Prop_Serialize();
}







bool IFleeToRegion::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106c4720
{
	if (!Parent::IsTacticallyValid(pAI, pRequest, pResponse, TACTICS_Standard))
		return false;
	return true;







}








bool IFleeToRegion::GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response) // FUNCTION: SHH 0x106c4750
{
	response.m_coverFlags = 0;
	response.m_coverSlot = 0;
	GetRandomPosition(response.m_vPosition);
	response.m_fOffset = GetOffset();
	return true;

}








bool IFleeToRegion::GetRandomPosition(TVector& vPosition) // FUNCTION: SHH 0x106c47a0
{
	vPosition = Mtx_GetWorld().rl;
	return true;



}






void IFleeToRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106c47e0
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IFleeToRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c4800
{
	return "Cover";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106c49f0 ??_GIFleeToRegion@@UAEPAXI@Z
// FUNCTION: SHH 0x106c4d80 ??_E?$TScriptDefTemplate@UIFleeToRegion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c4a30 ?CreateInstance@?$TScriptDefTemplate@UIFleeToRegion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106c4bb0 ?GetTypeInfo@?$TScriptDefTemplate@UIFleeToRegion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106c4be0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFleeToRegion@@@@MAEPAUIInstance@@XZ
