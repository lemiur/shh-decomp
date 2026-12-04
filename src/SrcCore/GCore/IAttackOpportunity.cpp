#include "IAttackOpportunity.h"
#include "GObjects/InstanceManager.h"
#include "IAIHintRegion.h"
















































INSTANCE_IMPLEMENT(IAttackOpportunity, IAIHint) // FUNCTION: SHH 0x106bd520 // FUNCTION: SHH 0x106bd530 // FUNCTION: SHH 0x106bd540 // FUNCTION: SHH 0x106bd550 // FUNCTION: SHH 0x106bd560



















IAttackOpportunity::IAttackOpportunity() : m_eMode(MODE_AttackObject), m_usageFlags(USAGE_NoFlags), m_fAttackerRangeToEnemy(FLT_MAX), m_fFOVToEnemy(360.0f), m_fFOVToAttacker(360.0f), m_pAttackObj(0), m_fAttackObjRangeToEnemy(240.0f), m_pAttackerInRegion(0), m_pEnemyInRegion(0), m_vVisibilityPos(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x106bd5a0
{
	m_eUrgency = MOVEURGENCY_Run;


}

IAttackOpportunity::~IAttackOpportunity() // FUNCTION: SHH 0x106bd6b0
{

}









bool IAttackOpportunity::Init() // STUB: SHH 0x106bd6d0
{
	// Recover the attacker/target field-of-view initialization.

	return false;












}









void IAttackOpportunity::InitInLevel() // STUB: SHH 0x106bd7e0
{
	// Recover the attack-object visibility setup.













}













bool IAttackOpportunity::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // STUB: SHH 0x106bd8c0
{







	// Recover range, facing and visibility checks.
	return false;














































































































}









void IAttackOpportunity::Prop_Serialize() // STUB: SHH 0x106bdde0
{
	// Recover the attack opportunity property descriptors.






























}

void IAttackOpportunity::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x106be1b0
{
	// Recover the editor marker and linked region draws.



















}

const char* IAttackOpportunity::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106be600
{
	return "ai_attackopportunity";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106beb80 ??_GIAttackOpportunity@@UAEPAXI@Z
// FUNCTION: SHH 0x106befd0 ??_E?$TScriptDefTemplate@UIAttackOpportunity@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106bec80 ?CreateInstance@?$TScriptDefTemplate@UIAttackOpportunity@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bee00 ?GetTypeInfo@?$TScriptDefTemplate@UIAttackOpportunity@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bee30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAttackOpportunity@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x106bebc0 ??$Prop_AddInstPtr@UIAIHintRegion@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIAIHintRegion@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IAIHintRegion>(const char*, IInstancePtr<IAIHintRegion>&, unsigned short);
