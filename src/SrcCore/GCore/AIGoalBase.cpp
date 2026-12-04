#include "StdDynArray.hpp"
#include "AIGoalBase.h"
#include "GObjects/AI.h"
#include "AIDatabase.h"
#include "AISensorMgr.h"
#include "AIPlanner.h"
#include "AIWorldState.h"
#include "AIMgr.h"
#include "AIBrain.h"
#include "AITools.h"
#include "StdTimer.h"
#include "GO.h"
// include: c:\slayer\PC




























TAIGoalBase::TAIGoalBase() // FUNCTION: SHH 0x10685940
	: m_pAI(0), m_fGoalRelevance(0.0f), m_pGoalRecord(0), m_fNextRecalcTime(0.0), m_fActivationTime(0.0), m_bScripted(false), m_eGoalType(GOALTYPE_INVALID)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIGoalBase::~TAIGoalBase() // FUNCTION: SHH 0x10685a00
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









void TAIGoalBase::Save() // FUNCTION: SHH 0x10685a60
{

}

void TAIGoalBase::Load() // FUNCTION: SHH 0x10685a70
{

}









void TAIGoalBase::InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord) // FUNCTION: SHH 0x10685a80
{




	m_pAI = pAI;
	m_eGoalType = eGoalType;
	m_pGoalRecord = pRecord;

	if (m_pGoalRecord->fRecalcRateMax > 0.0)
	{
		SetNextRecalcTime();
	}

	EAISensorType eSensor;
	for (int iSensor = 0; iSensor < m_pGoalRecord->dSensorTypes.Length(); ++iSensor)
	{
		eSensor = m_pGoalRecord->dSensorTypes[iSensor];
		m_pAI->GetSensorMgr()->AddAISensor(eSensor);
	}
}









void TAIGoalBase::TermGoal() // FUNCTION: SHH 0x10685b30
{



	EAISensorType eSensor;
	for (int iSensor = 0; iSensor < m_pGoalRecord->dSensorTypes.Length(); ++iSensor)
	{
		eSensor = m_pGoalRecord->dSensorTypes[iSensor];
		m_pAI->GetSensorMgr()->RemoveAISensor(eSensor);
	}
}




bool TAIGoalBase::GetReEvalOnSatisfaction() const // FUNCTION: SHH 0x10685ba0
{
	return m_pGoalRecord->bReEvalOnSatisfaction;
}



void TAIGoalBase::ActivateGoal() // FUNCTION: SHH 0x10685bc0
{
	m_fActivationTime = TAITools::GetElapsedTime();


	m_pAI->GetBrain()->Set_CurrentGoal(this);


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_Standard);

}



void TAIGoalBase::DeactivateGoal() // FUNCTION: SHH 0x10685c10
{
	if (m_pGoalRecord->fFrequency > 0.0)
	{
		m_fNextRecalcTime = TAITools::GetElapsedTime() + m_pGoalRecord->fFrequency;
	}





	m_pAI->GetWorldState()->SetWSProp(WSK_ReactedToWorldStateEvent, m_pAI->GetHOBJECT(), WST_WorldStateEvent, -1);

}



void TAIGoalBase::SetNextRecalcTime() // FUNCTION: SHH 0x10685c90
{
	if (m_pGoalRecord->fRecalcRateMax > 0.0)
	{
		m_fNextRecalcTime = TAITools::GetElapsedTime() + TGO::RandInRange(m_pGoalRecord->fRecalcRateMin, m_pGoalRecord->fRecalcRateMax);
	}
}



float TAIGoalBase::GetActivateChance() const // FUNCTION: SHH 0x10685cf0
{
	return m_pGoalRecord->fActivateChance;
}



float TAIGoalBase::GetInterruptPriority() const // FUNCTION: SHH 0x10685d10
{
	return m_pGoalRecord->fInterruptPriority;
}






bool TAIGoalBase::BuildPlan() // FUNCTION: SHH 0x10685d30
{



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Planner");
	bool bPlan = TAIMgr::GetPlanner()->BuildPlan(m_pAI, this);
	TTimerManager::PopTimer(__FILE__, __LINE__);



	m_pAI->GetBrain()->Set_LastPlanTime(TAIMgr::GetElapsedTime());

	return bPlan;
}









void TAIGoalBase::SetAIPlan(TAIPlan* pPlan) // FUNCTION: SHH 0x10685db0
{
	if (!pPlan)
	{
		return;
	}
	m_pAI->SetPlan(pPlan);
}











void TAIGoalBase::ActivatePlan() // FUNCTION: SHH 0x10685de0
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		pPlan->ActivatePlan(m_pAI);
	}
}











bool TAIGoalBase::UpdateGoal() // FUNCTION: SHH 0x10685e20
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (!pPlan)
	{
		return true;
	}




	if (!pPlan->PlanStepIsComplete())
	{
		if (!pPlan->UpdatePlan(TAITools::GetLastDelta()))
		{
			return false;
		}
	}
	else
	{
		return pPlan->AdvancePlan();
	}



	return true;
}









bool TAIGoalBase::IsPlanValid() // FUNCTION: SHH 0x10685e90
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (!pPlan)
	{
		return false;
	}
	return pPlan->IsPlanValid();
}










void TAIGoalBase::ClearPlan() // FUNCTION: SHH 0x10685ed0
{
	m_pAI->SetPlan(0);
}










bool TAIGoalBase::IsPlanInterruptible() // FUNCTION: SHH 0x10685ef0
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		return pPlan->PlanStepIsInterruptible();
	}
	return true;
}










TAIActionBase* TAIGoalBase::GetCurrentAction() // FUNCTION: SHH 0x10685f30
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		return pPlan->GetCurrentPlanStepAction();
	}
	return 0;
}

















bool TAIGoalBase::IsAwarenessValid() // FUNCTION: SHH 0x10685f70
{
	EAIAwareness eCurrentAwareness = m_pAI->GetBrain()->Get_Awareness();




	if ((m_pGoalRecord->eMinAwareness != AWARE_None && eCurrentAwareness < m_pGoalRecord->eMinAwareness) ||
		(m_pGoalRecord->eMaxAwareness != AWARE_None && eCurrentAwareness > m_pGoalRecord->eMaxAwareness))
	{
		return false;
	}

	return true;
}
















bool TAIGoalBase::IsAggressionValid() // FUNCTION: SHH 0x10685fe0
{
	EAIAggressionLevel eCurrentAggression = m_pAI->GetBrain()->Get_AggressionLevel();
	EAIAggressionLevel eMinAggression = TAITools::GetAggressionIndex(m_pGoalRecord->minAggression);
	EAIAggressionLevel eMaxAggression = TAITools::GetAggressionIndex(m_pGoalRecord->maxAggression);


	if ((eMinAggression != AGGRESSION_INVALID && eCurrentAggression < eMinAggression) ||
		(eMaxAggression != AGGRESSION_INVALID && eCurrentAggression > eMaxAggression))
	{
		return false;
	}

	return true;
}

void TAIGoalBase::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10686060
{
	TString debugMsg;



	debugMsg.Set("%s", TAITools::GoalTypeNameFromEnum(m_eGoalType));

	text.Add(debugMsg);
}









void TAIGoalBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x106860e0
{
	m_pGoalRecord = TAIDatabaseMgr::GetInstance()->GetGoalRecord(m_eGoalType);
}









void TAIGoalBase::OnMapUnload() // FUNCTION: SHH 0x10686110
{
	m_fGoalRelevance = 0.0f;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10686370 ??_GTAIGoalBase@@UAEPAXI@Z

// FUNCTION: SHH 0x106863b0 ?At@?$TArray@W4EAISensorType@@@@QAEAAW4EAISensorType@@H@Z
template EAISensorType& TArray<EAISensorType>::At(int);
