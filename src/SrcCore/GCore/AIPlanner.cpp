// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarPlanner.h"
#include "AIPlanner.h"
#include "AIActionBase.h"
#include "AIActionMgr.h"
#include "AIMgr.h"
































TAIPlan::TAIPlan() // FUNCTION: SHH 0x10607560
	: m_pAI(0), m_iPlanStep(0), m_fPlanActivationTime(0.0)
{
}




























void TAIPlan::Save() // FUNCTION: SHH 0x106076e0
{

}

void TAIPlan::Load() // FUNCTION: SHH 0x106076f0
{

}








































































void TAIPlan::DeactivatePlan() // FUNCTION: SHH 0x106078d0
{


	TAIActionBase* pAction = GetCurrentPlanStepAction();
	if (pAction)
	{
		pAction->DeactivateAction(m_pAI);
	}
}









bool TAIPlan::PlanStepIsComplete() // FUNCTION: SHH 0x10607910
{
	if (m_iPlanStep >= (unsigned int)m_dAIPlanSteps.Length())
	{
		return false;
	}

	TAIPlanStep* pPlanStep = m_dAIPlanSteps[m_iPlanStep];
	if (pPlanStep)
	{
		TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
		if (pAction)
		{
			return pAction->IsActionComplete(m_pAI);
		}
	}

	return false;
}









bool TAIPlan::PlanStepIsInterruptible() // FUNCTION: SHH 0x106079a0
{
	if (m_iPlanStep >= (unsigned int)m_dAIPlanSteps.Length())
	{
		return true;
	}

	TAIPlanStep* pPlanStep = m_dAIPlanSteps[m_iPlanStep];
	if (pPlanStep)
	{
		TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
		if (pAction)
		{
			return pAction->IsActionInterruptible(m_pAI);
		}
	}

	return true;
}


















































































































































bool TAIPlan::IsPlanValid() // FUNCTION: SHH 0x10607dc0
{
	if (m_iPlanStep >= (unsigned int)m_dAIPlanSteps.Length())
	{
		return false;
	}

	TAIPlanStep* pPlanStep = m_dAIPlanSteps[m_iPlanStep];
	if (pPlanStep)
	{
		TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
		if (pAction)
		{
			return pAction->ValidateAction(m_pAI);
		}
	}

	return false;
}









TAIActionBase* TAIPlan::GetCurrentPlanStepAction() // FUNCTION: SHH 0x10607e50
{
	if (m_iPlanStep >= (unsigned int)m_dAIPlanSteps.Length())
	{
		return 0;
	}

	TAIPlanStep* pPlanStep = m_dAIPlanSteps[m_iPlanStep];
	if (pPlanStep)
	{
		return TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
	}

	return 0;
}

































void TAIPlanner::Reset() // FUNCTION: SHH 0x10608020
{
	m_AStarStoragePlanner.ResetAStarStorage();
}









void TAIPlanner::InitAIPlanner() // FUNCTION: SHH 0x10608040
{
	m_AStarStoragePlanner.InitAStarStoragePlanner(&m_AStar);
	m_AStar.InitAStar(&m_AStarMapPlanner, &m_AStarGoalPlanner, &m_AStarStoragePlanner);
	m_AStarMapPlanner.BuildEffectActionsTable();
}

struct TAIPlanStep;

// FUNCTION: SHH 0x10609970 ??0?$TArray@PAUTAIPlanStep@@@@QAE@XZ
// FUNCTION: SHH 0x106099f0 ??1?$TArray@PAUTAIPlanStep@@@@UAE@XZ
// FUNCTION: SHH 0x10609ae0 ?Clear@?$TArray@PAUTAIPlanStep@@@@QAEXXZ
// FUNCTION: SHH 0x10609b60 ?OnHeapSwitch@?$TArray@PAUTAIPlanStep@@@@UAEXXZ
// FUNCTION: SHH 0x10609ba0 ?OnHeapReset@?$TArray@PAUTAIPlanStep@@@@UAEXXZ
// FUNCTION: SHH 0x10609c60 ?Add@?$TArray@PAUTAIPlanStep@@@@QAEHABQAUTAIPlanStep@@@Z
// FUNCTION: SHH 0x10609f00 ??_E?$TArray@PAUTAIPlanStep@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1060a360 ?Expand@?$TArray@PAUTAIPlanStep@@@@AAEXH@Z
// FUNCTION: SHH 0x1060a400 ?MoveToNewBuffer@?$TArray@PAUTAIPlanStep@@@@AAEXXZ
// FUNCTION: SHH 0x1060a600 ?SetAllocLength@?$TArray@PAUTAIPlanStep@@@@QAEXH@Z
// FUNCTION: SHH 0x1060a7b0 ?Allocate@?$TArray@PAUTAIPlanStep@@@@CAPAPAUTAIPlanStep@@H@Z
// FUNCTION: SHH 0x1060a800 ?Erase@?$TArray@PAUTAIPlanStep@@@@QAEXPAPAUTAIPlanStep@@0@Z

template TArray<TAIPlanStep*>::TArray();
template TArray<TAIPlanStep*>::~TArray();
template void TArray<TAIPlanStep*>::Clear();
template void TArray<TAIPlanStep*>::OnHeapSwitch();
template void TArray<TAIPlanStep*>::OnHeapReset();
template int TArray<TAIPlanStep*>::Add(TAIPlanStep* const&);
template void TArray<TAIPlanStep*>::Expand(int);
template void TArray<TAIPlanStep*>::MoveToNewBuffer();
template void TArray<TAIPlanStep*>::SetAllocLength(int);
template TAIPlanStep** TArray<TAIPlanStep*>::Allocate(int);
template void TArray<TAIPlanStep*>::Erase(TAIPlanStep**, TAIPlanStep**);

// FUNCTION: SHH 0x10608d70 ?RenderDebug@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEXXZ
template void TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::RenderDebug();
// FUNCTION: SHH 0x10608d80 ?DebugText@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEXAAUTString@@@Z
template void TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::DebugText(TString&);
// FUNCTION: SHH 0x10608d90 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x10608e00 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAE@XZ
template TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::~TAIAStarStorageLinkedList();
// FUNCTION: SHH 0x10608e70 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAUTAIAStarNodePlanner@@I@Z
template TAIAStarNodePlanner* TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::CreateAStarNode(unsigned int);
// FUNCTION: SHH 0x10608e90 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEXPAUTAIAStarNodePlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::DestroyAStarNode(TAIAStarNodePlanner*);
// FUNCTION: SHH 0x10608ea0 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXXZ
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::ResetAStarStorage();
// FUNCTION: SHH 0x10608ef0 ?OnHeapSwitch@?$TSimplePool@UTAIAStarNodePlanner@@@@UAEXXZ
template void TSimplePool<TAIAStarNodePlanner>::OnHeapSwitch();
// FUNCTION: SHH 0x10608f20 ?OnHeapReset@?$TSimplePool@UTAIAStarNodePlanner@@@@UAEXXZ
template void TSimplePool<TAIAStarNodePlanner>::OnHeapReset();
// FUNCTION: SHH 0x10608f70 ??0?$TSimplePool@UTAIAStarNodePlanner@@@@QAE@XZ
template TSimplePool<TAIAStarNodePlanner>::TSimplePool();
// FUNCTION: SHH 0x10609030 ??0?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAE@XZ
template TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::TAStarBase();
// FUNCTION: SHH 0x106090f0 ??1?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAE@XZ
template TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::~TAStarBase();
// FUNCTION: SHH 0x10609160 ?InitAStar@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXPAUTAIAStarMapPlanner@@PAUTAIAStarGoalPlanner@@PAUTAIAStarStoragePlanner@@@Z
template void TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::InitAStar(TAIAStarMapPlanner*, TAIAStarGoalPlanner*, TAIAStarStoragePlanner*);
// FUNCTION: SHH 0x10609350 ?SetAStarSource@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXI@Z
template void TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::SetAStarSource(unsigned int);
// FUNCTION: SHH 0x10609380 ?RunAStar@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXPAUTAI@@@Z
template void TAStarBase<TAIAStarMapPlanner, TAIAStarGoalPlanner, TAIAStarStoragePlanner, TAIAStarNodePlanner>::RunAStar(TAI*);
// FUNCTION: SHH 0x10609dc0 ??_G?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609e00 ??1?$TAIAStarStorageBase@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAE@XZ
// FUNCTION: SHH 0x10609e20 ??_E?$TSimplePool@UTAIAStarNodePlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609ec0 ??_E?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609f40 ??_E?$TAIAStarStorageBase@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609f80 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@PAUTAIAStarMapPlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::AddToOpenList(TAIAStarNodePlanner*, TAIAStarMapPlanner*);
// FUNCTION: SHH 0x1060a000 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@PAUTAIAStarMapPlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::AddToClosedList(TAIAStarNodePlanner*, TAIAStarMapPlanner*);
// FUNCTION: SHH 0x1060a060 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::RemoveFromClosedList(TAIAStarNodePlanner*);
// FUNCTION: SHH 0x1060a0a0 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@I@Z
template TAIAStarNodePlanner* TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::FindInOpenList(unsigned int);
// FUNCTION: SHH 0x1060a0d0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@I@Z
template TAIAStarNodePlanner* TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::FindInClosedList(unsigned int);
// FUNCTION: SHH 0x1060a100 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@XZ
template TAIAStarNodePlanner* TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::RemoveCheapestOpenNode();
// FUNCTION: SHH 0x1060a190 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::ClearList(TAIAStarNodePlanner*&);
// FUNCTION: SHH 0x1060a200 ?Reset@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXXZ
template void TSimplePool<TAIAStarNodePlanner>::Reset();
// FUNCTION: SHH 0x1060a4b0 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::RemoveFromOpenList(TAIAStarNodePlanner*);
// FUNCTION: SHH 0x1060a4f0 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::AddToList(TAIAStarNodePlanner*&, TAIAStarNodePlanner*);
// FUNCTION: SHH 0x1060a530 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@PAU2@@Z
template void TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::RemoveFromList(TAIAStarNodePlanner*&, TAIAStarNodePlanner*);
// FUNCTION: SHH 0x1060a5b0 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEPAUTAIAStarNodePlanner@@PAU2@I@Z
template TAIAStarNodePlanner* TAIAStarStorageLinkedList<TAIAStarNodePlanner, TAIAStarMapPlanner>::FindInList(TAIAStarNodePlanner*, unsigned int);
