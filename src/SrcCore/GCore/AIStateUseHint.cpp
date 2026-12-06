#include "AIStateUseHint.h"
#include "AIConditions.h"
#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AIWorldState.h"
#include "AIWorkingMemory.h"
#include "GObjects/ICharacter.h"
#include "GObjects/GameCharState.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "AIConditionMgr.h"
#include "GObjects/GO.h"
#include "GObjects/CharScriptImplement.h"

#include "GObjects/IInteractiveMesh.h"






































TAIStateUseHint::TAIStateUseHint() // FUNCTION: SHH 0x106da470
	: m_pSeq(0), m_pFullyCommittedSeq(0), m_iCurrentDependency(-1), m_nNumDependencies(0), m_bTaskInProgress(false), m_bScriptTaskComplete(false), m_bHandledFacing(false), m_bNeedToShiftZAfterInteract(false), m_bIgnoreFacing(false), m_pUseHint(0)
{
}

TAIStateUseHint::~TAIStateUseHint() // FUNCTION: SHH 0x106da530
{
}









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









TAIStateBase* TAIStateUseHint::Clone() // FUNCTION: SHH 0x106da910
{
	TAIStateUseHint* pState = new TAIStateUseHint;

	return pState;
}









bool TAIStateUseHint::TasksComplete() const // FUNCTION: SHH 0x106da990
{


	if (m_iCurrentDependency >= m_nNumDependencies && !m_bTaskInProgress)

		return true;


	return false;
}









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









bool TAIStateUseHint::IsCommitted() // FUNCTION: SHH 0x106dac10
{
	return m_pAI->m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted);
}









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









void TAIStateUseHint::SetUseHintComplete() // FUNCTION: SHH 0x106dae20
{
	m_eStateStatus = STATESTATUS_Complete;
	if (m_pUseHint)
	{
		m_pUseHint->HandleUseComplete(m_pAI);
	}

	m_pAI->GetBrain()->Set_LastHintUseTime(TAITools::GetElapsedTime());
}









void TAIStateUseHint::SetUseHintBegun() // FUNCTION: SHH 0x106daea0
{
	if (m_pUseHint)
	{
		m_pUseHint->HandleUseBegin(m_pAI);
	}
}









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











void TAIStateUseHint::OnMapUnload() // FUNCTION: SHH 0x106dbf10
{
	Parent::OnMapUnload();

	m_pUseHint = 0;
}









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
template TAIConditionProps const& TArray<TAIConditionProps>::At(int)const ;
// FUNCTION: SHH 0x106dcd30 ?At@?$TArray@UTAIHintDependency@@@@QBEABUTAIHintDependency@@H@Z
template TAIHintDependency const& TArray<TAIHintDependency>::At(int)const ;
