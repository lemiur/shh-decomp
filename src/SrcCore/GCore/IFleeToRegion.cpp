#include "IFleeToRegion.h"
#include "InstanceManager.h"
#include "AIHintDefines.h"






















INSTANCE_IMPLEMENT(IFleeToRegion, IAIHintRegion) // FUNCTION: SHH 0x106c4550 // FUNCTION: SHH 0x106c4560 // FUNCTION: SHH 0x106c4570 // FUNCTION: SHH 0x106c4580 // FUNCTION: SHH 0x106c4590




// Starts as a box of 60 by 60 units, 36 units high, that characters run to. They turn in its direction on
// arrival.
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
// Nothing to release beyond the members.
IFleeToRegion::~IFleeToRegion() // FUNCTION: SHH 0x106c4660
{

}





// Does only what every hint region does.
bool IFleeToRegion::Init() // FUNCTION: SHH 0x106c4680
{
	if (!Parent::Init())
		return false;
	return true;



}






// Adds nothing to what every hint does on arrival.
void IFleeToRegion::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106c46a0
{
	Parent::HandleArrival(pAI);
}






// Adds nothing to what every hint does when the AI leaves.
void IFleeToRegion::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106c46c0
{
	Parent::HandleDeparture(pAI);
}





// Adds nothing to what every hint does at the end of its use.
void IFleeToRegion::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c46e0
{
	Parent::HandleUseComplete(pAI);
}






// Adds no settings to those of a hint region.
void IFleeToRegion::Prop_Serialize() // FUNCTION: SHH 0x106c4700
{
	Parent::Prop_Serialize();
}





// Checks the region like any other hint. The strictness makes no difference, because the check of the base
// class ignores it.
bool IFleeToRegion::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106c4720
{
	if (!Parent::IsTacticallyValid(pAI, pRequest, pResponse, TACTICS_Standard))
		return false;
	return true;







}







// Sends the AI to the origin of the region, without cover information. Always returns true.
bool IFleeToRegion::GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response) // FUNCTION: SHH 0x106c4750
{
	response.m_coverFlags = 0;
	response.m_coverSlot = 0;
	GetRandomPosition(response.m_vPosition);
	response.m_fOffset = GetOffset();
	return true;

}







// Returns the origin of the region, which is not random in spite of the name. Always returns true.
bool IFleeToRegion::GetRandomPosition(TVector& vPosition) // FUNCTION: SHH 0x106c47a0
{
	vPosition = Mtx_GetWorld().rl;
	return true;



}





// Shows the same as every hint region.
void IFleeToRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106c47e0
{
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Uses the cover icon in the editor.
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
