#include "AIStateUseHint.h"
#include "AIConditions.h"
#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWorldState.h"
#include "AIWorkingMemory.h"
#include "ICharacter.h"
#include "GObjects/GameCharState.h"
#include "ScriptCharacter.h"
#include "AIConditionMgr.h"
#include "GObjects/GO.h"
#include "GObjects/CharScriptImplement.h"

#include "GObjects/IInteractiveMesh.h"





































// Starts without a hint and without a task.
TAIStateUseHint::TAIStateUseHint() // FUNCTION: SHH 0x106da470
	: m_pSeq(0), m_pFullyCommittedSeq(0), m_iCurrentDependency(-1), m_nNumDependencies(0), m_bTaskInProgress(false), m_bScriptTaskComplete(false), m_bHandledFacing(false), m_bNeedToShiftZAfterInteract(false), m_bIgnoreFacing(false), m_pUseHint(0)
{
}
// Has nothing to release beyond the members; the hint belongs to the level.
TAIStateUseHint::~TAIStateUseHint() // FUNCTION: SHH 0x106da530
{
}








// Attaches the state to an AI and clears what is left of the last hint. SetHint() must follow.
bool TAIStateUseHint::Initialize(TAI* pAI) // FUNCTION: SHH 0x106da5b0
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}

	m_pUseHint = 0;
	m_pSeq = 0;
	m_iCurrentDependency = -1;
	m_bScriptTaskComplete = false;
	m_bTaskInProgress = false;
	m_bHandledFacing = false;
	m_bIgnoreFacing = false;
	m_pFullyCommittedSeq = 0;

	return true;
}







// Gives facing and animation control back to the AI. If the hint's animation is still playing, a script is run
// to get the character out of it.
void TAIStateUseHint::Uninitialize() // FUNCTION: SHH 0x106da650
{
	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);
	m_pAI->GetBrain()->Set_FaceObject(0);
	m_pAI->GetBrain()->Set_FaceType(FACETYPE_None);

	m_pAI->GetBrain()->Set_OverrideAnims(false);



	if (m_pFullyCommittedSeq && m_pAI->GetCharacter()->pState && m_pFullyCommittedSeq == m_pAI->GetCharacter()->pState->GetCurrentSequence())

		m_pAI->GetCharacter()->m_script->ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0);

	m_pFullyCommittedSeq = 0;






	Parent::Uninitialize();
}






// Carries out the use of a hint. The AI first turns to the hint's direction, then works through the hint's
// tasks one by one. The hint is done when all tasks are finished and a script has reported completion. Fails if
// no hint was set.
void TAIStateUseHint::Update() // FUNCTION: SHH 0x106da7a0
{

	bool bTaskComplete = false;

	if (m_eStateStatus != STATESTATUS_Complete)
	{






		if (!m_pUseHint)
		{
			m_eStateStatus = STATESTATUS_Failed;
			return;
		}
		if (m_eStateStatus != STATESTATUS_Ready)
		{
			return;
		}


		switch (m_pAI->GetBrain()->Get_SequenceStatus())
		{
		case SEQSTATUS_Set:



			if (!m_bHandledFacing && !IsFacingComplete())
			{
				return;
			}
			else
			{
				m_bHandledFacing = true;
			}
			if (m_pUseHint->GetDependencies().Length() == 0)
			{
				if (m_bScriptTaskComplete)
				{
					SetUseHintComplete();
					return;
				}
			}
			else
			{
				bTaskComplete = UpdateCurrentTask();
				if (m_eStateStatus != STATESTATUS_Failed && bTaskComplete)
				{
					if (m_iCurrentDependency >= m_nNumDependencies)
					{
						if (m_bScriptTaskComplete)
						{
							SetUseHintComplete();
							return;
						}
					}
					else
					{
						m_iCurrentDependency++;
					}
				}
			}
			break;







		case SEQSTATUS_Unset:
			SetUseHintBegun();
			m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);
			break;
		}


	}
}








// Creates a new state without a hint; nothing is copied from this one.
TAIStateBase* TAIStateUseHint::Clone() // FUNCTION: SHH 0x106da910
{
	TAIStateUseHint* pState = new TAIStateUseHint;

	return pState;
}








// Returns true when all of the hint's tasks are done. A script may still have to end the use of the hint.
bool TAIStateUseHint::TasksComplete() const // FUNCTION: SHH 0x106da990
{


	if (m_iCurrentDependency >= m_nNumDependencies && !m_bTaskInProgress)

		return true;


	return false;
}







// Returns true if the character looks in the hint's direction (within about 11 degrees), or if its direction
// doesn't matter: no hint, a hint that doesn't ask for it, or an interaction already under way.
bool TAIStateUseHint::IsFacingComplete() const // FUNCTION: SHH 0x106da9c0
{
	if (!m_pUseHint)
	{
		return true;
	}



	if (m_bIgnoreFacing)
	{
		return true;
	}



	if (!m_pUseHint->MustObeyFacing())
	{
		return true;
	}



	TVector vFacing = m_pAI->m_pCharacter->Mtx_GetWorld().rz;
	TVector vHintFacing = m_pUseHint->Facing();

	m_pAI->GetOrientationPlane().ProjectVector(vHintFacing, vHintFacing);

	vFacing.Normalize();
	vHintFacing.Normalize();
	if ((vFacing ^ vHintFacing) > 0.98f)
		return true;

	return false;
}







// Sets the hint to use and starts with its first task. If the AI is already using this hint, the state is
// complete at once.
void TAIStateUseHint::SetHint(IAIHint* pHint) // FUNCTION: SHH 0x106dab20
{
	ASSERT(pHint != NULL);



	if (pHint->id == m_pAI->GetWorldState()->GetWSProp(WSK_UsingNode)->m_hWSValue)
	{

		m_eStateStatus = STATESTATUS_Complete;
		pHint->HandleUseComplete(m_pAI);
		return;
	}
	m_pUseHint = pHint;
	m_nNumDependencies = pHint->GetDependencies().Length();
	m_iCurrentDependency = 0;
	m_bHandledFacing = false;
}








// Returns true while the character plays a sequence that can't be broken off ("fully committed").
bool TAIStateUseHint::IsCommitted() // FUNCTION: SHH 0x106dac10
{
	return m_pAI->m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted);
}







// Called when a script reports that the use of the hint is finished. A hint without tasks is completed at once
// if the character faces the right way; one with tasks still finishes those first.
void TAIStateUseHint::NotifyActionComplete() // FUNCTION: SHH 0x106dac50
{
	m_bScriptTaskComplete = true;
	m_bHandledFacing = true;




	if (m_pUseHint->GetDependencies().Length() == 0 && IsFacingComplete())
	{
		SetUseHintBegun();
		SetUseHintComplete();
	}
}







// Runs the current task: play an animation, pause, or use an interactive mesh. Returns true when it is
// finished, when one of its conditions isn't met, or when there is no task left.
bool TAIStateUseHint::UpdateCurrentTask() // FUNCTION: SHH 0x106dacb0
{


	if (!m_pUseHint || m_pUseHint->GetDependencies().Length() <= m_iCurrentDependency)
	{
		m_bTaskInProgress = false;
		return true;
	}



	const TAIHintDependency& hintDep = m_pUseHint->GetDependencies()[m_iCurrentDependency];



	for (unsigned int i = 0; i < hintDep.m_dConditions.Length(); i++)
	{
		const TAIConditionProps* pProps = &hintDep.m_dConditions.At(i);
		if (!TAIConditionMgr::GetInstance()->EvaluateCondition(m_pAI, pProps))
		{
			m_bTaskInProgress = false;
			return true;
		}
	}




	bool bTaskComplete = false;
	switch (hintDep.GetTrait())
	{
	case HINTDEP_PlaySequence:
		bTaskComplete = UpdateCurrentTask_PlaySequence(hintDep);
		break;
	case HINTDEP_Pause:
		bTaskComplete = UpdateCurrentTask_Pause(hintDep);
		break;
	case HINTDEP_Interact:
		bTaskComplete = UpdateCurrentTask_Interact(hintDep);
		break;
	default:
		bTaskComplete = true;
		break;
	}
	if (bTaskComplete)
	{
		m_bTaskInProgress = false;
	}
	return bTaskComplete;
}








// Marks the state as complete, tells the hint, and notes the time in the AI's brain.
void TAIStateUseHint::SetUseHintComplete() // FUNCTION: SHH 0x106dae20
{
	m_eStateStatus = STATESTATUS_Complete;
	if (m_pUseHint)
	{
		m_pUseHint->HandleUseComplete(m_pAI);
	}

	m_pAI->GetBrain()->Set_LastHintUseTime(TAITools::GetElapsedTime());
}








// Tells the hint that the AI has begun to use it.
void TAIStateUseHint::SetUseHintBegun() // FUNCTION: SHH 0x106daea0
{
	if (m_pUseHint)
	{
		m_pUseHint->HandleUseBegin(m_pAI);
	}
}








// Returns true while the AI waits in a "pause" task.
bool TAIStateUseHint::IsPaused() // FUNCTION: SHH 0x106daef0
{


	if (!m_pUseHint || m_iCurrentDependency < 0 || m_pUseHint->GetDependencies().Length() <= m_iCurrentDependency)
	{
		return false;
	}

	const TAIHintDependency& hintDep = m_pUseHint->GetDependencies()[m_iCurrentDependency];
	if (hintDep.GetTrait() == HINTDEP_Pause && m_bTaskInProgress)
	{
		return true;
	}

	return false;
}






// Plays the animation sequence of the task. In play mode 0 the task is finished when the character has left the
// sequence. Mode 1 is meant to last until a script ends it, but it never finishes here, not even then. A
// sequence that is already playing when the task starts counts as finished.
bool TAIStateUseHint::UpdateCurrentTask_PlaySequence(const TAIHintDependency& hintDep) // FUNCTION: SHH 0x106dafa0
{

	TAIHintDependency::TAIHintDependencyInfo_PlaySequence* pTask = (TAIHintDependency::TAIHintDependencyInfo_PlaySequence*)hintDep.GetData();
	if (!pTask)
	{
		ASSERT(0);
		return true;
	}



	if (!m_bTaskInProgress)
	{
		switch (pTask->m_ePlayMode)
		{
		case 0:
		case 1:
			{
				const scripting::TSequence* pSeq = m_pAI->m_pCharacter->pState->GetCurrentSequence();
				TString toSeq = pTask->m_seqController.GetSequence();

				if (pSeq && !toSeq.IsEmpty() && StrICmp(pSeq->GetName(), toSeq.GetBufPtr()) != 0)
				{
					m_pAI->GetBrain()->Set_OverrideAnims(true);
					m_pAI->m_pCharacter->TriggerToSequence(m_pAI->m_pCharacter, toSeq.GetBufPtr(), 0.2f, 0, false, 1.0f, false);
					m_pSeq = m_pAI->m_pCharacter->pState->GetCurrentSequence();
					m_pFullyCommittedSeq = m_pSeq;
					m_bTaskInProgress = true;
					return false;
				}
				else
				{
					return true;
				}
			}
			break;
		}
	}
	else
	{
		switch (pTask->m_ePlayMode)
		{
		case 1:
			return false;
			break;
		case 0:
			{
				const scripting::TSequence* pSeq = m_pAI->m_pCharacter->pState->GetCurrentSequence();
				if (pSeq != m_pSeq)
				{
					m_pAI->GetBrain()->Set_OverrideAnims(false);
					return true;
				}
			}
			break;
		}
	}

	return false;
}





























// Waits for a random time between the task's minimum and maximum, in seconds. Returns true when the time is
// over.
bool TAIStateUseHint::UpdateCurrentTask_Pause(const TAIHintDependency& hintDep) // FUNCTION: SHH 0x106db200
{

	const TAIHintDependency::TAIHintDependencyInfo_Pause* pTask = (const TAIHintDependency::TAIHintDependencyInfo_Pause*)hintDep.GetData();
	if (!pTask)
	{
		ASSERT(0);
		return true;
	}



	if (!m_bTaskInProgress)
	{

		float fMin = pTask->m_fPauseTimeMin;
		float fMax = pTask->m_fPauseTimeMax;
		if (fMax == 0.0f || fMax < fMin)

			fMax = fMin;
		m_fPauseTime = fMin < fMax ? TGO::RandInRange(fMin, fMax) : fMin;
		m_fPauseUntil = TAITools::GetElapsedTime() + m_fPauseTime;

		m_bTaskInProgress = true;





		return false;
	}
	else if (TAITools::GetElapsedTime() > m_fPauseUntil)
	{
		return true;
	}

	return false;
}







// Makes the AI use the task's interactive mesh until that reaches its success state. The state fails if the
// mesh reaches the failure state, isn't ready, can't be started, or if the interaction ends early. Depending on
// the task, a failure also makes the AI forget that it was told to use the hint.
bool TAIStateUseHint::UpdateCurrentTask_Interact(const TAIHintDependency& hintDep) // FUNCTION: SHH 0x106db330
{
	TAIHintDependency::TAIHintDependencyInfo_Interact* pTask = (TAIHintDependency::TAIHintDependencyInfo_Interact*)hintDep.GetData();
	if (!pTask)
	{
		ASSERT(0);
		return true;
	}



	IInteractiveMesh* pMesh = pTask->m_pInteractiveMesh;
	if (!pMesh)
	{

		Warning(WARNING_LevelDesign, TString("Hint %d has an INTERACT dependency with no IInteractiveMesh.", m_pUseHint->GetID()));
		return true;
	}




	m_currentIMSState = pMesh->m_idsState;

	if (m_currentIMSState == pTask->m_failureState)
	{
		m_eStateStatus = STATESTATUS_Failed;
		m_bTaskInProgress = false;

		if (pTask->m_bCancelTaskOnFailure)
			ClearHintTask();


		Warning(WARNING_LevelDesign, TString("Hint %d has an INTERACT dependency, which reached the failure state of \"%s\".", m_pUseHint->GetID(), pTask->m_failureState.ToString().GetBufPtr()));

		return true;
	}
	else if (m_currentIMSState == pTask->m_successState)
	{
		m_bTaskInProgress = false;



		if (m_bNeedToShiftZAfterInteract)
		{
			Interact_ShiftZ(pTask);
			m_bNeedToShiftZAfterInteract = false;
		}

		return true;
	}
	else if (m_bTaskInProgress && !m_pAI->GetCharacter()->GetInteractiveMesh())
	{


		m_bTaskInProgress = false;
		m_eStateStatus = STATESTATUS_Failed;


		NotifyHintOfDeparture();

		if (pTask->m_bCancelTaskOnFailure)
			ClearHintTask();

		return false;
	}




	m_bNeedToShiftZAfterInteract = true;



	if (!m_bTaskInProgress && m_pAI->m_pCharacter->GetInteractiveMesh() != pMesh)
	{


		bool bAutoStarting = false;
		bool bAlign = false;
		bool bHasReq = true;
		bool bHasFailSequence = false;
		float HorizDist = 0.0f;
		float Angle = 0.0f;
		scripting::TScriptCharacter::ReplicatedControls Controls;


		if (!pMesh->ReadyToUse(m_pAI->GetCharacter(), bAutoStarting, bAlign, HorizDist, Angle, Controls, bHasReq, bHasFailSequence, 30.0f, 10.0f))
		{


			Warning(WARNING_LevelDesign, TString("AI %d Failed IMS dependency on hint %d because IMS %d is not ready for use.", m_pAI->GetHOBJECT(), m_pUseHint->GetID(), pMesh->GetID()));
			m_bTaskInProgress = false;

			m_eStateStatus = STATESTATUS_Failed;
			if (pTask->m_bCancelTaskOnFailure) ClearHintTask();

			return true;
		}



		bool bSuccess = false;
		for (unsigned int iTouching = 0; iTouching < m_pAI->GetCharacter()->m_dTouching.Length(); ++iTouching)
		{
			TOverlapData& overlapData = m_pAI->GetCharacter()->m_dTouching[iTouching];
			if (overlapData.objectId == pMesh->GetID())
			{
				bSuccess = pMesh->StartInteraction(m_pAI->GetCharacter()->GetID(), overlapData.otherBoundIndex, -1, -1, false, false);
				break;
			}
		}

		if (!bSuccess)
		{

			Warning(WARNING_LevelDesign, TString("AI %d Failed IMS dependency on hint %d because StartInteraction() failed on IMS %d.", m_pAI->GetHOBJECT(), m_pUseHint->GetID(), pMesh->GetID()));



			m_bTaskInProgress = false;
			m_eStateStatus = STATESTATUS_Failed;

			if (pTask->m_bCancelTaskOnFailure) ClearHintTask();
			return true;
		}




		m_bIgnoreFacing = true;

	}

	m_bTaskInProgress = true;
	return false;
}








// Removes the task to use this hint from the AI's memory, so that it won't be tried again.
void TAIStateUseHint::ClearHintTask() // FUNCTION: SHH 0x106dbcc0
{
	if (m_pUseHint)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTargetObject(m_pUseHint->GetID(), 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);
	}
}








// Moves the hint itself, not the AI, along its facing by the distance set in the task.
void TAIStateUseHint::Interact_ShiftZ(const TAIHintDependency::TAIHintDependencyInfo_Interact* pTask) // FUNCTION: SHH 0x106dbdb0
{
	if (pTask && m_pUseHint && MAbs(pTask->m_fShiftOnZAfterIMSUse) > 0.0f)
	{
		TMatrix4 mWorld = m_pUseHint->Mtx_GetWorld();
		const TVector& vFacing = m_pUseHint->Facing();
		mWorld.rl += vFacing.Normal() * pTask->m_fShiftOnZAfterIMSUse;
		m_pUseHint->Mtx_SetWorld(mWorld, true);
	}
}










// Ends the state and lets go of the hint, which is deleted with the map.
void TAIStateUseHint::OnMapUnload() // FUNCTION: SHH 0x106dbf10
{
	Parent::OnMapUnload();

	m_pUseHint = 0;
}







// Adds the task in progress to the AI debug text: the animation, the time left to pause, or the interactive
// mesh's current state and the ones it should reach or avoid.
void TAIStateUseHint::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x106dbf60
{
	if (!m_pUseHint || m_pUseHint->GetDependencies().Length() <= m_iCurrentDependency || m_iCurrentDependency < 0)
		return;

	const TAIHintDependency& hintDep = m_pUseHint->GetDependencies()[m_iCurrentDependency];
	TAIHintDependency::TAIHintDependencyInfo_PlaySequence* pPlaySeq = 0;
	const TAIHintDependency::TAIHintDependencyInfo_Pause* pTaskPause = 0;
	const TAIHintDependency::TAIHintDependencyInfo_Interact* pIntTask = 0;
	char szText[128] = { 0 };

	switch (hintDep.GetTrait())
	{
	case HINTDEP_PlaySequence:
		pPlaySeq = (TAIHintDependency::TAIHintDependencyInfo_PlaySequence*)hintDep.GetData();
		debugText.Add(TString("Playing Seq \"%s\"", pPlaySeq->m_seqController.GetSequence().GetBufPtr()));
		debugText.Add(pPlaySeq->m_ePlayMode == 0 ? "Playing once" : "Awaiting script completion");
		break;
	case HINTDEP_Pause:
		pTaskPause = (const TAIHintDependency::TAIHintDependencyInfo_Pause*)hintDep.GetData();
		debugText.Add(TString("Pausing for %.2fs, Remaining %.2fs ", m_fPauseTime, m_fPauseUntil - TAITools::GetElapsedTime()));
		break;
	case HINTDEP_Interact:
		pIntTask = (const TAIHintDependency::TAIHintDependencyInfo_Interact*)hintDep.GetData();
		debugText.Add(TString("Success: \"%s\"", pIntTask->m_successState.ToString().GetBufPtr()));
		debugText.Add(TString("Failure: \"%s\"", pIntTask->m_failureState.ToString().GetBufPtr()));
		debugText.Add(TString("Currently: \"%s\"", m_currentIMSState.ToString().GetBufPtr()));
		break;
	}
}

















// Compiler-generated in this object:
// FUNCTION: SHH 0x106dcc00 ??_GTAIStateUseHint@@UAEPAXI@Z

// FUNCTION: SHH 0x106dcc40 ?At@?$TArray@UTAIConditionProps@@@@QBEABUTAIConditionProps@@H@Z

// FUNCTION: SHH 0x106dcd30 ?At@?$TArray@UTAIHintDependency@@@@QBEABUTAIHintDependency@@H@Z

