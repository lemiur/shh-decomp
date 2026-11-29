#include "RndDriver_DX9.hpp"
#include "../../system/rndDeviceManager.h"
#include "../../material/RndTexture.h"



































































#include "../../../../Standard/StdAssert.h"
void TRndDriver::ResetPlatform() // STUB: SHH 0x11160b40 // Frame-buffer reset and gamma-ramp assignment still differ in their emitted code.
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
	TRndPlatformDriver::m_lastGammaRamp = TRndGammaRamp(1.0f);
	TRndPlatformDriver::m_gammaRampChanged = true;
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
				IDirect3DSurface9* pColSurface0 = m_samplers[i].m_pTexture->m_platformSpecific.m_pDX9ColorSurfaceHandle;
				IDirect3DSurface9* pColSurface1 = m_frameBuffer.m_buffer[j].m_pTexture->m_platformSpecific.m_pDX9ColorSurfaceHandle;
				if (pColSurface0 && pColSurface1)
					ASSERT(pColSurface0 != pColSurface1);
			}
		}
	}
}

TRndSampler TRndPlatformDriver::m_samplers[20];
TRndXBoxCopyStates TRndPlatformDriver::m_copyStates;

IDirect3DVertexDeclaration9* TRndPlatformDriver::m_pVtxDecl;
TRndVShader* TRndPlatformDriver::m_pVShader;
TRndPShader* TRndPlatformDriver::m_pPShader;
unsigned int TRndPlatformDriver::m_depthEnableMask = unsigned(-1);
unsigned int TRndPlatformDriver::m_colourEnableMask = unsigned(-1);
TRndFrameBuffer TRndPlatformDriver::m_frameBuffer;
unsigned int TRndPlatformDriver::m_frameBufferFlags;
unsigned int TRndPlatformDriver::m_frameBufferWriteable;
IDirect3DDevice9* TRndPlatformDriver::m_pDriverStack[4];
unsigned int TRndPlatformDriver::m_curDriver;
unsigned int TRndPlatformDriver::m_sceneDepth;
unsigned int TRndPlatformDriver::m_queryIndex;
unsigned int TRndPlatformDriver::m_clipPlaneFlags;
TRndGammaRamp TRndPlatformDriver::m_lastGammaRamp;
bool TRndPlatformDriver::m_gammaRampChanged;
