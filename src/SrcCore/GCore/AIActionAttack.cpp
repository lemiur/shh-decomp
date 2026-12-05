#include "AIActionAttack.h"
#include "GObjects/AI.h"
#include "AIMgr.h"
#include "AISquadMgr.h"
#include "AISquad.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GObjects/ICharacter.h"
#include "GObjects/GO.h"
#include "StdMathTrig.h"





















TAIActionAttack::TAIActionAttack() // FUNCTION: SHH 0x10676990
{

}

TAIActionAttack::~TAIActionAttack() // FUNCTION: SHH 0x106769b0
{

}










void TAIActionAttack::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106769d0
{
	Parent::InitAction(pActionRecord);







	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Int, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Int, 1);







	m_worldStateEffects.SetWSProp(WSK_TargetIsDead, 0, WST_Int, 1);

}










void TAIActionAttack::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10676a30
{
	Parent::ActivateAction(pAI, worldState);
}












bool TAIActionAttack::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10676a50
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}

	return true;
}









bool TAIActionAttack::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10676aa0
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;











}









bool TAIActionAttack::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10676ad0
{


	return true;

}









void TAIActionAttack::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10676ae0
{
	Parent::DeactivateAction(pAI);
}






void TAIActionAttack::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10676b00
{
	Parent::DebugText(debugText, pAI);
}


bool TAIActionAttack::SafeToAttack(TAI* pAI, const TVector* pvAltFromPos) // FUNCTION: SHH 0x10676b20
{
	TAISquadMgr* pSquadMgr = TAIMgr::GetSquadMgr();
	unsigned int nSquadID = pSquadMgr->GetSquadID(pAI);
	if (nSquadID == ~0u)
		return true;

	TAISquad* pSquad = pSquadMgr->FindSquad(nSquadID);
	if (!pSquad)
		return true;

	IObject* pTarget = TAITools::GetObject(pAI->GetBrain()->Get_TargetObject());
	if (!pTarget)
		return false;

	const TVector& vTargetPos = pTarget->Mtx_GetPosition();
	const TVector& vMyPos = pvAltFromPos ? *pvAltFromPos : pAI->m_pCharacter->Mtx_GetPosition();
	TVector vToTarget = vTargetPos - vMyPos;
	float fDistToTargetSq = vToTarget.LengthSquared();

	for (unsigned int i = 0; i < (unsigned int)pSquad->GetSquadMembers().Length(); ++i)
	{
		TAI* pMember = pSquad->GetSquadMembers().At(i);
		if (PartnerInWay(pAI, pMember, vMyPos, vToTarget, fDistToTargetSq))
		{
			CreateDesireToMove(pAI);
			return false;
		}
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!TAITools::ShouldAttack(pAI, pPlayer->GetID(), true))
	{
		if (PartnerInWay(pAI, pPlayer->GetAI(), vMyPos, vToTarget, fDistToTargetSq))
		{
			CreateDesireToMove(pAI);
			return false;
		}
	}

	return true;


















































}

bool TAIActionAttack::PartnerInWay(TAI* pAI, TAI* pSquadPartner, const TVector& vMyPos, const TVector& vToTarget, float fDistToTargetSq) // STUB: SHH 0x10676d10 // Blocked on TVector::Normal() inline vs out-of-line (triage #25).
{
	if (!pSquadPartner)
		return false;

	if (pSquadPartner == pAI)
		return false;

	const TVector& vPartnerPos = pSquadPartner->m_pCharacter->Mtx_GetPosition();
	TVector vToPartner = vPartnerPos - vMyPos;
	float fDistToPartnerSq = vToPartner.LengthSquared();
	if (fDistToPartnerSq > fDistToTargetSq)
		return false;

	float fDot = vToTarget.Normal() ^ vToPartner.Normal();
	float fAngle = MACos(fDot) * (180.0f / 3.14159265f);

	IObject* pTarget = TGO::GetObject(pAI->GetBrain()->Get_TargetObject(), false);
	if (pTarget && fAngle < pAI->GetAttributes()->Get_CarefulFriendlyShootAngle())
	{
		if (pAI->GetAttributes()->Get_CarefulWithRangedAttacks())
		{
			CreateDesireToMove(pAI);
			return true;
		}

		TCollision col;
		TVector vStart = TGO::GetChestLocation(pAI->m_pCharacter) + pAI->m_pCharacter->Mtx_GetWorld().rz * 12.0f;
		TVector vEnd = TGO::GetChestLocation(pTarget);
		IObject* pHitObj = 0;
		if (TGO::TestCollision_LineTrace(col, vStart, vEnd, 1.0f, 0x60, &pHitObj, 0))
		{
			if (pHitObj == pSquadPartner->m_pCharacter)
			{
				CreateDesireToMove(pAI);
				return true;
			}
		}
	}

	return false;


















































}

void TAIActionAttack::CreateDesireToMove(TAI* pAI) // FUNCTION: SHH 0x10676f70
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Dodge, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact)
	{
		pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
		pFact->SetDesireType(DESIRE_Dodge, 1.0f);
		pFact->SetTime(TAITools::GetElapsedTime(), 1.0f);
	}










}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10677210 ??_GTAIActionAttack@@UAEPAXI@Z
