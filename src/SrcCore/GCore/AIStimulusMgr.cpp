// include: c:\slayer\PC
#include "Slayer\standard\StdPool.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "StdMemory.h"
#include "StdString.h"
#include "AIStimulusMgr.h"
#include "AIDatabase.h"
#include "AI.h"
#include "StdTimer.h"
#include "StdMathMatrix.h"



























// Does nothing: stimulus descriptions are not saved.
void TAIStimulusRecordCreateStruct::Save() // FUNCTION: SHH 0x1060bed0
{
}
// Does nothing: stimulus descriptions are not loaded.
void TAIStimulusRecordCreateStruct::Load() // FUNCTION: SHH 0x1060bee0
{
}














// Starts as an invalid stimulus that never expires, with room for 12 AIs that respond to it.
TAIStimulusRecord::TAIStimulusRecord() // FUNCTION: SHH 0x1060bef0
{
	m_eStimulusType = STIMTYPE_INVALID;
	m_stimulusID = (unsigned int)(-1);
	m_vStimulusPos = TVector(0.0f, 0.0f, 0.0f);
	m_vStimulusDir = TVector(0.0f, 0.0f, 0.0f);
	m_nStimulusAlarmLevel = 0;
	m_fDistance = 0.0f;
	m_eDamageType = DAMAGETYPE_INVALID;
	m_fDamageAmount = 0.0f;
	m_vDamageDir = TVector(0.0f, 0.0f, 0.0f);
	m_fTimeStamp = 0.0f;
	m_fExpirationTime = 0.0f;
	m_dwDynamicPosFlags = DYNAMICPOS_Clear;
	m_dwDetectionFlags = DETECTIONFLAG_None;
	m_dCurResponders.Reserve(12);
	m_vDynamicSourceOffset.Zero();
	m_pStimulusRecordNext = 0;
}



// Has nothing to release beyond the members.
TAIStimulusRecord::~TAIStimulusRecord() // FUNCTION: SHH 0x1060c150
{
}








// Returns true if this AI has already responded to the stimulus.
bool TAIStimulusRecord::IsAIResponding(unsigned int hObject) const // FUNCTION: SHH 0x1060c1b0
{
	for (int iResponder = 0; iResponder < m_dCurResponders.Length(); ++iResponder)
	{
		if (m_dCurResponders[iResponder] == hObject)
		{
			return true;
		}
	}
	return false;
}









// Takes an AI off the list of those that have responded, so that it can notice the stimulus again. If it is the
// last entry of the list, the loop runs on past the end.
void TAIStimulusRecord::ClearResponder(unsigned int hObject) // FUNCTION: SHH 0x1060c210
{
	unsigned int* itResponder;
	for (itResponder = m_dCurResponders.Begin(); itResponder != m_dCurResponders.End(); ++itResponder)
	{
		if (*itResponder == hObject)
		{
			m_dCurResponders.Erase(itResponder, itResponder + 1);
		}
	}
}








// Does nothing: active stimuli are not saved.
void TAIStimulusRecord::Save() // FUNCTION: SHH 0x1060c280
{
}
// Does nothing: active stimuli are not loaded.
void TAIStimulusRecord::Load() // FUNCTION: SHH 0x1060c290
{
}









// Starts with an empty stimulus list and registers for AI database refreshes.
TAIStimulusMgr::TAIStimulusMgr() // FUNCTION: SHH 0x1060c2a0
{
	m_nCycle = 0;
	m_nNextStimulusID = 0;
	m_bRenderStimulus = false;
	m_iNextStimulationResponseIndex = 1;
	m_bStimulusCriticalSection = false;
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	InitStimulusMgr();
}









// Stops listening for AI database refreshes and frees all stimuli.
TAIStimulusMgr::~TAIStimulusMgr() // FUNCTION: SHH 0x1060c360
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
	TermStimulusMgr();
}









// Does nothing: the list of stimuli is not saved.
void TAIStimulusMgr::Save() // FUNCTION: SHH 0x1060c410
{
}
// Does nothing: the list of stimuli is not loaded.
void TAIStimulusMgr::Load() // FUNCTION: SHH 0x1060c420
{
}









// Empties the list of stimuli without freeing them. IDs go on from where they were, so that old IDs are not
// used again.
void TAIStimulusMgr::InitStimulusMgr() // FUNCTION: SHH 0x1060c430
{
	m_pStimuliListHead = 0;
	m_nCycle = 0;
	unsigned int id = m_nNextStimulusID;
	m_nNextStimulusID = (id <= 1u) ? 1u : id;
	m_bRenderStimulus = false;
	unsigned int idx = m_iNextStimulationResponseIndex;
	m_iNextStimulationResponseIndex = (idx <= 1u) ? 1u : idx;
	m_bStimulusCriticalSection = false;
}


















// Frees all stimuli and forgets the AIs that sense them.
void TAIStimulusMgr::TermStimulusMgr() // FUNCTION: SHH 0x1060c4b0
{
	ClearStimuli();
	m_dSensing.Reset();
}






// Frees all active stimuli.
void TAIStimulusMgr::ClearStimuli() // FUNCTION: SHH 0x1060c4d0
{
	TAIStimulusRecord* pNextRecord;
	while (m_pStimuliListHead)
	{
		pNextRecord = m_pStimuliListHead->m_pStimulusRecordNext;
		m_dStimulusPool.Free(m_pStimuliListHead);
		m_pStimuliListHead = pNextRecord;
	}
	m_pStimuliListHead = 0;
	m_dStimulusPool.Reset();
}










// Adds an AI to those that sense stimuli. It is not checked whether the AI is already in the list.
void TAIStimulusMgr::AddSensingObject(TAI* pSensing) // FUNCTION: SHH 0x1060c530
{
	if (!pSensing)
	{
		ASSERTMSG(0, "TAIStimulusMgr::AddSensingObject: Sensing AI object is NULL.");
		return;
	}
	m_dSensing.Add(pSensing);
}

// Stops an AI from sensing stimuli, for example before it is deleted.
void TAIStimulusMgr::RemoveSensingObject(TAI* pSensing) // FUNCTION: SHH 0x1060c5e0
{
	if (!pSensing)
	{
		ASSERTMSG(0, "TAIStimulusMgr::RemoveSensingObject: Attempting to remove a sensing object that is NULL.");
		return;
	}

	TAI** itSensingObject;
	for (itSensingObject = m_dSensing.Begin(); itSensingObject != m_dSensing.End(); ++itSensingObject)
	{
		if (*itSensingObject == pSensing)
		{
			m_dSensing.Erase(itSensingObject, itSensingObject + 1);
			return;
		}
	}
}











// Returns a new ID for a stimulus; each call gives the next higher number.
unsigned int TAIStimulusMgr::GetNextStimulusID() // FUNCTION: SHH 0x1060c6e0
{
	return m_nNextStimulusID++;
}









// Takes a blank stimulus record from the pool; ClearStimuli(), RemoveStimulus() or its expiry gives it back.
TAIStimulusRecord* TAIStimulusMgr::AllocateStimulusRecord() // FUNCTION: SHH 0x1060c710
{
	TAIStimulusRecord* pNewRec = 0;
	Mem_PushCategory("AI_AI_MEMCAT_PLANNER", MEMORYGROUP_PROGRAMMING);
	pNewRec = m_dStimulusPool.Alloc();
	Mem_PopCategory("AI_AI_MEMCAT_PLANNER");
	return pNewRec;
}















// Adds a new stimulus (a noise, the sight of a character, damage) that nearby AIs can sense from now on. Range
// and duration come from the AI database, scaled by the description. Returns its ID, or -1 on failure or while
// the AIs are sensing. The alarm level always ends up as 0, because the level in the database is not used.
unsigned int TAIStimulusMgr::RegisterStimulus(const TAIStimulusRecordCreateStruct& desc) // FUNCTION: SHH 0x1060c760
{

	if (m_bStimulusCriticalSection)
	{
		ASSERTMSG(0, "TAIStimulusMgr::RegisterStimulus: Attempting to register a stimulus while in critical section.");
		return (unsigned int)-1;
	}



	TAIDB_StimulusRecord* pAIDB_Stimulus = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(desc.m_eStimulusType);
	if (!pAIDB_Stimulus)
	{

		ASSERTMSG(0, TString("TAIStimulusMgr::RegisterStimulus: The stimulus type \"%s\" could not be loaded from the database.", TAITools::StimulusNameFromEnum(desc.m_eStimulusType)));
		return (unsigned int)-1;
	}



	TAIStimulusRecord* pStimRecord = AllocateStimulusRecord();
	if (!pStimRecord)
	{

		ASSERTMSG(0, TString("TAIStimulusMgr::RegisterStimulus: A new record for stimulus \"%s\" could not be created.", TAITools::StimulusNameFromEnum(desc.m_eStimulusType)));
		return (unsigned int)-1;
	}






	pStimRecord->m_eStimulusType = desc.m_eStimulusType;
	pStimRecord->m_hStimulusSource = desc.m_hStimulusSource;
	pStimRecord->m_hStimulusTarget = desc.m_hStimulusTarget;
	pStimRecord->m_vStimulusPos = desc.m_vStimulusPos;
	pStimRecord->m_dwDynamicPosFlags = desc.m_dwDynamicPosFlags;
	pStimRecord->m_dwDetectionFlags = desc.m_dwDetectionFlags;
	pStimRecord->m_eDamageType = desc.m_eDamageType;
	pStimRecord->m_fDamageAmount = desc.m_fDamageAmount;
	pStimRecord->m_vDamageDir = desc.m_vDamageDir;
	pStimRecord->m_vStimulusPos2 = desc.m_vStimulusPos2;

	if (pStimRecord->m_dwDynamicPosFlags & TAIStimulusRecord::DYNAMICPOS_TrackSource)
	{
		TAITools::GetObjectPosition(pStimRecord->m_hStimulusSource, pStimRecord->m_vStimulusPos);
	}
	else if (pStimRecord->m_dwDynamicPosFlags & TAIStimulusRecord::DYNAMICPOS_TrackTarget)
	{
		TAITools::GetObjectPosition(pStimRecord->m_hStimulusTarget, pStimRecord->m_vStimulusPos);
	}

	if (desc.m_vOffset.LengthSquared() > 0.1f)
	{
		pStimRecord->m_dwDynamicPosFlags |= TAIStimulusRecord::DYNAMICPOS_HasOffset;
		TMatrix4 mRot(true);
		TAITools::GetObjectRotation(pStimRecord->m_hStimulusSource, mRot);
		pStimRecord->m_vDynamicSourceOffset = desc.m_vOffset;
		pStimRecord->m_vStimulusPos += mRot * pStimRecord->m_vDynamicSourceOffset;
	}

	TVector vSrcPos;
	TVector vStimDir;
	if (TAITools::GetObjectPosition(pStimRecord->m_hStimulusSource, vSrcPos))
	{
		vStimDir = vSrcPos - pStimRecord->m_vStimulusPos;
		vStimDir.Normalize();
	}
	pStimRecord->m_vStimulusDir = vStimDir;

	unsigned int nAlarmLevel = (unsigned int)(pStimRecord->m_nStimulusAlarmLevel * desc.m_fAlarmScalar);
	pStimRecord->m_fDistance = pAIDB_Stimulus->fDistance * desc.m_fRadiusScalar;
	pStimRecord->m_fTimeStamp = TAITools::GetElapsedTime();
	pStimRecord->m_nStimulusAlarmLevel = nAlarmLevel;
	pStimRecord->m_pAIDB_Stimulus = pAIDB_Stimulus;

	if (pAIDB_Stimulus->fDuration * desc.m_fDurationScalar != 0.0)
	{
		pStimRecord->m_fExpirationTime = pStimRecord->m_fTimeStamp + pAIDB_Stimulus->fDuration * desc.m_fDurationScalar;
	}

	pStimRecord->m_stimulusID = GetNextStimulusID();
	InsertStimulusRecord(pStimRecord);



























	AI_DEBUG_MSG(32, 0, "Senses", TString("Stimulus %d Received: %s", pStimRecord->m_stimulusID, TAITools::StimulusNameFromEnum(pStimRecord->m_eStimulusType)));

	return pStimRecord->m_stimulusID;
}







// Adds a stimulus to the list, which is sorted by alarm level with the highest first. The search never moves
// on, so this hangs if the stimulus belongs behind the second entry.
void TAIStimulusMgr::InsertStimulusRecord(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1060d060
{
	if (!pStimulusRecord)
	{
		return;
	}

	if (!m_pStimuliListHead)
	{
		m_pStimuliListHead = pStimulusRecord;
		return;
	}

	if (pStimulusRecord->m_nStimulusAlarmLevel >= m_pStimuliListHead->m_nStimulusAlarmLevel)
	{
		pStimulusRecord->m_pStimulusRecordNext = m_pStimuliListHead;
		m_pStimuliListHead = pStimulusRecord;
		return;
	}

	TAIStimulusRecord* pAtStim = m_pStimuliListHead;
	while (pAtStim->m_pStimulusRecordNext)
	{
		if (pStimulusRecord->m_nStimulusAlarmLevel >= pAtStim->m_pStimulusRecordNext->m_nStimulusAlarmLevel)
		{
			pStimulusRecord->m_pStimulusRecordNext = pAtStim->m_pStimulusRecordNext;
			pAtStim->m_pStimulusRecordNext = pStimulusRecord;
			return;
		}
		// Original bug: pAtStim is not advanced inside the loop.
	}

	pAtStim->m_pStimulusRecordNext = pStimulusRecord;
}















// Removes the stimulus with this ID before it expires. Not allowed while the AIs are sensing; an unknown ID is
// ignored.
void TAIStimulusMgr::RemoveStimulus(unsigned int stimulusID) // FUNCTION: SHH 0x1060d110
{


	if (stimulusID == (unsigned int)(-1))
	{
		return;
	}

	if (m_bStimulusCriticalSection)
	{
		ASSERTMSG(0, "TAIStimulusMgr::RemoveStimulus: Cannot remove stimulus while in critical section.");
		return;
	}

	TAIStimulusRecord* pPrev = 0;
	TAIStimulusRecord* pStim = m_pStimuliListHead;
	while (pStim)
	{
		if (pStim->m_stimulusID == stimulusID)
		{
			if (pPrev)
			{
				pPrev->m_pStimulusRecordNext = pStim->m_pStimulusRecordNext;
			}
			else
			{
				m_pStimuliListHead = pStim->m_pStimulusRecordNext;
			}
			m_dStimulusPool.Free(pStim);
			return;
		}
		pPrev = pStim;
		pStim = pStim->m_pStimulusRecordNext;
	}
}













// Returns true while the stimulus with this ID is still active.
bool TAIStimulusMgr::StimulusExists(unsigned int stimulusID) // FUNCTION: SHH 0x1060d230
{
	return GetStimulusRecord(stimulusID) != 0;
}








// Returns how many stimuli were handled for the last AI in the latest sensing pass, not how many are active.
unsigned int TAIStimulusMgr::GetStimulusRecordCount() const // FUNCTION: SHH 0x1060d250
{
	return m_nNumStimuli;
}











// Returns the active stimulus with this ID, or NULL.
TAIStimulusRecord* TAIStimulusMgr::GetStimulusRecord(unsigned int stimulusID) // FUNCTION: SHH 0x1060d270
{
	TAIStimulusRecord* pStim = m_pStimuliListHead;
	while (pStim)
	{
		if (pStim->m_stimulusID == stimulusID)
		{
			return pStim;
		}
		pStim = pStim->m_pStimulusRecordNext;
	}
	return 0;
}















// Returns the first active stimulus of this type that is aimed at hStimulusTarget, or NULL.
TAIStimulusRecord* TAIStimulusMgr::GetStimulusRecord(EAIStimulusType eStimType, unsigned int hStimulusTarget) // FUNCTION: SHH 0x1060d2b0
{
	TAIStimulusRecord* pStim = m_pStimuliListHead;
	while (pStim)
	{
		if (pStim->m_eStimulusType == eStimType && pStim->m_hStimulusTarget == hStimulusTarget)
		{
			return pStim;
		}
		pStim = pStim->m_pStimulusRecordNext;
	}
	return 0;
}














// Returns the number of AIs that have responded to a stimulus. The ID check is the wrong way round, so it
// asserts for every valid ID.
unsigned int TAIStimulusMgr::GetNumResponders(unsigned int stimulusID) // FUNCTION: SHH 0x1060d300
{
	ASSERTMSG(stimulusID == (-1), "TAISTimulusMgr::GetNumResponders: Invalid stimulus ID"); // Original quirk: inverted condition and typo in class name.

	TAIStimulusRecord* pRecord = GetStimulusRecord(stimulusID);
	if (pRecord)
	{
		return pRecord->m_dCurResponders.Length();
	}

	ASSERTMSG(0, "TAIStimulusMgr::GetNumResponders: Unable to locate stimulus record.");
	return 0;
}







// Lets an AI respond to a stimulus again, as if it had not noticed it yet.
void TAIStimulusMgr::ClearResponder(unsigned int stimulusID, unsigned int hResponder) // FUNCTION: SHH 0x1060d430
{
	ASSERTMSG(stimulusID != (-1), "TAIStimulusMgr::ClearResponder(): Invalid stimulus ID.");

	TAIStimulusRecord* pStimRec = GetStimulusRecord(stimulusID);
	if (pStimRec)
	{
		pStimRec->ClearResponder(hResponder);
	}
}










// Makes an AI ignore the stimuli of this type that are aimed at hStimulusTarget. The loop never moves on to the
// next stimulus, so this hangs as soon as there is any active stimulus.
void TAIStimulusMgr::IgnoreStimulusByTarget(unsigned int hAI, EAIStimulusType eStimType, unsigned int hStimulusTarget) // FUNCTION: SHH 0x1060d4f0
{
	TAIStimulusRecord* pStimRec = m_pStimuliListHead;
	while (pStimRec)
	{
		if (pStimRec->m_eStimulusType == eStimType && pStimRec->m_hStimulusTarget == hStimulusTarget)
		{
			if (!pStimRec->IsAIResponding(hAI))
			{
				pStimRec->m_dCurResponders.Add(hAI);
			}
		}
		// Original bug: pStimRec is not advanced inside the loop.
	}
}








// Per-frame update: removes expired stimuli, moves those that follow an object, and then lets the AIs sense.
// AIs that have responded to a stimulus that follows an object can notice it again in their next sensing pass.
void TAIStimulusMgr::Update() // FUNCTION: SHH 0x1060d550
{

	float fCurTime = TAITools::GetElapsedTime();



	TAIStimulusRecord* pPrevStimRec = 0;
	TAIStimulusRecord* pStimRec = m_pStimuliListHead;
	while (pStimRec)
	{


		if ((pStimRec->m_fExpirationTime != 0.0) && (pStimRec->m_fExpirationTime < fCurTime))
		{


			AI_DEBUG_MSG(32, 0, "Senses", TString("Stimulus %d (%s) expired after %.2fs.", pStimRec->m_stimulusID, TAITools::StimulusNameFromEnum(pStimRec->m_eStimulusType), pStimRec->m_pAIDB_Stimulus->fDuration));

			TAIStimulusRecord* pNextStimRec = pStimRec->m_pStimulusRecordNext;
			if (!pPrevStimRec)
			{
				m_pStimuliListHead = pNextStimRec;
			}
			else
			{
				pPrevStimRec->m_pStimulusRecordNext = pNextStimRec;
			}

			m_dStimulusPool.Free(pStimRec);
			pStimRec = pNextStimRec;
		}
		else
		{
			unsigned int hTrackObj = 0;
			if (pStimRec->m_dwDynamicPosFlags & TAIStimulusRecord::DYNAMICPOS_TrackSource)
			{
				hTrackObj = pStimRec->m_hStimulusSource;
			}
			else if (pStimRec->m_dwDynamicPosFlags & TAIStimulusRecord::DYNAMICPOS_TrackTarget)
			{
				hTrackObj = pStimRec->m_hStimulusTarget;
			}

			if (hTrackObj)
			{
				TAITools::GetObjectPosition(hTrackObj, pStimRec->m_vStimulusPos);
				if (pStimRec->m_dwDynamicPosFlags & TAIStimulusRecord::DYNAMICPOS_HasOffset)
				{
					TMatrix4 mRotation;
					TAITools::GetObjectRotation(hTrackObj, mRotation);
					pStimRec->m_vStimulusPos += mRotation * pStimRec->m_vDynamicSourceOffset;
				}
				pStimRec->m_fTimeStamp = fCurTime;
				pStimRec->m_dCurResponders.Clear();
			}

			pPrevStimRec = pStimRec;
			pStimRec = pStimRec->m_pStimulusRecordNext;
		}
	}

	++m_nCycle;
	m_bStimulusCriticalSection = true;























	TTimerManager::PushTimer(__FILE__, __LINE__, "_SensingList");
	UpdateSensingList();
	TTimerManager::PopTimer(__FILE__, __LINE__);

	m_bStimulusCriticalSection = false;
}











// Lets each AI process the active stimuli when its next sense update is due. An AI is stopped after about 5 ray
// casts and goes on with the rest in the next frame. When it is through the list, the memories that were not
// refreshed begin to fade.
void TAIStimulusMgr::UpdateSensingList() // FUNCTION: SHH 0x1060d910
{
	TAI* pSensing = 0;
	bool bNewSenseCycle = false;
	int nRaycastBudget = 0;
	float fCurTime = TAITools::GetElapsedTime();
	unsigned int uRayCount;
	for (int iSensing = 0; iSensing < m_dSensing.Length(); ++iSensing)
	{
		pSensing = m_dSensing[iSensing];
		if (!pSensing)
		{
			continue;
		}

		if ((pSensing->GetSenseUpdateRate() <= 0.0) || !pSensing->IsSensing())
		{
			continue;
		}

		nRaycastBudget = 5;
		bNewSenseCycle = false;

		if (fCurTime > pSensing->GetNextSenseUpdate())
		{
			float fNextUpdate = pSensing->GetNextSenseUpdate() + pSensing->GetSenseUpdateRate();
			while (fNextUpdate < fCurTime)
			{
				fNextUpdate += pSensing->GetSenseUpdateRate() * pSensing->GetBrain()->Get_OptimizationDelayFactor();
			}
			pSensing->SetNextSenseUpdate(fNextUpdate);

			if (!pSensing->GetDoneProcessingStimuli())
			{
				pSensing->HandleSenses(m_nCycle);
				if (pSensing->GetRayCastCount() < 5)
				{
					nRaycastBudget += (5 - pSensing->GetRayCastCount());
				}
			}
			else
			{
				pSensing->ClearProcessedStimuli();
				pSensing->SetDoneProcessingStimuli(false);
			}

			pSensing->ClearRayCastCount();
			pSensing->UpdateSensingMembers();
			bNewSenseCycle = true;
		}
		else if (pSensing->GetDoneProcessingStimuli())
		{
			continue;
		}

		uRayCount = TAITools::GetRayCastCounter();
		TAIStimulusRecord* pStimRec = m_pStimuliListHead;
		m_nNumStimuli = 0;
		for (; pStimRec != 0; pStimRec = pStimRec->m_pStimulusRecordNext)
		{
			if (!pSensing->ProcessStimulus(pStimRec))
			{
				continue;
			}

			if (CanSense(pSensing, pStimRec))
			{
				if (pSensing->HandleSenseRecord(pStimRec, m_nCycle))
				{
					pStimRec->m_dCurResponders.Add(pSensing->GetHOBJECT());
				}

				if (uRayCount < TAITools::GetRayCastCounter())
				{
					nRaycastBudget -= (TAITools::GetRayCastCounter() - uRayCount);
					if (nRaycastBudget <= 0)
					{
						break;
					}
				}
			}

			++m_nNumStimuli;
		}

		if (!pStimRec || pSensing->GetDoneProcessingStimuli())
		{
			pSensing->HandleSenses(m_nCycle);
			pSensing->SetDoneProcessingStimuli(true);
		}
	}
}

























































// Returns true if the AI may sense the stimulus: it meets the rule about its own stimuli and the AI has not
// responded to it yet. The AI's sense flags must also contain the stimulus type, but they always contain all
// types. Distance is checked later, by the sensor.
bool TAIStimulusMgr::CanSense(TAI* pSensing, TAIStimulusRecord* pRecord) // FUNCTION: SHH 0x1060dc00
{

	ASSERTMSG(pSensing, "TAIStimulusMgr::CanSense(): Invalid sensing object (NULL)");
	ASSERTMSG(pRecord, "TAIStimulusMgr::CanSense(): Invalid stimulus record (NULL)");

	unsigned int hSensing = pSensing->GetHOBJECT();
	EAISenseType eSenseType = pRecord->m_pAIDB_Stimulus->eSenseType;
	if (pRecord->m_pAIDB_Stimulus->eStimulusType & pSensing->GetSenseFlags())
	{
		if (pRecord->m_pAIDB_Stimulus->bRequireSourceIsNotSelf && (pRecord->m_hStimulusSource == hSensing))
		{
			return false;
		}
		if (pRecord->m_pAIDB_Stimulus->bRequireSourceIsSelf && (pRecord->m_hStimulusSource != hSensing))
		{
			return false;
		}
		if (!pRecord->IsAIResponding(hSensing))
		{
			return true;
		}
	}
	return false;
}























// Does nothing: there is no debug drawing for stimuli.
void TAIStimulusMgr::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x1060dda0
{
}








// Writes the number of stimuli handled in the latest sensing pass.
void TAIStimulusMgr::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x1060ddb0
{
	text.Set("Stimuli: %d", m_nNumStimuli);
}



// Removes all active stimuli, because they point to settings of the old AI database.
void TAIStimulusMgr::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1060dde0
{
	ClearStimuli();
}

// FUNCTION: SHH 0x1060e5c0 ??_GTAIStimulusRecord@@UAEPAXI@Z

// FUNCTION: SHH 0x1060e600 ??_ETAIStimulusMgr@@MAEPAXI@Z


// FUNCTION: SHH 0x1060e640 ?OnHeapSwitch@?$TSimplePool@UTAIStimulusRecord@@@@UAEXXZ

// FUNCTION: SHH 0x1060e670 ?OnHeapReset@?$TSimplePool@UTAIStimulusRecord@@@@UAEXXZ

// FUNCTION: SHH 0x1060e6c0 ??0?$TSimplePool@UTAIStimulusRecord@@@@QAE@XZ

// FUNCTION: SHH 0x1060e780 ??1?$TSimplePool@UTAIStimulusRecord@@@@UAE@XZ

// FUNCTION: SHH 0x1060e800 ?Alloc@?$TSimplePool@UTAIStimulusRecord@@@@QAEPAUTAIStimulusRecord@@XZ

// FUNCTION: SHH 0x1060e8d0 ?Free@?$TSimplePool@UTAIStimulusRecord@@@@QAEXPAUTAIStimulusRecord@@@Z

// FUNCTION: SHH 0x1060e9c0 ?Reset@?$TSimplePool@UTAIStimulusRecord@@@@QAEXXZ

// FUNCTION: SHH 0x1060eb20 ??_G?$TSimplePool@UTAIStimulusRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1060ebc0 ?GetMemory@?$TSimplePool@UTAIStimulusRecord@@@@AAEPAUSimplePoolNode@1@XZ









