#include "SHV_AISensorApproachingCharacter.h"
#include "AI.h"
#include "GO.h"
#include "ICharacter.h"
#include "SHV_AIAttributesSHV.h"
#include "GPhysicsInterface.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "../../SrcCore/GCore/AITools.h"
#include "VariableOperationNames.h"
#undef GetObject

























// Marks the target as a danger and a disturbance when it comes closer than the safe distance for ranged combat
// while facing, approaching or targeting the AI. Forgets the danger once this ends. Nothing changes while the
// target is out of the line of fire or the AI uses a combat hint.
bool TAISensorApproachingCharacter::UpdateSensor() // FUNCTION: SHH 0x10df8f50
{






	if (m_pAI->GetBrain()->Get_TargetType() == TARGET_Character && m_pAI->GetBrain()->Get_TargetObject())
	{
		unsigned int hEnemy = m_pAI->GetBrain()->Get_TargetObject();

		TAIWMFact factDangerQuery;
		factDangerQuery.SetFactType(FACT_Danger, 1.0f);
		factDangerQuery.SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
		TAIWMFact* pFactDanger = m_pAI->GetWorkingMemory()->FindWMFact(factDangerQuery);



		IAIHint* pCurrentHint = m_pAI->GetCurrentHint(false);

		ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(hEnemy, false));


		if (pEnemy && m_pAI->GetBrain()->Get_TargetVisibleFromWeapon() && (!pCurrentHint || !pCurrentHint->IsCombatHint()))
		{




			TVector vCharVelocity;
			bool bMoving = physics::sim::GetCharacterProxyVelocity(pEnemy, vCharVelocity);
			bMoving &= vCharVelocity.LengthSquared() > 0.01f;



			TVector vEnemyToUs = m_pAI->GetPosition() - pEnemy->Mtx_GetPosition();
			TVector vEnemyTravelDir = bMoving ? vCharVelocity.Normal() : pEnemy->Mtx_GetWorld().rz;
			TVector vEnemyToUsDir = vEnemyToUs.Normal();
			bool bFacingUs = (vEnemyTravelDir ^ vEnemyToUsDir) > 0.4f;

			bool bTargetingUs = pEnemy->GetAI()->GetBrain()->Get_TargetType() == TARGET_Character &&
				pEnemy->GetAI()->GetBrain()->Get_TargetObject() == m_pAI->GetHOBJECT();


			float fRangedDist = static_cast<TAIAttributesSHV*>(m_pAI->GetAttributes())->Get_MinSafeRangedDistance();

			if ((bFacingUs || bTargetingUs) && vEnemyToUs.LengthSquared() < fRangedDist * fRangedDist)
			{
				bool bDisturbanceAlreadyExists = true;



				if (!pFactDanger)
				{
					pFactDanger = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Danger);
					pFactDanger->SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
					pFactDanger->SetTargetObject(hEnemy, 1.0f);

					bDisturbanceAlreadyExists = false;
				}




				m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, m_pAI->GetHOBJECT(), WST_Bool, 1);



				if (!bDisturbanceAlreadyExists)
				{
					m_pAI->GetBrain()->Set_SelectAction(true);
				}





			}
			else
			{


				if (pFactDanger)
				{
					m_pAI->GetWorkingMemory()->ClearWMFact(pFactDanger);
				}
			}
		}
	}


	return true;
}
