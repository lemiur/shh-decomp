// include: c:\slayer\pc\srccore\gcore
#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_AISensorNeedlerFleshSack.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "AIWorldState.h"
#include "GO.h"
#include "GPhysicsData.h"
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#include "CharacterInventory.h"
#include "IWeapon.h"
#include "SHV_IAlex.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "SceneBoneAnimAPI.h"
#include "Scene/RndCamera.hpp"
#include "StdDynArray.hpp"




















// Starts without a bone for the flesh sack. InitSensor() looks it up.
TAISensorNeedlerFleshSack::TAISensorNeedlerFleshSack() // FUNCTION: SHH 0x10dfb7b0
{
	m_nFleshSackBoneIndex = -1;
}
TAISensorNeedlerFleshSack::~TAISensorNeedlerFleshSack() // FUNCTION: SHH 0x10dfb7e0
{

}








// Attaches the sensor to the Needler and looks up the bone of its flesh sack.
void TAISensorNeedlerFleshSack::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfb800
{
	Parent::InitSensor(eSensorType, pAI);
	NotifyDatabaseRefreshed();
}







// Looks up the flesh sack's bone by the name in the AI database. Warns and keeps the old bone if the name is
// missing or the character has no mesh.
void TAISensorNeedlerFleshSack::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10dfb830
{
	Parent::NotifyDatabaseRefreshed();

	const TXMLCustomField* pFieldBoneIndex = m_pSensorRecord->GetCustomField(TIDStringLiteral("FleshSackBoneName"));
	if (pFieldBoneIndex && m_pAI->GetCharacter()->m_pMesh)
	{
		TIDString idsBoneName(pFieldBoneIndex->GetAsString());
		m_nFleshSackBoneIndex = TAnimationAPI::Skel_GetBoneIndex(m_pAI->GetCharacter()->m_pMesh->GetSkelInst(), idsBoneName);
	}
	else
	{
		Warning(WARNING_Programming, "NeedlerFleshSack sensor was unable to load FleshSackBoneName custom field.");
	}
}







// Checks whether the player points a gun at the flesh sack. If not, checks whether the Needler's aggression is
// at level 0. Always returns true.
bool TAISensorNeedlerFleshSack::UpdateSensor() // FUNCTION: SHH 0x10dfb9c0
{
	if (CheckAimingAtFleshSack())
		return true;
	if (CheckAggressionLevel())
		return true;
	return true;












}







// Makes the Needler feel aimed at and in danger while Alex holds a ranged weapon and the camera points at the
// flesh sack. The danger is forgotten after 5 seconds without aiming, but only while Alex still holds such a
// weapon. Returns true if he does and the sack was aimed at in the last 5 seconds.
bool TAISensorNeedlerFleshSack::CheckAimingAtFleshSack() // FUNCTION: SHH 0x10dfba00
{



	if (m_nFleshSackBoneIndex < 0)
		return false;



	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (!pAlex)
		return false;

	IWeapon* pWeapon = rtti_cast<IWeapon>(pAlex->Inventory()->HeldItem());
	if (!pWeapon)
		return false;

	if (!pWeapon->Weapon_HasRangedComponent())
		return false;



	const TVector& vFrom = TRndCamera::GetCurrent()->GetMatrix().rl;
	const TVector& vCamLookDir = TRndCamera::GetCurrent()->GetMatrix().rz;
	physics::tests::TWorldTraceOutput coll;
	static TArray<IObject*> dIgnoreList;
	IObject* pHitObject = 0;


	float fDistFromCam = (m_pAI->GetPosition() - vFrom).Length();


	TVector vTo = vFrom + vCamLookDir * (fDistFromCam + m_pAI->GetCharacter()->GetCombatBoundRadius());


	dIgnoreList.Clear();
	dIgnoreList.Add(pAlex->pCapsules);







	bool bCollision = TGO::TestCollision_LineTrace(coll, vFrom, vTo, 1.0f, 0x100, &pHitObject, &dIgnoreList);




	if (bCollision)
	{
		ICharacterCapsules* pCaps = static_cast<ICharacterCapsules*>(pHitObject);
		if (pCaps && pCaps->m_pOwner == m_pAI->m_pCharacter)
		{



			TRegisterCapsule* pHitCap = m_pAI->m_pCharacter->QueryCapsule(coll.m_rep);
			if (pHitCap && pHitCap->boneIndex == m_nFleshSackBoneIndex)
			{
				m_fLastTimeAimedAt = TAITools::GetElapsedTime();



				m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 1);
				m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 1);



				TAIWMFact factQuery;
				factQuery.SetFactType(FACT_Danger, 1.0f);
				factQuery.SetDangerType(static_cast<EAIDangerType>(3), 1.0f);
				TAIWMFact* pDangerFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
				if (!pDangerFact)
				{
					pDangerFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Danger);
					pDangerFact->SetDangerType(static_cast<EAIDangerType>(3), 1.0f);
					pDangerFact->SetTargetObject(pAlex->GetID(), 1.0f);
					pDangerFact->SetTime(TAITools::GetElapsedTime(), 1.0f);

					m_pAI->GetBrain()->Set_SelectAction(true);
				}
			}
		}
	}





	if (TAITools::GetElapsedTime() - 5.0 > m_fLastTimeAimedAt)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Danger, 1.0f);
		factQuery.SetDangerType(static_cast<EAIDangerType>(3), 1.0f);

		TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact)
		{
			m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 0);
			m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);

			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
		}


		return false;
	}


	return true;
}








// At aggression level 0, makes the Needler treat its target as a danger, and returns true. At any other level,
// forgets that danger and returns false.
bool TAISensorNeedlerFleshSack::CheckAggressionLevel() // FUNCTION: SHH 0x10dfc120
{


	if (m_pAI->GetBrain()->Get_AggressionLevel() == 0)
	{



		m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 1);

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Danger, 1.0f);
		factQuery.SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
		TAIWMFact* pDangerFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pDangerFact)
		{
			pDangerFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Danger);
			pDangerFact->SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
			pDangerFact->SetTargetObject(m_pAI->GetBrain()->Get_TargetObject(), 1.0f);
			pDangerFact->SetTime(TAITools::GetElapsedTime(), 1.0f);

			m_pAI->GetBrain()->Set_SelectAction(true);
		}


		return true;
	}
	else
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Danger, 1.0f);
		factQuery.SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
		TAIWMFact* pDangerFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pDangerFact)
		{
			m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);
			m_pAI->GetWorkingMemory()->ClearWMFact(pDangerFact);
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfc6e0 ??_ETAISensorNeedlerFleshSack@@UAEPAXI@Z
