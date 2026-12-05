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









// void TAIStateUseHint::Update() // STUB: SHH 0x106da7a0


























































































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









// bool TAIStateUseHint::IsFacingComplete() const // STUB: SHH 0x106da9c0











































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









// bool TAIStateUseHint::IsCommitted() // STUB: SHH 0x106dac10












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









// bool TAIStateUseHint::UpdateCurrentTask() // STUB: SHH 0x106dacb0



























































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









// bool TAIStateUseHint::UpdateCurrentTask_PlaySequence(const TAIHintDependency& hintDep) // STUB: SHH 0x106dafa0



























































































// bool TAIStateUseHint::UpdateCurrentTask_Pause(const TAIHintDependency& hintDep) // STUB: SHH 0x106db200














































// bool TAIStateUseHint::UpdateCurrentTask_Interact(const TAIHintDependency& hintDep) // STUB: SHH 0x106db330


















































































































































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









// void TAIStateUseHint::Interact_ShiftZ(const TAIHintDependency::TAIHintDependencyInfo_Interact* pTask) // STUB: SHH 0x106dbdb0






















void TAIStateUseHint::OnMapUnload() // FUNCTION: SHH 0x106dbf10
{
	Parent::OnMapUnload();

	m_pUseHint = 0;
}









// void TAIStateUseHint::DebugText(TArray<TString>& debugText, TAI* pAI) const // STUB: SHH 0x106dbf60














































// Compiler-generated in this object:
// FUNCTION: SHH 0x106dcc00 ??_GTAIStateUseHint@@UAEPAXI@Z

// FUNCTION: SHH 0x106dcc40 ?At@?$TArray@UTAIConditionProps@@@@QBEABUTAIConditionProps@@H@Z
template TAIConditionProps const& TArray<TAIConditionProps>::At(int)const ;
// FUNCTION: SHH 0x106dcd30 ?At@?$TArray@UTAIHintDependency@@@@QBEABUTAIHintDependency@@H@Z
template TAIHintDependency const& TArray<TAIHintDependency>::At(int)const ;
