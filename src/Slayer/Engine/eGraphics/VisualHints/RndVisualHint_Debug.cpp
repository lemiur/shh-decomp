#include "RndVisualHint_Debug.h"
#include "../material/RndTexture.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdSimple.h"

// GLOBAL: SHH 0x11e5b1cc
TResource<TRndTexture> TRndVisualHintP_Debug::m_pWhiteTexture;
TRndVisualHintP_Debug::TRndVisualHintP_Debug() // STUB: SHH 0x1115b610 // The constructor requires the original inline base constructor and its virtual-table access layout.
{
	// The base vtable uses protected overrides in retail.
	m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
	m_type = RND_VISUALHINT_DEBUG;
	m_WireFrame = false;
	m_NoTexture = false;
	m_NoLight = false;
}

TRndVisualHintP_Debug::~TRndVisualHintP_Debug() // STUB: SHH 0x1115b680 // The destructor requires the original inline base destructor and its virtual-table access layout.
{
	// The inline base destructor would emit a vtable with the shared header's public signatures.
}

void TRndVisualHintP_Debug::Init() // FUNCTION: SHH 0x1115b6a0
{
	ShutDown();
	if (!m_pWhiteTexture.IsPtrValid())
		m_pWhiteTexture = TRndTexture::CreateFromAsset("white");



}

void TRndVisualHintP_Debug::ShutDown() // STUB: SHH 0x1115b700 // The resource-handle validity check and release still allocate different temporaries.
{
	if (m_pWhiteTexture.IsPtrValid())
	{
		if (TResourceManager::s_bUseResourceManager)
		{
			TResourceManager* pRes = IStandard->base.pIF->Res();
			pRes->Unlock(m_pWhiteTexture.GetResourceBase(), false, false);
		}
		else
		{
			m_pWhiteTexture.Free(false);
		}
		m_pWhiteTexture.m_pResBase = 0;
	}










}

TResource<TRndTexture>& TRndVisualHintP_Debug::GetDebugTexture() // FUNCTION: SHH 0x1115b780
{
	return m_pWhiteTexture;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1115b7f0 ??_ETRndVisualHintP_Debug@@UAEPAXI@Z
