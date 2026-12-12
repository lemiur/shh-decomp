// include: c:\slayer\pc\srccore\gcore
#include "SHV_AISensorPartnerPosition.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIGoalBase.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AIStateBase.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GO.h"
#include "ICharacter.h"
#include "SHV_AIEnumValues.h"




























void TAISensorPartnerPosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dff290
{
	Parent::InitSensor(eSensorType, pAI);
	NotifyDatabaseRefreshed();
	m_fPartnerEncroachmentDistance = 64.0f;
	m_fDistanceToMove = 48.0f;


}









void TAISensorPartnerPosition::NotifyDatabaseRefreshed() // STUB: SHH 0x10dff2e0 // Second site only: its GetAsRef trial tries TArray::At (TErrorString temp, 4 bytes), the first site does not; retail tries it at neither (cause shared with 0x10dfd260).
{
	Parent::NotifyDatabaseRefreshed();

	const TXMLCustomField* pFieldEncroachDist = m_pSensorRecord->GetCustomField(TIDStringLiteral("PartnerEncroachmentDistance"));
	if (pFieldEncroachDist)
	{
		m_fPartnerEncroachmentDistance = pFieldEncroachDist->GetAsFloat();
	}

	const TXMLCustomField* pFieldMoveDist = m_pSensorRecord->GetCustomField(TIDStringLiteral("MoveDistanceWhenBlockingPartner"));
	if (pFieldMoveDist)
	{
		m_fDistanceToMove = pFieldMoveDist->GetAsFloat();
	}
}









bool TAISensorPartnerPosition::UpdateSensor() // FUNCTION: SHH 0x10dff460
{


	unsigned int hPartner = m_pAI->GetBrain()->Get_PrimaryPartner();
	if (!hPartner)
	{
		if (!TAITools::ShouldAttack(m_pAI, TGO::GetPlayer()->GetID(), true))
		{
			hPartner = TGO::GetPlayer()->GetID();
		}
	}






	if (m_pAI->GetBrain()->Get_CurrentGoal() && m_pAI->GetBrain()->Get_CurrentGoal()->GetGoalType() != static_cast<EAIGoalType>(GOALTYPE_Follow))
	{
		m_pAI->GetBrain()->Set_SelectAction(true);
	}



	CheckIfBlockingPartner(hPartner);


	return false;
}









void TAISensorPartnerPosition::CheckIfBlockingPartner(unsigned int hPartner) // FUNCTION: SHH 0x10dff540
{









	const unsigned int nNumDirections = 5;
	static const float aRelativeMoveDirectionAngles[5] = { 0.0f, -30.0f, 30.0f, -90.0f, 90.0f };



	if (m_pAI->GetCharacter()->GetInteractiveMesh())
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Desire, 1.0f);
		factQuery.SetDesireType(DESIRE_Move, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);

		return;
	}




	ICharacter* pPartner = TAITools::FastCharacterCast(hPartner);
	if (pPartner)
	{



	TAIStateBase* pStateGoto = m_pAI->GetActiveState(STATE_Goto);
	bool bMoving = pStateGoto && pStateGoto->GetStatus() == STATESTATUS_Ready;



	TAIStateBase* pPartnerStateGoto = pPartner->GetAI()->GetActiveState(STATE_Goto);


	bool bOtherCharMoving = pPartner->AI() ? (pPartnerStateGoto && pPartnerStateGoto->GetStatus() == STATESTATUS_Ready) : (pPartner->GetAverageVelocity().LengthSquared() > 0.01f);



	if (!bMoving && bOtherCharMoving)
	{
		TVector vFromPartner = m_pAI->GetPosition() - pPartner->Mtx_GetPosition();
		m_pAI->GetOrientationPlane().ProjectVector(vFromPartner, vFromPartner);


		float fEncroachDistSq = m_fPartnerEncroachmentDistance * m_fPartnerEncroachmentDistance;
		if (!TAITools::ShouldAttack(m_pAI, hPartner, true) && vFromPartner.LengthSquared() < fEncroachDistSq)
		{
			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Desire, 1.0f);
			factQuery.SetDesireType(DESIRE_Move, 1.0f);
			TAIWMFact* pFactDesire = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);




			if (pFactDesire && !pFactDesire->IsSet(TAIWMFact::FACTMASK_Position))
			{
				pFactDesire = 0;
			}




			if (pFactDesire)
			{
				const TVector& vMoveToPos = pFactDesire->GetPos();
				const TVector& vFromPos = m_pAI->GetPosition();
				if (!TAIMgr::GetPathFinder()->StraightPathExists(m_pAI, vMoveToPos, &vFromPos, 0))
				{
					m_pAI->GetWorkingMemory()->ClearWMFact(pFactDesire);
					pFactDesire = 0;
				}
			}





			TVector vValidMovePos(0.0f, 0.0f, 0.0f);
			if (!pFactDesire)
			{
				vFromPartner.Normalize();
				for (unsigned int iDir = 0; iDir < nNumDirections; ++iDir)
				{
					TVector vMoveDir = vFromPartner;
					if (aRelativeMoveDirectionAngles[iDir] != 0.0)
						vMoveDir.RotateAroundVector(TVector(m_pAI->GetOrientationPlane().n), aRelativeMoveDirectionAngles[iDir] * (3.14159265f / 180.0f));

					TVector vTestMovePos = m_pAI->GetPosition() + vMoveDir * (m_fDistanceToMove + m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f);
					TVector vMoveToPos = m_pAI->GetPosition() + vMoveDir * m_fDistanceToMove;

					if (TAIMgr::GetPathFinder()->StraightPathExists(m_pAI, vTestMovePos, 0, 0))
					{
						vValidMovePos = vMoveToPos;
						break;
					}
				}
			}




			if (!pFactDesire && vValidMovePos.IsNonZero())
			{
				pFactDesire = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
				pFactDesire->SetDesireType(DESIRE_Move, 1.0f);
				pFactDesire->SetPos(vValidMovePos, 1.0f);



				m_pAI->GetBrain()->Set_SelectAction(true);
			}
		}
	}
	}
}
