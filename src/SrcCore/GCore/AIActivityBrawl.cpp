#include "AIActivityBrawl.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdMem_Helper.h"
#include "StdDynArray.hpp"
#include "AITools.h"
#include "ICharacter.h"
#include "GObjects/GameCharState.h"
#include "GObjects/GO.h"
#include "AISquad.h"
#include "AIWorkingMemory.h"
#include "AIAttributes.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include <float.h>
#include "VariableOperationNames.h"


























// Starts without any fights. A brawl lets only one squad member at a time attack each target.
TAIActivityBrawl::TAIActivityBrawl() : m_nBrawlTargets(0), m_fNewFightOwnerTime(0.0f) // FUNCTION: SHH 0x106dd6b0
{
	MemSet(m_aBrawlTargets, 0, sizeof(m_aBrawlTargets));
}
// Nothing to release beyond the members.
TAIActivityBrawl::~TAIActivityBrawl() // FUNCTION: SHH 0x106dd740
{

}
// Gives every current fight owner its permission to attack in melee, then forgets all fights.
void TAIActivityBrawl::ResetBrawlInfo() // FUNCTION: SHH 0x106dd7a0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].pOwner && m_aBrawlTargets[i].pOwner->GetBrain())
		{


			m_aBrawlTargets[i].pOwner->GetBrain()->Set_CanAttackMelee(true);
		}

		m_aBrawlTargets[i].hTarget = 0;
		m_aBrawlTargets[i].pOwner = 0;
	}
	m_nBrawlTargets = 0;
	m_fNewFightOwnerTime = 0.0f;
	m_dBrawlingAIs.Clear();
}







// Collects the possible participants like any other activity, but always returns false. The squad ignores the
// result.
bool TAIActivityBrawl::InitializeSquad() // FUNCTION: SHH 0x106dd850
{
	// The retail override always returns false.
	if (!Parent::InitializeSquad())
		return false;
	return false;


}







// Collects the squad members who are ready to fight a character hand to hand, and makes the targets that they
// could attack right now brawl targets, up to four at a time. Members with a scripted task are left out.
// Returns false if nobody wants to fight.
bool TAIActivityBrawl::FindActivityParticipants() // FUNCTION: SHH 0x106dd870
{
	ClearInvalidMembers();
	if (m_dBrawlingAIs.Length() == 0 || !VerifyFightOwners())
	{
		ResetBrawlInfo();
	}

	TAI* pAI = 0;
	for (unsigned int i = 0; i < (unsigned int)m_dPotentialParticipants.Length(); ++i)
	{
		pAI = m_dPotentialParticipants.At(i);
		if (!pAI)
			continue;

		if (TAITools::CharacterIsDead(pAI->m_pCharacter))
			continue;

		if (!pAI->GetBrain()->Get_TargetObject() || !(pAI->GetBrain()->Get_TargetType() & 1))
			continue;

		if (!TAITools::CanAttackMelee(pAI))
			continue;

		unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();
		if (m_nBrawlTargets == 4 && !IsBrawlTarget(hTarget))
			continue;

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetFactFlags(1, 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact)
			continue;

		if (!m_dBrawlingAIs.Contains(pAI))
		{
			m_dBrawlingAIs.Add(pAI);
		}

		if (!IsBrawlTarget(hTarget) && ValidateOwnership(pAI, TGO::GetObject(hTarget, false)))
		{
			m_aBrawlTargets[m_nBrawlTargets].hTarget = hTarget;
			m_aBrawlTargets[m_nBrawlTargets].pOwner = 0;
			m_nBrawlTargets++;
		}
	}

	if (m_dBrawlingAIs.Length() == 0)
		return false;

	return true;




























}








// Starts the brawl. Fails if no squad member takes part in it.
bool TAIActivityBrawl::Activate() // FUNCTION: SHH 0x106ddbf0
{
	if (!Parent::Activate())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	m_eStatus = ACTIVITYSTATUS_Ready;
	return true;









}








// Only does the standard end of an activity.
void TAIActivityBrawl::Deactivate() // FUNCTION: SHH 0x106ddc30
{
	Parent::Deactivate();
}








// Checks that at least one target has a suitable attacker, and hands out the melee permissions again one update
// later. The brawl then ends, but the squad may start it again. Returns false when it is over, or when no squad
// member is left to fight.
bool TAIActivityBrawl::Update() // FUNCTION: SHH 0x106ddc50
{
	if (!Parent::Update())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	if (m_eStatus == ACTIVITYSTATUS_Failed)
		return false;

	bool bOwnersValid = VerifyFightOwners();
	switch (m_eStatus)
	{
	case ACTIVITYSTATUS_Ready:
		m_eStatus = ACTIVITYSTATUS_Advancing;
		if (!bOwnersValid)
		{
			m_eStatus = ACTIVITYSTATUS_Failed;
		}
		break;

	case ACTIVITYSTATUS_Advancing:
		NotifyFightOwners();
		m_eStatus = ACTIVITYSTATUS_Complete;
		break;

	case ACTIVITYSTATUS_Complete:
		return false;
	}

	return true;


















}
// Gives this AI the right to attack the target, if it may have it. Returns true if that worked.
bool TAIActivityBrawl::ForceFightOwner(TAI* pOwner, IObject* pTarget) // FUNCTION: SHH 0x106ddd00
{
	unsigned int hTarget = pTarget->GetID();
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].hTarget == hTarget && ValidateOwnership(pOwner, pTarget))

		{

			m_aBrawlTargets[i].pOwner = pOwner;
			NotifyFightOwners();
			pOwner->GetBrain()->Set_SelectAction(true);

			return true;
		}
	}


	return false;

}
// Chooses anew who may attack this target; it can be the same AI. Returns false if it is no brawl target.
bool TAIActivityBrawl::InvalidateFightOwner(IObject* pTarget) // FUNCTION: SHH 0x106ddd90
{
	unsigned int hTarget = pTarget->GetID();
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].hTarget == hTarget)
		{
			FindNewFightOwner(i);

			return true;
		}
	}

	return false;

}








// Returns true if at least one AI is still fighting.
bool TAIActivityBrawl::ValidParticipantsRemain() // FUNCTION: SHH 0x106dddf0
{
	return m_dBrawlingAIs.Length() > 0;
}






// Removes dead AIs from the brawl and frees their targets. Hidden (ghosted) AIs leave the brawl too, but stay
// the attacker of their target until another one is found.
void TAIActivityBrawl::ClearDeadMembers() // FUNCTION: SHH 0x106dde10
{

	for (TArray<TAI*>::iterator it = m_dBrawlingAIs.Begin(); it != m_dBrawlingAIs.End(); ++it)
	{
		TAI* pAI = *it;



		if (TAITools::CharacterIsDead(pAI->m_pCharacter))
		{
			ClearOwner(pAI);
			m_dBrawlingAIs.Erase(it--);

		}
		else if (pAI->m_pCharacter->Ghosted())
		{
			m_dBrawlingAIs.Erase(it--);

		}
	}
}







// Removes AIs that have left the squad from the brawl and frees their targets. Returns how many are left.
unsigned int TAIActivityBrawl::ClearInvalidMembers() // FUNCTION: SHH 0x106ddef0
{
	for (TArray<TAI*>::iterator it = m_dBrawlingAIs.Begin(); it != m_dBrawlingAIs.End(); ++it)
	{
		TAI* pAI = *it;
		if (!m_pSquad->GetSquadMembers().Contains(pAI))
		{
			ClearOwner(pAI);
			m_dBrawlingAIs.Erase(it--);

		}
	}
	return m_dBrawlingAIs.Length();
}









// Takes a squad member out of the brawl completely and frees its target.
void TAIActivityBrawl::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106ddfa0
{
	Parent::IgnoreMember(pAI);
	ClearOwner(pAI);

	int iAt = -1;




	if (m_dBrawlingAIs.FindItem(pAI, iAt))
	{
		m_dBrawlingAIs.Erase(m_dBrawlingAIs.Begin() + iAt);

	}
}








// Puts all possible participants on alert.
void TAIActivityBrawl::SetAllMembersAlert() // FUNCTION: SHH 0x106de020
{
	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
			pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


}






// Makes sure that each target has a valid attacker. A new one is chosen if the old one is no longer suitable,
// and the choice is made again for all targets every 3 seconds. Returns true if at least one target has an
// attacker.
bool TAIActivityBrawl::VerifyFightOwners() // FUNCTION: SHH 0x106de080
{
	bool bValid = false;
	for (unsigned int i = 0; i < 4; ++i)
	{
		TAI* pOwner = m_aBrawlTargets[i].pOwner;
		unsigned int hTarget = m_aBrawlTargets[i].hTarget;
		if (!hTarget)
			continue;

		if (TAITools::GetElapsedTime() > m_fNewFightOwnerTime)
		{
			FindNewFightOwner(i);
		}
		else if (!pOwner || !ValidateOwnership(pOwner, TGO::GetObject(hTarget, false)))
		{
			FindNewFightOwner(i);
		}

		if (m_aBrawlTargets[i].pOwner)
			bValid = true;
	}

	if (TAITools::GetElapsedTime() > m_fNewFightOwnerTime)
	{
		m_fNewFightOwnerTime = TAITools::GetElapsedTime() + 3.0;
	}

	return bValid;








}







// Takes the melee permission away from the whole squad and gives it back to the chosen attackers, who also
// choose a new action. In "armageddon" mode everybody keeps the permission.
void TAIActivityBrawl::NotifyFightOwners() // FUNCTION: SHH 0x106de170
{
	const TArray<TAI*>& dMembers = m_pSquad->GetSquadMembers();
	for (unsigned int i = 0; i < (unsigned int)dMembers.Length(); ++i)
	{
		TAI* pAI = dMembers[i];
		if (pAI)
		{
			if (IStandard->base.pIF->pDynamicParams->armageddon)
			{
				pAI->GetBrain()->Set_CanAttackMelee(true);
				pAI->m_pCharacter->pState->EnableBuddyTransFlag(false);
			}
			else
			{
				pAI->GetBrain()->Set_CanAttackMelee(false);
				pAI->m_pCharacter->pState->EnableBuddyTransFlag(true);
			}
		}
	}

	for (unsigned int i = 0; i < 4; ++i)
	{
		TAI* pOwner = m_aBrawlTargets[i].pOwner;
		if (pOwner)
		{
			pOwner->GetBrain()->Set_CanAttackMelee(true);
			pOwner->GetBrain()->Set_SelectAction(true);
			pOwner->m_pCharacter->pState->EnableBuddyTransFlag(false);
		}
	}





}






// Returns true if this AI may be the one to attack the target: it must target it, belong to the squad, be
// within its outer waiting distance and not be hidden or barred from attacking for now. Unless told to ignore
// this, it must also hold the side of the target that is nearest to it.
bool TAIActivityBrawl::ValidateOwnership(TAI* pAI, IObject* pTarget) // FUNCTION: SHH 0x106de2b0
{
	if (!pTarget)
		return false;

	EAIAttackQuadrant eQuad = TAITools::GetOccupiedQuadrant(pAI->GetHOBJECT(), pTarget->GetID());
	const TVector& vTargetPos = pTarget->Mtx_GetPosition();

	if (pAI && pAI->GetBrain()->Get_TargetObject() != pTarget->GetID())
		return false;
	else if (pAI && pAI->m_pCharacter && pAI->m_pCharacter->Ghosted())
		return false;
	else if (pAI && pAI->GetBrain()->Get_DisallowBrawlOwnerUntil() > TAITools::GetElapsedTime())
		return false;
	else if (pAI && !m_pSquad->GetSquadMembers().Contains(pAI))
		return false;
	else if (pAI && !TAITools::DistanceWithinThreshold(pAI, pAI->GetPosition(), vTargetPos, pAI->GetAttributes()->Get_OuterWaitRadius()))
		return false;
	else if (pAI && !pAI->GetBrain()->Get_IgnoreQuadrantToAttack() && eQuad != TAITools::GetNearestQuadrant(pAI->GetHOBJECT(), pTarget->GetID()))
		return false;

	return true;

















}





// Chooses who may attack the target next. An AI in front of the target is preferred, the closest one first,
// with an advantage for one that is an attacker already. Otherwise it is the AI nearest to the target's line of
// sight. Returns false if nobody is suitable; the old attacker then stays, unless the target is gone or nobody
// is left in the brawl.
bool TAIActivityBrawl::FindNewFightOwner(unsigned int iTargetIndex) // FUNCTION: SHH 0x106de4a0
{
	if (m_dBrawlingAIs.Length() == 0)
	{
		m_aBrawlTargets[iTargetIndex].pOwner = 0;
		return false;
	}

	unsigned int hTarget = m_aBrawlTargets[iTargetIndex].hTarget;
	IObject* pTarget = TGO::GetObject(hTarget, false);
	if (!pTarget)
	{
		m_aBrawlTargets[iTargetIndex].pOwner = 0;
		return false;
	}

	TAI* pBestFacingAI = 0;
	TAI* pBestInConeAI = 0;
	float fBestDot = -1.0f;
	float fBestDistSq = FLT_MAX;

	for (unsigned int i = 0; i < (unsigned int)m_dBrawlingAIs.Length(); ++i)
	{
		TAI* pAI = m_dBrawlingAIs.At(i);
		if (!ValidateOwnership(pAI, pTarget))
			continue;

		TVector vDir = pAI->GetPosition() - pTarget->Mtx_GetPosition();
		float fDistSq = vDir.LengthSquared();
		vDir.Normalize();
		TVector vTargetLook = TGO::GetEyeDirection(pTarget);
		float fDot = vDir ^ vTargetLook;
		if (fDot > 0.7f && ((IsOwner(pAI) && fBestDistSq * 2.0 > fDistSq) || fDistSq < fBestDistSq))
		{
			pBestInConeAI = pAI;
			fBestDistSq = fDistSq;
		}
		else if (fDot >= fBestDot)
		{
			pBestFacingAI = pAI;
			fBestDot = fDot;
		}
	}

	TAI* pNewOwner = pBestInConeAI ? pBestInConeAI : pBestFacingAI;
	if (pNewOwner)
	{
		m_aBrawlTargets[iTargetIndex].pOwner = pNewOwner;
		NotifyFightOwners();
		pNewOwner->GetBrain()->Set_SelectAction(true);
		return true;
	}

	return false;

















}









// Returns true if the object is one of the targets of the brawl.
bool TAIActivityBrawl::IsBrawlTarget(unsigned int hObject) // FUNCTION: SHH 0x106de6f0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].hTarget == hObject)
			return true;
	}
	return false;



}







// Takes the AI off the targets it attacks and removes those targets. The number of targets is set to 0 as well,
// even if others remain.
void TAIActivityBrawl::ClearOwner(TAI* pAI) // FUNCTION: SHH 0x106de730
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].pOwner == pAI)
		{
			m_aBrawlTargets[i].pOwner = 0;
			m_aBrawlTargets[i].hTarget = 0;
			m_nBrawlTargets = 0;
		}
	}
}









// Returns the target that this AI is chosen to attack, or 0 if it is not a chosen attacker.
unsigned int TAIActivityBrawl::IsOwner(TAI* pAI) // FUNCTION: SHH 0x106de7a0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].pOwner == pAI)
			return m_aBrawlTargets[i].hTarget;
	}
	return 0;



}








// Returns the AI that may attack this target, or null if there is none.
TAI* TAIActivityBrawl::GetOwner(unsigned int hTarget) // FUNCTION: SHH 0x106de7f0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].hTarget == hTarget)
			return m_aBrawlTargets[i].pOwner;
	}
	return 0;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106deca0 ??_GTAIActivityBrawl@@UAEPAXI@Z
