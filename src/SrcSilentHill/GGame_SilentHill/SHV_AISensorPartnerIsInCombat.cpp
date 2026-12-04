#include "SHV_AISensorPartnerIsInCombat.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIGoalBase.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
































TAISensorPartnerIsInCombat::TAISensorPartnerIsInCombat() // FUNCTION: SHH 0x10dfedd0
{
	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);
}









bool TAISensorPartnerIsInCombat::UpdateSensor() // STUB: SHH 0x10dfee00
{
	// Pending the partner combat state query.
	return false;





























}









void TAISensorPartnerIsInCombat::CreateFleeDesire() // FUNCTION: SHH 0x10dfef40
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact)
	{
		pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
		pFact->SetDesireType(DESIRE_Flee, 1.0f);
		m_nFleeDesireMemFactID = pFact->GetFactID();
	}
}









void TAISensorPartnerIsInCombat::ClearFleeDesire() // FUNCTION: SHH 0x10dff040
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);

	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);

	if (m_pAI->GetBrain()->Get_CurrentGoal() &&
		m_pAI->GetBrain()->Get_CurrentGoal()->GetGoalType() == GOALTYPE_Flee)
	{
		m_pAI->GetBrain()->Set_SelectAction(true);
	}
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10dff250 ??_ETAISensorPartnerIsInCombat@@UAEPAXI@Z
