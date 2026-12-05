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
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AIAttributes.h"
#include "GObjects/GO.h"
#include "StdTimer.h"
#include "StdSimple.h"




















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










void TAIGoalMgr::Terminate(bool bDestroyAll) // FUNCTION: SHH 0x105fe110
{
	TAIGoalBase* pGoal;


	for (int iGoal = m_dGoals.Length() - 1; iGoal >= 0; iGoal--)
	{
		pGoal = m_dGoals[iGoal];

		if (!pGoal->IsPermanentGoal() || bDestroyAll)
		{

			AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Removing Goal %s", TAITools::GoalTypeNameFromEnum(pGoal->GetGoalType())));
			RemoveGoal(pGoal->GetGoalType());
		}
		else if (pGoal->IsPermanentGoal())
		{

			AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Goal %s is permanent and was not removed.", TAITools::GoalTypeNameFromEnum(pGoal->GetGoalType())));
		}
	}
}









void TAIGoalMgr::SetGoalSet(unsigned int nGoalSetID, bool bClearGoals) // FUNCTION: SHH 0x105fe290
{

	ASSERTMSG(nGoalSetID != (-1), "TAIGoalMgr::SetGoalSet(): Invalid goal set.");



	TAIDB_GoalSetRecord* pGoalSet = TAIDatabaseMgr::GetInstance()->GetGoalSetRecord(nGoalSetID);
	if (!pGoalSet) Warning(WARNING_Programming, "TAIGoalMgr::SetGoalSet(): Goal set record could not be retrieved.  Please ensure you have the latest Engine/AI folder.");



	if (bClearGoals)
	{
		Terminate(false);
		Initialize(m_pAI);



		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Character, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);



		factQuery.SetFactType(FACT_Disturbance, 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);



		m_pAI->GetBrain()->Set_InvalidateTarget(true);
	}

	m_nGoalSet = nGoalSetID;
	m_fGoalSetTime = TAITools::GetElapsedTime();




	for (int iGoal = 0; iGoal < TAITools::GetNumGoals(); iGoal++)
	{
		EAIGoalType eGoalType = (EAIGoalType)iGoal;



		bool bRequired = false;
		TAIDB_GoalRecord* pGoalDB = TAIDatabaseMgr::GetInstance()->GetGoalRecord(eGoalType);
		if (pGoalDB)
		{
			bRequired = pGoalDB->bRequired;
		}
		else
		{

			Warning(WARNING_Programming, TString("Unable to locate database record for goal \"%s\".", TAITools::GoalTypeNameFromEnum(eGoalType)));
		}




		if (bRequired || m_pAI->GetAttributes()->GoalInSet(eGoalType))
		{
			AddGoal(eGoalType, m_fGoalSetTime);
		}
	}

}









TAIGoalBase* TAIGoalMgr::AllocateGoal(EAIGoalType eGoalType) // FUNCTION: SHH 0x105fe650
{
	TAIGoalBase* pGoal = TGCoreInterface::GetGCoreInterface()->AI_AllocateGoal(eGoalType);

	if (!pGoal)
	{


		ASSERTMSG(0, TString("TAIGoalMgr::AllocateGoal(): Failed to allocate goal \"%s\".  Update TGCoreInterface::AllocateAIGoal().", TAITools::GoalTypeNameFromEnum(eGoalType)));
	}

	return pGoal;
}









TAIGoalBase* TAIGoalMgr::AddGoal(EAIGoalType eGoalType, float fTime) // FUNCTION: SHH 0x105fe760
{

	ASSERTMSG(eGoalType != GOALTYPE_INVALID && eGoalType < TAITools::GetNumGoals(), "TAIGoalmgr::AddGoal(): Invalid goal type specified.");


	TAIGoalBase* pGoal = 0;




	for (int iGoal = 0; iGoal < m_dGoals.Length(); iGoal++)
	{
		pGoal = m_dGoals[iGoal];
		if (pGoal && pGoal->GetGoalType() == eGoalType)
		{
			return pGoal;
		}
	}

	TAIDB_GoalRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetGoalRecord(eGoalType);
	if (pRecord && pRecord->eGoalClass != GOALTYPE_INVALID)
	{




		pGoal = AllocateGoal(pRecord->eGoalClass);
		if (!pGoal)
		{
			ASSERTMSG(0, TString("TAIGoalMgr::AddGoal(): Failed to allocate new goal of type %s", TAITools::GoalTypeNameFromEnum(pRecord->eGoalType)));
			return 0;
		}

		m_dGoals.Add(pGoal);



		pGoal->InitGoal(m_pAI, eGoalType, pRecord);
	}
	else
	{


		ASSERTMSG(0, TString("TAIGoalMgr::AddGoal(): Failed to retrieve record for goal type %s", TAITools::GoalTypeNameFromEnum(eGoalType)));
		return 0;
	}

	return pGoal;
}









void TAIGoalMgr::RemoveGoal(EAIGoalType eGoalType) // FUNCTION: SHH 0x105fea50
{
	ASSERTMSG(eGoalType != GOALTYPE_INVALID, "TAIGoalMgr::RemoveGoal(): Invalid goal type specified.");



	TAIGoalBase* pGoal = 0;
	TAIGoalBase** itGoal;
	for (itGoal = m_dGoals.Begin(); itGoal != m_dGoals.End(); itGoal++)
	{
		pGoal = *itGoal;
		if (pGoal && pGoal->GetGoalType() == eGoalType)
		{


			if (m_pCurrentGoal == pGoal)
			{
				m_pAI->GetBrain()->Set_CurrentGoal(0);
				m_pAI->GetBrain()->Set_InvalidatePlan(true);
				m_pCurrentGoal = 0;
			}



			pGoal->TermGoal();
			delete pGoal;
			m_dGoals.Erase(itGoal, itGoal + 1);

			break;
		}
	}
}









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









void TAIGoalMgr::UpdateGoalRelevances(bool bReplan) // FUNCTION: SHH 0x105fecf0
{
	bool bGoalChanged = false;
	bool bRequiresHigherInterruptPriority = false;










	if (m_pCurrentGoal && m_pCurrentGoal->GetGoalRelevance() > 0.0f && !m_pCurrentGoal->IsPlanInterruptible())
	{
		bRequiresHigherInterruptPriority = true;
	}




	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_GoalRelevance");

	TAIGoalBase* pMaxGoal = FindMostRelevantGoal(true);

	TTimerManager::PopTimer(__FILE__, __LINE__);



	while (pMaxGoal)
	{






		if (pMaxGoal && m_pCurrentGoal && pMaxGoal != m_pCurrentGoal && m_pCurrentGoal->GetGoalRelevance() == pMaxGoal->GetGoalRelevance())
		{
			pMaxGoal = m_pCurrentGoal;
		}






		if (pMaxGoal == m_pCurrentGoal && !bReplan && !m_pCurrentGoal->ReplanRequired())
		{
			break;
		}









		if (bRequiresHigherInterruptPriority && pMaxGoal && m_pCurrentGoal && pMaxGoal != m_pCurrentGoal && pMaxGoal->GetInterruptPriority() <= m_pCurrentGoal->GetInterruptPriority())
		{
			pMaxGoal->ClearGoalRelevance();
		}
		else
		{


			if (pMaxGoal->GetActivateChance() < 1.0f && pMaxGoal->GetActivateChance() < TGO::RandInRange(0.0f, 1.0f))
			{
				pMaxGoal->ClearGoalRelevance();
			}
			else if (pMaxGoal->BuildPlan())
			{
				if (m_pCurrentGoal)
				{
					m_pCurrentGoal->DeactivateGoal();

					AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Deactivating Goal: %s", TAITools::GoalTypeNameFromEnum(m_pCurrentGoal->GetGoalType())));
				}

				m_pCurrentGoal = pMaxGoal;

				AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Selected Goal: %s", TAITools::GoalTypeNameFromEnum(m_pCurrentGoal->GetGoalType())));



				m_pCurrentGoal->ActivateGoal();
				m_pCurrentGoal->ActivatePlan();

				bGoalChanged = true;
				break;
			}
			else
			{
				pMaxGoal->HandleBuildPlanFailure();
			}
		}


		pMaxGoal = FindMostRelevantGoal(false);
	}




	if (bReplan && !pMaxGoal && !bRequiresHigherInterruptPriority)
	{
		m_pCurrentGoal = 0;
		m_pAI->ClearState(STATE_INVALID);
	}




	m_pAI->GetBrain()->Set_LastGoalRelevanceCalcTime(TAIMgr::GetElapsedTime());



	m_pAI->GetBrain()->Set_SelectAction(false);










}












TAIGoalBase* TAIGoalMgr::FindMostRelevantGoal(bool bRecalculate) // FUNCTION: SHH 0x105ff0b0
{
	float fRelevance = 0.0f;
	float fBestRelevance = 0.0f;

	float fNextRecalcTime = 0.0f;

	TAIGoalBase* pGoal = 0;
	TAIGoalBase* pMaxGoal = 0;




	for (int iGoal = 0; iGoal < m_dGoals.Length(); iGoal++)
	{
		pGoal = m_dGoals[iGoal];

		if (bRecalculate)
		{



			fNextRecalcTime = pGoal->GetNextRecalcTime();


			if ((pGoal != m_pCurrentGoal || !m_pAI->GetPlan()) && fNextRecalcTime > 0.0f && fNextRecalcTime > TAITools::GetElapsedTime())
			{
				pGoal->ClearGoalRelevance();
			}
			else
			{




				if (!pGoal->GetReEvalOnSatisfaction() && pGoal->IsWSSatisfied(*m_pAI->GetWorldState()))
				{
					pGoal->ClearGoalRelevance();
				}
				else
				{




					if (!pGoal->IsAwarenessValid() || !pGoal->IsAggressionValid())
					{
						pGoal->ClearGoalRelevance();
					}
					else
					{






						pGoal->CalculateGoalRelevance();


						if (fNextRecalcTime > 0.0f)
						{
							pGoal->SetNextRecalcTime();
						}
					}
				}
			}
		}

		fRelevance = pGoal->GetGoalRelevance();



		if (fRelevance > fBestRelevance)
		{
			fBestRelevance = fRelevance;
			pMaxGoal = pGoal;
		}
	}



	return pMaxGoal;
}






void TAIGoalMgr::SelectRelevantGoal() // FUNCTION: SHH 0x105ff280
{


	if (m_pAI->GetBrain()->Get_PlanningDisabled())
	{
		return;
	}




	m_pAI->GetBrain()->Set_LastEvaluationTime(TAITools::GetElapsedTime());




	bool bUpdateGoals = false;
	bool bForcePlan = false;

	if (m_pCurrentGoal)
	{




		if (!m_pCurrentGoal->IsPlanValid())
		{


			AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Plan is invalid for current goal: %s", TAITools::GoalTypeNameFromEnum(m_pCurrentGoal->GetGoalType())));
			bUpdateGoals = true;
			bForcePlan = true;
		}




		if (m_pCurrentGoal->IsWSSatisfied(*m_pAI->GetWorldState()))
		{


			AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Current goal is already satisfied: %s", TAITools::GoalTypeNameFromEnum(m_pCurrentGoal->GetGoalType())));
			bUpdateGoals = true;
			bForcePlan = true;
		}
	}
	else
	{




		bUpdateGoals = true;
	}




	if (m_pAI->GetBrain()->Get_SelectAction())
	{
		bUpdateGoals = true;
	}



	if (m_pAI->GetBrain()->Get_InvalidatePlan())
	{
		AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("A re-plan has been forced."));
		bUpdateGoals = true;
		bForcePlan = true;
	}

	if (m_pCurrentGoal && m_pCurrentGoal->ReplanRequired())
	{
		AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWPLANNING, m_pAI, "Planner", TString("Replan required for goal %s.", TAITools::GoalTypeNameFromEnum(m_pCurrentGoal->GetGoalType())));
		bUpdateGoals = true;
	}




	if (bUpdateGoals)
	{






		UpdateGoalRelevances(bForcePlan);
	}









	m_pAI->GetBrain()->Set_InvalidatePlan(false);

}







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
