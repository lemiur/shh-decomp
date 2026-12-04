#include "StdDynArray.hpp"
#include "AIEnumValues.h"
#include "IAIHint.h"
#include "StdRTTI.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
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































void TAI::UpdateSensingMembers() // FUNCTION: SHH 0x106005f0
{

}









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









bool TAI::GetDoneProcessingStimuli() // FUNCTION: SHH 0x10600660
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->GetDoneProcessingStimuli();
	}

	return false;
}









void TAI::SetDoneProcessingStimuli(bool bDone) // FUNCTION: SHH 0x10600690
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->SetDoneProcessingStimuli(bDone);
	}
}









void TAI::ClearProcessedStimuli() // FUNCTION: SHH 0x106006c0
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->ClearProcessedStimuli();
	}
}









bool TAI::ProcessStimulus(TAIStimulusRecord* pRecord) // FUNCTION: SHH 0x106006e0
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->ProcessStimulus(pRecord);
	}

	return false;
}









int TAI::GetRayCastCount() // FUNCTION: SHH 0x10600710
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->GetRayCastCount();
	}

	return 0;
}

void TAI::ClearRayCastCount() // FUNCTION: SHH 0x10600740
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->ClearRayCastCount();
	}
}


void TAI::IncrementRayCastCount() // FUNCTION: SHH 0x10600760
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->IncrementRayCastCount();
	}
}









bool TAI::HandleSenseRecord(TAIStimulusRecord* pStimRecord, unsigned int nCycle) // FUNCTION: SHH 0x10600780
{
	if (m_pSensorMgr)
	{
		return m_pSensorMgr->StimulateSensors(pStimRecord);
	}

	return false;
}

void TAI::HandleSenses(unsigned int nCycle) // FUNCTION: SHH 0x106007b0
{
	if (m_pSensorMgr)
	{
		m_pSensorMgr->HandlesSense(nCycle);
	}
}









void TAI::InitInLevel() // FUNCTION: SHH 0x106007e0
{
	GetBrain()->Set_NavMeshFace(TNMFaceLocater());
	GetWorkingMemory()->ResetWorkingMemory();
	GetBrain()->Set_InvalidatePlan(true);
	GetBrain()->Set_InvalidatePath(true);
	GetBrain()->Set_InvalidateTarget(true);
}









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


































































































































































































void TAI::UpdateOrientationPlane() // STUB: SHH 0x10600ee0 // TVector::Length is inline in StdMathVector.h; retail calls it out of line.
{


	const TMatrix4& unk1 = m_pCharacter->Mtx_GetWorld();
	TVector unk2 = unk1.ry * unk1.rl;

	float unk3 = unk2.Length();
	if ((unk2.Normal() ^ unk1.ry) < 0.0f) unk3 *= -1.0;
	m_orientationPlane.Set(unk1.ry, unk3);
}










void TAI::UpdateConfidence(float fElapsed) // STUB: SHH 0x10600fd0 // Needs MClamp(float) as MathMin(MathMax(value, min), max) (StdMathTrig.h); a probe of that shape fixes the slot order, 4 frame bytes still short.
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



























































































void TAI::DetermineOptimizationDelayFactor() // FUNCTION: SHH 0x10601650
{





	float unk1 = 1.0f;

	if (GetBrain()->Get_TargetObject() == 0)
		unk1 *= 2.0;















	GetBrain()->Set_OptimizationDelayFactor(unk1);
}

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

bool TAI::FindState(EAIState eState) const // FUNCTION: SHH 0x10601710
{
	return m_dActiveStates[eState] || m_dInactiveStates[eState];
}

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

TIDString TAI::GetStateName(EAIState eState) // FUNCTION: SHH 0x10601820
{
	if (eState < m_dStateNames.Length() && eState != STATE_INVALID)

		return m_dStateNames[eState];


	return TIDStringLiteral("");
}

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


void TAI::DestroyState(TAIStateBase* pState) // FUNCTION: SHH 0x106019d0
{
	if (pState)
		delete pState;
}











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

const TVector& TAI::GetPosition() // FUNCTION: SHH 0x10603030
{
	return m_pCharacter->Mtx_GetWorld().rl;
}

const TVector& TAI::GetSensingPosition() // FUNCTION: SHH 0x10603050
{
	return GetPosition();
}

float TAI::GetSightRange() const // FUNCTION: SHH 0x10603070
{
	return GetAttributes()->Get_SightRadius();
}

float TAI::GetHearingRange() const // FUNCTION: SHH 0x106030a0
{
	return GetAttributes()->Get_HearingRadius();
}

void TAI::ProcOrder_ClearTasks() // FUNCTION: SHH 0x106030d0
{


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	GetWorkingMemory()->ClearWMFacts(factQuery);
}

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



























































































































void TAI::SetPlan(TAIPlan* pPlan) // FUNCTION: SHH 0x10603a70
{
	if (m_pBrain->Get_CurrentPlan())
	{
		delete m_pBrain->Get_CurrentPlan();
	}

	m_pBrain->Set_CurrentPlan(pPlan);
}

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

bool TAI::CanUseCover() // FUNCTION: SHH 0x10603c10
{

	if (!GetAttributes()->GoalInSet(GOALTYPE_UseHintCoverPoint) && !GetAttributes()->GoalInSet(GOALTYPE_UseHintCoverRegion))
	{
		return false;
	}

	return GetAttributes()->ActivityInSet(ACTIVITYTYPE_CoverNow);
}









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









bool TAI::HintUsageInProgress() // FUNCTION: SHH 0x10603d30
{

	TAIStateBase* pState = GetActiveState(STATE_UseHint);

	if (pState && pState->GetStatus() == STATESTATUS_Ready)
	{
		return true;
	}

	return false;
}









TAISquad* TAI::GetCurrentSquad() // FUNCTION: SHH 0x10603d70
{


	unsigned int nSquadID = TAIMgr::GetSquadMgr()->GetSquadID(this);
	if (nSquadID != -1)
	{
		return TAIMgr::GetSquadMgr()->FindSquad(nSquadID);
	}


	return 0;
}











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

template void TArray<TAIStateBase*>::Clear();
template int TArray<TAIStateBase*>::Add(TAIStateBase* const&);
template TAIStateBase*& TArray<TAIStateBase*>::At(int);
template TAIStateBase* const& TArray<TAIStateBase*>::At(int)const ;
template void TArray<TAIStateBase*>::Expand(int);
template void TArray<TAIStateBase*>::MoveToNewBuffer();
template void TArray<TAIStateBase*>::SetAllocLength(int);
template TAIStateBase** TArray<TAIStateBase*>::Allocate(int);
template void TArray<TAIStateBase*>::Erase(TAIStateBase**, TAIStateBase**);

// FUNCTION: SHH 0x10604da0 ??$rtti_cast@UIAIHint@@@@YAPAUIAIHint@@PAUTRTTI@@@Z
template IAIHint* rtti_cast<IAIHint>(TRTTI*);

// FUNCTION: SHH 0x10604e10 ?At@?$TArray@W4EAISensorType@@@@QBEABW4EAISensorType@@H@Z
template EAISensorType const& TArray<EAISensorType>::At(int) const;
