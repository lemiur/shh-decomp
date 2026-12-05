#include "AISensorSquadAggression.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AISquad.h"























TAISensorSquadAggression::TAISensorSquadAggression() : m_ePrevSquadAggression(AGGRESSION_INVALID) // FUNCTION: SHH 0x106940f0
{

}









bool TAISensorSquadAggression::UpdateSensor() // FUNCTION: SHH 0x10694120
{
	TAISquad* pSquad = m_pAI->GetCurrentSquad();
	if (pSquad)
	{
		TAI* pLeader = pSquad->GetSquadLeader();
		EAIAggressionLevel eSquadAggression = AGGRESSION_INVALID;
		if (pLeader && pLeader != m_pAI)
		{
			eSquadAggression = pSquad->GetSquadLeader()->GetBrain()->Get_AggressionLevel();
			if (m_ePrevSquadAggression != AGGRESSION_INVALID && eSquadAggression != m_ePrevSquadAggression)
			{
				if (eSquadAggression > m_ePrevSquadAggression)
					m_pAI->GetBrain()->Mult_Confidence(2.0f);
				else
					m_pAI->GetBrain()->Mult_Confidence(0.5f);
			}
		}
		m_ePrevSquadAggression = eSquadAggression;
	}
	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10694230 ??_GTAISensorSquadAggression@@UAEPAXI@Z
