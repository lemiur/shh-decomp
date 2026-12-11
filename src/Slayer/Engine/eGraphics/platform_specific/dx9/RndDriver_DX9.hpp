#ifndef RNDDRIVER_DX9_HPP
#define RNDDRIVER_DX9_HPP

#include "RndDriver_DX9.h"
#include "RndShaderLib_DX9.h"
#include "RndResource_DX9.h"
#include "../../material/RndTexture.h"
#include <d3d9.h>

extern IDirect3D9* gpD3D;
extern IDirect3DDevice9* gpD3DDevice;
#include "../../system/rndDeviceManager.h"
extern D3DPRESENT_PARAMETERS gD3DPresentParams;


inline void TRndDriver::BeginScene(bool bEnableAntiAliasing)
{
	if (TRndPlatformDriver::m_sceneDepth == 0)
	{
		m_bRenderingScene = true;
		gpD3DDevice->BeginScene();
	}
	TRndPlatformDriver::m_sceneDepth++;

	enum { FRAMEBUFFER_ANTIALIASING = 0x20 };
	TRndPlatformDriver::m_frameBufferFlags |= FRAMEBUFFER_ANTIALIASING;
	TRndPlatformDriver::m_bAllowAntiAliasing = bEnableAntiAliasing;
	m_currentRenderMode = RND_MODE_NORMAL;
}

inline void TRndDriver::EnableClipPlane(unsigned int planeID, const TVector4& plane)
{
	TRndPlatformDriver::m_clipPlaneFlags |= 1 << planeID;
	gpD3DDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, TRndPlatformDriver::m_clipPlaneFlags);
	gpD3DDevice->SetClipPlane(planeID, reinterpret_cast<const float*>(&plane));
}

inline void TRndDriver::DisableClipPlane(unsigned int planeID)
{
	TRndPlatformDriver::m_clipPlaneFlags &= ~(1 << planeID);
	gpD3DDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, TRndPlatformDriver::m_clipPlaneFlags);
}

inline void TRndDriver::SetInvertCulling(bool invert)
{
	TRndPlatformDriver::m_invertCulling = invert;
}

















































































inline void TRndDriver::SetDepthTexture(unsigned int samplerStage, TRndTexture* pTexture, bool bPS3UseRawTexture) // STUB: SHH 0x1109cc80 // The sampler calls agree, but their declined inlines reserve four extra bytes.
{
	SetTexture(samplerStage, pTexture);
	if (pTexture)
	{
		SetSamplerState(samplerStage, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		SetSamplerState(samplerStage, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		SetSamplerState(samplerStage, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		SetSamplerState(samplerStage, RND_SMP_MINFILTER, D3DTEXF_POINT);
		SetSamplerState(samplerStage, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	}
}

// The Direct3D sampler of each vertex texture stage.
static unsigned int s_vertexTextureSamplers[4] = { D3DVERTEXTEXTURESAMPLER0, D3DVERTEXTEXTURESAMPLER1, D3DVERTEXTEXTURESAMPLER2, D3DVERTEXTEXTURESAMPLER3 };

// The Direct3D sampler of a texture stage: a vertex texture stage maps through the table above. The name is
// inferred; the callers keep its local below their own scope, so it was a helper, not open code.
inline unsigned int GetD3DSampler(unsigned int stage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	unsigned int d3dSampler = stage;
	if (stage & VERTEX_TEXTURE_STAGE)
		d3dSampler = s_vertexTextureSamplers[stage & ~VERTEX_TEXTURE_STAGE];
	return d3dSampler;
}

inline void TRndDriver::DisableTexture(unsigned int stage) // FUNCTION: SHH 0x110684c0
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16 };
	unsigned int cacheIndex = stage;
	if (stage & VERTEX_TEXTURE_STAGE)
	{
		cacheIndex = stage & ~VERTEX_TEXTURE_STAGE;
		cacheIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	TRndPlatformDriver::m_samplers[cacheIndex].m_pTexture = 0;

	unsigned int d3dSampler = stage;
	if (stage & VERTEX_TEXTURE_STAGE)
		d3dSampler = s_vertexTextureSamplers[stage & ~VERTEX_TEXTURE_STAGE];
	gpD3DDevice->SetTexture(d3dSampler, 0);
}

inline void TRndDriver::SetSamplerState(unsigned int samplerStage, TRndSamplerState samplerState, int stateVal) // FUNCTION: SHH 0x11068330
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16, SAMPLER_STATE_INDEX_MASK = 0xF, SAMPLER_STATE_D3D_SHIFT = 4 };
	unsigned int samplerIndex = samplerStage;
	if (samplerStage & VERTEX_TEXTURE_STAGE)
	{
		samplerIndex = samplerStage & ~VERTEX_TEXTURE_STAGE;
		samplerIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	TRndSampler& sampler = TRndPlatformDriver::m_samplers[samplerIndex];
	unsigned int& currentVal = sampler.m_state[samplerState & SAMPLER_STATE_INDEX_MASK];
	if (currentVal != stateVal)
	{
		currentVal = stateVal;
		gpD3DDevice->SetSamplerState(GetD3DSampler(samplerStage), D3DSAMPLERSTATETYPE(samplerState >> SAMPLER_STATE_D3D_SHIFT), stateVal);
	}
}

inline void TRndDriver::SetVertexTexture(unsigned int stage, TRndTexture* pTexture)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	SetTexture(stage | VERTEX_TEXTURE_STAGE, pTexture);
}
inline void TRndDriver::SetVertexShaderConstant(const unsigned int registerID, const float* pConstantData,
	const int offset, const int count, const int elementSize) // FUNCTION: SHH 0x110765c0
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

inline void TRndDriver::EnqueueGammaRampChange(const TRndGammaRamp& ramp)
{
	TRndPlatformDriver::m_lastGammaRamp = ramp;
	TRndPlatformDriver::m_gammaRampChanged = true;
}

inline void TRndDriver::SetPixelShader(TRndPShader* pPShader)
{
	if (TRndPlatformDriver::m_pPShader != pPShader)
	{
		TRndPlatformDriver::m_pPShader = pPShader;
		if (pPShader)
			gpD3DDevice->SetPixelShader(pPShader->m_pDX9Handle);
		else
			gpD3DDevice->SetPixelShader(0);
	}
}

inline void TRndFrameBuffer::SetRenderTarget(unsigned int idx, TRndTexture* pTexture, unsigned int mipLevel,
	eRndCubeFaceID faceID, bool bUseBoundDepth)
{
	if (pTexture)
	{
		if (idx == 0)
		{
			if (pTexture->m_flags & 2)
			{
				m_bufferSetFlags |= (1 << idx);
				m_buffer[0].m_pTexture = pTexture;
				m_buffer[0].m_mipLevel = (unsigned short)mipLevel;
				m_buffer[0].m_faceID = (unsigned short)faceID;
			}
			if ((pTexture->m_flags & 4) && bUseBoundDepth)
			{
				TRndTexture* pDepth;
				if (pTexture->m_pSharedDepth)
					pDepth = pTexture->m_pSharedDepth;
				else
					pDepth = pTexture;
				SetRenderTarget(4, pDepth, 0, RND_CUBEFACE_FIRST, true);
			}
		}
		else
		{
			m_bufferSetFlags |= (1 << idx);
			m_buffer[idx].m_pTexture = pTexture;
			m_buffer[idx].m_mipLevel = (unsigned short)mipLevel;
			m_buffer[idx].m_faceID = (unsigned short)faceID;
		}
	}
}

#include "RndStateStack_DX9.hpp"

inline bool TRndDriver::GetFrameBufferDimension(unsigned int& width, unsigned int& height)
{
	TRndTexture* pTex = TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture ? TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture : TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture;
	if (pTex)
	{
		width = pTex->Width() >> TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_mipLevel;
		height = pTex->Height() >> TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_mipLevel;
		return true;
	}
	return false;
}

inline void TRndDriver::SetFrameBuffer(const TRndFrameBuffer& newFrameBuffer)
{
	unsigned int colorMaskBit = 1;
	TRndPlatformDriver::m_depthEnableMask = 0;
	TRndPlatformDriver::m_colourEnableMask = 0;
	for (unsigned int rtIdx = 0; rtIdx < 4; ++rtIdx)
	{
		const TRndFrameBuffer::TRenderTarget& target = newFrameBuffer.m_buffer[rtIdx];
		TRndTexture* pTexture = target.m_pTexture;
		IDirect3DSurface9* pSurface = 0;
		IDirect3DSurface9* pOldSurface = 0;
		TRndFrameBuffer::TRenderTarget& oldTarget = TRndPlatformDriver::m_frameBuffer.m_buffer[rtIdx];
		TRndTexture* pOldTexture = oldTarget.m_pTexture;
		if (pOldTexture && (pOldTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE || oldTarget.m_mipLevel > 0))
		{
			gpD3DDevice->GetRenderTarget(rtIdx, &pOldSurface);
		}
		if (pTexture)
		{
			if (pTexture->m_dimensionType == ST_TEXTUREDIMENSION_CUBE)
			{
				((IDirect3DCubeTexture9*)pTexture->m_platformSpecific.m_ActivepDX9Handle)->GetCubeMapSurface((D3DCUBEMAP_FACES)target.m_faceID, 0, &pSurface);
			}
			else if (target.m_mipLevel > 0)
			{
				((IDirect3DTexture9*)pTexture->m_platformSpecific.m_ActivepDX9Handle)->GetSurfaceLevel(target.m_mipLevel, &pSurface);
			}
			else
			{
				pSurface = pTexture->m_platformSpecific.m_pDX9ColorSurfaceHandle;
			}
		}
		if (pSurface)
		{







			ASSERTMSG(pTexture->m_flags & RND_TEXTUREUSAGE_COLORBUFFER, "Render target is not a color buffer!");
			gpD3DDevice->SetRenderTarget(rtIdx, pSurface);
			TRndPlatformDriver::m_colourEnableMask |= colorMaskBit;
		}
		if (pOldSurface)
		{
			pOldSurface->Release();
		}
		ColorWrite_Set(rtIdx, Current(RND_STID_REQUESTED_COLORWRITEENABLE0 + rtIdx).iValue);
		colorMaskBit <<= 1;
	}
	TRndPlatformDriver::m_frameBuffer = newFrameBuffer;
	TRndTexture* pDepthTexture = TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture;
	if (pDepthTexture)
	{
		gpD3DDevice->SetDepthStencilSurface(pDepthTexture->m_platformSpecific.m_pDX9DepthSurfaceHandle);
		TRndPlatformDriver::m_depthEnableMask = ~0U;
	}
	else
	{
		gpD3DDevice->SetDepthStencilSurface(0);
		TRndPlatformDriver::m_depthEnableMask = 0;
	}
	DepthTest_Set(Current(RND_STID_REQUESTED_ZTESTENABLE).iValue, Current(RND_STID_REQUESTED_ZWRITEENABLE).iValue);
	StencilTestEnable_Set(Current(RND_STID_REQUESTED_STENCILENABLE).iValue);
}

inline void TRndDriver::SetVertexShader(TRndVShader* pVShader)
{
	if (TRndPlatformDriver::m_pVShader != pVShader)
	{
		TRndPlatformDriver::m_pVShader = pVShader;
		if (pVShader)
			gpD3DDevice->SetVertexShader(pVShader->m_pDX9Handle);
		else
			gpD3DDevice->SetVertexShader(0);
	}
}

inline void TRndDriver::SetViewport(const int x, const int y, const int width, const int height, const float minz, const float maxz)
{
	TRndPlatformDriver::m_currentViewport.MinZ = minz;
	TRndPlatformDriver::m_currentViewport.MaxZ = maxz;
	TRndPlatformDriver::m_currentViewport.X = x;
	TRndPlatformDriver::m_currentViewport.Y = y;
	TRndPlatformDriver::m_currentViewport.Width = width;
	TRndPlatformDriver::m_currentViewport.Height = height;
	gpD3DDevice->SetViewport(&TRndPlatformDriver::m_currentViewport);
}

inline void TRndDriver::SetScissor(const int x, const int y, const int width, const int height)
{
	TRndPlatformDriver::m_currentScissor.left = x;
	TRndPlatformDriver::m_currentScissor.top = y;
	TRndPlatformDriver::m_currentScissor.right = x + width;
	TRndPlatformDriver::m_currentScissor.bottom = y + height;
	gpD3DDevice->SetScissorRect(&TRndPlatformDriver::m_currentScissor);
}

inline void TRndDriver::SetStreamSource(const unsigned char streamNum, TRndVertexBufferResource* pVB, unsigned int offset, unsigned short stride)
{
	gpD3DDevice->SetStreamSource(streamNum, pVB ? pVB->GetBuffer() : 0, offset, stride);
}

inline void TRndDriver::SetStreamSourceFreq(const unsigned char streamNum, unsigned int freq)
{
	gpD3DDevice->SetStreamSourceFreq(streamNum, freq);
}

inline void TRndDriver::SetIndices(TRndIndexBufferResource* pIB)
{
	gpD3DDevice->SetIndices(pIB ? pIB->GetBuffer() : 0);
}

inline void TRndDriver::SetVertexDeclaration(IDirect3DVertexDeclaration9* pVtxDecl)
{
	if (TRndPlatformDriver::m_pVtxDecl != pVtxDecl)
	{
		TRndPlatformDriver::m_pVtxDecl = pVtxDecl;
		gpD3DDevice->SetVertexDeclaration(pVtxDecl);
	}
}

inline void TRndDriver::DrawPrimitive(unsigned int primType, unsigned int startVertex, unsigned int primCount)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), startVertex, primCount);
}

inline void TRndDriver::DrawIndexedPrimitive(unsigned int primType, int baseVertexIndex, unsigned int minVertexIndex, unsigned int numVertices, unsigned int startIndex, unsigned int primCount)
{
	TRndPlatformDriver::m_frameBufferFlags |= TRndPlatformDriver::m_frameBufferWriteable;
	gpD3DDevice->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(primType), baseVertexIndex, minVertexIndex, numVertices, startIndex, primCount);
}

#include "../../../../Standard/StdColor.h"

inline void TRndDriver::ClearFrameBuffer(unsigned int clearFlags, TColor color, float depth, unsigned int stencil)
{
	unsigned int d3dFlags = 0;
	unsigned int dirtyFlags = 0;
	if ((clearFlags & 1) && TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags & 2))
	{
		d3dFlags |= D3DCLEAR_TARGET;
		dirtyFlags |= 1;
		TRndPlatformDriver::m_frameBuffer.m_buffer[0].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 2) && TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture->m_flags & 2))
	{
		d3dFlags |= D3DCLEAR_TARGET;
		dirtyFlags |= 2;
		TRndPlatformDriver::m_frameBuffer.m_buffer[1].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 4) && TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture->m_flags & 2))
	{
		d3dFlags |= D3DCLEAR_TARGET;
		dirtyFlags |= 4;
		TRndPlatformDriver::m_frameBuffer.m_buffer[2].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 8) && TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture->m_flags & 2))
	{
		d3dFlags |= D3DCLEAR_TARGET;
		dirtyFlags |= 8;
		TRndPlatformDriver::m_frameBuffer.m_buffer[3].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 0x10) && TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags & 4))
	{
		d3dFlags |= D3DCLEAR_ZBUFFER;
		dirtyFlags |= 0x10;
		TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags &= ~0x40;
	}
	if ((clearFlags & 0x20) && TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture && (TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags & 4))
	{
		d3dFlags |= D3DCLEAR_STENCIL;
		dirtyFlags |= 0x10;
		TRndPlatformDriver::m_frameBuffer.m_buffer[4].m_pTexture->m_flags &= ~0x40;
	}
	if (d3dFlags)
	{
		if (d3dFlags)
			gpD3DDevice->Clear(0, 0, d3dFlags, color.GetUlong(), depth, stencil);
		TRndPlatformDriver::m_frameBufferFlags |= dirtyFlags & TRndPlatformDriver::m_frameBufferWriteable;
	}
}

inline void TRndDriver::ApplyQueuedGammaChangeIfAny() // FUNCTION: SHH 0x1116e900
{
	if (!TRndPlatformDriver::m_gammaRampChanged)
		return;
	D3DGAMMARAMP d3dRamp;
	for (int i = 0; i < 256; ++i)
	{
		d3dRamp.red[i] = TRndPlatformDriver::m_lastGammaRamp.m_red[i >> 1].m_base;
		d3dRamp.green[i] = TRndPlatformDriver::m_lastGammaRamp.m_green[i >> 1].m_base;
		d3dRamp.blue[i] = TRndPlatformDriver::m_lastGammaRamp.m_blue[i >> 1].m_base;
	}
	gpD3DDevice->SetGammaRamp(0, 0, &d3dRamp);
	Log(TString("TRndDriver::ApplyQueuedGammaChangeIfAny: new gamma ramp set from gamma=%0.2f.", TRndPlatformDriver::m_lastGammaRamp.GetGeneratedFromGamma()));
	TRndPlatformDriver::m_gammaRampChanged = false;
}

inline TRndTexture* TRndDriver::GetTexture(unsigned int samplerStage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000, NUM_PIXEL_TEXTURE_STAGES = 16 };
	unsigned int cacheIndex = samplerStage;
	if (samplerStage & VERTEX_TEXTURE_STAGE)
	{
		cacheIndex = samplerStage & ~VERTEX_TEXTURE_STAGE;
		cacheIndex += NUM_PIXEL_TEXTURE_STAGES;
	}
	return TRndPlatformDriver::m_samplers[cacheIndex].m_pTexture;
}

inline void TRndDriver::DisableVertexTexture(unsigned int stage)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	DisableTexture(stage | VERTEX_TEXTURE_STAGE);
}

inline void TRndDriver::SetVertexSamplerState(unsigned int samplerStage, TRndSamplerState samplerState, int stateVal)
{
	enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
	SetSamplerState(samplerStage | VERTEX_TEXTURE_STAGE, samplerState, stateVal);
}




































































inline unsigned int TRndDriver::GetNewQueryIndex() // FUNCTION: SHH 0x1113f4f0
{
	unsigned short queryIndex = TRndPlatformDriver::m_queryIndex;


	ASSERTMSG(queryIndex < RND_MAX_QUERIES, "Out of queries!");
	TRndPlatformDriver::m_queryIndex++;
	return queryIndex;
}

#endif
