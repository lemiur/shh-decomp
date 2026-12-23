#include "XMLHeader.h"
#include "AIDialogMgr.h"
#include <AIMgr.h>
#include <float.h>
// include: c:\slayer\pc\srccore\gcore
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"


















TAIDialogMgr::TAIDialogMgr() // FUNCTION: SHH 0x105f67e0
{
	m_iEmptySlot = 0;
	m_pAI = 0;
}
TAIDialogMgr::~TAIDialogMgr() // FUNCTION: SHH 0x105f6840
{

}

bool TAIDialogMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x105f6850
{
	m_pAI = pAI;



	if (m_pAI)
		return true;
	return false;

}

void TAIDialogMgr::QueueDialogRequest(const char* dialogName, float fDelay) // FUNCTION: SHH 0x105f6880
{
	m_dDialogQueue[m_iEmptySlot].Set(dialogName, fDelay, TAIMgr::GetElapsedTime());
	m_iEmptySlot = FindEmptySlot();
}

bool TAIDialogMgr::Update() // FUNCTION: SHH 0x105f6910
{


	float fElapsed = TAIMgr::GetElapsedTime(); // R36: This build retains the clock read and queue walk.

	for (unsigned int i = 0; i < sizeof(m_dDialogQueue) / sizeof(m_dDialogQueue[0]); ++i)
	{
		TDialogRequest* pRequest = &m_dDialogQueue[i]; // R36: Playback is disabled in this build.
	}























	return true;
}

































unsigned int TAIDialogMgr::FindEmptySlot() // FUNCTION: SHH 0x105f6950
{
	unsigned int iOldest = -1;
	float fOldestTime = FLT_MAX;

	for (unsigned int i = 0; i < sizeof(m_dDialogQueue) / sizeof(m_dDialogQueue[0]); ++i)
	{
		TDialogRequest* pRequest = &m_dDialogQueue[i];
		if (!pRequest->m_bActive)
			return i;

		if (pRequest->m_fQueuedAt < fOldestTime)
		{
			fOldestTime = pRequest->m_fQueuedAt;
			iOldest = i;
		}
	}

	if (iOldest >= 0) // R36: The original compares the unsigned slot index against zero.
	{
		m_dDialogQueue[iOldest].UnSet();
		return iOldest;
	}

	return -1;








}
