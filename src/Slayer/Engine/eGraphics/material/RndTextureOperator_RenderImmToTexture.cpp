#include "RndTextureOperator_RenderImmToTexture.h"
#include "RndTextureOperator_BlendBlit.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndDriver.hpp"
#include "../system/RndCameraState.hpp"
#include "../ViewportFX/RndVFXManager.h"
#include "../Geometry/RndIMM.h"
TRndVShader* TRndTextureOperator_RenderImmToTexture::m_pVShader; // GLOBAL: SHH 0x11dfef4c
TRndPShader* TRndTextureOperator_RenderImmToTexture::m_pPShaderColor; // GLOBAL: SHH 0x11dfef50
TRndPShader* TRndTextureOperator_RenderImmToTexture::m_pPShaderDiffuse; // GLOBAL: SHH 0x11dfef54
TRndPShader* TRndTextureOperator_RenderImmToTexture::m_pPShaderMask; // GLOBAL: SHH 0x11dfef58












TRndTextureOperator_RenderImmToTexture::TRndTextureOperator_RenderImmToTexture() // FUNCTION: SHH 0x11075c50
{
	LoadShaders();
	TRndTextureOperator_BlendBlit::LoadShaders();
	m_Type = RND_TEXTUREOPERATOR_RENDERIMMTOTEXTURE;
}



TRndTextureOperator_RenderImmToTexture::~TRndTextureOperator_RenderImmToTexture() // FUNCTION: SHH 0x11075d30
{
	UnloadShaders();
	TRndTextureOperator_BlendBlit::UnloadShaders();
}



void TRndTextureOperator_RenderImmToTexture::LoadShaders() // FUNCTION: SHH 0x11075d90
{
	m_pVShader = TRndShaderLib::GetVShaderByName("MPT_BlendBlit", "VS_PassThru");
	m_pPShaderDiffuse = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_RendIMM2TexDiffuse");
	m_pPShaderMask = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_RendIMM2TexAlphaMask");
	m_pPShaderColor = TRndShaderLib::GetPShaderByName("MPT_BlendBlit", "PS_RendIMM2TexColor");
}



void TRndTextureOperator_RenderImmToTexture::UnloadShaders() // FUNCTION: SHH 0x11075e00
{
	if (m_pVShader)
	{
		TRndShaderLib::ReleaseVShader(m_pVShader);
		m_pVShader = 0;
	}

	if (m_pPShaderColor)
	{
		TRndShaderLib::ReleasePShader(m_pPShaderColor);
		m_pPShaderColor = 0;
	}

	if (m_pPShaderDiffuse)
	{
		TRndShaderLib::ReleasePShader(m_pPShaderDiffuse);
		m_pPShaderDiffuse = 0;
	}

	if (m_pPShaderMask)
	{
		TRndShaderLib::ReleasePShader(m_pPShaderMask);
		m_pPShaderMask = 0;
	}
}



void TRndTextureOperator_RenderImmToTexture::SetupBlit(const TRndTextureOperator_RenderImmToTexture::RenderImmToTextureBlitInfo& input) // FUNCTION: SHH 0x11075e90
{
	m_blitInfo = input;
}



TRndTextureOperator* TRndTextureOperator_RenderImmToTexture::CreateInstance() const // FUNCTION: SHH 0x11075ec0
{
	return 0;
}



void TRndTextureOperator_RenderImmToTexture::Execute() // STUB: SHH 0x11075ed0 // Instructions agree; frame 0xfc against 0xdc: the declined SetTexture/SetSamplerState/state-setter inlines reserve 32 more bytes than in retail.
{
	TRndTexture* pRenderTarget = m_blitInfo.PtrResultTexture->GetTexture();
	TRndTexture* pDestTexture = m_blitInfo.PtrSourceTexture->GetTexture();
	TRndTexture* pDiffuseTexture = m_blitInfo.PtrDiffuseTexture->GetTexture();

	if (m_blitInfo.AlphaMaskBlit)
		TRndTextureOperator_BlendBlit::CopyBufferAlphaMask(pDestTexture, pRenderTarget, m_blitInfo.SourceReadMask, m_blitInfo.ResultRenderWriteMask);
	else
		TRndVFX::CopyBuffer(pDestTexture, pRenderTarget, 0, 0, 0);

	TRndCameraState::PushCurrent((TRndCameraBase*)m_blitInfo.PtrCamera);
	TRndCameraState::BeginContext(0, false);

	if (pDiffuseTexture)
	{
		TRndDriver::SetTexture(1, pDiffuseTexture);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	}

	TRndDriver::SetTexture(0, pDestTexture);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

	TRndDriver::SetVertexShader(m_pVShader);
	TRndDriver::SetVertexShaderConstant(0, (const float*)&TRndCameraState::GetShaderScreenMatrix(), 0, 1, 4);

	if (m_blitInfo.AlphaMaskBlit)
		TRndDriver::SetPixelShader(m_pPShaderMask);
	else if (pDiffuseTexture)
		TRndDriver::SetPixelShader(m_pPShaderDiffuse);
	else
		TRndDriver::SetPixelShader(m_pPShaderColor);

	TRndDriver::SetPixelShaderConstant(104, &m_blitInfo.BlendAmount, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(109, &m_blitInfo.BlitColor.r, 0, 1, 1);
	TRndDriver::SetPixelShaderVPOSToUVScaleConstant(110, pRenderTarget->Height(), pRenderTarget->Width(), pRenderTarget->Height());

	TRndCameraState::SetRenderTarget(pRenderTarget, true);

	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::DepthTest_Set(false, false);

	unsigned int driverResultRenderWriteMask = 0xf;
	if (m_blitInfo.AlphaMaskBlit)
		TRndDynamicTexture::GetDriverMask(m_blitInfo.ResultRenderWriteMask, driverResultRenderWriteMask);
	TRndDriver::ColorWrite_Set(0, driverResultRenderWriteMask);

	if (m_blitInfo.AlphaMaskBlit)
	{
		TRndDriver::SetPixelShaderConstant(107, m_blitInfo.DiffuseReadMask, 0, 1, 1);
		float pixelShaderColorSourceReadMask[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		TRndDynamicTexture::GetPixelShaderMask(m_blitInfo.SourceReadMask, pixelShaderColorSourceReadMask);
		TRndDriver::SetPixelShaderConstant(108, pixelShaderColorSourceReadMask, 0, 1, 1);
	}

	m_blitInfo.PtrImmGeometry->Render();
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110763d0 ??_GTRndTextureOperator_RenderImmToTexture@@UAEPAXI@Z
// FUNCTION: SHH 0x11076620 ?SetVertexShader@TRndDriver@@SAXPAUTRndVShader@@@Z
