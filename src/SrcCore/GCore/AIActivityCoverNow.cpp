#include "AIActivityCoverNow.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdDynArray.hpp"
#include "AIWorkingMemory.h"









































TAIActivityCoverNow::TAIActivityCoverNow() : m_hKillTarget(0), m_hSuppressTarget(0), m_bOnlyCoverIfShotAt(false) // FUNCTION: SHH 0x106dece0
{

}

TAIActivityCoverNow::~TAIActivityCoverNow() // FUNCTION: SHH 0x106ded60
{

}









bool TAIActivityCoverNow::InitializeSquad() // FUNCTION: SHH 0x106dedc0
{
	// The retail override always returns false.
	if (!Parent::InitializeSquad())
		return false;

	m_hSuppressTarget = 0;
	m_hKillTarget = 0;
	return false;


}










bool TAIActivityCoverNow::FindActivityParticipants() // STUB: SHH 0x106dee00 // Needs the cover candidate selection pass.
{
	// Needs the cover candidate selection pass.
	return false;
































































































































}









bool TAIActivityCoverNow::Activate() // STUB: SHH 0x106df380 // Needs the squad lead's activation dialogue.
{
	// Needs the squad lead's activation dialogue.
	return false;



























}









void TAIActivityCoverNow::Deactivate() // FUNCTION: SHH 0x106df3f0
{
	Parent::Deactivate();
	m_hKillTarget = 0;
	m_hSuppressTarget = 0;

}










bool TAIActivityCoverNow::Update() // STUB: SHH 0x106df420 // Needs the cover order transition logic.
{
	// Needs the cover order transition logic.
	return false;

























































}









unsigned int TAIActivityCoverNow::SendCoverOrders() // STUB: SHH 0x106df560 // Needs cover task dispatch.
{
	// Needs cover task dispatch.
	return 0;




































































}










unsigned int TAIActivityCoverNow::ClearCompleted() // STUB: SHH 0x106df780 // Needs the completed cover task filters.
{
	// Needs the completed cover task filters.
	return 0;



































}









unsigned int TAIActivityCoverNow::GetCurrentCoverNode(TAI* pAI, bool bMustHaveArrived) // FUNCTION: SHH 0x106dfac0
{
	if (!pAI)
		return 0;



	IAIHint* pHint = pAI->GetCurrentHint(false);
	if (!bMustHaveArrived && !pHint)
	{
		pHint = pAI->GetBrain()->Get_DestinationHint();
	}
	if (pHint && pHint->IsCombatHint())
	{
		return pHint->GetID();
	}

	return 0;
}









void TAIActivityCoverNow::ClearCoverTasks(TAI* pAI) // FUNCTION: SHH 0x106dfb40
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	factQuery.SetHintType(HINTTYPE_CoverPoint, 1.0f);
	pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}










bool TAIActivityCoverNow::DestinationsStillValid() // STUB: SHH 0x106dfbf0 // Needs the cover destination revalidation pass.
{
	// Needs the cover destination revalidation pass.
	return false;
















































}









bool TAIActivityCoverNow::ValidParticipantsRemain() // FUNCTION: SHH 0x106dfe40
{
	return m_dCoveringAI.Length() > 0;
}









void TAIActivityCoverNow::ClearDeadMembers() // STUB: SHH 0x106dfe60 // Needs the cover-task selection, validation, or participant cleanup.
{


















}










void TAIActivityCoverNow::IgnoreMember(TAI* pAI) // FUNCTION: SHH 0x106dff60
{
	Parent::IgnoreMember(pAI);



	int iAt = -1;
	if (m_dCoveringAI.FindItem(pAI, iAt))
	{
		m_dCoveringAI.Erase(m_dCoveringAI.Begin() + iAt);
	}

}









void TAIActivityCoverNow::SetAllMembersAlert() // FUNCTION: SHH 0x106dffd0
{
	for (int i = 0; i < m_dPotentialParticipants.Length(); ++i)
	{
		TAI* pAI = m_dPotentialParticipants.At(i);
		if (pAI)
			pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


}









TAIWMFact* TAIActivityCoverNow::FindValidCoverFact(TAI* pAI, unsigned int hTarget) // FUNCTION: SHH 0x106e0030
{
	// Needs the strict and fallback cover fact filters.
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindFactHintMax(pAI, HINTTYPE_CoverPoint, 0, TACTICS_Strict, 0);

	if (!pFact)
	{


		pFact = pAI->GetWorkingMemory()->FindFactHintMax(pAI, HINTTYPE_CoverRegion, 0, TACTICS_Strict, 0);
	}

	return pFact;

}








unsigned int TAIActivityCoverNow::EnRouteToCover(TAI* pAI) // FUNCTION: SHH 0x106e0090
{
	if (!pAI)
		return 0;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	factQuery.SetHintType(HINTTYPE_CoverPoint, 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact)
	{
		return pFact->GetTargetObject();
	}

	return 0;
}











bool TAIActivityCoverNow::IsCoverValid(TAI* pAI, unsigned int hNode, unsigned int hTarget) // FUNCTION: SHH 0x106e0180
{
	IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hNode));
	if (pHint)
		return pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard);
	return false;



}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106e0700 ??_GTAIActivityCoverNow@@UAEPAXI@Z
