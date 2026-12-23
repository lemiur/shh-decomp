#include "SHV_AISensorPartnerIsInCombat.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIGoalBase.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AITools.h"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include "GO.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"

























TAISensorPartnerIsInCombat::TAISensorPartnerIsInCombat() // FUNCTION: SHH 0x10dfedd0
{
	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);
}









bool TAISensorPartnerIsInCombat::UpdateSensor() // FUNCTION: SHH 0x10dfee00
{
	bool bIsInCombat = false;
	unsigned int hPartner = m_pAI->GetBrain()->Get_PrimaryPartner();
	if (!hPartner)
	{
		if (!TAITools::ShouldAttack(m_pAI, TGO::GetPlayer()->GetID(), true))
		{
			hPartner = TGO::GetPlayer()->GetID();
		}
	}

	if (hPartner)
	{
		ICharacter* pPartnerChar = TAITools::FastCharacterCast(hPartner);
		if (pPartnerChar)
		{
			static TIDString s_idsIsInCombat = TIDStringLiteral("IsInCombat");
			pPartnerChar->m_script->Script_ExecuteScript(s_idsIsInCombat, &bIsInCombat);
		}
	}

	if (bIsInCombat)
		CreateFleeDesire();
	else
		ClearFleeDesire();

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
