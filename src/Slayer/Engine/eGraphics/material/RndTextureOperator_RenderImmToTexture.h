#ifndef RNDTEXTUREOPERATOR_RENDERIMMTOTEXTURE_H
#define RNDTEXTUREOPERATOR_RENDERIMMTOTEXTURE_H

#include "RndTextureOperator.h"
#include "RndDynamicTexture.h"
#include "../RndColor.h"

struct TRndCamera;
struct TRndImmGeometry;
struct TRndVShader;
struct TRndPShader;

struct TRndTextureOperator_RenderImmToTexture : public TRndTextureOperator
{
	struct RenderImmToTextureBlitInfo
	{
		RenderImmToTextureBlitInfo();
		TRndCamera* PtrCamera;
		TRndImmGeometry* PtrImmGeometry;
		TRndDynamicTexture* PtrDiffuseTexture;
		TRndDynamicTexture* PtrSourceTexture;
		TRndDynamicTexture* PtrResultTexture;
		TRndColor BlitColor;
		float BlendAmount;
		bool AlphaMaskBlit;
		float DiffuseReadMask[4];
		TRndDynamicTextureMaskChannel SourceReadMask;
		TRndDynamicTextureMaskChannel ResultRenderWriteMask;
	};

	TRndTextureOperator_RenderImmToTexture();
	virtual ~TRndTextureOperator_RenderImmToTexture();
	virtual void Execute();
	virtual TRndTextureOperator* CreateInstance() const;
	void SetupBlit(const RenderImmToTextureBlitInfo& input);
	static void LoadShaders();
	static void UnloadShaders();
private:
	static TRndVShader* m_pVShader;
	static TRndPShader* m_pPShaderColor;
	static TRndPShader* m_pPShaderDiffuse;
	static TRndPShader* m_pPShaderMask;
	RenderImmToTextureBlitInfo m_blitInfo;
};

inline TRndTextureOperator_RenderImmToTexture::RenderImmToTextureBlitInfo::RenderImmToTextureBlitInfo()
	: PtrCamera(0), PtrImmGeometry(0), PtrDiffuseTexture(0), PtrSourceTexture(0), PtrResultTexture(0), AlphaMaskBlit(false)
{
}

#endif
