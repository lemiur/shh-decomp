#include "IInterestPoint.h"
#include "GObjects/InstanceManager.h"
#include "AIDatabase.h"























INSTANCE_IMPLEMENT(IInterestPoint, IAIHint) // FUNCTION: SHH 0x106c4dd0 // FUNCTION: SHH 0x106c4de0 // FUNCTION: SHH 0x106c4df0 // FUNCTION: SHH 0x106c4e00 // FUNCTION: SHH 0x106c4e10










IInterestPoint::IInterestPoint() // FUNCTION: SHH 0x106c4e50
{
	m_eHintType = HINTTYPE_InterestPoint;
	m_bObeyFacing = true;
}

IInterestPoint::~IInterestPoint() // FUNCTION: SHH 0x106c4ed0
{

}

void IInterestPoint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c4f30
{
	Parent::HandleUseComplete(pAI);
}

void IInterestPoint::Prop_Serialize() // STUB: SHH 0x106c4f50 // Resolve the retail property serializer frame.
{
	Parent::Prop_Serialize();
	const TArray<TIDString>& types = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->GetInterestPointTypes();
	GetClassScriptDef()->Prop_AddDrpIDStr("Interest Point Type", m_interestPointType, 0x40, types);

}









void IInterestPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106c4fb0
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IInterestPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c4fd0
{
	return "InterestPoints";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106c51a0 ??_EIInterestPoint@@UAEPAXI@Z
// FUNCTION: SHH 0x106c5530 ??_E?$TScriptDefTemplate@UIInterestPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c51e0 ?CreateInstance@?$TScriptDefTemplate@UIInterestPoint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106c5360 ?GetTypeInfo@?$TScriptDefTemplate@UIInterestPoint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106c5390 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInterestPoint@@@@MAEPAUIInstance@@XZ
