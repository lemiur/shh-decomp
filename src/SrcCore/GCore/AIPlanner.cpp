// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "AIAStarBase.hpp"
#include "AIAStarPlanner.h"
#include "AIPlanner.h"
#include "AIActionBase.h"
#include "AIActionMgr.h"
#include "AIGoalBase.h"
#include "AIMgr.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIDebug.h"
#include "GObjects/AI.h"
#include "StdAssert.h"
#include "StdString.h"



















TAIPlan::TAIPlan() // FUNCTION: SHH 0x10607560
	: m_pAI(0), m_iPlanStep(0), m_fPlanActivationTime(0.0)
{
}

TAIPlan::~TAIPlan() // FUNCTION: SHH 0x106075e0
{
	if (!TAITools::ObjectIsDead(TAITools::GetAIObjectID(m_pAI)))
	{
		DeactivatePlan();
	}




	TAIPlanStep* pPlanStep;
	for (int i = 0; i < m_dAIPlanSteps.Length(); ++i)
	{
		pPlanStep = m_dAIPlanSteps[i];
		delete pPlanStep;
	}

	m_dAIPlanSteps.Clear();
}









void TAIPlan::Save() // FUNCTION: SHH 0x106076e0
{

}

void TAIPlan::Load() // FUNCTION: SHH 0x106076f0
{

}









void TAIPlan::ActivatePlan(TAI* pAI) // FUNCTION: SHH 0x10607700
{



	if (!pAI)
	{
		return;
	}

	m_pAI = pAI;

	m_fPlanActivationTime = TAITools::GetElapsedTime();

	TAIPlanStep* pPlanStep = m_dAIPlanSteps[0];
	if (pPlanStep)
	{
		TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
		if (pAction)
		{



			if (!pAction->ValidateContextPreconditions(m_pAI, pPlanStep->worldState, false))
			{


				m_pAI->GetBrain()->Set_InvalidatePlan(true);
				return;
			}





			pAI->GetBrain()->Set_CurrentPlanStep(0);

			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Activating Action A: %s (%.2f)", TAITools::ActionNameFromEnum(pPlanStep->eAIAction), pAction->GetActionCost()));
			pAction->ActivateAction(m_pAI, pPlanStep->worldState);



			if (pAction->GetUpdateRate() > 0.0f)
			{
				pAction->UpdateAction(m_pAI, TAITools::GetLastDelta());
			}




			if (pAction->IsActionComplete(m_pAI))
			{
				AdvancePlan();
			}
		}
	}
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









bool TAIPlan::UpdatePlan(float fElapsed) // FUNCTION: SHH 0x10607a20
{


	if (m_iPlanStep >= 0 && m_iPlanStep < (unsigned int)m_dAIPlanSteps.Length())
	{
		EAIActionType eAction = m_dAIPlanSteps[m_iPlanStep]->eAIAction;
		if (eAction != ACTIONTYPE_INVALID)
		{
			TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(eAction);





			pAction->UpdateScript(m_pAI, fElapsed);











			float fNextUpdate = m_pAI->GetBrain()->Get_LastActionUpdateTime() + TAIDatabaseMgr::GetInstance()->GetActionRecord(eAction)->fUpdateRate;





			if (pAction && pAction->GetUpdateRate() > 0.0f && TAIMgr::GetElapsedTime() > fNextUpdate)
			{
				if (!pAction->UpdateAction(m_pAI, fElapsed))
				{
					return false;
				}
			}
		}
	}

	return true;
}






bool TAIPlan::AdvancePlan() // FUNCTION: SHH 0x10607b50
{












	while (true)
	{
		TAIActionBase* pAction;
		TAIPlanStep* pPlanStep = m_dAIPlanSteps[m_iPlanStep];
		if (pPlanStep)
		{
			pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
			if (pAction)
			{
				pAction->ApplyContextEffect(m_pAI, m_pAI->GetWorldState(), &pPlanStep->worldState);
				pAction->DeactivateAction(m_pAI);
			}
		}




		++m_iPlanStep;
		if (m_iPlanStep >= (unsigned int)m_dAIPlanSteps.Length())
		{
			return false;
		}


		pPlanStep = m_dAIPlanSteps[m_iPlanStep];
		if (pPlanStep)
		{
			pAction = TAIMgr::GetActionMgr()->GetAIAction(pPlanStep->eAIAction);
			if (pAction)
			{



				if (!pAction->ValidateContextPreconditions(m_pAI, pPlanStep->worldState, false))
				{
					return false;
				}




				m_pAI->GetBrain()->Set_CurrentPlanStep(m_iPlanStep);



				AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Activating Action B: %s (%.2f)", TAITools::ActionNameFromEnum(pAction->m_eActionType), pAction->GetActionRecord()->fActionCost));
				pAction->ActivateAction(m_pAI, pPlanStep->worldState);
				if (!pAction->IsActionComplete(m_pAI))
				{
					return true;
				}




				pAction->DeactivateAction(m_pAI);
			}
		}
	}

	return false;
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
















TAIPlanner::TAIPlanner() // FUNCTION: SHH 0x10607ec0
{
}

TAIPlanner::~TAIPlanner() // FUNCTION: SHH 0x10607f80
{
	m_AStarStoragePlanner.ResetAStarStorage();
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









bool TAIPlanner::BuildPlan(TAI* pAI, TAIGoalBase* pGoal) // FUNCTION: SHH 0x10608090
{

	TAIDebugMgr::IncrementPlanCounter(pAI);



	m_AStarMapPlanner.InitAStarMapPlanner(pAI);
	m_AStarGoalPlanner.InitAStarGoalPlanner(pAI, &m_AStarMapPlanner, pGoal);




	m_AStar.SetAStarSource((unsigned int)-1);



	AI_DEBUG_MSG(8, pAI, "Planner", TString("Planner starting for Goal '%s'...", TAITools::GoalTypeNameFromEnum(pGoal->GetGoalType())));
	m_AStar.RunAStar(pAI);



	TAIAStarNodePlanner* pNode = m_AStar.GetAStarNodeCur();
	if (!pNode)
	{
		AI_DEBUG_MSG(8, pAI, "Planner", TString("No plan found."));
		return false;
	}



	TAIPlan* pPlan = TAIPlan::AllocatePlan();
	AI_DEBUG_MSG(8, pAI, "Planner", TString("Found a plan."));






	EAIActionType eAction;
	TAIPlanStep* pPlanStep;
	while (pNode)
	{
		eAction = (EAIActionType)pNode->m_AStarNodeID;
		if (eAction == ACTIONTYPE_INVALID)
		{
			break;
		}


		pPlanStep = TAIPlanStep::AllocatePlanStep();
		pPlanStep->eAIAction = eAction;
		AI_DEBUG_MSG(8, pAI, "Planner", TString(" Action: %s", TAITools::ActionNameFromEnum(eAction)));



		pNode = (TAIAStarNodePlanner*)pNode->m_pAStarParent;




		pPlanStep->worldState.CopyWorldState(pNode->m_worldStateGoal);



		pPlan->m_dAIPlanSteps.Add(pPlanStep);





	}

	pGoal->SetAIPlan(pPlan);
	return true;
}





void TAIPlanner::MergeWorldStates(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10608330
{









	TAIWorldStateProperty* pPropGoal;
	TBitField<128>* pFlagsCur = worldStateCur.GetWSPropSetFlags();
	TBitField<128>* pFlagsGoal = worldStateGoal.GetWSPropSetFlags();




	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{



		if (!pFlagsGoal->IsSet(iProp) || pFlagsCur->IsSet(iProp))
		{
			continue;
		}





		pPropGoal = worldStateGoal.GetWSProp(iProp);
		if (!pPropGoal)
		{
			continue;
		}



		TAIWorldStateProperty prop;
		prop.m_eWSKey = pPropGoal->m_eWSKey;
		prop.m_eWSType = WST_Unset;
		EvaluateWorldStateProp(pAI, prop);
		worldStateCur.SetWSProp(&prop);
	}
}










void TAIPlanner::EvaluateWorldStateProp(TAI* pAI, TAIWorldStateProperty& prop) // FUNCTION: SHH 0x10608420
{
	TAIWorldState* pWorldState = pAI->GetWorldState();
	if (!pWorldState)
	{
		return;
	}


	TAIWorldStateProperty* pWSProp = pWorldState->GetWSProp(prop.m_eWSKey, 0);
	if (!pWSProp)
	{
		ASSERTMSG(0, "TAIPlanner::EvaluateWorldStateprop: Unhandled World State.  Make sure this world state value was initialized in TAI or game-level derivative's Initialize().");
		return;
	}

	prop = *pWSProp;
}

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













// FUNCTION: SHH 0x10608d70 ?RenderDebug@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEXXZ

// FUNCTION: SHH 0x10608d80 ?DebugText@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEXAAUTString@@@Z

// FUNCTION: SHH 0x10608d90 ??0?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAE@XZ

// FUNCTION: SHH 0x10608e00 ??1?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAE@XZ

// FUNCTION: SHH 0x10608e70 ?CreateAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAUTAIAStarNodePlanner@@I@Z

// FUNCTION: SHH 0x10608e90 ?DestroyAStarNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEXPAUTAIAStarNodePlanner@@@Z

// FUNCTION: SHH 0x10608ea0 ?ResetAStarStorage@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXXZ

// FUNCTION: SHH 0x10608ef0 ?OnHeapSwitch@?$TSimplePool@UTAIAStarNodePlanner@@@@UAEXXZ

// FUNCTION: SHH 0x10608f20 ?OnHeapReset@?$TSimplePool@UTAIAStarNodePlanner@@@@UAEXXZ

// FUNCTION: SHH 0x10608f70 ??0?$TSimplePool@UTAIAStarNodePlanner@@@@QAE@XZ

// FUNCTION: SHH 0x10609030 ??0?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAE@XZ

// FUNCTION: SHH 0x106090f0 ??1?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAE@XZ

// FUNCTION: SHH 0x10609160 ?InitAStar@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXPAUTAIAStarMapPlanner@@PAUTAIAStarGoalPlanner@@PAUTAIAStarStoragePlanner@@@Z

// FUNCTION: SHH 0x10609350 ?SetAStarSource@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXI@Z

// FUNCTION: SHH 0x10609380 ?RunAStar@?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@QAEXPAUTAI@@@Z

// FUNCTION: SHH 0x10609dc0 ??_G?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609e00 ??1?$TAIAStarStorageBase@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAE@XZ
// FUNCTION: SHH 0x10609e20 ??_E?$TSimplePool@UTAIAStarNodePlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609ec0 ??_E?$TAStarBase@UTAIAStarMapPlanner@@UTAIAStarGoalPlanner@@UTAIAStarStoragePlanner@@UTAIAStarNodePlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609f40 ??_E?$TAIAStarStorageBase@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10609f80 ?AddToOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@PAUTAIAStarMapPlanner@@@Z

// FUNCTION: SHH 0x1060a000 ?AddToClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@PAUTAIAStarMapPlanner@@@Z

// FUNCTION: SHH 0x1060a060 ?RemoveFromClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z

// FUNCTION: SHH 0x1060a0a0 ?FindInOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@I@Z

// FUNCTION: SHH 0x1060a0d0 ?FindInClosedList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@I@Z

// FUNCTION: SHH 0x1060a100 ?RemoveCheapestOpenNode@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEPAUTAIAStarNodePlanner@@XZ

// FUNCTION: SHH 0x1060a190 ?ClearList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@@Z

// FUNCTION: SHH 0x1060a200 ?Reset@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXXZ

// FUNCTION: SHH 0x1060a4b0 ?RemoveFromOpenList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z

// FUNCTION: SHH 0x1060a4f0 ?AddToList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@PAU2@@Z

// FUNCTION: SHH 0x1060a530 ?RemoveFromList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEXAAPAUTAIAStarNodePlanner@@PAU2@@Z

// FUNCTION: SHH 0x1060a5b0 ?FindInList@?$TAIAStarStorageLinkedList@UTAIAStarNodePlanner@@UTAIAStarMapPlanner@@@@IAEPAUTAIAStarNodePlanner@@PAU2@I@Z


// FUNCTION: SHH 0x106088e0 ??_GTAIPlan@@UAEPAXI@Z
// FUNCTION: SHH 0x10608920 ??_ETAIAStarPlanner@@UAEPAXI@Z
// FUNCTION: SHH 0x10608960 ??1TAIAStarPlanner@@UAE@XZ
// FUNCTION: SHH 0x10608980 ??_ETAIPlanner@@MAEPAXI@Z
// FUNCTION: SHH 0x106089c0 ??1TAIAStarStoragePlanner@@UAE@XZ
// FUNCTION: SHH 0x10608a60 ??_GTAIAStarStoragePlanner@@UAEPAXI@Z
// FUNCTION: SHH 0x10608d50 ??1TAIWorldStateProperty@@UAE@XZ
