#include "StdDynArray.hpp"
#include "AIEnumValues.h"
#include "IAIHint.h"
#include "StdRtti.h"
#include "AI.h"
#include "ICharacter.h"
#include "AISensorMgr.h"
#include "AIStateBase.h"

#include "AIPlanner.h"
#include "AIAttributes.h"
// include: c:\slayer\PC
#include "AIMgr.h"
#include "AISquadMgr.h"
#include "AIWorldState.h"
#include "TGCoreInterface.h"
#include "StdMathMatrix.h"
#include "IPatrolPath.h"

#include "AIGoalMgr.h"
#include "AITarget.h"
#include "AIMovement.h"
#include "AINavigationMgr_NavMesh.h"
#include "AIAttackMgr.h"
#include "AIWeaponMgr.h"
#include "AIDialogMgr.h"
#include "AIPathKnowledgeMgr.h"
#include "AIDatabase.h"
#include "StdTimer.h"
#include "AITriggers.h"
#include "AIConditions.h"
#include "AIEvents.h"
#include "GObjects/GO.h"

TVector TAI::m_vTestFrom;
TVector TAI::m_vTestTo;






















// Does nothing: this AI has no extra data to refresh when a new round of sensing starts.
void TAI::UpdateSensingMembers() // FUNCTION: SHH 0x106005f0
{

}







// Returns true if the AI can notice anything at all: it is not disabled and its character is neither ghosted
// nor dead.
bool TAI::IsSensing() // FUNCTION: SHH 0x10600600
{


	if (m_bDisabled)
	{
		return false;
	}

	if (m_pCharacter->Ghosted())
	{
		return false;
	}



	if (TAITools::CharacterIsDead(m_pCharacter))
		return false;

	return true;


}







// Returns true if the AI has already looked at all stimuli in this round of sensing. False without a sensor
// manager.
bool TAI::GetDoneProcessingStimuli() // FUNCTION: SHH 0x10600660
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->GetDoneProcessingStimuli();
	}

	return false;
}








// Marks the current round of sensing as finished or not finished.
void TAI::SetDoneProcessingStimuli(bool bDone) // FUNCTION: SHH 0x10600690
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->SetDoneProcessingStimuli(bDone);
	}
}








// Forgets which stimuli the AI has already looked at, so that a new round of sensing can start.
void TAI::ClearProcessedStimuli() // FUNCTION: SHH 0x106006c0
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->ClearProcessedStimuli();
	}
}







// Marks a stimulus as looked at. Returns false if the AI has already looked at it in this round, or has no
// sensor manager.
bool TAI::ProcessStimulus(TAIStimulusRecord* pRecord) // FUNCTION: SHH 0x106006e0
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->ProcessStimulus(pRecord);
	}

	return false;
}







// Returns the ray cast count of this AI, or 0 without a sensor manager. The count stays at 0, because nothing
// calls IncrementRayCastCount().
int TAI::GetRayCastCount() // FUNCTION: SHH 0x10600710
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->GetRayCastCount();
	}

	return 0;
}
// Resets the ray cast count of this AI to 0.
void TAI::ClearRayCastCount() // FUNCTION: SHH 0x10600740
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->ClearRayCastCount();
	}
}

// Adds one to the ray cast count of this AI. Nothing calls it, so the count stays at 0.
void TAI::IncrementRayCastCount() // FUNCTION: SHH 0x10600760
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->IncrementRayCastCount();
	}
}








// Shows a stimulus to all sensors of the AI. Returns true if at least one of them reacted. nCycle is not used.
bool TAI::HandleSenseRecord(TAIStimulusRecord* pStimRecord, unsigned int nCycle) // FUNCTION: SHH 0x10600780
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->StimulateSensors(pStimRecord);
	}

	return false;
}
// Lets the sensors lose stimulation that is no longer being renewed. nCycle has no effect.
void TAI::HandleSenses(unsigned int nCycle) // FUNCTION: SHH 0x106007b0
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->HandlesSense(nCycle);
	}
}







// Prepares the AI for a new level: clears its memory and its nav mesh face, and asks for a new plan, path and
// target.
void TAI::InitInLevel() // FUNCTION: SHH 0x106007e0
{
	GetBrain()->Set_NavMeshFace(TNMFaceLocater());
	GetWorkingMemory()->ResetWorkingMemory();
	GetBrain()->Set_InvalidatePlan(true);
	GetBrain()->Set_InvalidatePath(true);
	GetBrain()->Set_InvalidateTarget(true);
}







// Clears everything that refers to the map being unloaded: the brain's targets and plan, the states, the goals
// and the working memory.
void TAI::OnMapUnload() // FUNCTION: SHH 0x10600850
{


	GetBrain()->OnMapUnload();



	for (unsigned int i = 0; i < m_dActiveStates.Length(); i++)
	{
		if (m_dActiveStates[i])
			m_dActiveStates[i]->OnMapUnload();
	}

	for (unsigned int i = 0; i < m_dInactiveStates.Length(); i++)
	{
		if (m_dInactiveStates[i])
			m_dInactiveStates[i]->OnMapUnload();
	}





	if (m_pGoalMgr)
		m_pGoalMgr->OnMapUnload();



	if (m_pWorkingMemory)
		m_pWorkingMemory->ResetWorkingMemory();
}






// Deletes the plan and the states that were allocated from the level's heap, then does the same cleanup as when
// a map is unloaded.
void TAI::CleanupLevelData() // FUNCTION: SHH 0x10600990
{


	TAIPlan* pPlan = m_pBrain->Get_CurrentPlan();

	if (pPlan && !Mem_DataIsInGlobalHeap(pPlan)) {
		delete pPlan;
		GetBrain()->Set_CurrentPlan(0);
		GetBrain()->Set_CurrentPlanStep(0);
	}

	unsigned int nNumStates = TAITools::GetNumStates();
	for (unsigned int i = 0; i < nNumStates; i++)
	{
		TAIStateBase* pState = m_dActiveStates[i] ? m_dActiveStates[i] : m_dInactiveStates[i];
		if (pState && !Mem_DataIsInGlobalHeap(pState))
		{
			m_dInactiveStates[i] = 0;
			m_dActiveStates[i] = 0;
			delete pState;
		}
	}

	OnMapUnload();
}








// Tells the brain which nav mesh face the character is on, or an invalid face if it is not on the nav mesh.
void TAI::UpdateNavMeshPoly() // FUNCTION: SHH 0x10600b20
{
	const TNMFaceLocater& faceLocator = m_pCharacter->GetNearestFace();
	if (faceLocator.IsValid())
	{
		GetBrain()->Set_NavMeshFace(faceLocator);
	}
	else
	{
		GetBrain()->Set_NavMeshFace(TNMFaceLocater());
	}
}







// Runs one frame of the AI: confidence, navigation, active states, choice of goal, movement, target, weapon and
// the current plan. A dead AI is cleaned up once and then skipped. A disabled AI only has its controls cleared.
void TAI::TickGoap(float fElapsed) // FUNCTION: SHH 0x10600bd0
{


	float fTotalTime = TAITools::GetElapsedTime();

	if (TAITools::ObjectIsDead(m_pCharacter->id))
	{
		if (!m_bHandledDeath)
		{
			TAITools::HandleDeadAI(this, false);
		}
		return;
	}

	if (fElapsed == 0.0f)
		return;



	UpdateNavMeshPoly();



	if (m_bDisabled || TGO::AIDisabled())
	{
		ClearControls();
		return;
	}

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_AI);
	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Tick");




	DetermineOptimizationDelayFactor();



	UpdateConfidence(fElapsed);






	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Nav");




	m_pMovement->UpdateMovementStatus();



	m_pNavigationMgr->UpdateNavigation();

	TTimerManager::PopTimer(__FILE__, __LINE__);




	bool bNavCompletedPre = (GetBrain()->Get_NavStatus() != NAV_Set);







	for (unsigned int iState = 0; iState < m_dActiveStates.Length(); iState++)
	{
		TAIStateBase* pState = m_dActiveStates[iState];
		if (pState)
		{
			pState->Update();
		}
	}



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_GoalRel");
	m_pGoalMgr->SelectRelevantGoal();
	TTimerManager::PopTimer(__FILE__, __LINE__);






	bool bNavCompletedPost = (GetBrain()->Get_NavStatus() != NAV_Set);

	if (bNavCompletedPre && !bNavCompletedPost)
	{
		m_pNavigationMgr->UpdateNavigation();
	}








	m_pMovement->CalculateMovement();







	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_TickTarget1");
	m_pTarget->UpdateTarget();
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_TickTarget2");
	m_pTarget->UpdateVisibility(false);
	TTimerManager::PopTimer(__FILE__, __LINE__);

	m_pDialogMgr->Update();
	m_pWeaponMgr->Update();







	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_ActionHandlers");



	m_pGoalMgr->UpdateGoal();

	TTimerManager::PopTimer(__FILE__, __LINE__);



	if (m_pEvents)
		m_pEvents->HandleEvent(AIEVENT_EveryFrame, 0);











	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_AI);
}







// Sets the AI's ground plane to go through the character's position, at right angles to its up axis. The
// distance is only exact if the character stands upright along a world axis.
void TAI::UpdateOrientationPlane() // FUNCTION: SHH 0x10600ee0
{


	const TMatrix4& unk1 = m_pCharacter->Mtx_GetWorld();
	TVector unk2 = unk1.ry * unk1.rl;

	float unk3 = unk2.Length();
	if ((unk2.Normal() ^ unk1.ry) < 0.0f) unk3 *= -1.0;
	m_orientationPlane.Set(unk1.ry, unk3);
}







// Moves the AI to the next lower aggression level when its confidence has dropped to 0, or to the next higher
// one when it has reached 200. The confidence then starts again at 100. At the lowest or highest level nothing
// changes.
void TAI::UpdateConfidence(float fElapsed) // FUNCTION: SHH 0x10600fd0
{
	int nAggression = GetBrain()->Get_AggressionLevel();
	float fConfidence = GetBrain()->Get_Confidence();
	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();

	ASSERTMSG(pConstantsDB, "AI Constants DB record could not be retrieved.");





	if (fConfidence <= 0.0)
	{
		if (nAggression > 0)
		{
			nAggression--;
			fConfidence = 100.0f;
		}
	}
	else if (fConfidence >= 200.0)
	{
		if (nAggression + 1 < pConstantsDB->m_dAggressionLevels.Length())
		{
			nAggression++;
			fConfidence = 100.0f;
		}
	}


	GetBrain()->Set_Confidence(fConfidence);


	GetBrain()->Set_AggressionLevel((EAIAggressionLevel)nAggression);
}







// Sets the starting values that depend on the character: aggression level, confidence, drives and the height
// difference that navigation ignores, at least a third of the character's height. An unknown aggression level
// is replaced by the middle one.
void TAI::PostInitValidate(ICharacter* pCharacter) // FUNCTION: SHH 0x106011b0
{
	m_pCharacter = pCharacter;
	ASSERT(pCharacter);







	float fHeightFraction = m_pCharacter->GetPrimaryBoundHeight() * 0.33f;
	if (GetAttributes()->Get_VerticalDisregardDistance() < fHeightFraction)
	{
		GetAttributes()->Set_VerticalDisregardDistance(fHeightFraction);
	}







	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	ASSERT(pConstantsDB);



	if (pConstantsDB->m_dAggressionLevels.Length() == 0)
	{
		GetBrain()->Set_AggressionLevel(AGGRESSION_INVALID);
	}


	else
	{
		int iDefaultAggr = -1;
		TArray<TIDString>& dAggressionLevels = pConstantsDB->m_dAggressionLevels;
		if (!dAggressionLevels.FindItem(GetAttributes()->Get_DefaultAggressionLevel(), iDefaultAggr))
		{
			int iMiddleAggr = dAggressionLevels.Length() / 2;
			const TIDString& idsMiddleAggr = dAggressionLevels[iMiddleAggr];
			if (GetAttributes()->Get_DefaultAggressionLevel().ToUlong() != 0)
			{



				Warning(WARNING_Programming, TString("Failed to set character's default aggression level.  \"%s\" could not be found.  Using average value of \"%s\".", GetAttributes()->Get_DefaultAggressionLevel().ToCharPtr(), idsMiddleAggr.ToCharPtr()));
			}

			GetBrain()->Set_AggressionLevel((EAIAggressionLevel)iMiddleAggr);
		}
		else
		{
			GetBrain()->Set_AggressionLevel((EAIAggressionLevel)iDefaultAggr);
		}
	}



	GetBrain()->Set_Confidence(GetAttributes()->Get_DefaultConfidence() + 100.0);



	GetBrain()->Set_AlphaDrive(GetAttributes()->Get_InitialAlpha());
	GetBrain()->Set_BetaDrive(GetAttributes()->Get_InitialBeta());
	GetBrain()->Set_GammaDrive(GetAttributes()->Get_InitialGamma());

}











// Doubles the wait between two sight checks on the same character for an AI without a target, to save time.
void TAI::DetermineOptimizationDelayFactor() // FUNCTION: SHH 0x10601650
{





	float unk1 = 1.0f;

	if (GetBrain()->Get_TargetObject() == 0)
		unk1 *= 2.0;















	GetBrain()->Set_OptimizationDelayFactor(unk1);
}
// Returns the active state of this type, or NULL if that state is not running.
TAIStateBase* TAI::GetActiveState(EAIState eState) const // FUNCTION: SHH 0x106016c0
{
	if (m_dActiveStates.Length() <= eState)
	{
		return 0;
	}

	if (eState != STATE_INVALID)
	{
		return m_dActiveStates[eState];
	}

	return 0;
}
// Returns true if the AI already has a state object of this type, active or not. The type is not checked.
bool TAI::FindState(EAIState eState) const // FUNCTION: SHH 0x10601710
{
	return m_dActiveStates[eState] || m_dInactiveStates[eState];
}
// Chooses by name which version of a state the AI uses. Returns false if that state already exists.
bool TAI::NameState(EAIState eState, TIDString unk1) // FUNCTION: SHH 0x10601770
{
	if (eState < m_dStateNames.Length() && eState != STATE_INVALID)
	{
		if (!FindState(eState))
		{
			m_dStateNames[eState] = unk1;

			return true;
		}
	}








	return false;
}
// Returns the name of the version chosen for a state, or an empty name if none was chosen.
TIDString TAI::GetStateName(EAIState eState) // FUNCTION: SHH 0x10601820
{
	if (eState < m_dStateNames.Length() && eState != STATE_INVALID)

		return m_dStateNames[eState];


	return TIDStringLiteral("");
}
// Returns the AI's inactive state of this type for reuse, or creates one. NULL if type or name is unknown.
TAIStateBase* TAI::AllocateState(EAIState eState) // FUNCTION: SHH 0x106018b0
{
	if (eState < m_dInactiveStates.Length() && eState != STATE_INVALID)
	{
		if (m_dInactiveStates[eState])
		{
			TAIStateBase* pState = m_dInactiveStates[eState];

			m_dInactiveStates[eState] = 0;

			return pState;
		}
		else
		{
			return TGCoreInterface::GetGCoreInterface()->AI_AllocateState(eState, GetStateName(eState));
		}
	}

	return 0;
}

// Deletes a state. NULL is allowed.
void TAI::DestroyState(TAIStateBase* pState) // FUNCTION: SHH 0x106019d0
{
	if (pState)
		delete pState;
}










// Starts a state next to those that are already running. If that state itself is running, it starts over.
void TAI::LayerState(EAIState eState) // FUNCTION: SHH 0x10601a20
{
	if (eState < 0 || eState >= TAITools::GetNumStates())
		return;



	ClearState(eState);

	Mem_PushCategory("AI_AI_MEMCAT_STATE", MEMORYGROUP_PROGRAMMING);
	TAIStateBase* pState = AllocateState(eState);
	Mem_PopCategory("AI_AI_MEMCAT_STATE");

	if (!pState)
	{
		ASSERTMSG(0, "TAI::SetState(): The state could not be allocated.");
		return;
	}

	if (!pState->Initialize(this))
	{
		ASSERTMSG(0, "TAI::SetState(): The state could not be initialized.");
		DestroyState(pState);
		return;
	}

	m_dActiveStates[eState] = pState;

	AI_DEBUG_MSG(8, this, "Planner", TString("State changed to %s [%s]", TAITools::StateNameFromEnum(eState), pState->m_sStateName.ToCharPtr()));

}
// Ends all running states and starts this one. Does nothing if the state is invalid.
void TAI::SetState(EAIState eState) // FUNCTION: SHH 0x10601c30
{
	if (eState < 0 || eState >= TAITools::GetNumStates())
		return;





	ClearState(STATE_INVALID);




	if (eState < 0 || eState >= TAITools::GetNumStates())
		return;



	Mem_PushCategory("AI_AI_MEMCAT_STATE", MEMORYGROUP_PROGRAMMING);
	TAIStateBase* pState = AllocateState(eState);
	Mem_PopCategory("AI_AI_MEMCAT_STATE");

	if (!pState)
	{
		ASSERTMSG(0, "TAI::SetState(): The state could not be allocated.");
		return;
	}

	if (!pState->Initialize(this))
	{
		ASSERTMSG(0, "TAI::SetState(): The state could not be initialized.");
		DestroyState(pState);
		return;
	}

	m_dActiveStates[eState] = pState;

	AI_DEBUG_MSG(8, this, "Planner", TString("State changed to %s [%s]", TAITools::StateNameFromEnum(eState), pState->m_sStateName.ToCharPtr()));

}







// Lists the characters that the AI remembers and may attack. Dead ones are forgotten on the way. The list stays
// empty unless the lowest bit of nGCharType is set.
void TAI::GetTargetProspects(unsigned int nGCharType, TArray<unsigned int>& dList) // FUNCTION: SHH 0x10601e60
{

	TAIWMFact* pFact = 0;

	if (nGCharType & 1)
	{




		const TArray<TAIWMFact*>& dFacts = GetWorkingMemory()->GetFactList();
		TAIWMFact* const* itFact;
		for (itFact = dFacts.Begin(); itFact != dFacts.End(); itFact++)
		{ pFact = *itFact;



			if (pFact->IsDeleted())
				continue;



			if (pFact->GetFactType() != FACT_Character)
				continue;



			if (pFact->GetTargetObject() == (unsigned int)TAITools::GetAIObjectID(this))
				continue;



			if (TAITools::ObjectIsDead(pFact->GetTargetObject()))
			{
				GetWorkingMemory()->ClearWMFact(pFact);
				continue;
			}



			if (!TAITools::ShouldAttack(this, pFact->GetTargetObject(), true))
				continue;



			dList.Add(pFact->GetTargetObject());
		}
	}



}








// Creates the parts of the AI: memory, sensors, goals, movement, targeting, attacks, weapons, dialog and
// navigation. They are connected to the AI in InitObjects().
void TAI::CreateObjects() // FUNCTION: SHH 0x10601f90
{
	m_pPathKnowledgeMgr = new TAIPathKnowledgeMgr;
	m_pWorkingMemory = new TAIWorkingMemory;
	m_pSensorMgr = new TAISensorMgr;
	m_pWorldState = new TAIWorldState;
	m_pGoalMgr = new TAIGoalMgr;
	m_pMovement = new TAIMovement;
	m_pTarget = new TAITarget;
	m_pAttackMgr = new TAIAttackMgr;
	m_pWeaponMgr = new TAIWeaponMgr;
	m_pDialogMgr = new TAIDialogMgr;

	m_pNavigationMgr = new TAINavigationMgr_NavMesh;









}









// Connects the parts of the AI to it and loads the AI's data. Always returns true.
bool TAI::InitObjects() // FUNCTION: SHH 0x10602360
{
	m_pPathKnowledgeMgr->Initialize(this);
	m_pSensorMgr->Initialize(this);
	m_pGoalMgr->Initialize(this);
	m_pGoalMgr->Load();
	m_pMovement->Initialize(this);
	m_pTarget->InitializeTarget(this);
	m_pNavigationMgr->Initialize(this);
	m_pAttackMgr->Initialize(this);
	m_pWeaponMgr->Initialize(this);
	m_pDialogMgr->Initialize(this);












	InitData();

	return true;
}








// Looks up the goal, action, target selection and activity sets named in the attributes, adds the default
// sensors and starts with empty states. A set that cannot be found asserts.
void TAI::InitData() // FUNCTION: SHH 0x10602420
{


	UpdateOrientationPlane();








	TAIDB_GoalSetRecord* pGoalSet = TAIDatabaseMgr::GetInstance()->GetGoalSetRecord(m_pCharacter->GetAI()->GetAttributes()->Get_GoalSetName().GetBufPtr());




	if (pGoalSet && pGoalSet->goalSetID != (unsigned int)-1)
	{
		GetBrain()->Set_GoalSetID(pGoalSet->goalSetID);
		m_pGoalMgr->SetGoalSet(pGoalSet->goalSetID, true);
	}
	else
	{

		ASSERTMSG(0, "TAI::FirstTickInit(): The goal set ID is invalid.  It should've been set in character controller.");
	}




	TAIDB_ActionSetRecord* pActionSet = TAIDatabaseMgr::GetInstance()->GetActionSetRecord(GetAttributes()->Get_ActionSetName().GetBufPtr());



	if (pActionSet && pActionSet->actionSetID != (unsigned int)-1)
	{
		GetBrain()->Set_ActionSetID(pActionSet->actionSetID);
	}
	else
	{

		ASSERTMSG(0, "TAI::FirstTickInit(): The action set ID is invalid.  It should've been set in character controller.");
	}




	pActionSet = TAIDatabaseMgr::GetInstance()->GetActionSetRecord(GetAttributes()->Get_TargetActionSetName().GetBufPtr());



	if (pActionSet && pActionSet->actionSetID != (unsigned int)-1)
	{
		GetBrain()->Set_TargetSelectionActionSetID(pActionSet->actionSetID);
	}
	else
	{

		ASSERTMSG(0, "TAI::FirstTickInit(): The target-selection action set ID is invalid.  It should've been set in character controller.");
	}




	TAIDB_ActivitySetRecord* pActivitySet = TAIDatabaseMgr::GetInstance()->GetActivitySetRecord(GetAttributes()->Get_ActivitySetName().GetBufPtr());



	if (pActivitySet && pActivitySet->activitySetID != (unsigned int)-1)
	{
		GetBrain()->Set_ActivitySetID(pActivitySet->activitySetID);
	}
	else
	{

		ASSERTMSG(0, "TAI::FirstTickInit(): The activity set ID is invalid.  It should've been set in character controller.");
	}



	EAISensorType eSensor;
	for (unsigned int iSensor = 0; iSensor < GetAttributes()->GetDefaultSensorList().Length(); iSensor++)
	{
		eSensor = GetAttributes()->GetDefaultSensorList()[iSensor];
		GetSensorMgr()->AddAISensor(eSensor);
	}



	m_fSenseUpdateRate = m_pCharacter->GetAI()->GetAttributes()->Get_SenseUpdateRate();

	m_fNextSenseUpdate = TAITools::GetElapsedTime();



	ClearState(STATE_INVALID);

	m_dActiveStates.Clear();
	m_dInactiveStates.Clear();
	m_dStateNames.Clear();

	for (unsigned int iState = 0; iState < TAITools::GetNumStates(); iState++)
	{
		m_dActiveStates.Add(0);
		m_dInactiveStates.Add(0);
		m_dStateNames.Add(TIDStringLiteral(""));
	}

	ASSERT(m_dActiveStates.Length() == m_dInactiveStates.Length() && m_dActiveStates.Length() == m_dStateNames.Length());
}









// Unregisters the AI and deletes its parts, its plan and all of its states.
void TAI::DestroyObjects() // FUNCTION: SHH 0x10602a30
{
	if (m_bRegistered)
	{
		TAIMgr::UnregisterAI(this);
		m_bRegistered = false;
	}



	if (m_pPathKnowledgeMgr)
		delete m_pPathKnowledgeMgr;
	if (m_pWorkingMemory)
		delete m_pWorkingMemory;

	if (m_pGoalMgr)
		delete m_pGoalMgr;
	if (m_pSensorMgr)
		delete m_pSensorMgr;
	if (m_pMovement)
		delete m_pMovement;
	if (m_pTarget)
		delete m_pTarget;
	if (m_pAttackMgr)
		delete m_pAttackMgr;
	if (m_pWeaponMgr)
		delete m_pWeaponMgr;
	if (m_pWorldState)
		delete m_pWorldState;
	if (m_pNavigationMgr)
		delete m_pNavigationMgr;
	if (m_pBrain->Get_CurrentPlan())
	{
		delete m_pBrain->Get_CurrentPlan();
		GetBrain()->Set_CurrentPlan(0);
	}

	if (m_pDialogMgr)
		delete m_pDialogMgr;














	FlushStates();
	m_pDialogMgr = 0;

	m_pNavigationMgr = 0;

	m_pWorldState = 0;


	m_pPathKnowledgeMgr = 0;






	m_pWorkingMemory = 0;
	m_pGoalMgr = 0;
	m_pSensorMgr = 0;
	m_pMovement = 0;
	m_pTarget = 0;
	m_pAttackMgr = 0;
	m_pWeaponMgr = 0;





}
// Ends the running state of this type, or all states for STATE_INVALID. They are kept for later use.
void TAI::ClearState(EAIState eState) // FUNCTION: SHH 0x10602e40
{
	for (unsigned int i = 0; i < m_dActiveStates.Length(); i++)
	{
		TAIStateBase* pState = m_dActiveStates[i];
		if (pState && (eState == pState->m_eStateType || eState == STATE_INVALID))
		{
			pState->Uninitialize();
			m_dActiveStates[i] = 0;
			m_dInactiveStates[i] = pState;
		}
	}
}
// Ends and deletes all states, including the inactive ones that were kept for reuse.
void TAI::FlushStates() // FUNCTION: SHH 0x10602ef0
{
	for (unsigned int i = 0; i < m_dActiveStates.Length(); i++)
	{
		if (m_dActiveStates[i])
		{
			m_dActiveStates[i]->Uninitialize();
			DestroyState(m_dActiveStates[i]);
			m_dActiveStates[i] = 0;
		}
	}

	for (unsigned int i = 0; i < m_dInactiveStates.Length(); i++)
	{
		if (m_dInactiveStates[i])
		{
			DestroyState(m_dInactiveStates[i]);
			m_dInactiveStates[i] = 0;
		}
	}
}
// Returns the position of the AI's character in the world.
const TVector& TAI::GetPosition() // FUNCTION: SHH 0x10603030
{
	return m_pCharacter->Mtx_GetWorld().rl;
}
// Returns the position that the AI senses from, which is simply the character's position.
const TVector& TAI::GetSensingPosition() // FUNCTION: SHH 0x10603050
{
	return GetPosition();
}
// Returns how far the AI can see.
float TAI::GetSightRange() const // FUNCTION: SHH 0x10603070
{
	return GetAttributes()->Get_SightRadius();
}
// Returns how far the AI can hear.
float TAI::GetHearingRange() const // FUNCTION: SHH 0x106030a0
{
	return GetAttributes()->Get_HearingRadius();
}
// Makes the AI forget all of its orders.
void TAI::ProcOrder_ClearTasks() // FUNCTION: SHH 0x106030d0
{


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	GetWorkingMemory()->ClearWMFacts(factQuery);
}
// Orders the AI to walk a patrol path, in place of any earlier patrol order.
void TAI::ProcOrder_Patrol(IPatrolPath* pPatrolPath, bool bScripted) // FUNCTION: SHH 0x10603160
{
	ASSERT(pPatrolPath);



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Patrol, 1.0f);
	TAIWMFact* pFact = GetWorkingMemory()->FindWMFact(factQuery);

	if (!pFact)
	{
		pFact = GetWorkingMemory()->CreateWMFact(FACT_Task);
		pFact->SetTaskType(TASK_Patrol, 1.0f);
	}

	pFact->SetTargetObject(pPatrolPath->GetID(), 1.0f);



	unsigned int unk1 = bScripted ? FLAG_Scripted : FLAG_None;
	pFact->SetFactFlags(unk1, 1.0f);



	GetBrain()->Set_SelectAction(true);
}
// Orders the AI to go to an entity, in place of any earlier order of that kind. NULL is ignored.
void TAI::ProcOrder_GotoEntity(IEntity* pEntity, EAINodeType eNodeType, bool bScripted) // FUNCTION: SHH 0x106032d0
{

	if (!pEntity)
		return;



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Goto, 1.0f);
	GetWorkingMemory()->ClearWMFacts(factQuery);



	TAIWMFact* pFact = GetWorkingMemory()->CreateWMFact(FACT_Task);
	if (pFact)
	{
		pFact->SetTaskType(TASK_Goto, 1.0f);
		pFact->SetTargetObject(pEntity->GetID(), 1.0f);
		pFact->SetNodeType(eNodeType, 1.0f);
		pFact->SetPos(pEntity->Mtx_GetPosition(), 1.0f);



		unsigned int unk1 = bScripted ? FLAG_Scripted : FLAG_None;
		pFact->SetFactFlags(unk1, 1.0f);



		GetBrain()->Set_SelectAction(true);
	}


}


// Orders the AI to use the hint with the ID nHintSpecifier, which must be of the given type. The order replaces
// earlier ones of the same kind. Does nothing if the AI is already using that hint. bForceSquadTarget has no
// effect: the squad's target is looked up, but not used.
void TAI::ProcOrder_UseHint(EAIHintType eHintType, EAIMemoryFactTask eTaskType, bool bForceSquadTarget, EAIMemoryFactFlag eTaskFlags, unsigned int nHintSpecifier) // FUNCTION: SHH 0x10603440
{

	TAIWMFact* pFact = 0;







	if (!m_pCharacter)
	{

		Warning(WARNING_LevelDesign, TString("The character %d is being triggered to a hint, but has not yet initialized.", GetHOBJECT()));
		return;
	}



	if (nHintSpecifier < 0)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(eTaskType, 1.0f);
		GetWorkingMemory()->ClearWMFact(factQuery);



		GetBrain()->Set_SelectAction(true);
		return;
	}



	IAIHint* pHint = rtti_cast<IAIHint>(TAITools::GetObject(nHintSpecifier));
	if (!pHint)
	{
		ASSERTMSG(0, "ProcMsg_UseHintOrder(): The specified hint ID does not point to an IAIHint.");
		return;
	}

	if (pHint->GetHintType() != eHintType)
	{
		ASSERTMSG(0, "ProcMsg_UseHintOrder(): The specified hint does not match the specified type.");
		return;
	}




	IAIHint* pCurrentHint = GetCurrentHint(true);
	TAIStateBase* pStateUseHint = GetActiveState(STATE_UseHint);

	if (pHint == pCurrentHint && pStateUseHint && pStateUseHint->GetStatus() == STATESTATUS_Ready)
	{
		return;
	}
	else if (pHint == pCurrentHint)
	{
		pCurrentHint->HandleDeparture(this);
	}




	if (bForceSquadTarget)
	{



		if (!GetBrain()->Get_TargetObject())
		{


			unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(this);
			if (squadID != (unsigned int)-1)
			{
				TAIWMFact factQuery;
				factQuery.SetFactType(FACT_Knowledge, 1.0f);
				factQuery.SetKnowledgeType(KNOWLEDGE_SquadTarget, 1.0f);
				factQuery.SetIndex(squadID, 1.0f);



				pFact = TAIMgr::GetWorkingMemoryCentral()->FindWMFact(factQuery);
			}
		}
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(eTaskType, 1.0f);
	GetWorkingMemory()->ClearWMFacts(factQuery);



	pFact = GetWorkingMemory()->CreateWMFact(FACT_Task);
	if (pFact)
	{
		pFact->SetTaskType(eTaskType, 1.0f);
		pFact->SetTargetObject(nHintSpecifier, 1.0f);
		pFact->SetHintType(eHintType, 1.0f);
		pFact->SetPos(pHint->Mtx_GetPosition(), 1.0f);



		pFact->SetFactFlags(eTaskFlags, 1.0f);



		GetBrain()->Set_SelectAction(true);
	}

}
// Replaces the AI's plan and deletes the old one. The AI owns the new plan. NULL removes the plan.
void TAI::SetPlan(TAIPlan* pPlan) // FUNCTION: SHH 0x10603a70
{
	if (m_pBrain->Get_CurrentPlan())
	{
		delete m_pBrain->Get_CurrentPlan();
	}

	m_pBrain->Set_CurrentPlan(pPlan);
}
// Records in the memory shared by all AIs whom this AI is stalking; 0 stands for nobody.
void TAI::UpdateStalkTarget(unsigned int hTarget) // FUNCTION: SHH 0x10603ae0
{
	TAIWMFact factAttackerQuery;
	factAttackerQuery.SetFactType(FACT_Knowledge, 1.0f);
	factAttackerQuery.SetKnowledgeType(KNOWLEDGE_StalkTarget, 1.0f);
	factAttackerQuery.SetSourceObject(TAITools::GetAIObjectID(this), 1.0f);
	TAIWMFact* pFact = TAIMgr::GetWorkingMemoryCentral()->FindWMFact(factAttackerQuery);
	if (!pFact)
	{
		pFact = TAIMgr::GetWorkingMemoryCentral()->CreateWMFact(FACT_Knowledge);
		pFact->SetKnowledgeType(KNOWLEDGE_StalkTarget, 1.0f);
		pFact->SetSourceObject(TAITools::GetAIObjectID(this), 1.0f);
	}

	pFact->SetTargetObject(hTarget, 1.0f);

}
// Returns true if the AI has a goal for cover points or cover regions, and the activity to take cover.
bool TAI::CanUseCover() // FUNCTION: SHH 0x10603c10
{

	if (!GetAttributes()->GoalInSet(GOALTYPE_UseHintCoverPoint) && !GetAttributes()->GoalInSet(GOALTYPE_UseHintCoverRegion))
	{
		return false;
	}

	return GetAttributes()->ActivityInSet(ACTIVITYTYPE_CoverNow);
}








// Returns the hint that the AI is at, or with bMustBeUsing the one that it is using. NULL if there is none.
IAIHint* TAI::GetCurrentHint(bool bMustBeUsing) // FUNCTION: SHH 0x10603c90
{


	IAIHint* pHint = 0;

	if (!bMustBeUsing) {
		TAIWorldStateProperty* pProp = GetWorldState()->GetWSProp(WSK_AtNode);
		if (pProp)
			pHint = rtti_cast<IAIHint>(TAITools::GetObject(pProp->m_hWSValue));
	}
	else {
		TAIWorldStateProperty* pProp = GetWorldState()->GetWSProp(WSK_UsingNode);
		if (pProp)
			pHint = rtti_cast<IAIHint>(TAITools::GetObject(pProp->m_hWSValue));
	}

	return pHint;
}








// Returns true while the AI is busy using a hint.
bool TAI::HintUsageInProgress() // FUNCTION: SHH 0x10603d30
{

	TAIStateBase* pState = GetActiveState(STATE_UseHint);

	if (pState && pState->GetStatus() == STATESTATUS_Ready)
	{
		return true;
	}

	return false;
}








// Returns the squad that the AI belongs to, or NULL.
TAISquad* TAI::GetCurrentSquad() // FUNCTION: SHH 0x10603d70
{


	unsigned int nSquadID = TAIMgr::GetSquadMgr()->GetSquadID(this);
	if (nSquadID != -1)
	{
		return TAIMgr::GetSquadMgr()->FindSquad(nSquadID);
	}


	return 0;
}










// Does nothing: the AI has no script functions to register.
void TAI::Script_Setup() // FUNCTION: SHH 0x10603dc0
{
































}
struct TRTTI;

struct TAIStateBase;

// FUNCTION: SHH 0x10604bc0 ?Clear@?$TArray@PAUTAIStateBase@@@@QAEXXZ
// FUNCTION: SHH 0x10604c40 ?Add@?$TArray@PAUTAIStateBase@@@@QAEHABQAUTAIStateBase@@@Z
// FUNCTION: SHH 0x10604f00 ?At@?$TArray@PAUTAIStateBase@@@@QAEAAPAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x10604ff0 ?At@?$TArray@PAUTAIStateBase@@@@QBEABQAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x106050e0 ?Expand@?$TArray@PAUTAIStateBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10605180 ?MoveToNewBuffer@?$TArray@PAUTAIStateBase@@@@AAEXXZ
// FUNCTION: SHH 0x10605230 ?SetAllocLength@?$TArray@PAUTAIStateBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106053e0 ?Allocate@?$TArray@PAUTAIStateBase@@@@CAPAPAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x10605430 ?Erase@?$TArray@PAUTAIStateBase@@@@QAEXPAPAUTAIStateBase@@0@Z











// FUNCTION: SHH 0x10604da0 ??$rtti_cast@UIAIHint@@@@YAPAUIAIHint@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10604e10 ?At@?$TArray@W4EAISensorType@@@@QBEABW4EAISensorType@@H@Z

