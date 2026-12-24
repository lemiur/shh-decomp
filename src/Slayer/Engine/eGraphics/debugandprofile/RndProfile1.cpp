#include "RenderAPI.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "System/RndMemory.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdTimer.h"
#include <windows.h>
TRndProfile* TRndProfile::s_pNodes; TRndProfile* TRndProfile::s_pCurrent;
TRndProfile* TRndProfile::s_pGPUNodes = 0;
unsigned int TRndProfile::s_bIsGPU = 0;

















// Records the start time of the profile sample whose address is passed as the context.
void TRndProfile::BeginGPUSampleCallback(unsigned int context) // FUNCTION: SHH 0x1102ebc0
{
	QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&reinterpret_cast<TRndProfile*>(context)->m_ticks));
}


// Stores the time since BeginGPUSampleCallback() in the profile sample whose address is passed as the context.
void TRndProfile::EndGPUSampleCallback(unsigned int context) // FUNCTION: SHH 0x1102ebe0
{
	LARGE_INTEGER ticks;
	QueryPerformanceCounter(&ticks);
	reinterpret_cast<TRndProfile*>(context)->m_accumulatedTicks = ticks.QuadPart - reinterpret_cast<TRndProfile*>(context)->m_ticks;
}

// Takes a sample's time off its parent, and so on upward. Nested samples are not timed, so this takes off 0.
void TRndProfile::SubtractChildTime(TRndProfile* pChild) // FUNCTION: SHH 0x1102ec10
{
	TRndProfile* pParent = pChild->m_pParent;
	if (pParent)
	{
		SubtractChildTime(pParent);
		pParent->m_pParent = 0;
		pParent->m_accumulatedTicks -= pChild->m_accumulatedTicks;
	}


}

// Reports the frame's GPU samples to the timers, summed by name, and clears the list. Nested ones count as 0.
void TRndProfile::OutputStats() // FUNCTION: SHH 0x1102ec60 // MATCH-PENDING: R17, the empty dead conditional stands in for the X360 GPU-profiler BlockUntilIdle; without it every register is off by one, and the PC text is unknown
{
	if (false && TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_GPUPROFILER)) // X360 _d lines 55-57 block the GPU until idle here; the PC build compiles the test away
	{
	}

	TRndProfile* pNode = s_pGPUNodes;
	unsigned int numNodes = 0;
	while (pNode)
	{
		if (pNode->m_pParent)
			pNode->m_pParent->m_bHasChildren = true;
		++numNodes;
		pNode = pNode->m_pNext;
	}

	pNode = s_pGPUNodes;
	while (pNode)
	{
		if (!pNode->m_bHasChildren)
			SubtractChildTime(pNode);
		pNode = pNode->m_pNext;
	}

	TRndProfile* pTmpNodes = static_cast<TRndProfile*>(TRndStackPool::Push(numNodes * sizeof(TRndProfile), RND_MEM_ALIGN_16));
	if (pTmpNodes)
	{
		TRndProfile* pNode = s_pGPUNodes;
		unsigned int numUniqueNodes = 0;
		while (pNode)
		{
			TIDString name(pNode->m_name);
			bool foundOne = false;
			for (unsigned int i = 0; i < numUniqueNodes; ++i)
			{
				if (name == TIDString(pTmpNodes[i].m_name))
				{
					++pTmpNodes[i].m_hits;
					pTmpNodes[i].m_accumulatedTicks += pNode->m_accumulatedTicks;
					foundOne = true;
					break;
				}
			}

			if (!foundOne)
			{
				pTmpNodes[numUniqueNodes] = *pNode;
				++numUniqueNodes;
			}
			pNode = pNode->m_pNext;
		}

		for (unsigned int i = 0; i < numUniqueNodes; ++i)
		{
			ETimerGroup timeGroup = TIMERCAT_INVALID;
			if (pTmpNodes[i].m_bIsGPU)
				timeGroup = TIMERCAT_RENDERTHREAD;
			TTimerManager::SetTimerExplicit(timeGroup, pTmpNodes[i].m_name, pTmpNodes[i].m_hits, pTmpNodes[i].m_accumulatedTicks, 0);
		}

		TRndStackPool::Pop();
		TTimerManager::Update(0);
	}
	s_pGPUNodes = 0;




























































































}
