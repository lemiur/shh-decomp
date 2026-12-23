#include "RenderAPI.h"
#include "RndDriver_DX9.hpp"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndTexture.h"
// path: Slayer\Engine\eGraphics\platform_specific\Dx9\RndDX9.cpp
D3DPRESENT_PARAMETERS gD3DPresentParams;
D3DVIEWPORT9 TRndPlatformDriver::m_currentViewport;
RECT TRndPlatformDriver::m_currentScissor;
IDirect3D9* gpD3D = 0;
IDirect3DDevice9* gpD3DDevice = 0; IDirect3DDevice9* gpD3DPCBDevice = 0;
IDirect3DVertexDeclaration9* TRndPlatformDriver::m_pVtxDecl = 0;
TRndVShader* TRndPlatformDriver::m_pVShader = 0;


























































#include "../../../../Standard/StdAssert.h"
void TRndDriver::ResetPlatform() // FUNCTION: SHH 0x11160b40
{
	TRndPlatformDriver::m_pVtxDecl = 0;
	TRndPlatformDriver::m_pVShader = 0;
	TRndPlatformDriver::m_pPShader = 0;
	TRndPlatformDriver::m_depthEnableMask = unsigned(-1);
	TRndPlatformDriver::m_colourEnableMask = unsigned(-1);
	TRndPlatformDriver::m_frameBuffer.Clear();
	TRndPlatformDriver::m_frameBufferFlags = 0;
	TRndPlatformDriver::m_frameBufferWriteable = 0;
	TRndPlatformDriver::m_pDriverStack[0] = gpD3DDevice;
	TRndPlatformDriver::m_curDriver = 0;
	TRndPlatformDriver::m_sceneDepth = 0;
	TRndPlatformDriver::m_queryIndex = 0;
	TRndPlatformDriver::m_clipPlaneFlags = 0;
	EnqueueGammaRampChange(TRndGammaRamp(1.0f));

}
void TRndDriver::InitPlatform() // FUNCTION: SHH 0x11160c70
{
	ResetPlatform();
}
void TRndPlatformDriver::CheckRenderTargetsAgainstTextures() // FUNCTION: SHH 0x11160c80
{
	for (unsigned int i = 0; i < RND_MAX_TEXTURE_SAMPLERS; ++i)
	{
		for (unsigned int j = 0; j < RND_MAX_FRAMEBUFFER_TARGETS; ++j)
		{
			if (m_samplers[i].m_pTexture && m_frameBuffer.m_buffer[j].m_pTexture)
			{
				IDirect3DBaseTexture9* pColSurface0 = m_samplers[i].m_pTexture->m_platformSpecific.m_ActivepDX9Handle;
				IDirect3DBaseTexture9* pColSurface1 = m_frameBuffer.m_buffer[j].m_pTexture->m_platformSpecific.m_ActivepDX9Handle;
				if (pColSurface0 && pColSurface1)
					ASSERT(pColSurface0 != pColSurface1);
			}
		}
	}
}

TRndSampler TRndPlatformDriver::m_samplers[20];
TRndXBoxCopyStates TRndPlatformDriver::m_copyStates;

TRndPShader* TRndPlatformDriver::m_pPShader = 0;
unsigned int TRndPlatformDriver::m_frameBufferFlags = 0;
unsigned int TRndPlatformDriver::m_frameBufferWriteable = 0;
unsigned int TRndPlatformDriver::m_depthEnableMask = unsigned(-1);
unsigned int TRndPlatformDriver::m_colourEnableMask = unsigned(-1);
TRndFrameBuffer TRndPlatformDriver::m_frameBuffer;
unsigned int TRndPlatformDriver::m_curDriver = 0;
unsigned int TRndPlatformDriver::m_sceneDepth = 0;
IDirect3DDevice9* TRndPlatformDriver::m_pDriverStack[4];
unsigned int TRndPlatformDriver::m_queryIndex = 0;
bool TRndPlatformDriver::m_bAllowAntiAliasing = false;
bool TRndPlatformDriver::m_invertCulling = false;
bool TRndPlatformDriver::m_gammaRampChanged = false;
TRndGammaRamp TRndPlatformDriver::m_lastGammaRamp(1.0f);
unsigned int TRndPlatformDriver::m_clipPlaneFlags = 0;
