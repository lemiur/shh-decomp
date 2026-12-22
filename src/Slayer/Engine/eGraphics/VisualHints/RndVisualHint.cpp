// include: c:\slayer\pc\slayer\engine\egraphics
#include "RndVisualHint_Debug.h"
#include "../Geometry/RndRenderable.h"
#include "RndVisualHint_Texture.h"
#include "Scene/rndLight.h"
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
void TRndVisualHintManager::Clean() // FUNCTION: SHH 0x11159fb0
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


void TRndVisualHintManager::Add(TRndVisualHint* pHint) // FUNCTION: SHH 0x1115a110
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


void TRndVisualHintManager::CopyPersistentHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent) // FUNCTION: SHH 0x1115a1e0
{
	TRndVisualHint* pNext = pSrcHint->m_pNext;

	if (pNext != pParent)
		CopyPersistentHints(pNext, pParent);

	switch (pSrcHint->GetType())
	{
	case RND_VISUALHINT_ADDLIGHT:
	{
		TRndVisualHintP_AddLight* pSrcLightHint = static_cast<TRndVisualHintP_AddLight*>(pSrcHint);
		TRndLight* pLight = const_cast<TRndLight*>(pSrcLightHint->GetLight());
		TRndLight* pLightClone = pLight->CloneAndSynchronize();
		Add(new TRndVisualHintT_AddLight(pLightClone, pSrcLightHint->GetRadianceTexture(), pSrcLightHint->GetBeautyStrength(), pSrcLightHint->GetAmbient(), 1.0f));
		break;
	}
	case RND_VISUALHINT_TEXTURE:
	{
		TRndVisualHintP_Texture* pHint = static_cast<TRndVisualHintP_Texture*>(pSrcHint);
		Add(new TRndVisualHintT_Texture(pHint->m_pTexture, 0, false));
		break;
	}
	case RND_VISUALHINT_DEBUG:
	{
		TRndVisualHintP_Debug* pDebugHint = static_cast<TRndVisualHintP_Debug*>(pSrcHint);
		TRndVisualHintT_Debug* pNewDebugHint = new TRndVisualHintT_Debug;
		pNewDebugHint->SetWireFrame(pDebugHint->IsWireFrame());
		pNewDebugHint->SetNoTexture(pDebugHint->IsNoTexture());
		pNewDebugHint->SetNoLight(pDebugHint->IsNoLight());
		Add(pNewDebugHint);
		break;
	}
	case RND_VISUALHINT_WEATHER_DATA:
	{
		TRndVisualHintP_WeatherData* pWeatherHint = static_cast<TRndVisualHintP_WeatherData*>(pSrcHint);
		TRndVisualHintT_WeatherData* pNewWeatherHint = new TRndVisualHintT_WeatherData(pWeatherHint->GetGridCenter(), pWeatherHint->GetOffset());
		pNewWeatherHint->SetBlockableFlags(pWeatherHint->GetBlockableFlags());
		Add(pNewWeatherHint);
		break;
	}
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



void TRndVisualHintManager::OnMapUnload() // FUNCTION: SHH 0x1115a650
{
	TRndVisualHintQueue& queue = m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT];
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



void TRndRenderable::VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants) // FUNCTION: SHH 0x1115a950
{	TRndVisualHintManager& hintManager = m_visualHints[RndThreadBufferIndex()];
	TRndVisualHint* pHint = hintManager.GetTemporaryHintHead();
	while (pHint)
	{
		if (pHint->GetType() == RND_VISUALHINT_LIGHTBATCH)
			break;
		pHint = pHint->m_pNext;
	}

	TRndLightBatch* pBatch;
	if (pHint)
	{
		TRndVisualHintT_LightBatch* pBatchHint = static_cast<TRndVisualHintT_LightBatch*>(pHint);
		pBatch = pBatchHint->m_pBatchData;
	}
	else
	{
		pBatch = static_cast<TRndLightBatch*>(TRndStackPool::Alloc(sizeof(TRndLightBatch), RND_MEM_ALIGN_8));
		TRndVisualHintT_LightBatch* pNewHint = new TRndVisualHintT_LightBatch(pBatch);
		pBatch->ClearBatch();
		hintManager.Add(pNewHint);
	}

	switch (pLight->m_technique)
	{
	case RND_LIGHT_TECHNIQUE_PROJECTOR:
	{



		ASSERTMSG(pProjectorConstants, "Cannot assign a projector light with no constants!");
		const unsigned char numProjectors = pBatch->m_numProjectors;
		if (numProjectors < 5)
		{
			const unsigned short projectorKey = static_cast<unsigned short>(pProjectorConstants->m_key);
			TRndProjectorLightShaderConstants** ppProjectorLights = pBatch->m_pProjectorLights;
			unsigned int index;
			for (index = 0; index < numProjectors; ++index)
			{
				if (projectorKey < ppProjectorLights[index]->m_key)
				{
					for (unsigned int i = numProjectors; i > index; --i)
						ppProjectorLights[i] = ppProjectorLights[i - 1];
					break;
				}
			}
			ppProjectorLights[index] = pProjectorConstants;
			++pBatch->m_numProjectors;
		}
		++pBatch->m_numProjectorsUncapped;
		break;
	}
	case RND_LIGHT_TECHNIQUE_PERPIXEL:
	{
		const unsigned char numPerPixels = pBatch->m_numPerPixels;
		if (numPerPixels < 5)
		{
			TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(const_cast<TRndLight*>(pLight));
			TRndPixelLight** ppPixelLights = pBatch->m_pPerPixelLights;
			const unsigned short pixelKey = static_cast<unsigned short>(pPixelLight->GetShaderLightKey());
			unsigned int perPixelIndex;
			for (perPixelIndex = 0; perPixelIndex < numPerPixels; ++perPixelIndex)
			{
				if (pixelKey < ppPixelLights[perPixelIndex]->GetShaderLightKey())
				{
					for (unsigned int i = numPerPixels; i > perPixelIndex; --i)
						ppPixelLights[i] = ppPixelLights[i - 1];
					break;
				}
			}
			ppPixelLights[perPixelIndex] = pPixelLight;
			++pBatch->m_numPerPixels;
		}
		++pBatch->m_numPerPixelsUncapped;
		break;
	}
	}






























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1115b2b0 ??_GTRndVisualHintT_AddLight@@UAEPAXI@Z
// FUNCTION: SHH 0x1115b370 ??_GTRndVisualHintT_Debug@@UAEPAXI@Z
// FUNCTION: SHH 0x1115b4a0 ??_GTRndVisualHintP_WeatherData@@UAEPAXI@Z
// FUNCTION: SHH 0x1115b5a0 ??_ETRndVisualHintT_WeatherData@@UAEPAXI@Z
// FUNCTION: SHH 0x1115b5e0 ??_ETRndVisualHintT_LightBatch@@UAEPAXI@Z

// The PC renderer has one visual-hint thread buffer.
inline void TRndVisualHintP_AddLight::SetLight(const TRndLight* pLight, TRndColor* pAmbient, TRndTexture* pRadianceTexture, float beautyStrength, float sunStrength) // FUNCTION: SHH 0x1115b1e0
{
	m_pLight = pLight;
	m_pAmbient = pAmbient;
	m_pRadianceTexture = pRadianceTexture;
	m_beautyStrength = beautyStrength;
	m_sunStrength = sunStrength;
	m_type = RND_VISUALHINT_ADDLIGHT;
}

inline TRndVisualHintT_WeatherData::TRndVisualHintT_WeatherData(const TVector& gridCenter, const TVector2& offset) // FUNCTION: SHH 0x1115b3a0
	: TRndVisualHintP_WeatherData(gridCenter, offset)
{
	m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
}

inline TRndVisualHint* TRndVisualHintT_WeatherData::Duplicate()
{
	TRndVisualHintT_WeatherData* pHint = new TRndVisualHintT_WeatherData(m_gridCenter, m_offset);
	return pHint;
}



// FUNCTION: SHH 0x1115b500 ?Duplicate@TRndVisualHintT_WeatherData@@UAEPAUTRndVisualHint@@XZ
