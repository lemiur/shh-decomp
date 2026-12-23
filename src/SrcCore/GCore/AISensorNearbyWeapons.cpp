#include "AISensorNearbyWeapons.h"
#include "AIWorldState.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "AIAttributes.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#include "AITools.h"
#include "GObjects/IObject.h"
#include "VariableOperationNames.h"

















// Has nothing to set up; the list of weapons is filled and emptied by each update.
TAISensorNearbyWeapons::TAISensorNearbyWeapons() // FUNCTION: SHH 0x10692050
{

}
// Has nothing to release beyond the members.
TAISensorNearbyWeapons::~TAISensorNearbyWeapons() // FUNCTION: SHH 0x106920b0
{

}







// Replaces the AI's remembered weapons by the ownerless ones nearby that it is allowed to go to. Always returns
// true.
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







// Stores each weapon in working memory. The confidence is higher the nearer the weapon is, and 0 for the
// farthest, or only, one.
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








// Removes the weapons that are too far away, already have an owner or lie where the AI may not go. A weapon at
// a steep angle above or below the AI stays in the list without that last test.
void TAISensorNearbyWeapons::FilterWeapons(TArray<IObject *>& dList) // FUNCTION: SHH 0x106924a0
{
	IWeapon* pWeapon = 0;

	for (IObject** it = dList.Begin(); it != dList.End(); ++it)
	{


		pWeapon = static_cast<IWeapon*>(*it);

		float fSenseDistSq = m_pAI->GetAttributes()->Get_HintSenseDistance_Other();
		fSenseDistSq *= fSenseDistSq;

		if ((pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared() > fSenseDistSq)
		{
			dList.Erase(it--);
			continue;
		}


		// Retail checks for a null weapon after the distance test.
		if (!pWeapon || pWeapon->GetOwnerID() != 0)
		{
			dList.Erase(it--);
			continue;
		}
		TVector vToGunActual = pWeapon->Mtx_GetPosition() - m_pAI->GetPosition();
		TVector vToGunProjected;
		m_pAI->GetOrientationPlane().ProjectVector(vToGunProjected, vToGunActual);
		if ((vToGunActual.Normal() ^ vToGunProjected.Normal()) < 0.8f)
			continue;





		if (!TAITools::CanMoveTo(m_pAI, pWeapon->Mtx_GetPosition(), 6.0f))
		{
			dList.Erase(it--);
			continue;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106928c0 ??_ETAISensorNearbyWeapons@@UAEPAXI@Z
