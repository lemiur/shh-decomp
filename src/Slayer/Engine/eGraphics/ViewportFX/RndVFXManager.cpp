#include "RenderAPI.h"
#include "RndVFXManager.h"
#include "System/RndDisplayManager.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdMem_Track.h"

static TCriticalSection s_vfxListCriticalSection;


TRndVFX* TRndVFX::s_pFXList;
TRndVFX** TRndVFX::s_ppFXList = &s_pFXList;
bool TRndVFX::s_bRefreshAll = true;
float TRndVFX::s_currentDepthCoeffs[4];
TRndVFXLink* TRndVFXLink::s_pFXList = 0;
TRndVFXLink* TRndVFXLink::s_pNextFX = 0;













// Appends the effect to the global list of effects.
void TRndVFX::Register() // FUNCTION: SHH 0x111603f0
{
	TCriticalSectionLocker lock(s_vfxListCriticalSection);

	*s_ppFXList = this;
	m_ppThis = s_ppFXList;
	s_ppFXList = &m_pNext;

}

// Takes the effect out of the global list; does nothing if it is not in the list.
void TRndVFX::UnRegister() // FUNCTION: SHH 0x11160440
{
	TCriticalSectionLocker lock(s_vfxListCriticalSection);

	if (m_ppThis)
	{
		*m_ppThis = m_pNext;
		if (m_pNext)
		{
			m_pNext->m_ppThis = m_ppThis;
		}
		if (s_ppFXList == &m_pNext)
		{
			s_ppFXList = m_ppThis;
		}
		m_ppThis = NULL;
	}


}

// Adds the effect to the global list. It starts disabled.
TRndVFX::TRndVFX() // FUNCTION: SHH 0x111604c0
{
	Register();

	m_pNext = NULL;
	m_bRenderedThisFrame = false;
	m_bIsEnabled = false;
}

// Takes the effect out of the global list.
TRndVFX::~TRndVFX() // FUNCTION: SHH 0x11160500
{
	UnRegister();
}

// Creates the pool of effect links and the resources that all effects share.
void TRndVFX::Init() // FUNCTION: SHH 0x11160520
{
	TRndVFXLink::Init();

	InitCommon();
}

// Releases every effect in the global list and the shared resources, then empties the list.
void TRndVFX::ShutDown() // FUNCTION: SHH 0x11160530
{
	TRndVFX* pFX = s_pFXList;

	while (pFX)
	{


		TRndVFX* pNext = pFX->m_pNext;
		pFX->Release();





		pFX = pNext;
	}

	ReleaseCommon();


	s_pFXList = NULL;
	s_ppFXList = &s_pFXList;
	TRndVFXLink::ShutDown();
}

// Updates the enabled effects for a new frame; does nothing if the full-screen effects are switched off.
void TRndVFX::PrepareAllForRendering() // FUNCTION: SHH 0x11160590
{
	if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOFULLSCREENFX))
	{
		TRndVFX* pFX = s_pFXList;

		while (pFX)
		{
			pFX->m_bRenderedThisFrame = false;



			if (pFX->m_bIsEnabled)
			{
				pFX->PreRenderUpdateState();
			}
			pFX = pFX->m_pNext;
		}
		if (TRndDeviceManager::RenderTargetsWereReset()) s_bRefreshAll = true; else s_bRefreshAll = false;
	}

}


// Creates the pool of 32 effect links. The links cannot be used before this call.
void TRndVFXLink::Init() // FUNCTION: SHH 0x11160600
{
	ASSERT(s_pFXList==NULL);

	enum { MAX_FX_LINKS = 32 };
	TRndVFXLink* pLinks = new TRndVFXLink[MAX_FX_LINKS];
	for (int i = 0; i < MAX_FX_LINKS - 1; ++i)
	{
		pLinks[i].m_pNextFree = &pLinks[i + 1];
	}

	s_pFXList = pLinks;
	s_pNextFX = s_pFXList;
}

// Frees the whole pool, including links that are still in use.
void TRndVFXLink::ShutDown() // FUNCTION: SHH 0x11160700
{
	if (s_pFXList)
	{
		delete[] s_pFXList;
		s_pFXList = NULL;
		s_pNextFX = s_pFXList;
	}

}

// Takes a link from the pool and points it at pFX; the pool must not be empty.
TRndVFXLink* TRndVFXLink::Alloc(TRndVFX* pFX) // FUNCTION: SHH 0x11160740
{
	TCriticalSectionLocker lock(s_vfxListCriticalSection);

	ASSERT(s_pNextFX);




	TRndVFXLink* pLink = s_pNextFX;
	pLink->m_pFX = pFX;
	pLink->m_pNext = NULL;
	s_pNextFX = pLink->m_pNextFree;
	return pLink;
}

// Clears the link and returns it to the pool.
void TRndVFXLink::Free() // FUNCTION: SHH 0x111607f0
{
	m_pFX = NULL;
	m_pNext = NULL;


	TCriticalSectionLocker lock(s_vfxListCriticalSection);


	m_pNextFree = s_pNextFX;
	s_pNextFX = this;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11160960 ??_ETRndVFX@@UAEPAXI@Z
