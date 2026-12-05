#ifndef RNDDRIVER_DX9_HPP
#define RNDDRIVER_DX9_HPP

#include "RndDriver_DX9.h"
#include <d3d9.h>

extern IDirect3D9* gpD3D;
extern IDirect3DDevice9* gpD3DDevice;



































































































































// The Direct3D sampler of each vertex texture stage.
static unsigned int s_vertexTextureSamplers[4] = { D3DVERTEXTEXTURESAMPLER0, D3DVERTEXTEXTURESAMPLER1, D3DVERTEXTEXTURESAMPLER2, D3DVERTEXTEXTURESAMPLER3 };

inline void TRndDriver::DisableTexture(unsigned int stage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16 };
	unsigned int samplerIndex = stage;
	if (stage & VERTEX_TEXTURE_STAGE)
	{
		samplerIndex = stage & ~VERTEX_TEXTURE_STAGE;
		samplerIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	TRndPlatformDriver::m_samplers[samplerIndex].m_pTexture = 0;

	unsigned int d3dSampler = stage;
	if (stage & VERTEX_TEXTURE_STAGE)
		d3dSampler = s_vertexTextureSamplers[stage & ~VERTEX_TEXTURE_STAGE];
	gpD3DDevice->SetTexture(d3dSampler, 0);
}

inline void TRndDriver::SetVertexTexture(unsigned int stage, TRndTexture* pTexture)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	SetTexture(stage | VERTEX_TEXTURE_STAGE, pTexture);
}
inline void TRndDriver::SetVertexShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize) // STUB: SHH 0x110765c0 // Execute needs Standard TSList before it can instantiate this inline helper.
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetVertexShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

inline void TRndDriver::SetPixelShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize)
{
	const int registerOffset = offset * elementSize;
	const int registerCount = count * elementSize;
	gpD3DDevice->SetPixelShaderConstantF(registerID + registerOffset, pConstantData, registerCount);
}

inline void TRndDriver::EndScene() // FUNCTION: SHH 0x11145bc0
{
	if (--TRndPlatformDriver::m_sceneDepth == 0)
	{
		gpD3DDevice->SetIndices(0);
		for (unsigned int i = 0; i < 8; ++i)
			gpD3DDevice->SetStreamSource(i, 0, 0, 0);
		TRndPlatformDriver::m_pVtxDecl = 0;
		TRndPlatformDriver::m_pVShader = 0;
		gpD3DDevice->SetVertexShader(0);
		TRndPlatformDriver::m_pPShader = 0;
		gpD3DDevice->SetPixelShader(0);
		gpD3DDevice->SetVertexDeclaration(0);
		m_bRenderingScene = false;
		gpD3DDevice->EndScene();
	}

	enum { FRAMEBUFFER_ANTIALIASING = 0x20, VERTEX_TEXTURE_STAGE = 0x80000000 };
	TRndPlatformDriver::m_frameBufferFlags &= ~FRAMEBUFFER_ANTIALIASING;
	TRndPlatformDriver::m_bAllowAntiAliasing = false;
	for (int j = 0; j < 16; ++j)
		DisableTexture(j);
	for (int k = 0; k < 4; ++k)
		DisableTexture(k | VERTEX_TEXTURE_STAGE);
}

#endif
