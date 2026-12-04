#include "AIActivityBrawl.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdMem_Helper.h"
#include "StdDynArray.hpp"
#include "AITools.h"
#include "GObjects/ICharacter.h"





































TAIActivityBrawl::TAIActivityBrawl() : m_nBrawlTargets(0), m_fNewFightOwnerTime(0.0f) // FUNCTION: SHH 0x106dd6b0
{
	MemSet(m_aBrawlTargets, 0, sizeof(m_aBrawlTargets));
}

TAIActivityBrawl::~TAIActivityBrawl() // FUNCTION: SHH 0x106dd740
{

}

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









bool TAIActivityBrawl::InitializeSquad() // FUNCTION: SHH 0x106dd850
{
	// The retail override always returns false.
	if (!Parent::InitializeSquad())
		return false;
	return false;


}










bool TAIActivityBrawl::FindActivityParticipants() // STUB: SHH 0x106dd870 // Needs the squad participant and target selection pass.
{
	// Needs the squad participant and target selection pass.
	return false;














































































}









bool TAIActivityBrawl::Activate() // FUNCTION: SHH 0x106ddbf0
{
	if (!Parent::Activate())
		return false;

	if (!ValidParticipantsRemain())
		return false;

	m_eStatus = ACTIVITYSTATUS_Ready;
	return true;









}









void TAIActivityBrawl::Deactivate() // FUNCTION: SHH 0x106ddc30
{
	Parent::Deactivate();
}











bool TAIActivityBrawl::Update() // STUB: SHH 0x106ddc50 // Needs the activity status transitions and fight owner notifications.
{
	// Needs the activity status transitions and fight owner notifications.
	return false;
















































}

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









bool TAIActivityBrawl::ValidParticipantsRemain() // FUNCTION: SHH 0x106dddf0
{
	return m_dBrawlingAIs.Length() > 0;
}








void TAIActivityBrawl::ClearDeadMembers() // STUB: SHH 0x106dde10 // Needs the PC ICharacter bool at +0x213 (unmodelled IObject/IEntity tail); retail also copies the iterator into the Erase(T*) parameter slot.
{

	for (TArray<TAI*>::iterator it = m_dBrawlingAIs.Begin(); it != m_dBrawlingAIs.End(); ++it)
	{
		TAI* pAI = *it;



		if (TAITools::CharacterIsDead(pAI->m_pCharacter))
		{
			ClearOwner(pAI);
			m_dBrawlingAIs.Erase(it);
			--it;
		}
		else if (pAI->m_pCharacter->IsHordeManaged())
		{
			m_dBrawlingAIs.Erase(it);
			--it;
		}
	}
}








unsigned int TAIActivityBrawl::ClearInvalidMembers() // STUB: SHH 0x106ddef0 // Needs the invalid participant removal pass.
{
	// Needs the invalid participant removal pass.
	return 0;











}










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









void TAIActivityBrawl::SetAllMembersAlert() // FUNCTION: SHH 0x106de020
{
	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
			pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


}









bool TAIActivityBrawl::VerifyFightOwners() // STUB: SHH 0x106de080 // Needs the fight owner validation pass.
{
	// Needs the fight owner validation pass.
	return false;




































}









void TAIActivityBrawl::NotifyFightOwners() // STUB: SHH 0x106de170 // Needs the squad participant and fight-owner policy.
{




































}









bool TAIActivityBrawl::ValidateOwnership(TAI* pAI, IObject* pTarget) // STUB: SHH 0x106de2b0 // Needs the target and squad ownership conditions.
{
	// Needs the target and squad ownership conditions.
	return false;






































}









bool TAIActivityBrawl::FindNewFightOwner(unsigned int iTargetIndex) // STUB: SHH 0x106de4a0 // Needs the fight owner selection pass.
{
	// Needs the fight owner selection pass.
	return false;







































































}










bool TAIActivityBrawl::IsBrawlTarget(unsigned int hObject) // FUNCTION: SHH 0x106de6f0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].hTarget == hObject)
			return true;
	}
	return false;



}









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










unsigned int TAIActivityBrawl::IsOwner(TAI* pAI) // FUNCTION: SHH 0x106de7a0
{
	for (unsigned int i = 0; i < sizeof(m_aBrawlTargets) / sizeof(m_aBrawlTargets[0]); ++i)
	{
		if (m_aBrawlTargets[i].pOwner == pAI)
			return m_aBrawlTargets[i].hTarget;
	}
	return 0;



}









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
