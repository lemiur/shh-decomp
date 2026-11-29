#include "RndVFXManager.h"
#include "../system/RndDisplayManager.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdMem_Track.h"


static TCriticalSection s_vfxListCriticalSection;


TRndVFX* TRndVFX::s_pFXList;
TRndVFX** TRndVFX::s_ppFXList = &s_pFXList;
bool TRndVFX::s_bRefreshAll = true;
float TRndVFX::s_currentDepthCoeffs[4];
TRndVFXLink* TRndVFXLink::s_pFXList;
TRndVFXLink* TRndVFXLink::s_pNextFX;














void TRndVFX::Register() // STUB: SHH 0x111603f0 // The PC map declares this method public and the shared header declares it protected.
{
	TCriticalSectionLocker lock(s_vfxListCriticalSection);

	*s_ppFXList = this;
	m_ppThis = s_ppFXList;
	s_ppFXList = &m_pNext;

}


void TRndVFX::UnRegister() // STUB: SHH 0x11160440 // The PC map declares this method public and the shared header declares it protected.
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


TRndVFX::TRndVFX() // STUB: SHH 0x111604c0 // The call to Register needs the public PC referent.
{
	Register();

	m_pNext = NULL;
	m_bRenderedThisFrame = false;
	m_bIsEnabled = false;
}


TRndVFX::~TRndVFX() // STUB: SHH 0x11160500 // The call to UnRegister needs the public PC referent.
{
	UnRegister();
}


void TRndVFX::Init() // FUNCTION: SHH 0x11160520
{
	TRndVFXLink::Init();

	InitCommon();
}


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


void TRndVFX::PrepareAllForRendering() // STUB: SHH 0x11160590 // The PC map and shared header disagree on this method's access.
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
		s_bRefreshAll = TRndDeviceManager::RenderTargetsWereReset() ? true : false;
	}

}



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


void TRndVFXLink::ShutDown() // FUNCTION: SHH 0x11160700
{
	if (s_pFXList)
	{
		delete[] s_pFXList;
		s_pFXList = NULL;
		s_pNextFX = s_pFXList;
	}

}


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
