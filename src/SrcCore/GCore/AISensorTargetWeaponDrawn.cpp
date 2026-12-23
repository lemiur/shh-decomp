#include "AISensorTargetWeaponDrawn.h"
#include "AIWorldState.h"
#include "AIWeaponTools.h"
#include "AI.h"
#include "AIBrain.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "VariableOperationNames.h"














// Remembers as a danger that the target has drawn a ranged weapon, and makes the AI want to flee once it has
// been aimed at for more than 3 seconds. Only for AIs that have no ranged weapon themselves. Always returns
// false.
bool TAISensorTargetWeaponDrawn::UpdateSensor() // FUNCTION: SHH 0x10695fc0
{




	if (TAIWeaponTools::HasRangedWeapon(m_pAI, false))
	{
		return false;
	}







	if (m_pAI->GetBrain()->Get_TargetObject() &&
		m_pAI->GetBrain()->Get_TargetType() == TARGET_Character &&
		(m_pAI->GetBrain()->Get_TargetTrackFlags() & 1))
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_pAI->GetBrain()->Get_TargetObject(), false));
		if (pCharacter)
		{



			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Danger, 1.0f);
			factQuery.SetDangerType(DANGERTYPE_TargetWeaponDrawn, 1.0f);
			factQuery.SetTargetObject(m_pAI->GetBrain()->Get_TargetObject(), 1.0f);

			TAIWMFact* pExistingFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);

			if (TAIWeaponTools::HasRangedWeaponDrawn(pCharacter->GetAI(), false))
			{
				if (!pExistingFact)
				{



					pExistingFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Danger);
					pExistingFact->SetDangerType(DANGERTYPE_TargetWeaponDrawn, 1.0f);
					pExistingFact->SetTargetObject(m_pAI->GetBrain()->Get_TargetObject(), 1.0f);
					pExistingFact->SetSourceObject(TAITools::GetAIObjectID(m_pAI), 1.0f);
					pExistingFact->SetTime(TAITools::GetElapsedTime(), 1.0f);
					pExistingFact->SetPos(m_pAI->GetBrain()->Get_TargetPosition(), 1.0f);
					pExistingFact->SetStimulus(STIMTYPE_INVALID, (unsigned int)-1, 1.0f);
				}
				else
				{



					pExistingFact->SetTime(TAITools::GetElapsedTime(), 1.0f);



					if (m_pAI->GetBrain()->Get_ElapsedTargetAimingAtMe() > 3.0)
					{
						TAIWMFact factFlee;
						factFlee.SetFactType(FACT_Desire, 1.0f);
						factFlee.SetDesireType(DESIRE_Flee, 1.0f);
						TAIWMFact* pFactFlee = m_pAI->GetWorkingMemory()->FindWMFact(factFlee);
						if (!pFactFlee)
						{
							pFactFlee = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
							pFactFlee->SetDesireType(DESIRE_Flee, 1.0f);
						}
					}
				}
			}
		}
	}

	return false;
}
