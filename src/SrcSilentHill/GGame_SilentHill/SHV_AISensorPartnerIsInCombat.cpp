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
























// Starts without a remembered wish to flee.
TAISensorPartnerIsInCombat::TAISensorPartnerIsInCombat() // FUNCTION: SHH 0x10dfedd0
{
	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);
}







// Makes the AI want to flee while its partner is in combat, and drops the wish afterwards. Without a primary
// partner, the player counts as the partner unless the AI is hostile to the player.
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








// Stores a wish to flee in the AI's memory, unless there is one already.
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








// Removes the wish to flee from the AI's memory. An AI that is fleeing chooses its next action again.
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
