#include "XMLHeader.h"
#include "AISensorAttackOpportunities.h"
#include "AIWorldState.h"
#include "StdDynArray.hpp"
#include "GObjects/GO.h"
#include "IAttackOpportunity.h"
#include "AIWorkingMemory.h"
#include "AI.h"
#include "AIBrain.h"
#include "ICharacter.h"





















// Starts without a remembered target.
TAISensorAttackOpportunities::TAISensorAttackOpportunities() : m_hTargetWhenUpdated(0) // FUNCTION: SHH 0x1068c2a0
{

}






// Replaces the AI's remembered attack opportunities by all those in the level that it can use now and that make
// tactical sense. Returns true if any of those looked at needs a line-of-sight test, which makes the update
// expensive.
bool TAISensorAttackOpportunities::UpdateSensor() // FUNCTION: SHH 0x1068c2d0
{


	bool bExpensive = false;

	static TArray<IObject*> dAttackOps;
	dAttackOps.Reserve(32);
	dAttackOps.Clear();

	TProximity proximity;
	TGO::List_GetNearObject(dAttackOps, proximity, IAttackOpportunity::GetClassScriptDef(), true, (unsigned int)-1, false);



	TAIWMFact* pHintFact = 0;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Hint, 1.0f);
	factQuery.SetHintType(HINTTYPE_AttackOpportunity, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);




	for (IObject** itOp = dAttackOps.Begin(); itOp != dAttackOps.End(); ++itOp)
	{
		IObject* pObject = *itOp;
		if (pObject)
		{
			IAttackOpportunity* pAttackOp = static_cast<IAttackOpportunity*>(pObject);



			bExpensive = bExpensive || ((pAttackOp->GetUsageFlags() & (IAttackOpportunity::USAGE_RequiresLOSToAttacker | IAttackOpportunity::USAGE_RequiresLOSToEnemy)) > 0);




			if (!pAttackOp->ValidForCharacter(m_pAI->m_pCharacter) || !pAttackOp->IsTacticallyValid(m_pAI, 0, 0, (EAITacticsStrictnessLevel)2))
			{
				continue;
			}




			pHintFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Hint);
			if (pHintFact)
			{
				pHintFact->SetHintType(HINTTYPE_AttackOpportunity, 1.0f);
				pHintFact->SetTargetObject(pObject->GetID(), 1.0f);
				pHintFact->SetPos(pObject->Mtx_GetPosition(), 1.0f);
			}


			m_hTargetWhenUpdated = m_pAI->GetBrain()->Get_TargetObject();
		}
	}

	return bExpensive;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068c6b0 ??_GTAISensorAttackOpportunities@@UAEPAXI@Z

// FUNCTION: SHH 0x1068c6a0 ?DestimulateSensor@TAISensorBase@@UAEXXZ
