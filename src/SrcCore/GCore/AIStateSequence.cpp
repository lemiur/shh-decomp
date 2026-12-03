#include "AIStateSequence.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "StdMem_Track.h"








































TAIStateSequence::TAIStateSequence() // FUNCTION: SHH 0x106d6ed0
	: m_iCurrentTask(-1), m_bModeLegacy(false)
{
	// The retail constructor enables legacy mode after member initialization.
	m_bModeLegacy = true;
}
TAIStateSequence::~TAIStateSequence() // FUNCTION: SHH 0x106d6f40
{
}
// FUNCTION: SHH 0x106d79e0 ??_GTAIStateSequence@@UAEPAXI@Z








bool TAIStateSequence::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d6fc0
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}





	return true;
}








void TAIStateSequence::Uninitialize() // FUNCTION: SHH 0x106d6ff0
{
	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);

	Parent::Uninitialize();
}





















































































































































































































TAIStateBase* TAIStateSequence::Clone() // FUNCTION: SHH 0x106d71f0
{
	TAIStateSequence* pState = new TAIStateSequence;


	return pState;
}





















































































void TAIStateSequence::AddSequenceTask(short seqIndex, float fTweenTime, unsigned int nSkip, bool bDetectComplete) // FUNCTION: SHH 0x106d76a0
{
	TStateSequenceTask newTask;

	newTask.m_seqIndex = seqIndex;
	newTask.m_fTweenTime = fTweenTime;
	newTask.m_nSkip = nSkip;
	newTask.m_bAutoDetect = bDetectComplete;


	m_dTasks.Add(newTask);


	m_eStateStatus = STATESTATUS_Ready;

	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);
}


// FUNCTION: SHH 0x106d7a20 ??0?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAE@XZ
template TArray<TAIStateSequence::TStateSequenceTask>::TArray();
// FUNCTION: SHH 0x106d7aa0 ??1?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAE@XZ
template TArray<TAIStateSequence::TStateSequenceTask>::~TArray();
// FUNCTION: SHH 0x106d7bb0 ?OnHeapSwitch@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ
template void TArray<TAIStateSequence::TStateSequenceTask>::OnHeapSwitch();
// FUNCTION: SHH 0x106d7bf0 ?OnHeapReset@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ
template void TArray<TAIStateSequence::TStateSequenceTask>::OnHeapReset();
// FUNCTION: SHH 0x106d7cd0 ?Add@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEHABUTStateSequenceTask@TAIStateSequence@@@Z
template int TArray<TAIStateSequence::TStateSequenceTask>::Add(TAIStateSequence::TStateSequenceTask const&);
// FUNCTION: SHH 0x106d7e90 ?At@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEAAUTStateSequenceTask@TAIStateSequence@@H@Z
template TAIStateSequence::TStateSequenceTask& TArray<TAIStateSequence::TStateSequenceTask>::At(int);
// FUNCTION: SHH 0x106d7f80 ?Expand@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXH@Z
template void TArray<TAIStateSequence::TStateSequenceTask>::Expand(int);
// FUNCTION: SHH 0x106d8020 ?MoveToNewBuffer@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXXZ
template void TArray<TAIStateSequence::TStateSequenceTask>::MoveToNewBuffer();
// FUNCTION: SHH 0x106d8110 ?SetAllocLength@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXH@Z
template void TArray<TAIStateSequence::TStateSequenceTask>::SetAllocLength(int);
// FUNCTION: SHH 0x106d8360 ?Allocate@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@CAPAUTStateSequenceTask@TAIStateSequence@@H@Z
template TAIStateSequence::TStateSequenceTask* TArray<TAIStateSequence::TStateSequenceTask>::Allocate(int);
// FUNCTION: SHH 0x106d83b0 ?Erase@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXPAUTStateSequenceTask@TAIStateSequence@@0@Z
template void TArray<TAIStateSequence::TStateSequenceTask>::Erase(TAIStateSequence::TStateSequenceTask*, TAIStateSequence::TStateSequenceTask*);
// FUNCTION: SHH 0x106d7e50 ??_G?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEPAXI@Z
