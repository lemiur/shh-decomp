// include: c:\slayer\PC
#include "AIStateSequence.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "ICharacter.h"
#include "GObjects/GameCharState.h"
#include "GObjects/CharScriptImplement.h"
#include "ScriptCharacter.h"
#include "../GScriptCore/Scripting.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "VariableOperationNames.h"































// Starts without tasks, in the "legacy" mode that plays a list of sequences. Nothing turns that mode off.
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







// Adds nothing to the base class: attaches the state to its AI.
bool TAIStateSequence::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d6fc0
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}





	return true;
}







// Clears the AI's sequence status and detaches the state from the AI.
void TAIStateSequence::Uninitialize() // FUNCTION: SHH 0x106d6ff0
{
	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);

	Parent::Uninitialize();
}




























// Meant to play queued animation sequences, going on to the next once the character has left one with
// m_bAutoDetect set. Nothing calls AddSequenceTask(), so the queue is always empty: the state only marks the
// AI's sequence status as set and then waits until something else ends it.
void TAIStateSequence::Update() // FUNCTION: SHH 0x106d7020
{

	TStateSequenceTask currentTask;




	// Retail initializes these sequence parameters even though this update path leaves them unused.
	short seqIndex = -1;
	float fTweenTime = 0.0f;
	int nSkipTicks = 0;

	if (m_eStateStatus != STATESTATUS_Complete)
	{


		if (m_eStateStatus != STATESTATUS_Ready)
		{
			return;
		}

		switch (m_pAI->GetBrain()->Get_SequenceStatus())
		{


		case SEQSTATUS_Set:













































			if (!m_bModeLegacy)
			{
				m_eStateStatus = STATESTATUS_Complete;
				return;
			}
			else
			{





				if (m_dTasks.Length() == 0)
				{
					return;
				}



				currentTask = m_dTasks[m_iCurrentTask];





				if (currentTask.m_bAutoDetect)
				{
					scripting::TSequence* pSeq = m_pAI->m_pCharacter->pState->GetCurrentSequence();
					if (pSeq && pSeq->GetSeqIndex() != currentTask.m_seqIndex)
					{
						if (!StartSequenceTask(m_iCurrentTask + 1))
						{



							m_eStateStatus = STATESTATUS_Complete;

							return;
						}
					}


					return;
				}
				else
				{


					return;
				}
			}

			break;





		case SEQSTATUS_Unset:
			if (!m_bModeLegacy)
			{
				m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);

			}






			else if (m_dTasks.Length() == 0)
			{
				m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);
			}



			// Retail repeats the empty-list test after the branch above.
			else if (m_dTasks.Length() == 0)
			{
				m_eStateStatus = STATESTATUS_Complete;
			}


			else
			{
				StartSequenceTask(0);
			}
			break;
		}
	}

}













// Creates a new sequence state; the queued tasks are not copied.
TAIStateBase* TAIStateSequence::Clone() // FUNCTION: SHH 0x106d71f0
{
	TAIStateSequence* pState = new TAIStateSequence;


	return pState;
}
void TAIStateSequence::InsureSequenceRunning(short seqIndex, float fTweenTime, unsigned int nSkip) // FUNCTION: SHH 0x106d7270
{
	const scripting::TSequenceMapping& seqMap = m_pAI->m_pCharacter->m_script->GetMySequence(seqIndex);

	if (!seqMap.IsValid())
	{



		ASSERTMSG(0, "TAIStateSequence::Update(): The sequence could not be found.");
		m_eStateStatus = STATESTATUS_Failed;
		return;
	}

	if (m_currentSeqIndex != seqIndex)
	{
		if (m_pAI->m_pCharacter->pState->GetCurrentSequence() != seqMap.GetSequence())
		{


			m_pAI->m_pCharacter->TriggerToSequence(seqMap.GetSequence(), fTweenTime, nSkip, false, 1.0f);

			m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);
			m_currentSeqIndex = seqIndex;
		}
	}
}


// Starts the sequence of one task on the character. Returns false if there is no such task, or if the character
// doesn't have the sequence, which also makes the state fail.
bool TAIStateSequence::StartSequenceTask(unsigned int iTask) // FUNCTION: SHH 0x106d73f0
{
	if (iTask >= (unsigned int)m_dTasks.Length())
		return false;



	TStateSequenceTask& task = m_dTasks.At(iTask);


	const scripting::TSequenceMapping& seqMap = m_pAI->m_pCharacter->m_script->GetMySequence(task.m_seqIndex);

	if (!seqMap.IsValid())
	{
		ASSERTMSG(0, "TAIStateSequence::Update(): The sequence could not be found.");
		m_eStateStatus = STATESTATUS_Failed;
		return false;
	}



	m_pAI->m_pCharacter->TriggerToSequence(seqMap.GetSequence(), task.m_fTweenTime, task.m_nSkip, false, 1.0f);



	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);



	m_iCurrentTask = iTask;
	return true;
}








// Queues a sequence by name. The state fails if the character has no sequence of that name.
void TAIStateSequence::AddSequenceTask(const char* sequenceName, float fTweenTime, unsigned int nSkip, bool bDetectComplete) // FUNCTION: SHH 0x106d7570
{


	short seqIndex = (short)m_pAI->m_pCharacter->m_script->FindSequenceIndex(sequenceName);
	if (seqIndex < 0)
	{

		ASSERTMSG(0, TString("TAIStateSequence::SetSequenceInfo: %s is not a valid sequence for this character.", sequenceName));
		m_eStateStatus = STATESTATUS_Failed;
		return;
	}

	AddSequenceTask(seqIndex, fTweenTime, nSkip, bDetectComplete);
}

// Queues a sequence and restarts playback at the first task. bDetectComplete: go on once the sequence is left.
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








// Returns true while the character plays a sequence that is marked as fully committed.
bool TAIStateSequence::IsCommitted() // FUNCTION: SHH 0x106d7710
{
	return m_pAI->m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted);
}

// FUNCTION: SHH 0x106d7970 ??1TAIStateBase@@UAE@XZ

// FUNCTION: SHH 0x106d7a20 ??0?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAE@XZ

// FUNCTION: SHH 0x106d7aa0 ??1?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAE@XZ

// FUNCTION: SHH 0x106d7bb0 ?OnHeapSwitch@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ

// FUNCTION: SHH 0x106d7bf0 ?OnHeapReset@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ

// FUNCTION: SHH 0x106d7cd0 ?Add@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEHABUTStateSequenceTask@TAIStateSequence@@@Z

// FUNCTION: SHH 0x106d7e90 ?At@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEAAUTStateSequenceTask@TAIStateSequence@@H@Z

// FUNCTION: SHH 0x106d7f80 ?Expand@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXH@Z

// FUNCTION: SHH 0x106d8020 ?MoveToNewBuffer@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXXZ

// FUNCTION: SHH 0x106d8110 ?SetAllocLength@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXH@Z

// FUNCTION: SHH 0x106d8360 ?Allocate@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@CAPAUTStateSequenceTask@TAIStateSequence@@H@Z

// FUNCTION: SHH 0x106d83b0 ?Erase@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXPAUTStateSequenceTask@TAIStateSequence@@0@Z

// FUNCTION: SHH 0x106d7e50 ??_G?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEPAXI@Z
