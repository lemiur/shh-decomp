#include "AIGoalInvestigate.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIWorkingMemory.h"
#include "ICharacter.h"
#include "VariableOperationNames.h"


























// Starts without a disturbance to investigate.
TAIGoalInvestigate::TAIGoalInvestigate() : m_hTarget(0) // FUNCTION: SHH 0x106876b0
{

}
// Nothing to release beyond the members.
TAIGoalInvestigate::~TAIGoalInvestigate() // FUNCTION: SHH 0x106876e0
{

}








// Does nothing: there is no state to save.
void TAIGoalInvestigate::Save() // FUNCTION: SHH 0x10687700
{

}
// Does nothing: there is no state to load.
void TAIGoalInvestigate::Load() // FUNCTION: SHH 0x10687710
{

}








// Relevant while the AI's target is a disturbance, such as a noise.
void TAIGoalInvestigate::CalculateGoalRelevance() // FUNCTION: SHH 0x10687720
{



	if (m_pAI->GetBrain()->Get_TargetType() == TARGET_Disturbance)
	{
		m_fGoalRelevance = m_pGoalRecord->fIntrinsicRelevance;
		return;
	}

	m_hTarget = 0;
	ClearGoalRelevance();
}







// Asks for a new plan if the AI has a new target, or if the disturbance has moved by more than twice the
// character's radius since the goal started.
bool TAIGoalInvestigate::ReplanRequired() // FUNCTION: SHH 0x10687780
{


	if (m_hTarget != m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}



	if (m_vDisturbancePos.IsNonZero())
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Disturbance, 1.0f);
		factQuery.SetTargetObject(m_hTarget, 1.0f);
		TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
		{
			float fThreshold = m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f;
			fThreshold *= fThreshold;
			float fDistSq = (pFact->GetPos() - m_vDisturbancePos).LengthSquared();
			if (fDistSq > fThreshold)
			{
				return true;
			}
		}
	}




	return false;
}








// Remembers the disturbance and where it is, to notice later if it moves.
void TAIGoalInvestigate::ActivateGoal() // FUNCTION: SHH 0x10687a80
{
	Parent::ActivateGoal();

	m_hTarget = m_pAI->GetBrain()->Get_TargetObject();




	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Disturbance, 1.0f);
	factQuery.SetTargetObject(m_hTarget, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);




	m_vDisturbancePos.Set(0.0f, 0.0f, 0.0f);
	if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Position))
	{
		m_vDisturbancePos = pFact->GetPos();
	}
}








// Forgets the disturbance.
void TAIGoalInvestigate::DeactivateGoal() // FUNCTION: SHH 0x10687c00
{
	Parent::DeactivateGoal();
	m_hTarget = 0;

}








// The goal is reached when the AI has surveyed the area.
void TAIGoalInvestigate::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10687c20
{
	TAI* pAI = m_pAI;
	worldState.SetWSProp(WSK_SurveyedArea, TAITools::GetAIObjectID(pAI), WST_Int, 1);
}







// Gives up on the disturbance if no plan can be made.
void TAIGoalInvestigate::HandleBuildPlanFailure() // FUNCTION: SHH 0x10687c60
{
	m_fGoalRelevance = 0.0f;
	m_hTarget = 0;

}








// Resets the relevance and forgets the disturbance, which belongs to the old map.
void TAIGoalInvestigate::OnMapUnload() // FUNCTION: SHH 0x10687c90
{
	Parent::OnMapUnload();
	m_hTarget = 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10687e30 ??_ETAIGoalInvestigate@@UAEPAXI@Z
