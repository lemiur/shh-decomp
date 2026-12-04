#include "AIGoalMgr.h"
#include "AIGoalBase.h"
#include "AIBrain.h"
#include "AIDebug.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "StdString.h"
#include "TGCoreInterface.h"



























TAIGoalMgr::TAIGoalMgr() : m_pAI(0) // FUNCTION: SHH 0x105fdfd0
{
	Initialize(0);
}

TAIGoalMgr::~TAIGoalMgr() // FUNCTION: SHH 0x105fe040
{
	Terminate(true);
}









void TAIGoalMgr::Save() // FUNCTION: SHH 0x105fe0b0
{

}

void TAIGoalMgr::Load() // FUNCTION: SHH 0x105fe0c0
{

}









void TAIGoalMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x105fe0d0
{
	m_pAI = pAI;
	m_pCurrentGoal = 0;
	m_nGoalSet = (unsigned int)-1;
	m_fGoalSetTime = 0.0f;
}









// void TAIGoalMgr::Terminate(bool bDestroyAll) // STUB: SHH 0x105fe110 // Body not reconstructed yet.






























// void TAIGoalMgr::SetGoalSet(unsigned int nGoalSetID, bool bClearGoals) // STUB: SHH 0x105fe290 // Body not reconstructed yet.











































































TAIGoalBase* TAIGoalMgr::AllocateGoal(EAIGoalType eGoalType) // FUNCTION: SHH 0x105fe650
{
	TAIGoalBase* pGoal = TGCoreInterface::GetGCoreInterface()->AI_AllocateGoal(eGoalType);

	if (!pGoal)
	{


		ASSERTMSG(0, TString("TAIGoalMgr::AllocateGoal(): Failed to allocate goal \"%s\".  Update TGCoreInterface::AllocateAIGoal().", TAITools::GoalTypeNameFromEnum(eGoalType)));
	}

	return pGoal;
}









// TAIGoalBase* TAIGoalMgr::AddGoal(EAIGoalType eGoalType, float fTime) // STUB: SHH 0x105fe760 // Body not reconstructed yet.


























































// void TAIGoalMgr::RemoveGoal(EAIGoalType eGoalType) // STUB: SHH 0x105fea50 // Body not reconstructed yet.








































TAIGoalBase* TAIGoalMgr::FindGoalByType(EAIGoalType eGoalType) // FUNCTION: SHH 0x105febf0
{
	ASSERTMSG(eGoalType != GOALTYPE_INVALID, "TAIGoalMgr::FindGoalbyType(): Invalid goal type.");




	TAIGoalBase* pGoal = 0;
	for (int i = 0; i < m_dGoals.Length(); i++) {
		pGoal = m_dGoals[i];
		if (pGoal && pGoal->GetGoalType() == eGoalType)
			return pGoal;
	}



	return 0;
}









// void TAIGoalMgr::UpdateGoalRelevances(bool bReplan) // STUB: SHH 0x105fecf0 // Body not reconstructed yet.



















































































































































// TAIGoalBase* TAIGoalMgr::FindMostRelevantGoal(bool bRecalculate) // STUB: SHH 0x105ff0b0 // Body not reconstructed yet.
























































































// void TAIGoalMgr::SelectRelevantGoal() // STUB: SHH 0x105ff280 // Body not reconstructed yet.











































































































void TAIGoalMgr::UpdateGoal() // FUNCTION: SHH 0x105ff5d0
{
	if (m_pCurrentGoal)
	{
		if (!m_pCurrentGoal->UpdateGoal())
		{


			m_pAI->GetBrain()->Set_SelectAction(true);
			m_pCurrentGoal->ClearPlan();
		}

		if (m_pAI->GetBrain()->Get_TaskStatus() == TASKSTATUS_Set)
		{
			m_pCurrentGoal->UpdateTaskStatus();
		}
	}
}









void TAIGoalMgr::OnMapUnload() // FUNCTION: SHH 0x105ff650
{
	for (unsigned int i = 0; i < m_dGoals.Length(); i++)
	{
		m_dGoals[i]->OnMapUnload();
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105ffc80 ??_GTAIGoalMgr@@UAEPAXI@Z

#include "StdDynArray.hpp"

struct TAIGoalBase;

// FUNCTION: SHH 0x105ffcc0 ??0?$TArray@PAUTAIGoalBase@@@@QAE@XZ
// FUNCTION: SHH 0x105ffd40 ??1?$TArray@PAUTAIGoalBase@@@@UAE@XZ
// FUNCTION: SHH 0x105ffe30 ?OnHeapSwitch@?$TArray@PAUTAIGoalBase@@@@UAEXXZ
// FUNCTION: SHH 0x105ffe70 ?OnHeapReset@?$TArray@PAUTAIGoalBase@@@@UAEXXZ
// FUNCTION: SHH 0x105fff30 ?Add@?$TArray@PAUTAIGoalBase@@@@QAEHABQAUTAIGoalBase@@@Z
// FUNCTION: SHH 0x10600090 ??_E?$TArray@PAUTAIGoalBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106000d0 ?At@?$TArray@PAUTAIGoalBase@@@@QAEAAPAUTAIGoalBase@@H@Z
// FUNCTION: SHH 0x106001c0 ?Erase@?$TArray@PAUTAIGoalBase@@@@QAEXPAPAUTAIGoalBase@@0@Z
// FUNCTION: SHH 0x106002a0 ?Expand@?$TArray@PAUTAIGoalBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10600340 ?MoveToNewBuffer@?$TArray@PAUTAIGoalBase@@@@AAEXXZ
// FUNCTION: SHH 0x106003f0 ?SetAllocLength@?$TArray@PAUTAIGoalBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106005a0 ?Allocate@?$TArray@PAUTAIGoalBase@@@@CAPAPAUTAIGoalBase@@H@Z

template TArray<TAIGoalBase*>::TArray();
template TArray<TAIGoalBase*>::~TArray();
template void TArray<TAIGoalBase*>::OnHeapSwitch();
template void TArray<TAIGoalBase*>::OnHeapReset();
template int TArray<TAIGoalBase*>::Add(TAIGoalBase* const&);
template TAIGoalBase*& TArray<TAIGoalBase*>::At(int);
template void TArray<TAIGoalBase*>::Erase(TAIGoalBase**, TAIGoalBase**);
template void TArray<TAIGoalBase*>::Expand(int);
template void TArray<TAIGoalBase*>::MoveToNewBuffer();
template void TArray<TAIGoalBase*>::SetAllocLength(int);
template TAIGoalBase** TArray<TAIGoalBase*>::Allocate(int);
