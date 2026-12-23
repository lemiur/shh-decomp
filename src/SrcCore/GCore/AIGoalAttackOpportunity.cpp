#include "AIGoalAttackOpportunity.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "IAttackOpportunity.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"




























// Starts without an attack opportunity.
TAIGoalAttackOpportunity::TAIGoalAttackOpportunity() : m_pAttackOpportunity(0), m_hPrimaryTarget(0), m_hAttackObj(0) // FUNCTION: SHH 0x10685060
{

}







// Relevant while the AI remembers an attack opportunity, such as an object worth destroying near the enemy. It
// stays with the current one for as long as that still exists.
void TAIGoalAttackOpportunity::CalculateGoalRelevance() // FUNCTION: SHH 0x106850a0
{


	if (m_pAI->GetBrain()->Get_CurrentGoal() == this)
	{
		if (!OpportunityStillExists())
		{

			ClearGoalRelevance();
			return;
		}
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}



	m_pAttackOpportunity = FindBestAttackOpportunity();
	if (m_pAttackOpportunity)
	{
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
		return;
	}

	ClearGoalRelevance();
}
// Asks for a new plan once the opportunity is gone.
bool TAIGoalAttackOpportunity::ReplanRequired() // FUNCTION: SHH 0x10685180
{
	if (!OpportunityStillExists())
		return true;
	return false;





}







// Remembers the current enemy. If the opportunity is an object to attack, that object becomes the AI's scripted
// target.
void TAIGoalAttackOpportunity::ActivateGoal() // FUNCTION: SHH 0x106851a0
{
	Parent::ActivateGoal();






	m_hPrimaryTarget = m_pAI->GetBrain()->Get_TargetObject();

	if (m_pAttackOpportunity && m_pAttackOpportunity->GetMode() == IAttackOpportunity::MODE_AttackObject)
	{
		m_pAI->GetBrain()->Set_ScriptedTargetObject(m_pAttackOpportunity->GetAttackObject()->GetID());
		m_pAI->GetBrain()->Set_InvalidateTarget(true);
	}
}






// Clears the scripted target, so that the AI can choose its own targets again.
void TAIGoalAttackOpportunity::DeactivateGoal() // FUNCTION: SHH 0x10685290
{
	Parent::DeactivateGoal();

	m_pAI->GetBrain()->Set_ScriptedTargetObject(0);
}








// The goal is to use the opportunity as a hint, or to destroy the object that it names.
void TAIGoalAttackOpportunity::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x106852c0
{
	if (m_pAttackOpportunity)
	{
		if (m_pAttackOpportunity->GetMode() == IAttackOpportunity::MODE_UseHint)
		{
			worldState.SetWSProp(WSK_UsingNode, m_pAI->GetHOBJECT(), WST_HObject, m_pAttackOpportunity->GetID());
		}
		else
		{
			m_hAttackObj = m_pAttackOpportunity->GetAttackObject()->GetID();
			worldState.SetWSProp(WSK_ObjectDestroyed, m_pAI->GetHOBJECT(), WST_HObject, m_hAttackObj);
		}
	}
}




// Reached when the enemy or the object is dead, or when the AI has finished using the opportunity as a hint.
bool TAIGoalAttackOpportunity::IsWSSatisfied(TAIWorldState& worldState) // FUNCTION: SHH 0x106853d0
{



	if ((m_hPrimaryTarget && TAITools::ObjectIsDead(m_hPrimaryTarget)) || (m_hAttackObj && TAITools::ObjectIsDead(m_hAttackObj)))
	{
		return true;

	}
	else if (m_pAttackOpportunity && (m_pAttackOpportunity->GetMode() & IAttackOpportunity::MODE_UseHint))
	{


		TAIStateBase* pActiveState = m_pAI->GetActiveState(STATE_UseHint);
		bool bUseHintComplete = !pActiveState || pActiveState->GetStatus() == STATESTATUS_Complete;

		TAIWorldStateProperty* pUsingNodeProp = worldState.GetWSProp(WSK_UsingNode);


		if (m_pAttackOpportunity && pUsingNodeProp && pUsingNodeProp->m_hWSValue == m_pAttackOpportunity->GetID() && bUseHintComplete)
		{
			return true;
		}
	}

	return false;
}








// Returns the first attack opportunity in the AI's memory, or NULL. Despite the name, it does not compare them.
IAttackOpportunity* TAIGoalAttackOpportunity::FindBestAttackOpportunity() // FUNCTION: SHH 0x106854e0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Hint, 1.0f);
	factQuery.SetHintType(HINTTYPE_AttackOpportunity, 1.0f);

	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{

		IAttackOpportunity* pOpportunity = static_cast<IAttackOpportunity*>(TGO::GetObject(pFact->GetTargetObject(), false));
		return pOpportunity;
	}

	return 0;
}








// Returns true while the AI still remembers the chosen attack opportunity.
bool TAIGoalAttackOpportunity::OpportunityStillExists() // FUNCTION: SHH 0x106855e0
{
	if (m_pAttackOpportunity)
	{
		TAIWMFact factQuery;
		factQuery.SetHintType(HINTTYPE_AttackOpportunity, 1.0f);
		factQuery.SetTargetObject(m_pAttackOpportunity->GetID(), 1.0f);
		if (m_pAI->GetWorkingMemory()->FindWMFact(factQuery))
		{
			return true;
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106858c0 ??_ETAIGoalAttackOpportunity@@UAEPAXI@Z

// FUNCTION: SHH 0x10685880 ?HandleBuildPlanFailure@TAIGoalBase@@UAEXXZ
// FUNCTION: SHH 0x106858b0 ?UpdateTaskStatus@TAIGoalBase@@UAEXXZ
// FUNCTION: SHH 0x10685900 ?GetAttackObject@IAttackOpportunity@@QAE?AU?$IInstancePtr@UIObject@@@@XZ
