#include "StdDynArray.hpp"
#include "AIGoalBase.h"
#include "AI.h"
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



























// Starts without an AI or a type, and registers to be told when the AI database is reloaded.
TAIGoalBase::TAIGoalBase() // FUNCTION: SHH 0x10685940
	: m_pAI(0), m_fGoalRelevance(0.0f), m_pGoalRecord(0), m_fNextRecalcTime(0.0), m_fActivationTime(0.0), m_bScripted(false), m_eGoalType(GOALTYPE_INVALID)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}
// Stops listening for reloads of the AI database.
TAIGoalBase::~TAIGoalBase() // FUNCTION: SHH 0x10685a00
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}








// Does nothing: a goal has no state to save.
void TAIGoalBase::Save() // FUNCTION: SHH 0x10685a60
{

}
// Does nothing: a goal has no state to load.
void TAIGoalBase::Load() // FUNCTION: SHH 0x10685a70
{

}







// Binds the goal to an AI and to its database record, and gives the AI the sensors that the goal needs. A goal
// with a recalculation rate gets its first recalculation time here.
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








// Takes away the sensors that InitGoal() gave to the AI.
void TAIGoalBase::TermGoal() // FUNCTION: SHH 0x10685b30
{



	EAISensorType eSensor;
	for (int iSensor = 0; iSensor < m_pGoalRecord->dSensorTypes.Length(); ++iSensor)
	{
		eSensor = m_pGoalRecord->dSensorTypes[iSensor];
		m_pAI->GetSensorMgr()->RemoveAISensor(eSensor);
	}
}



// Returns true if the goal should still be considered when its aim has already been reached.
bool TAIGoalBase::GetReEvalOnSatisfaction() const // FUNCTION: SHH 0x10685ba0
{
	return m_pGoalRecord->bReEvalOnSatisfaction;
}


// Makes this the AI's current goal and resets the path type to standard.
void TAIGoalBase::ActivateGoal() // FUNCTION: SHH 0x10685bc0
{
	m_fActivationTime = TAITools::GetElapsedTime();


	m_pAI->GetBrain()->Set_CurrentGoal(this);


	m_pAI->GetBrain()->Set_PathType(PATHTYPE_Standard);

}


// Ends the goal. With a frequency set, it is not considered again until that much time has passed.
void TAIGoalBase::DeactivateGoal() // FUNCTION: SHH 0x10685c10
{
	if (m_pGoalRecord->fFrequency > 0.0)
	{
		m_fNextRecalcTime = TAITools::GetElapsedTime() + m_pGoalRecord->fFrequency;
	}





	m_pAI->GetWorldState()->SetWSProp(WSK_ReactedToWorldStateEvent, m_pAI->GetHOBJECT(), WST_WorldStateEvent, -1);

}


// Picks a random time for the next relevance check, within the range in the goal's record.
void TAIGoalBase::SetNextRecalcTime() // FUNCTION: SHH 0x10685c90
{
	if (m_pGoalRecord->fRecalcRateMax > 0.0)
	{
		m_fNextRecalcTime = TAITools::GetElapsedTime() + TGO::RandInRange(m_pGoalRecord->fRecalcRateMin, m_pGoalRecord->fRecalcRateMax);
	}
}


// Returns the chance, from 0 to 1, that the goal is taken when it is the most relevant one.
float TAIGoalBase::GetActivateChance() const // FUNCTION: SHH 0x10685cf0
{
	return m_pGoalRecord->fActivateChance;
}


// Returns the priority that decides whether this goal can interrupt a plan that is not interruptible.
float TAIGoalBase::GetInterruptPriority() const // FUNCTION: SHH 0x10685d10
{
	return m_pGoalRecord->fInterruptPriority;
}





// Asks the planner for a list of actions that reaches this goal. Returns false if it finds none.
bool TAIGoalBase::BuildPlan() // FUNCTION: SHH 0x10685d30
{



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Planner");
	bool bPlan = TAIMgr::GetPlanner()->BuildPlan(m_pAI, this);
	TTimerManager::PopTimer(__FILE__, __LINE__);



	m_pAI->GetBrain()->Set_LastPlanTime(TAIMgr::GetElapsedTime());

	return bPlan;
}








// Makes this the AI's plan. NULL is ignored; use ClearPlan() to remove the plan.
void TAIGoalBase::SetAIPlan(TAIPlan* pPlan) // FUNCTION: SHH 0x10685db0
{
	if (!pPlan)
	{
		return;
	}
	m_pAI->SetPlan(pPlan);
}










// Starts the AI's plan, if it has one.
void TAIGoalBase::ActivatePlan() // FUNCTION: SHH 0x10685de0
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		pPlan->ActivatePlan(m_pAI);
	}
}









// Runs the current step of the plan, or moves on to the next step once it is complete. Returns false when the
// plan is finished or cannot go on. Without a plan it returns true.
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








// Returns true if the AI has a plan and the action of the current step can still be carried out.
bool TAIGoalBase::IsPlanValid() // FUNCTION: SHH 0x10685e90
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (!pPlan)
	{
		return false;
	}
	return pPlan->IsPlanValid();
}









// Removes the AI's plan.
void TAIGoalBase::ClearPlan() // FUNCTION: SHH 0x10685ed0
{
	m_pAI->SetPlan(0);
}









// Returns true if the current step of the plan may be interrupted, or if there is no plan.
bool TAIGoalBase::IsPlanInterruptible() // FUNCTION: SHH 0x10685ef0
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		return pPlan->PlanStepIsInterruptible();
	}
	return true;
}









// Returns the action of the current step of the plan, or NULL if the AI has no plan.
TAIActionBase* TAIGoalBase::GetCurrentAction() // FUNCTION: SHH 0x10685f30
{
	TAIPlan* pPlan = m_pAI->GetPlan();
	if (pPlan)
	{
		return pPlan->GetCurrentPlanStepAction();
	}
	return 0;
}















// Returns true if the AI's awareness is within the range that the goal's record allows. A limit of "None" is
// open.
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














// Returns true if the AI's aggression level is within the range that the goal's record allows. A level that is
// not known leaves that end open.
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
// Adds the name of the goal's type to the debug display.
void TAIGoalBase::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10686060
{
	TString debugMsg;



	debugMsg.Set("%s", TAITools::GoalTypeNameFromEnum(m_eGoalType));

	text.Add(debugMsg);
}








// Looks up the goal's record again after the AI database has been reloaded, since the old record is gone.
void TAIGoalBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x106860e0
{
	m_pGoalRecord = TAIDatabaseMgr::GetInstance()->GetGoalRecord(m_eGoalType);
}








// Resets the relevance, so that the goal is not chosen because of the old map.
void TAIGoalBase::OnMapUnload() // FUNCTION: SHH 0x10686110
{
	m_fGoalRelevance = 0.0f;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10686370 ??_GTAIGoalBase@@UAEPAXI@Z

// FUNCTION: SHH 0x106863b0 ?At@?$TArray@W4EAISensorType@@@@QAEAAW4EAISensorType@@H@Z

