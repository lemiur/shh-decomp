#include "IAIHintRegion.h"
#include "GObjects/InstanceManager.h"
























INSTANCE_IMPLEMENT(IAIHintRegion, IAIHint) // FUNCTION: SHH 0x106b8a00 // FUNCTION: SHH 0x106b8a10 // FUNCTION: SHH 0x106b8a20 // FUNCTION: SHH 0x106b8a30 // FUNCTION: SHH 0x106b8a40















IAIHintRegion::IAIHintRegion() : m_eBoundType(HINTBOUND_Box), m_fWidth(24.0f), m_fHeight(24.0f), m_fDepth(24.0f) // FUNCTION: SHH 0x106b8a80
{
	m_fOffset = 72.0f;
	m_bObeyFacing = false;
	m_bAlignToGround = false;
	m_eHintType = HINTTYPE_GenericRegion;
	m_vUsePosition.Set(0.0f, 0.0f, 0.0f);
	m_vGroundPosition.Set(0.0f, 0.0f, 0.0f);



}

IAIHintRegion::~IAIHintRegion() // FUNCTION: SHH 0x106b8b90
{

}










void IAIHintRegion::InitInLevel() // STUB: SHH 0x106b8bb0
{
	// Recover projection onto the nav mesh and the region use positions.























}

const TVector& IAIHintRegion::GetHintUsePosition(TAI* pAI) // FUNCTION: SHH 0x106b8e10
{
	return m_vGroundPosition;
}









void IAIHintRegion::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x106b8e30
{
	Parent::SerializeProperties(aArchive);
}

void IAIHintRegion::Prop_Serialize() // STUB: SHH 0x106b8e50
{
	// Recover the region-specific property descriptors.







}









void IAIHintRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x106b8fa0
{
	// Requires TInstRenderDataAIRegionHandler and editor draw data.




}

const char* IAIHintRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106b9040
{
	return "AIRegion";
}














// STUB: SHH 0x106b9050 // Requires the TInstRenderDataHandler editor type.





























































// STUB: SHH 0x106b9b80 // Requires the TInstRenderDataHandler editor type.











































































void IAIHintRegion::RenderDebug() // STUB: SHH 0x106ba0d0
{
	// Recover the box and cylinder debug draws.
























}

bool IAIHintRegion::PointInRegion(const TVector& vPoint, float fBloat) // STUB: SHH 0x106ba360
{









	// Recover the box and cylinder point containment checks.



	return false;





































}

void IAIHintRegion::GetAABB(TBoundBox& AABB) // STUB: SHH 0x106ba7e0
{








	// Recover the rotated region bounds.





















}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106bb5f0 ??_EIAIHintRegion@@UAEPAXI@Z
// STUB: SHH 0x106bb630 ??_GTInstRenderDataAIRegionHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x106bb9c0 ??_E?$TScriptDefTemplate@UIAIHintRegion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106bb670 ?CreateInstance@?$TScriptDefTemplate@UIAIHintRegion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bb7f0 ?GetTypeInfo@?$TScriptDefTemplate@UIAIHintRegion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bb820 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAIHintRegion@@@@MAEPAUIInstance@@XZ
