#include "RenderAPI.h"
#include "RndVisualHint_Debug.h"
#include "../material/RndTexture.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdSimple.h"
// GLOBAL: SHH 0x11e5b1cc
TResource<TRndTexture> TRndVisualHintP_Debug::m_pWhiteTexture;
TRndVisualHintP_Debug::TRndVisualHintP_Debug() // FUNCTION: SHH 0x1115b610
{
	// The base vtable uses protected overrides in retail.
	m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
	m_type = RND_VISUALHINT_DEBUG;
	m_WireFrame = false;
	m_NoTexture = false;
	m_NoLight = false;
}
// Nothing to release; the white debug texture is shared by all debug hints and freed by ShutDown().
TRndVisualHintP_Debug::~TRndVisualHintP_Debug() // FUNCTION: SHH 0x1115b680
{
	// The inline base destructor would emit a vtable with the shared header's public signatures.
}
// Loads the "white" texture that replaces an object's own texture in the no-texture debug mode.
void TRndVisualHintP_Debug::Init() // FUNCTION: SHH 0x1115b6a0
{
	ShutDown();
	if (!m_pWhiteTexture.IsPtrValid())
		m_pWhiteTexture = TRndTexture::CreateFromAsset("white");



}
// Unlocks or frees the white debug texture, depending on whether the resource manager is in use.
void TRndVisualHintP_Debug::ShutDown() // FUNCTION: SHH 0x1115b700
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
	}
	m_pWhiteTexture.m_pResBase = 0;










}
// Returns the shared white debug texture; the handle is empty before Init() and after ShutDown().
TResource<TRndTexture>& TRndVisualHintP_Debug::GetDebugTexture() // FUNCTION: SHH 0x1115b780
{
	return m_pWhiteTexture;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1115b7f0 ??_ETRndVisualHintP_Debug@@UAEPAXI@Z
