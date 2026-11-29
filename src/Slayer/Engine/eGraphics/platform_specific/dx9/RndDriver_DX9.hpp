#ifndef RNDDRIVER_DX9_HPP
#define RNDDRIVER_DX9_HPP

#include "RndDriver_DX9.h"
#include <d3d9.h>

extern IDirect3D9* gpD3D;
extern IDirect3DDevice9* gpD3DDevice;




























































































































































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

inline void TRndDriver::EndScene() // STUB: SHH 0x11145bc0 // The emitted body differs in the amount of stack space reserved by the retail frame.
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
