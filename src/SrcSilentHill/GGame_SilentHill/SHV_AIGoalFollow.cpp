#include "SHV_AIGoalFollow.h"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "AI.h"
#include "GO.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GCore/AIDatabase.h"

























TAIGoalFollow::TAIGoalFollow() // FUNCTION: SHH 0x10e04a50
	: m_hFollowPartner(0), m_fFollowDistOuter(160.0f), m_fFollowDistInner(120.0f),
	  m_fFollowDistOuter_NoSight(120.0f), m_fFollowDistInner_NoSight(90.0f), m_fCurrentFollowDistInner(m_fFollowDistInner)
{
}
void TAIGoalFollow::InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord) // FUNCTION: SHH 0x10e04ad0
{
	Parent::InitGoal(pAI, eGoalType, pRecord);

	NotifyDatabaseRefreshed();
}

void TAIGoalFollow::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e04b00
{
	Parent::NotifyDatabaseRefreshed();


	const TXMLCustomField* pField = m_pGoalRecord->GetCustomField(TIDStringLiteral("FollowDistanceInner"));
	if (pField)
		m_fFollowDistInner = pField->GetAsFloat();

	pField = m_pGoalRecord->GetCustomField(TIDStringLiteral("FollowDistanceOuter"));
	if (pField)
		m_fFollowDistOuter = pField->GetAsFloat();

	pField = m_pGoalRecord->GetCustomField(TIDStringLiteral("FollowDistanceInner_NoSight"));
	if (pField)
		m_fFollowDistInner_NoSight = pField->GetAsFloat();

	pField = m_pGoalRecord->GetCustomField(TIDStringLiteral("FollowDistanceOuter_NoSight"));
	if (pField)
		m_fFollowDistOuter_NoSight = pField->GetAsFloat();

	ASSERTMSG(m_fFollowDistInner < m_fFollowDistOuter, "Invalid values for FollowDistInner and FollowDistOuter.");
	ASSERTMSG(m_fFollowDistInner_NoSight < m_fFollowDistOuter_NoSight, "Invalid values for FollowDistanceInner_NoSight and FollowDistanceOuter_NoSight.");
}








void TAIGoalFollow::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e04ee0
{
	worldState.SetWSProp(WSK_AtObjectPos, 0, WST_HObject, m_hFollowPartner);
}










void TAIGoalFollow::CalculateGoalRelevance() // FUNCTION: SHH 0x10e04f10
{
	if (m_pAI->GetBrain()->Get_PrimaryPartner())
	{
		m_fGoalRelevance = 0.0f;
		return;
	}

	m_hFollowPartner = TGO::GetPlayer()->GetID();

	ICharacter* pPartnerChar = TAITools::FastCharacterCast(m_hFollowPartner);
	if (pPartnerChar && pPartnerChar->m_pInteractiveMesh)
	{
		m_fGoalRelevance = 0.0f;
		return;
	}

	TVector vPartnerPos;
	if (TAITools::GetObjectPosition(m_hFollowPartner, vPartnerPos))
	{
		m_pAI->GetOrientationPlane().ProjectPoint(vPartnerPos);
		TVector vToPartner = TAITools::GetDistanceDelta(m_pAI, m_pAI->GetPosition(), vPartnerPos);
		float fDistToPartnerSq = vToPartner.LengthSquared();

		float fInnerRadius = m_fFollowDistInner;
		float fOuterRadius = m_fFollowDistOuter;

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Character, 1.0f);
		factQuery.SetTargetObject(m_hFollowPartner, 1.0f);
		TAIWMFact* pFactPartner = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFactPartner && pFactPartner->IsSet(TAIWMFact::FACTMASK_Stimulus) &&
			pFactPartner->GetConfidence(TAIWMFact::FACTMASK_Stimulus) < 0.8f)
		{
			fInnerRadius = m_fFollowDistInner_NoSight;
			fOuterRadius = m_fFollowDistOuter_NoSight;
		}

		if (this == m_pAI->GetBrain()->Get_CurrentGoal())
		{
			if (!TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vPartnerPos, fInnerRadius))
			{
				m_fCurrentFollowDistInner = fInnerRadius;
				m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
				return;
			}
		}

		if (!TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vPartnerPos, fOuterRadius))
		{
			m_fCurrentFollowDistInner = fInnerRadius;
			m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
			return;
		}
	}

	m_fGoalRelevance = 0.0f;












}









void TAIGoalFollow::ActivateGoal() // FUNCTION: SHH 0x10e05370
{
	Parent::ActivateGoal();

	m_pAI->GetBrain()->Set_DestDistanceThreshold(m_fCurrentFollowDistInner);
	m_pAI->GetBrain()->Set_DynamicRepathThreshold(36.0f);
}









void TAIGoalFollow::DeactivateGoal() // FUNCTION: SHH 0x10e053d0
{
	Parent::DeactivateGoal();
}


bool TAIGoalFollow::ReplanRequired() // FUNCTION: SHH 0x10e053f0
{
	if (Parent::ReplanRequired())
		return true;

	ICharacter* pPartnerChar = TAITools::FastCharacterCast(m_hFollowPartner);
	if (pPartnerChar && pPartnerChar->m_pInteractiveMesh)
	{
		return true;
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e056b0 ??_ETAIGoalFollow@@UAEPAXI@Z
