#include "RndTextureOperator_BlendBlit.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndCameraState.hpp"
#include "../ViewportFX/RndVFXManager.h"
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_TextureBlendDiffuse;
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_TextureBlendAlphaMask;
TRndPShader* TRndTextureOperator_BlendBlit::m_pPxlShader_CopyColorWithMask;
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"

















TRndTextureOperator_BlendBlit::TRndTextureOperator_BlendBlit() : m_blitInitialized(false) // FUNCTION: SHH 0x11073ec0
{
	m_Type = RND_TEXTUREOPERATOR_BLENDBLIT;
	LoadShaders();
}



void TRndTextureOperator_BlendBlit::LoadShaders() // FUNCTION: SHH 0x11073fa0
{
	if (!m_pPxlShader_TextureBlendDiffuse)
	{
		m_pPxlShader_TextureBlendDiffuse = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_BlendBlitDiffuse");
	}
	if (!m_pPxlShader_TextureBlendAlphaMask)
	{
		m_pPxlShader_TextureBlendAlphaMask = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_BlendBlitAlphaMask");
	}
	if (!m_pPxlShader_CopyColorWithMask)
	{
		m_pPxlShader_CopyColorWithMask = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_CopyColorWithMask");
	}
}



void TRndTextureOperator_BlendBlit::UnloadShaders() // FUNCTION: SHH 0x11074010
{
	if (m_pPxlShader_TextureBlendDiffuse)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_TextureBlendDiffuse);
		m_pPxlShader_TextureBlendDiffuse = 0;
	}
	if (m_pPxlShader_TextureBlendAlphaMask)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_TextureBlendAlphaMask);
		m_pPxlShader_TextureBlendAlphaMask = 0;
	}
	if (m_pPxlShader_CopyColorWithMask)
	{
		TRndShaderLib::ReleasePShader(m_pPxlShader_CopyColorWithMask);
		m_pPxlShader_CopyColorWithMask = 0;
	}


}



TRndTextureOperator_BlendBlit::~TRndTextureOperator_BlendBlit() // FUNCTION: SHH 0x11074080
{
	UnloadShaders();
}



void TRndTextureOperator_BlendBlit::SetupBlit(const TRndTextureOperator_BlendBlit::BlitInfo& blitInfo) // FUNCTION: SHH 0x110740d0
{
	m_BlitInfo = blitInfo;
	m_blitInitialized = true;
}



TRndTextureOperator* TRndTextureOperator_BlendBlit::CreateInstance() const // FUNCTION: SHH 0x11074100
{
	return 0;
}



void TRndTextureOperator_BlendBlit::CopyBufferAlphaMask(TRndTexture* pSrc, TRndTexture* pDest, TRndDynamicTextureMaskChannel colorReadMask, TRndDynamicTextureMaskChannel colorWriteMask) // STUB: SHH 0x11074110 // The alpha-mask copy uses the recovered shader variants, but framebuffer setup and restoration still expand differently.
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);
	TRndDriver::SetTexture(0, pSrc);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
	TRndDriver::SetPixelShader(m_pPxlShader_CopyColorWithMask);

	TRndFrameBuffer frameBuffer;
	frameBuffer.Clear();
	frameBuffer.SetRenderTarget(0, pDest, 0, RND_CUBEFACE_FIRST, true);
	TRndCameraState::SetRenderTarget(frameBuffer, true);

	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::DepthTest_Set(false, false);

	float pixelShaderMask[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	TRndDynamicTexture::GetPixelShaderMask(colorReadMask, pixelShaderMask);
	enum { COPY_MASK_REGISTER = 107 };
	TRndDriver::SetPixelShaderConstant(COPY_MASK_REGISTER, pixelShaderMask, 0, 1, 1);
	unsigned int writeMask = 0;
	TRndDynamicTexture::GetDriverMask(colorWriteMask, writeMask);
	TRndDriver::ColorWrite_Set(0, writeMask);

	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();











}



void TRndTextureOperator_BlendBlit::Execute() // STUB: SHH 0x11074320 // The blit execution still needs the framebuffer, viewport and per-channel blend sequence.
{






































































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11074d50 ??_GTRndTextureOperator@@UAEPAXI@Z
// FUNCTION: SHH 0x11074d90 ??_GTRndTextureOperator_BlendBlit@@UAEPAXI@Z

// Header-owned functions emitted by this unit.
// FUNCTION: SHH 0x11074c50 ??1TRndTextureOperator@@UAE@XZ
// FUNCTION: SHH 0x11074cf0 ??1TRndTextureProcedureDataList@@QAE@XZ
// FUNCTION: SHH 0x11075c30 ??1?$TSList@PAUTRndTextureProcedureData@@@@QAE@XZ

// STUB: SHH 0x11074dd0 ??0TRenderTarget@TRndFrameBuffer@@QAE@XZ // The blit path does not yet emit the framebuffer target constructor.
// STUB: SHH 0x11074e00 ?Clear@TRndFrameBuffer@@QAEXXZ // The blit path does not yet emit framebuffer target clearing.
// STUB: SHH 0x11074e90 ?PushCurrent@TRndCameraState@@SAXPAUTRndCameraBase@@@Z // The blit path does not yet emit camera-state save and restore.
// STUB: SHH 0x11074f10 ?PopCurrent@TRndCameraState@@SAXXZ // The blit path does not yet emit camera-state save and restore.
// STUB: SHH 0x11074f80 ?SetRenderTarget@TRndCameraState@@SAXABUTRndFrameBuffer@@_N@Z // The blit path does not yet emit the camera render-target binding helper.
// STUB: SHH 0x11075120 ?SetViewport@TRndCameraState@@SAXABUTRectangle@@_NMM@Z // The blit path does not yet emit viewport setup.
// STUB: SHH 0x11075230 ?ColorWrite_Set@TRndDriver@@SAXII@Z // The blit path does not yet emit per-target color write masks.
// STUB: SHH 0x11075420 ?SetRenderTarget@TRndFrameBuffer@@QAEXIPAUTRndTexture@@IW4eRndCubeFaceID@@_N@Z // The blit path does not yet emit the texture-backed framebuffer slot helper.
// STUB: SHH 0x11075540 ?SetPixelShaderConstant@TRndDriver@@SAXIPBMHHH@Z // The blit path does not yet emit pixel-shader constant upload.
// STUB: SHH 0x110755a0 ?GetFrameBufferDimension@TRndDriver@@SA_NAAI0@Z // The blit path does not yet emit framebuffer dimension lookup.
// STUB: SHH 0x11075630 ?SetFrameBuffer@TRndDriver@@CAXABUTRndFrameBuffer@@@Z // The Direct3D framebuffer binding path still needs the render-target and depth-surface ownership logic.
// STUB: SHH 0x11075a10 ?StencilTestEnable_Set@TRndDriver@@SAXI@Z // The blit path does not yet emit the requested stencil-enable update.
// STUB: SHH 0x11075af0 ?SetPixelShader@TRndDriver@@SAXPAUTRndPShader@@@Z // The blit path does not yet emit pixel-shader binding.
// STUB: SHH 0x11075b60 ??0TRectangle@@QAE@ABU0@@Z // The blit path does not yet emit the rectangle copy constructor.
