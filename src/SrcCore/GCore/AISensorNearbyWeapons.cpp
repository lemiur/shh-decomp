#include "AISensorNearbyWeapons.h"
#include "AIWorldState.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "AIAttributes.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#include "AITools.h"
#include "GObjects/IObject.h"



















TAISensorNearbyWeapons::TAISensorNearbyWeapons() // FUNCTION: SHH 0x10692050
{

}

TAISensorNearbyWeapons::~TAISensorNearbyWeapons() // FUNCTION: SHH 0x106920b0
{

}









bool TAISensorNearbyWeapons::UpdateSensor() // FUNCTION: SHH 0x10692110
{
	m_dNearbyWeapons.Reserve(8);
	TAIWMFact factQuery;

	// Forget every weapon fact; the ones still in sight are recreated below.

	factQuery.SetFactType(FACT_Knowledge, 1.0f);
	factQuery.SetKnowledgeType(KNOWLEDGE_WeaponItem, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	TProximity sightProximity(m_pAI->GetPosition(), m_pAI->GetAttributes()->Get_SightRadius());



	TGO::List_GetNearObject(m_dNearbyWeapons, sightProximity, IWeapon::GetClassScriptDef(), true, (unsigned int)-1, false);
	FilterWeapons(m_dNearbyWeapons);
	CreateWeaponMemoryFacts(m_dNearbyWeapons);


	m_dNearbyWeapons.Clear();

	return true;


}









void TAISensorNearbyWeapons::CreateWeaponMemoryFacts(const TArray<IObject *>& dList) // FUNCTION: SHH 0x106922c0
{
	IObject* pWeapon = 0;
	float fMaxDistSq = 0.0f;
	float fDistSq = 0.0f;
	unsigned int iWeapon;

	// The farthest weapon sets the scale for the confidence of the others.

	for (iWeapon = 0; iWeapon < dList.Length(); ++iWeapon)
	{
		pWeapon = dList.At(iWeapon);
		fDistSq = (pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();
		if (fDistSq > fMaxDistSq)
		{
			fMaxDistSq = fDistSq;
		}
	}

	// Nearer weapons are remembered with more confidence.

	for (iWeapon = 0; iWeapon < dList.Length(); ++iWeapon)
	{
		pWeapon = dList.At(iWeapon);
		fDistSq = (pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();

		TAIWMFact* pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Knowledge);
		if (pFact)
		{
			pFact->SetKnowledgeType(KNOWLEDGE_WeaponItem, 1.0f);
			pFact->SetTargetObject(pWeapon->GetID(), 1.0f);
			pFact->SetPos(pWeapon->Mtx_GetPosition(), (fMaxDistSq - fDistSq) / fMaxDistSq);
			pFact->SetUpdateTime(TAITools::GetElapsedTime());
		}
	}
}










void TAISensorNearbyWeapons::FilterWeapons(TArray<IObject *>& dList) // STUB: SHH 0x106924a0
{


	// Recover the retail control flow and call sites.








































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106928c0 ??_ETAISensorNearbyWeapons@@UAEPAXI@Z
