#ifndef RNDPROFILE_DX9_HPP
#define RNDPROFILE_DX9_HPP

struct TRndProfile
{
private:
	static TRndProfile* s_pNodes;
	static TRndProfile* s_pCurrent;
	static TRndProfile* s_pGPUNodes;
	static unsigned int s_bIsGPU;
	unsigned __int64 m_accumulatedTicks;
	unsigned __int64 m_ticks;
	TRndProfile* m_pParent;
	unsigned short m_hits;
	unsigned char m_bIsGPU;
	unsigned char m_bHasChildren;
	TRndProfile* m_pNext;
	const char* m_name;
	float GetTimeMS();
	void QueryTicks();
public:
	void BeginSample();
	void EndSample();
	void Reset();
	static void OutputStats();
	void ActivateNode();
	static void DeactivateNode();
	TRndProfile(const char*, bool);
	static void BeginGPUSample(const char* name);
	static void EndGPUSample();
	static void BeginGPUSampleCallback(unsigned int context);
	static void EndGPUSampleCallback(unsigned int context);
	static void SubtractChildTime(TRndProfile* pChild);
};

#include "../../system/RndDisplayManager.h"
#include "../../system/RndMemory.h"
#include "RndDriver_DX9.hpp"

inline void TRndProfile::BeginGPUSample(const char* name)
{
	if (TRndDisplayManager::DebugRenderModeEnabled((TRndDebugMode)0x80000))
	{
		TRndProfile* pNode = static_cast<TRndProfile*>(TRndStackPool::Alloc(sizeof(TRndProfile), RND_MEM_ALIGN_16));
		pNode->m_name = name;
		pNode->m_bIsGPU = 1;
		pNode->m_accumulatedTicks = 0;
		pNode->m_bHasChildren = 0;
		pNode->m_hits = 1;
		pNode->m_pNext = s_pGPUNodes;
		pNode->m_pParent = s_pCurrent;
		s_pGPUNodes = pNode;
		s_pCurrent = pNode;
		D3DPERF_BeginEvent(D3DCOLOR(0xFFFFFFFF), (LPCWSTR)name);
		++s_bIsGPU;
		if (s_bIsGPU == 1)
		{
			IDirect3DQuery9* pQuery;
			gpD3DDevice->CreateQuery(D3DQUERYTYPE_EVENT, &pQuery);
			pQuery->Issue(D3DISSUE_END);
			while (pQuery->GetData(0, 0, D3DGETDATA_FLUSH) == S_FALSE) {}
			QueryPerformanceCounter((LARGE_INTEGER*)&pNode->m_ticks);
		}
	}
}

inline void TRndProfile::EndSample()
{
	unsigned __int64 ticks;
	QueryPerformanceCounter((LARGE_INTEGER*)&ticks);
	m_accumulatedTicks = ticks - m_ticks;
}

inline void TRndProfile::EndGPUSample()
{
	if (TRndDisplayManager::DebugRenderModeEnabled((TRndDebugMode)0x80000))
	{
		D3DPERF_EndEvent();
		if (--s_bIsGPU == 0)
		{
			IDirect3DQuery9* pQuery;
			gpD3DDevice->CreateQuery(D3DQUERYTYPE_EVENT, &pQuery);
			pQuery->Issue(D3DISSUE_END);
			while (pQuery->GetData(0, 0, D3DGETDATA_FLUSH) == S_FALSE) {}
			s_pCurrent->EndSample();
		}
		s_pCurrent = s_pCurrent->m_pParent;
	}
}

#endif
