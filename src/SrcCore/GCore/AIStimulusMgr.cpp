// include: c:\slayer\PC
#include "Slayer/standard/StdPool.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "StdMemory.h"
#include "StdString.h"
#include "AIStimulusMgr.h"
#include "AIDatabase.h"
#include "GObjects/AI.h"






























void TAIStimulusRecordCreateStruct::Save() // FUNCTION: SHH 0x1060bed0
{
}

void TAIStimulusRecordCreateStruct::Load() // FUNCTION: SHH 0x1060bee0
{
}















TAIStimulusRecord::TAIStimulusRecord() // STUB: SHH 0x1060bef0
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
	m_dCurResponders.SetAllocLength(12);
	m_vDynamicSourceOffset.Zero();
	m_pStimulusRecordNext = 0;
}




TAIStimulusRecord::~TAIStimulusRecord() // FUNCTION: SHH 0x1060c150
{
}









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









void TAIStimulusRecord::Save() // FUNCTION: SHH 0x1060c280
{
}

void TAIStimulusRecord::Load() // FUNCTION: SHH 0x1060c290
{
}










TAIStimulusMgr::TAIStimulusMgr() // STUB: SHH 0x1060c2a0
	: m_nCycle(0),
	  m_nNextStimulusID(0),
	  m_bRenderStimulus(false),
	  m_iNextStimulationResponseIndex(1),
	  m_bStimulusCriticalSection(false)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	InitStimulusMgr();
}










TAIStimulusMgr::~TAIStimulusMgr() // FUNCTION: SHH 0x1060c360
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
	TermStimulusMgr();
}










void TAIStimulusMgr::Save() // FUNCTION: SHH 0x1060c410
{
}

void TAIStimulusMgr::Load() // FUNCTION: SHH 0x1060c420
{
}











void TAIStimulusMgr::InitStimulusMgr() // STUB: SHH 0x1060c430
{
	m_pStimuliListHead = 0;
	m_nCycle = 0;
	m_nNextStimulusID = MathMax(m_nNextStimulusID, 1u);
	m_bRenderStimulus = false;
	m_iNextStimulationResponseIndex = MathMax(m_iNextStimulationResponseIndex, 1u);
	m_bStimulusCriticalSection = false;
}





















void TAIStimulusMgr::TermStimulusMgr() // FUNCTION: SHH 0x1060c4b0
{
	ClearStimuli();
	m_dSensing.Reset();
}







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











void TAIStimulusMgr::AddSensingObject(TAI* pSensing) // FUNCTION: SHH 0x1060c530
{
	if (!pSensing)
	{
		ASSERTMSG(0, "TAIStimulusMgr::AddSensingObject: Sensing AI object is NULL.");
		return;
	}
	m_dSensing.Add(pSensing);
}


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












unsigned int TAIStimulusMgr::GetNextStimulusID() // FUNCTION: SHH 0x1060c6e0
{
	return m_nNextStimulusID++;
}










TAIStimulusRecord* TAIStimulusMgr::AllocateStimulusRecord() // FUNCTION: SHH 0x1060c710
{
	TAIStimulusRecord* pNewRec = 0;
	Mem_PushCategory("AI_AI_MEMCAT_PLANNER", MEMORYGROUP_PROGRAMMING);
	pNewRec = m_dStimulusPool.Alloc();
	Mem_PopCategory("AI_AI_MEMCAT_PLANNER");
	return pNewRec;
}















































































































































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














bool TAIStimulusMgr::StimulusExists(unsigned int stimulusID) // FUNCTION: SHH 0x1060d230
{
	return GetStimulusRecord(stimulusID) != 0;
}









unsigned int TAIStimulusMgr::GetStimulusRecordCount() const // FUNCTION: SHH 0x1060d250
{
	return m_nNumStimuli;
}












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








void TAIStimulusMgr::ClearResponder(unsigned int stimulusID, unsigned int hResponder) // FUNCTION: SHH 0x1060d430
{
	ASSERTMSG(stimulusID != (-1), "TAIStimulusMgr::ClearResponder(): Invalid stimulus ID.");

	TAIStimulusRecord* pStimRec = GetStimulusRecord(stimulusID);
	if (pStimRec)
	{
		pStimRec->ClearResponder(hResponder);
	}
}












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






























































































































































































































































































































void TAIStimulusMgr::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x1060dda0
{
}









void TAIStimulusMgr::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x1060ddb0
{
	text.Set("Stimuli: %d", m_nNumStimuli);
}




void TAIStimulusMgr::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1060dde0
{
	ClearStimuli();
}

// FUNCTION: SHH 0x1060e5c0 ??_GTAIStimulusRecord@@UAEPAXI@Z

// FUNCTION: SHH 0x1060e600 ??_ETAIStimulusMgr@@MAEPAXI@Z


// FUNCTION: SHH 0x1060e640 ?OnHeapSwitch@?$TSimplePool@UTAIStimulusRecord@@@@UAEXXZ
template void TSimplePool<TAIStimulusRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x1060e670 ?OnHeapReset@?$TSimplePool@UTAIStimulusRecord@@@@UAEXXZ
template void TSimplePool<TAIStimulusRecord>::OnHeapReset();
// FUNCTION: SHH 0x1060e6c0 ??0?$TSimplePool@UTAIStimulusRecord@@@@QAE@XZ
template TSimplePool<TAIStimulusRecord>::TSimplePool();
// FUNCTION: SHH 0x1060e780 ??1?$TSimplePool@UTAIStimulusRecord@@@@UAE@XZ
template TSimplePool<TAIStimulusRecord>::~TSimplePool();
// FUNCTION: SHH 0x1060e800 ?Alloc@?$TSimplePool@UTAIStimulusRecord@@@@QAEPAUTAIStimulusRecord@@XZ
template TAIStimulusRecord* TSimplePool<TAIStimulusRecord>::Alloc();
// FUNCTION: SHH 0x1060e8d0 ?Free@?$TSimplePool@UTAIStimulusRecord@@@@QAEXPAUTAIStimulusRecord@@@Z
template void TSimplePool<TAIStimulusRecord>::Free(TAIStimulusRecord*);
// FUNCTION: SHH 0x1060e9c0 ?Reset@?$TSimplePool@UTAIStimulusRecord@@@@QAEXXZ
template void TSimplePool<TAIStimulusRecord>::Reset();
// FUNCTION: SHH 0x1060eb20 ??_G?$TSimplePool@UTAIStimulusRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1060ebc0 ?GetMemory@?$TSimplePool@UTAIStimulusRecord@@@@AAEPAUSimplePoolNode@1@XZ
template TSimplePool<TAIStimulusRecord>::SimplePoolNode* TSimplePool<TAIStimulusRecord>::GetMemory();








