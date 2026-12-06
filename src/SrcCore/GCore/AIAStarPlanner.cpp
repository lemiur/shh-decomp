// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AIEnumValues.h"
#include "AIAStarPlanner.h"
#include "AIActionBase.h"
#include "AIActionMgr.h"
#include "AIDatabase.h"
#include "AIGoalBase.h"
#include "AIMgr.h"
#include "AIPlanner.h"
#include "AITools.h"
#include "GO.h"
#include "Slayer/standard/StdBitField.h"
#include "StdMem_Track.h"
#include "StdString.h"
#include "GObjects/AI.h"

















TAIAStarNodePlanner::TAIAStarNodePlanner() // FUNCTION: SHH 0x105df560
	: m_pAStar(0)
{
	m_worldStateCur.ResetWS();
	m_worldStateGoal.ResetWS();
}

TAIAStarNodePlanner::~TAIAStarNodePlanner() // FUNCTION: SHH 0x105df660
{

}

void TAIAStarNodePlanner::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x105df6d0
{

}

void TAIAStarNodePlanner::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x105df6e0
{
	TAIAStarMapPlanner* pMap = m_pAStar->GetAStarMap();
	if (pMap)
	{
		TAIActionBase* pAction = pMap->GetAIAction(m_AStarNodeID);
		if (pAction)
		{
			text.Set("Planner Expanding Action: %s", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionClass));
		}
		else
		{
			text.Set("Planner Expanding Goal");
		}
	}
}
















TAIAStarGoalPlanner::TAIAStarGoalPlanner() // FUNCTION: SHH 0x105df760
{
	m_AStarNodeDestID = (unsigned int)-1;
	m_pAStarMapPlanner = 0;
	m_pAIGoal = 0;
}

TAIAStarGoalPlanner::~TAIAStarGoalPlanner() // FUNCTION: SHH 0x105df790
{
}









void TAIAStarGoalPlanner::InitAStarGoalPlanner(TAI* pAI, TAIAStarMapPlanner* pAStarMapPlanner, TAIGoalBase* pGoal) // FUNCTION: SHH 0x105df7a0
{
	m_pAI = pAI;
	m_pAStarMapPlanner = pAStarMapPlanner;
	m_pAIGoal = pGoal;
}










float TAIAStarGoalPlanner::GetHeuristicDistance(TAIAStarNodePlanner* pAStarNode) // FUNCTION: SHH 0x105df7d0
{










	TAIAStarNodePlanner* pNode = pAStarNode;
	TAIActionBase* pAction = m_pAStarMapPlanner->GetAIAction(pAStarNode->m_AStarNodeID);




	if (pAction)
	{


		pAction->SolvePlanWSVariable(m_pAI, pNode->m_worldStateCur, pNode->m_worldStateGoal);
		pAction->SetDynPlanWSPreconditions(m_pAI, pNode->m_worldStateGoal);



		pAction->SetPlanWSPreconditions(m_pAI, pNode->m_worldStateGoal);




		TAIMgr::GetPlanner()->MergeWorldStates(m_pAI, pNode->m_worldStateCur, pNode->m_worldStateGoal);
	}
	else if (m_pAIGoal)
	{


		m_pAIGoal->SetWSSatisfaction(pNode->m_worldStateGoal);





		TAIMgr::GetPlanner()->MergeWorldStates(m_pAI, pNode->m_worldStateCur, pNode->m_worldStateGoal);
	}
	return (float)pNode->m_worldStateCur.GetNumWorldStateDifferences(pNode->m_worldStateGoal);
}










float TAIAStarGoalPlanner::GetActualCost(TAI* pAI, TAIAStarNodePlanner* pAStarNodeA, TAIAStarNodePlanner* pAStarNodeB) // FUNCTION: SHH 0x105df8e0
{





	TAIAStarNodePlanner* pNodeA = pAStarNodeA;
	TAIAStarNodePlanner* pNodeB = pAStarNodeB;



	pNodeB->m_worldStateCur.CopyWorldState(pNodeA->m_worldStateCur);
	pNodeB->m_worldStateGoal.CopyWorldState(pNodeA->m_worldStateGoal);

	TAIActionBase* pAction = m_pAStarMapPlanner->GetAIAction(pAStarNodeB->m_AStarNodeID);
	if (pAction)
		return pAction->GetActionCost();
	return 1.0f;
}









bool TAIAStarGoalPlanner::IsSearchFinished(TAIAStarNodePlanner* pAStarNode) // FUNCTION: SHH 0x105df950
{


	if (!pAStarNode)
		return true;

	TAIAStarNodePlanner* pNode = pAStarNode;



	if (IsPlanValid(pNode))
	{
		return true;
	}

	return false;
}










bool TAIAStarGoalPlanner::IsPlanValid(TAIAStarNodePlanner* pAStarNode) // FUNCTION: SHH 0x105df990
{


	TAIWorldState worldState;
	TAIMgr::GetPlanner()->MergeWorldStates(m_pAI, worldState, pAStarNode->m_worldStateCur);




	TAIActionBase* pAction = m_pAStarMapPlanner->GetAIAction(pAStarNode->m_AStarNodeID);
	if (!pAction)
		return false;

	TAIAStarNodePlanner* pNodeParent = 0;



	while (pAction)
	{


		pNodeParent = (TAIAStarNodePlanner*)pAStarNode->m_pAStarParent;



		if (!pAction->ValidateWSEffects(m_pAI, worldState, pNodeParent->m_worldStateGoal))
		{
			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Effect failed: %s", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType)));
			return false;
		}



		EAIWorldStatePropKey eFailedWSK = WSK_INVALID;
		if (!pAction->ValidateWSPreconditions(m_pAI, worldState, pNodeParent->m_worldStateGoal, &eFailedWSK))
		{
			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Precondition failed: %s (%s)", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType), GetAIWorldStatePropertyName(eFailedWSK)));
			return false;
		}

		if (!pAction->ValidateContextPreconditions(m_pAI, pNodeParent->m_worldStateGoal, true))
		{
			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Real-time Precondition failed: %s", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType)));
			return false;
		}




		if (pAction->GetActionProbability(m_pAI) < 1.0f && pAction->GetActionProbability(m_pAI) < TGO::RandInRange(0.0f, 1.0f))
		{
			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Probability failed: %s", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType)));
			pAction->FailActionProbability(m_pAI);
			return false;
		}



		pAction->ApplyWSEffect(m_pAI, &worldState, &pNodeParent->m_worldStateGoal);



		pAStarNode = (TAIAStarNodePlanner*)pAStarNode->m_pAStarParent;
		if (pAStarNode)
		{
			pAction = m_pAStarMapPlanner->GetAIAction(pAStarNode->m_AStarNodeID);
		}
	}





	if (m_pAIGoal && pNodeParent)
	{
		if (pNodeParent->m_worldStateGoal.GetNumUnsatisfiedWorldStateProps(worldState) > 0)
		{
			AI_DEBUG_MSG(8, m_pAI, "Planner", TString("Goal conditions not met by current plan."));
			return false;
		}

		return true;
	}

	return false;
}


















void TAIAStarStoragePlanner::InitAStarStoragePlanner(TAIAStarPlanner* pAStarMachine) // FUNCTION: SHH 0x105dff10
{
	m_pAIAStarMachine = pAStarMachine;
	m_NodePool.PreAllocate(TAITools::GetNumActions() + 1);
}









TAIAStarNodePlanner* TAIAStarStoragePlanner::CreateAStarNode(unsigned int AStarNodeID) // FUNCTION: SHH 0x105dff40
{



	Mem_PushCategory("AI_AI_MEMCAT_PLANNER", MEMORYGROUP_PROGRAMMING);


	TAIAStarNodePlanner* pNode = m_NodePool.Alloc();
	pNode->m_AStarNodeID = AStarNodeID;
	pNode->m_pAStar = m_pAIAStarMachine;

	Mem_PopCategory("AI_AI_MEMCAT_PLANNER");

	return pNode;
}









void TAIAStarStoragePlanner::DestroyAStarNode(TAIAStarNodePlanner* pAStarNode) // FUNCTION: SHH 0x105dffa0
{
	m_NodePool.Free(pAStarNode);
}

















TAIAStarMapPlanner::TAIAStarMapPlanner() // FUNCTION: SHH 0x105dffc0
{
	m_pAI = 0;
	m_bEffectTableBuilt = false;


}

TAIAStarMapPlanner::~TAIAStarMapPlanner() // FUNCTION: SHH 0x105e0030
{
}









void TAIAStarMapPlanner::BuildEffectActionsTable() // FUNCTION: SHH 0x105e0080
{
	if (m_bEffectTableBuilt)
		return;



	if (m_dEffectActions.Length() == 0)
	{
		m_dEffectActions.SetLength(TAITools::GetNumWorldStateProps(), TArray<EAIActionType>());
	}









	TAIActionBase* pAction;
	int iEffect;
	TAIWorldState* pEffects;
	int nActions = TAIMgr::GetActionMgr()->GetNumAIActions();
	TBitField<128>* pSetFlags;
	for (int iAction = 0; iAction < nActions; ++iAction)
	{


		pAction = TAIMgr::GetActionMgr()->GetAIAction((EAIActionType)iAction);
		if (!pAction)
			continue;






		pEffects = pAction->GetActionEffects();
		if (!pEffects)
			continue;






		pSetFlags = pEffects->GetWSPropSetFlags();
		if (!pSetFlags)
			continue;






		for (iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
		{


			if (pSetFlags->IsSet(iEffect))
			{
				m_dEffectActions[iEffect].Add((EAIActionType)iAction);
			}
		}
	}

	m_bEffectTableBuilt = true;

}









void TAIAStarMapPlanner::InitAStarMapPlanner(TAI* pAI) // FUNCTION: SHH 0x105e01d0
{
	if (m_pAI == pAI)
		return;

	m_pAI = pAI;
}









int CompareActions(const EAIActionType* arg1, const EAIActionType* arg2) // FUNCTION: SHH 0x105e0200
{
	if (!arg1 || !arg2)
		return 0;



	EAIActionType eAction1 = *arg1;
	EAIActionType eAction2 = *arg2;

	TAIActionBase* pAction1 = TAIMgr::GetActionMgr()->GetAIAction(eAction1);
	TAIActionBase* pAction2 = TAIMgr::GetActionMgr()->GetAIAction(eAction2);
	if (!pAction1 || !pAction2)
		return 0;



	if (pAction1->GetActionPrecedence() > pAction2->GetActionPrecedence())
	{
		return 1;
	}
	if (pAction1->GetActionPrecedence() < pAction2->GetActionPrecedence())
	{
		return -1;
	}

	return 0;
}











int TAIAStarMapPlanner::GetNumAStarNeighbors(TAI* pAI, TAIAStarNodePlanner* pAStarNode) // FUNCTION: SHH 0x105e02c0
{

	if (!pAStarNode)
		return 0;






	m_nNeighborActions = 0;
	m_dNeighborActions.Clear();

	TAIAStarNodePlanner* pNode = pAStarNode;
	TBitField<128>* pFlagsCur = pNode->m_worldStateCur.GetWSPropSetFlags();
	TBitField<128>* pFlagsGoal = pNode->m_worldStateGoal.GetWSPropSetFlags();
	EAIWorldStatePropKey eWSKey;
	TAIWorldStateProperty* pPropCur;
	TAIWorldStateProperty* pPropGoal;
	EAIActionType eAction;
	TAIActionBase* pAction;

	for (int iEffect = 0; iEffect < TAITools::GetNumWorldStateProps(); ++iEffect)
	{



		if (!pFlagsCur->IsSet(iEffect) || !pFlagsGoal->IsSet(iEffect))
			continue;


		eWSKey = (EAIWorldStatePropKey)iEffect;
		pPropCur = pNode->m_worldStateCur.GetWSProp(eWSKey, m_pAI->GetHOBJECT());
		pPropGoal = pNode->m_worldStateGoal.GetWSProp(eWSKey, m_pAI->GetHOBJECT());






		if (pPropCur && pPropGoal && (pPropCur->m_nWSValue != pPropGoal->m_nWSValue || pPropCur->m_eWSType != pPropGoal->m_eWSType))
		{
			for (int iAction = 0; iAction < m_dEffectActions[eWSKey].Length(); ++iAction)
			{
				eAction = m_dEffectActions[eWSKey][iAction];

				if (eAction == (EAIActionType)pAStarNode->m_AStarNodeID)
					continue;


				if (!TAIMgr::GetActionMgr()->IsActionInAIActionSet(m_pAI, eAction, true))
					continue;



				pAction = TAIMgr::GetActionMgr()->GetAIAction(eAction);





				if (!pAction->IsAggressionValid(m_pAI))
				{





					// original quirk: format string omits %s despite passing action name (R36)
					AI_DEBUG_MSG(8, m_pAI, "Planner", TString("  Action not neighbor (aggr).", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType)));
					continue;
				}



				if (!pAction || !pAction->ValidateContextPreconditions(m_pAI, pNode->m_worldStateGoal, true))
				{
					AI_DEBUG_MSG(8, m_pAI, "Planner", TString("  Action not neighbor (precon): %s", TAITools::ActionNameFromEnum(pAction->GetActionRecord()->eActionType)));
					continue;
				}


				m_dNeighborActions.Add(eAction);
				++m_nNeighborActions;

				if (m_nNeighborActions >= TAITools::GetNumActions())
					break;
			}
		}

		if (m_nNeighborActions >= TAITools::GetNumActions())
			break;
	}





	if (m_nNeighborActions > 1)
	{
		m_dNeighborActions.Sort(CompareActions);
	}




	if (TAIDebugMgr::m_nDebugLevelFlags & 8)
	{
		EAIActionType eNodeAction = (EAIActionType)pNode->m_AStarNodeID;

		TString neighborList;
		neighborList.Set("%s Neighbors:", TAITools::ActionNameFromEnum(eNodeAction));
		for (int iNeighbor = 0; iNeighbor < m_nNeighborActions; ++iNeighbor)
		{
			EAIActionType eNeighborAction = m_dNeighborActions[iNeighbor];
			neighborList += TString("%s,", TAITools::ActionNameFromEnum(eNeighborAction));
		}
		AI_DEBUG_MSG(8, m_pAI, "Planner", TString(neighborList));


		// original debug breakpoint quirk (R36)
		if (eNodeAction == ACTIONTYPE_AttackFromCover)
		{
			int i = 1;
		}
	}
	return m_nNeighborActions;
}










unsigned int TAIAStarMapPlanner::GetAStarNeighbor(TAI* pAI, TAIAStarNodePlanner* pAStarNode, int iNeighbor, TAIAStarStoragePlanner* pAStarStorage) // FUNCTION: SHH 0x105e0830
{
	return m_dNeighborActions[iNeighbor];
}









void TAIAStarMapPlanner::SetAStarFlags(unsigned int AStarNodeID, unsigned int dwFlags, unsigned int dwMask) // FUNCTION: SHH 0x105e0850
{



}









unsigned int TAIAStarMapPlanner::GetAStarFlags(unsigned int AStarNodeID) // FUNCTION: SHH 0x105e0860
{
	return 0;
}









TAIActionBase* TAIAStarMapPlanner::GetAIAction(unsigned int AStarNodeID) // FUNCTION: SHH 0x105e0870
{
	return TAIMgr::GetActionMgr()->GetAIAction((EAIActionType)AStarNodeID);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105e0d60 ??_GTAIAStarNodePlanner@@UAEPAXI@Z

// FUNCTION: SHH 0x105e0da0 ?IsSet@?$TBitField@$0IA@@@QBE_NI@Z
template bool TBitField<128>::IsSet(unsigned int) const;

// FUNCTION: SHH 0x105e0e20 ??0?$TArray@W4EAIActionType@@@@QAE@XZ
template TArray<EAIActionType>::TArray();
// FUNCTION: SHH 0x105e0ea0 ??1?$TArray@W4EAIActionType@@@@UAE@XZ
template TArray<EAIActionType>::~TArray();
// FUNCTION: SHH 0x105e0fb0 ?Clear@?$TArray@W4EAIActionType@@@@QAEXXZ
template void TArray<EAIActionType>::Clear();
// FUNCTION: SHH 0x105e1050 ?OnHeapSwitch@?$TArray@W4EAIActionType@@@@UAEXXZ
template void TArray<EAIActionType>::OnHeapSwitch();
// FUNCTION: SHH 0x105e1090 ?OnHeapReset@?$TArray@W4EAIActionType@@@@UAEXXZ
template void TArray<EAIActionType>::OnHeapReset();
// FUNCTION: SHH 0x105e1170 ?Add@?$TArray@W4EAIActionType@@@@QAEHABW4EAIActionType@@@Z
template int TArray<EAIActionType>::Add(EAIActionType const&);
// FUNCTION: SHH 0x105e12c0 ?Sort@?$TArray@W4EAIActionType@@@@QAEXP6AHPBW4EAIActionType@@0@Z@Z
template void TArray<EAIActionType>::Sort(int (__cdecl*)(EAIActionType const*, EAIActionType const*));
// FUNCTION: SHH 0x105e15c0 ??0?$TArray@U?$TArray@W4EAIActionType@@@@@@QAE@XZ
template TArray<TArray<EAIActionType> >::TArray();
// FUNCTION: SHH 0x105e1640 ??1?$TArray@U?$TArray@W4EAIActionType@@@@@@UAE@XZ
template TArray<TArray<EAIActionType> >::~TArray();
// FUNCTION: SHH 0x105e1770 ?OnHeapSwitch@?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEXXZ
template void TArray<TArray<EAIActionType> >::OnHeapSwitch();
// FUNCTION: SHH 0x105e17b0 ?OnHeapReset@?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEXXZ
template void TArray<TArray<EAIActionType> >::OnHeapReset();
// FUNCTION: SHH 0x105e18b0 ?SetLength@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXHABU?$TArray@W4EAIActionType@@@@@Z
template void TArray<TArray<EAIActionType> >::SetLength(int, TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e19f0 ??_E?$TArray@W4EAIActionType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105e1a30 ??_G?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105e1a70 ??0?$TArray@W4EAIActionType@@@@QAE@ABU0@@Z
template TArray<EAIActionType>::TArray(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e1b40 ?At@?$TArray@W4EAIActionType@@@@QAEAAW4EAIActionType@@H@Z
template EAIActionType& TArray<EAIActionType>::At(int);
// FUNCTION: SHH 0x105e1c30 ?Sort@?$TArray@W4EAIActionType@@@@QAEXHHP6AHPBW4EAIActionType@@0@Z@Z
template void TArray<EAIActionType>::Sort(int, int, int (__cdecl*)(EAIActionType const*, EAIActionType const*));
// FUNCTION: SHH 0x105e1d40 ?Expand@?$TArray@W4EAIActionType@@@@AAEXH@Z
template void TArray<EAIActionType>::Expand(int);
// FUNCTION: SHH 0x105e1de0 ?MoveToNewBuffer@?$TArray@W4EAIActionType@@@@AAEXXZ
template void TArray<EAIActionType>::MoveToNewBuffer();
// FUNCTION: SHH 0x105e1fb0 ?At@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEAAU?$TArray@W4EAIActionType@@@@H@Z
template TArray<EAIActionType>& TArray<TArray<EAIActionType> >::At(int);
// FUNCTION: SHH 0x105e20a0 ?Erase@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXPAU?$TArray@W4EAIActionType@@@@0@Z
template void TArray<TArray<EAIActionType> >::Erase(TArray<EAIActionType>*, TArray<EAIActionType>*);
// FUNCTION: SHH 0x105e21c0 ?Expand@?$TArray@U?$TArray@W4EAIActionType@@@@@@AAEXH@Z
template void TArray<TArray<EAIActionType> >::Expand(int);
// FUNCTION: SHH 0x105e2260 ??4?$TArray@W4EAIActionType@@@@QAEAAU0@ABU0@@Z
template TArray<EAIActionType>& TArray<EAIActionType>::operator=(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e2340 ?Add@?$TArray@W4EAIActionType@@@@QAEXABU1@@Z
template void TArray<EAIActionType>::Add(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e23d0 ?SetAllocLength@?$TArray@W4EAIActionType@@@@QAEXH@Z
template void TArray<EAIActionType>::SetAllocLength(int);
// FUNCTION: SHH 0x105e25f0 ?Allocate@?$TArray@W4EAIActionType@@@@CAPAW4EAIActionType@@H@Z
template EAIActionType* TArray<EAIActionType>::Allocate(int);
// FUNCTION: SHH 0x105e2640 ?SetAllocLength@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXH@Z
template void TArray<TArray<EAIActionType> >::SetAllocLength(int);
// FUNCTION: SHH 0x105e27a0 ?Reset@?$TArray@W4EAIActionType@@@@QAEXXZ
template void TArray<EAIActionType>::Reset();
// FUNCTION: SHH 0x105e2870 ?Erase@?$TArray@W4EAIActionType@@@@QAEXPAW4EAIActionType@@0@Z
template void TArray<EAIActionType>::Erase(EAIActionType*, EAIActionType*);
// FUNCTION: SHH 0x105e2970 ??$Add@PBW4EAIActionType@@@?$TArray@W4EAIActionType@@@@QAEXPBW4EAIActionType@@0@Z
template void TArray<EAIActionType>::Add<EAIActionType const*>(EAIActionType const*, EAIActionType const*);
// FUNCTION: SHH 0x105e29b0 ?Allocate@?$TArray@U?$TArray@W4EAIActionType@@@@@@CAPAU?$TArray@W4EAIActionType@@@@H@Z
template TArray<EAIActionType>* TArray<TArray<EAIActionType> >::Allocate(int);
// FUNCTION: SHH 0x105e2a00 ??$UninitializedCopy@PAU?$TArray@W4EAIActionType@@@@PAU1@@opt@@YAXPAU?$TArray@W4EAIActionType@@@@00@Z
template void opt::UninitializedCopy<TArray<EAIActionType>*, TArray<EAIActionType>*>(TArray<EAIActionType>*, TArray<EAIActionType>*, TArray<EAIActionType>*);
// FUNCTION: SHH 0x105e2ac0 ??$Move@PAU?$TArray@W4EAIActionType@@@@PAU1@@opt@@YAXPAU?$TArray@W4EAIActionType@@@@00@Z
template void opt::Move<TArray<EAIActionType>*, TArray<EAIActionType>*>(TArray<EAIActionType>*, TArray<EAIActionType>*, TArray<EAIActionType>*);

// FUNCTION: SHH 0x105e12f0 ?PreAllocate@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXH@Z
template void TSimplePool<TAIAStarNodePlanner>::PreAllocate(int);
// FUNCTION: SHH 0x105e1400 ?Alloc@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEPAUTAIAStarNodePlanner@@XZ
template TAIAStarNodePlanner* TSimplePool<TAIAStarNodePlanner>::Alloc();
// FUNCTION: SHH 0x105e14d0 ?Free@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z
template void TSimplePool<TAIAStarNodePlanner>::Free(TAIAStarNodePlanner*);
// FUNCTION: SHH 0x105e1eb0 ?GetMemory@?$TSimplePool@UTAIAStarNodePlanner@@@@AAEPAUSimplePoolNode@1@XZ
template TSimplePool<TAIAStarNodePlanner>::SimplePoolNode* TSimplePool<TAIAStarNodePlanner>::GetMemory();
