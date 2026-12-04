#include "RndTextureOperator_RenderImmToTexture.h"
#include "RndTextureOperator_BlendBlit.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../system/RndDriver.hpp"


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



void TRndTextureOperator_RenderImmToTexture::Execute() // STUB: SHH 0x11075ed0 // The render-target setup, shader constants, and render-state restoration need reconstruction.
{









































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110763d0 ??_GTRndTextureOperator_RenderImmToTexture@@UAEPAXI@Z
// STUB: SHH 0x11076620 ?SetVertexShader@TRndDriver@@SAXPAUTRndVShader@@@Z // The render pass must emit this vertex shader helper.
