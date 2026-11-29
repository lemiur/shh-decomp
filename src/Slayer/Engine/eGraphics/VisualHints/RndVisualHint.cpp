#include "RndVisualHint_Debug.h"
#include "../Geometry/RndRenderable.h"
#include "../system/RndMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include "RndVisualHint_AddLight.h"
#include "RndVisualHint_RainSplash.h"
#define RndThreadBufferIndex() 0
void TRndVisualHintManager::Init() // FUNCTION: SHH 0x11159f70
{
	for (int i = 0; i < RND_VISUALHINT_THREAD_BUFFER_COUNT; ++i)
	{
		s_pTempLink[i] = 0;
		s_bIsValid[i] = 0;
	}
}
void TRndVisualHintManager::Clean() // STUB: SHH 0x11159fb0 // Queue cleanup reserves a different stack slot for the expanded helper.
{
	int threadIndex = RndThreadBufferIndex();
	TRndVisualHintManagerLink* pLink = s_pTempLink[RndThreadBufferIndex()];
	while (pLink)
	{
		pLink->m_pQueue->Clean();
		pLink = pLink->m_pNext;

	}


	s_pTempLink[RndThreadBufferIndex()] = 0;
}
TRndVisualHintManagerLink* TRndVisualHintManager::s_pTempLink[2];
unsigned int TRndVisualHintManager::s_bIsValid[2];
void TRndVisualHintManager::BeginFrame() // FUNCTION: SHH 0x11159ff0
{
	++s_bIsValid[RndThreadBufferIndex()];
}


void TRndVisualHintManager::EndFrame() // FUNCTION: SHH 0x1115a010
{
	ASSERTMSG(s_bIsValid[RndThreadBufferIndex()] > 0, "EndFrame() called without BeginFrame()!!");

	--s_bIsValid[RndThreadBufferIndex()];
}


TRndVisualHint* TRndVisualHintManager::GetFirstHintOfType(eRndVisualHintType visualHintType, eRndVisualHintLife hintLife) // FUNCTION: SHH 0x1115a0c0
{
	TRndVisualHint* pHint = GetQueue(hintLife).GetHead();

	while (pHint)
	{
		if (pHint->GetType() == visualHintType)
		{
			break;
		}
		pHint = pHint->m_pNext;
	}
	return pHint;
}


void TRndVisualHintManager::Add(TRndVisualHint* pHint) // STUB: SHH 0x1115a110 // Hint insertion reserves a different frame for the expanded queue operation.
{
	eRndVisualHintLife lifeSpan = pHint->GetLifespan();
	TRndVisualHintQueue& hintQueue = GetQueue(lifeSpan);
	TRndVisualHintManagerLink* pLink = s_pTempLink[m_threadIndex];


	if (lifeSpan == RND_VISUALHINTLIFE_TEMPORARY && hintQueue.GetHead() == hintQueue.m_pParent)
	{


		TRndVisualHintManagerLink* pNewLink = static_cast<TRndVisualHintManagerLink*>(TRndStackPool::Alloc(sizeof(TRndVisualHintManagerLink), RND_MEM_ALIGN_16));


		pNewLink->m_pNext = pLink;
		pNewLink->m_pQueue = &hintQueue;
		s_pTempLink[m_threadIndex] = pNewLink;
	}

	hintQueue.Add(pHint);
}


void TRndVisualHintManager::CopyTemporaryHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent) // FUNCTION: SHH 0x1115a1a0
{
	TRndVisualHint* pNext = pSrcHint->m_pNext;

	if (pNext != pParent)
	{
		CopyTemporaryHints(pNext, pParent);
	}
	Add(pSrcHint);
}


void TRndVisualHintManager::CopyPersistentHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent) // STUB: SHH 0x1115a1e0 // Persistent copies handle weather data. Light and light-batch payload copies are still missing.
{
	TRndVisualHint* pNext = pSrcHint->m_pNext;
	if (pNext != pParent)
	{
		CopyPersistentHints(pNext, pParent);
	}

	if (pSrcHint->GetType() == RND_VISUALHINT_WEATHER_DATA)
	{
		TRndVisualHintP_WeatherData* pWeather = static_cast<TRndVisualHintP_WeatherData*>(pSrcHint);
		TRndVisualHintT_WeatherData* pCopy = new TRndVisualHintT_WeatherData(pWeather->GetGridCenter(), pWeather->GetOffset());
		pCopy->SetBlockableFlags(pWeather->GetBlockableFlags());
		Add(pCopy);
	}

































}


void TRndVisualHintManager::SynchronizeForMultiThreading(TRndVisualHintManager& original) // FUNCTION: SHH 0x1115a510
{








































}



void TRndVisualHintQueue::Remove(eRndVisualHintType hintType) // FUNCTION: SHH 0x1115a520
{
	TRndVisualHint* pPrev = this;
	TRndVisualHint* pHint = m_pNext;
	while (pHint && pHint != m_pParent)
	{
		TRndVisualHint* pNext = pHint->m_pNext;
		if (pHint->GetType() == hintType || hintType == RND_VISUALHINT_NUMTYPES)
		{
			pPrev->m_pNext = pNext;
			delete pHint;
		}
		else
		{
			pPrev = pHint;
		}
		pHint = pNext;
	}




}



void TRndVisualHintQueue::Remove(TRndVisualHint* pDeadHint) // FUNCTION: SHH 0x1115a5c0
{
	TRndVisualHint* pPrev = this;
	TRndVisualHint* pHint = m_pNext;
	while (pHint && pHint != m_pParent)
	{
		TRndVisualHint* pNext = pHint->m_pNext;
		if (pHint == pDeadHint)
		{
			pPrev->m_pNext = pNext;
			delete pHint;
		}
		else
		{
			pPrev = pHint;
		}
		pHint = pNext;
	}




}



void TRndVisualHintManager::OnMapUnload() // STUB: SHH 0x1115a650 // Map cleanup still traverses and unlinks queued hints differently.
{
	TRndVisualHintQueue& queue = GetQueue(RND_VISUALHINTLIFE_PERSISTENT);
	TRndVisualHint* pHint = queue.GetHead();
	TRndVisualHint* pPrev = &queue;
	while (pHint && pHint != queue.m_pParent)
	{
		TRndVisualHint* pNext = pHint->m_pNext;
		if (pHint->GetLifespan() == RND_VISUALHINTLIFE_PERSISTENT && pHint->GetType() != RND_VISUALHINT_NONE && !Mem_DataIsInGlobalHeap(pHint))
		{
			pPrev->m_pNext = pNext;
			delete pHint;
		}
		else
		{
			pPrev = pHint;
		}
		pHint = pNext;
	}











}



void TRndRenderable::VisualHint_SetDebugWireFrame(bool w) // FUNCTION: SHH 0x1115a710
{
	TRndVisualHintManager& hintManager = m_visualHints[RndThreadBufferIndex()];
	TRndVisualHintP_Debug* pHint = static_cast<TRndVisualHintP_Debug*>(hintManager.GetFirstHintOfType(RND_VISUALHINT_DEBUG, RND_VISUALHINTLIFE_TEMPORARY));
	if (!pHint)
	{
		pHint = new TRndVisualHintT_Debug;
		hintManager.Add(pHint);
	}
	pHint->SetWireFrame(w);

}



void TRndRenderable::VisualHint_SetDebugNoTexture(bool t) // FUNCTION: SHH 0x1115a7d0
{
	TRndVisualHintManager& hintManager = m_visualHints[RndThreadBufferIndex()];
	TRndVisualHintP_Debug* pHint = static_cast<TRndVisualHintP_Debug*>(hintManager.GetFirstHintOfType(RND_VISUALHINT_DEBUG, RND_VISUALHINTLIFE_TEMPORARY));
	if (!pHint)
	{
		pHint = new TRndVisualHintT_Debug;
		hintManager.Add(pHint);
	}
	pHint->SetNoTexture(t);

}



void TRndRenderable::VisualHint_SetDebugNoLight(bool l) // FUNCTION: SHH 0x1115a890
{
	TRndVisualHintManager& hintManager = m_visualHints[RndThreadBufferIndex()];
	TRndVisualHintP_Debug* pHint = static_cast<TRndVisualHintP_Debug*>(hintManager.GetFirstHintOfType(RND_VISUALHINT_DEBUG, RND_VISUALHINTLIFE_TEMPORARY));
	if (!pHint)
	{
		pHint = new TRndVisualHintT_Debug;
		hintManager.Add(pHint);
	}
	pHint->SetNoLight(l);

}



void TRndRenderable::VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants) // STUB: SHH 0x1115a950 // Light attachment still needs projector constants and persistent hint allocation.
{










































































































}


// Compiler-generated in this object:
// STUB: SHH 0x1115b2b0 ??_GTRndVisualHintT_AddLight@@UAEPAXI@Z // The add-light destruction path is incomplete and the unit does not emit this symbol.
// FUNCTION: SHH 0x1115b370 ??_GTRndVisualHintT_Debug@@UAEPAXI@Z
// STUB: SHH 0x1115b4a0 ??_GTRndVisualHintP_WeatherData@@UAEPAXI@Z // The delete thunk differs by one byte in the expanded visual-hint destructor.
// STUB: SHH 0x1115b5a0 ??_ETRndVisualHintT_WeatherData@@UAEPAXI@Z // The delete thunk differs by one byte in the expanded visual-hint destructor.
// STUB: SHH 0x1115b5e0 ??_ETRndVisualHintT_LightBatch@@UAEPAXI@Z // The transient light-batch creation path does not yet emit this deleting destructor.

// The PC renderer has one visual-hint thread buffer.
void TRndVisualHintP_AddLight::SetLight(const TRndLight* pLight, TRndColor* pAmbient, TRndTexture* pRadianceTexture, float beautyStrength, float sunStrength) // FUNCTION: SHH 0x1115b1e0
{
	m_pLight = pLight;
	m_pAmbient = pAmbient;
	m_pRadianceTexture = pRadianceTexture;
	m_beautyStrength = beautyStrength;
	m_sunStrength = sunStrength;
	m_type = RND_VISUALHINT_ADDLIGHT;
}

TRndVisualHintT_WeatherData::TRndVisualHintT_WeatherData(const TVector& gridCenter, const TVector2& offset) // STUB: SHH 0x1115b3a0 // The transient weather payload constructor still expands the base and vector initializers differently.
	: TRndVisualHintP_WeatherData(gridCenter, offset)
{
	m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
}

TRndVisualHint* TRndVisualHintT_WeatherData::Duplicate()
{
	TRndVisualHintT_WeatherData* pHint = new TRndVisualHintT_WeatherData(m_gridCenter, m_offset);
	return pHint;
}

// STUB: SHH 0x1115b0c0 ?Add@TRndVisualHintQueue@@AAEXPAUTRndVisualHint@@@Z // Retail queue assertions use the original header include-path spelling, which the current compile contract does not reproduce.
// STUB: SHH 0x1115b240 ??1TRndVisualHintP_AddLight@@UAE@XZ // The add-light destruction path is incomplete and the unit does not emit this symbol.
// FUNCTION: SHH 0x1115b500 ?Duplicate@TRndVisualHintT_WeatherData@@UAEPAUTRndVisualHint@@XZ
