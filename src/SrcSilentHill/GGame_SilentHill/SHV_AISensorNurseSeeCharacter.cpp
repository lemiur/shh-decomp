// include: c:\slayer\PC\SrcCore\GCore\GObjects
// include: c:\slayer\pc\srccore\gcore
#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_AISensorNurseSeeCharacter.h"
#include "AI.h"
#include "AIActionBase.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIEvents.h"
#include "AITriggers.h"
#include "AIGoalBase.h"
#include "AIStimulusMgr.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GO.h"
#include "gobjects\ICharacter.h"
#include "StdCollision.h"




















// Starts with a distance of 36 units (stored squared) within which a nurse notices an enemy at once. The
// distance for an alert, idle nurse is not set here.
TAISensorNurseSeeCharacter::TAISensorNurseSeeCharacter() // FUNCTION: SHH 0x10dfe1a0
{
	m_fInstantSeeDistSqNotAttacking = 1296.0f;
	m_fInstantSeeDistSqAttacking = 1296.0f;
	m_fInstantSeeDistSqInvestigating = 1296.0f;
}






// Attaches the sensor to the nurse and reads its distances from the AI database.
void TAISensorNurseSeeCharacter::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfe200
{
	Parent::InitSensor(eSensorType, pAI);

	NotifyDatabaseRefreshed();
}







// Reads the distances at which a nurse notices an enemy at once: while attacking, not attacking, investigating,
// or alert but idle. They are stored squared. Missing fields keep the present values.
void TAISensorNurseSeeCharacter::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10dfe230
{
	Parent::NotifyDatabaseRefreshed();





	const TXMLCustomField* pFieldInstantSeeDistanceAttacking = m_pSensorRecord->GetCustomField(TIDStringLiteral("InstantSeeDistanceAttacking"));


	const TXMLCustomField* pFieldInstantSeeDistanceNotAttacking = m_pSensorRecord->GetCustomField(TIDStringLiteral("InstantSeeDistanceNotAttacking"));


	const TXMLCustomField* pFieldInstantSeeDistanceInvestigating = m_pSensorRecord->GetCustomField(TIDStringLiteral("InstantSeeDistanceInvestigating"));


	const TXMLCustomField* pFieldInstantSeeDistanceAlertIdle = m_pSensorRecord->GetCustomField(TIDStringLiteral("InstantSeeDistanceAlertIdle"));

	if (pFieldInstantSeeDistanceAttacking)
	{
		m_fInstantSeeDistSqAttacking = pFieldInstantSeeDistanceAttacking->GetAsFloat();
		m_fInstantSeeDistSqAttacking *= m_fInstantSeeDistSqAttacking;
	}
	if (pFieldInstantSeeDistanceNotAttacking)
	{
		m_fInstantSeeDistSqNotAttacking = pFieldInstantSeeDistanceNotAttacking->GetAsFloat();
		m_fInstantSeeDistSqNotAttacking *= m_fInstantSeeDistSqNotAttacking;
	}
	if (pFieldInstantSeeDistanceInvestigating)
	{
		m_fInstantSeeDistSqInvestigating = pFieldInstantSeeDistanceInvestigating->GetAsFloat();
		m_fInstantSeeDistSqInvestigating *= m_fInstantSeeDistSqInvestigating;
	}
	if (pFieldInstantSeeDistanceAlertIdle)
	{
		m_fInstantSeeDistSqAlertIdle = pFieldInstantSeeDistanceAlertIdle->GetAsFloat();
		m_fInstantSeeDistSqAlertIdle *= m_fInstantSeeDistSqAlertIdle;
	}
}





// Returns true if an enemy is so close that the nurse notices it at once, even behind her or behind a wall. The
// distance depends on what she is doing. Farther away, the normal sight check applies, but CheckVisibility()
// makes it fail.
bool TAISensorNurseSeeCharacter::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x10dfe600
{


	if (!TAITools::ShouldAttack(m_pAI, pRecord->m_hStimulusSource, true))
	{
		return false;
	}




	TVector vTargetPos;
	if (TAITools::GetObjectPosition(pRecord->m_hStimulusSource, vTargetPos))
	{
		float fSeeDistSq = m_fInstantSeeDistSqNotAttacking;







		TAIGoalBase* pCurrentGoal = m_pAI->GetBrain()->Get_CurrentGoal();
		if (pCurrentGoal && pCurrentGoal->GetGoalType() == GOALTYPE_Investigate)
		{

			fSeeDistSq = m_fInstantSeeDistSqInvestigating;
		}
		else if (pCurrentGoal && pCurrentGoal->GetCurrentAction() && pCurrentGoal->GetCurrentAction()->m_eActionType == ACTIONTYPE_AttackMelee)
		{
			fSeeDistSq = m_fInstantSeeDistSqAttacking;
		}
		else if (TAITools::GetElapsedTime() - m_pAI->GetBrain()->Get_LastTimeAttacked() < 5.0 ||
			TAITools::GetElapsedTime() - m_pAI->GetBrain()->Get_LastAttackTimeMelee() < 5.0)
		{

			fSeeDistSq = m_fInstantSeeDistSqAttacking;
		}
		else if (m_pAI->GetBrain()->Get_Awareness() == AWARE_Alert)
		{


			fSeeDistSq = m_fInstantSeeDistSqAlertIdle;
		}




		if ((vTargetPos - m_pAI->GetPosition()).LengthSquared() < fSeeDistSq)
		{




			if (pRecord->m_hStimulusSource != m_pAI->GetBrain()->Get_TargetObject() || m_pAI->GetBrain()->Get_TargetVisibilityConfidence() == 0.0)
			{
				m_pAI->GetEvents()->HandleEvent(AIEVENT_NewThreatSpotted, (void*)pRecord->m_hStimulusSource);
			}



			if (m_pAI->GetBrain()->Get_TargetType() != TARGET_Character)
			{
				m_pAI->GetBrain()->Set_InvalidateTarget(true);
				m_pAI->GetBrain()->Set_SelectAction(true);
			}

			return true;
		}
	}



	return Parent::DoComplexCheck(pRecord, fRateModifier);
}







// Always returns false, because the test whether the character stands in light was never filled in. Also makes
// the nurse lose her certainty about the character and choose a new target if it was the current one.
bool TAISensorNurseSeeCharacter::CheckVisibility(const TVector& vMyPos, float fSeeDistSq, unsigned int hObject, bool bHostile) // FUNCTION: SHH 0x10dfe940
{


	ICharacter* pCharacter = TAITools::FastCharacterCast(hObject);
	if (!pCharacter)
	{
		return false;
	}




	TVector vCharacterCenter = TGO::GetCenter(pCharacter);
	TBoundSphere boundSphere(vCharacterCenter, pCharacter->GetPrimaryBoundRadius());



	bool bInLight = false;




































































































	if (bInLight)
	{
		return Parent::CheckVisibility(vMyPos, fSeeDistSq, hObject, bHostile);
	}
	else
	{





		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Character, 1.0f);
		factQuery.SetTargetObject(hObject, 1.0f);
		TAIWMFact* pFactTarget = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFactTarget)
		{
			pFactTarget->SetConfidence(TAIWMFact::FACTMASK_Stimulus, 0.0f);



			if (hObject == m_pAI->GetBrain()->Get_TargetObject())
			{
				m_pAI->GetBrain()->Set_InvalidateTarget(true);
			}
		}
	}


	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfed90 ??_ETAISensorNurseSeeCharacter@@UAEPAXI@Z
