#ifndef RNDTEXTUREOPERATOR_BLENDBLIT_H
#define RNDTEXTUREOPERATOR_BLENDBLIT_H

#include "RndTextureOperator.h"
#include "RndDynamicTexture.h"
#include "../../../Standard/StdSimple.h"

struct TRndTexture;
struct TRndPShader;

struct TRndTextureOperator_BlendBlit : public TRndTextureOperator
{
	TRndTextureOperator_BlendBlit();
	virtual ~TRndTextureOperator_BlendBlit();

	struct BlitInfo
	{
		TRectangle Source;
		TRectangle Destination;
		float BlendAmount;
		TRndDynamicTexture* PtrSrcReadTexture;
		TRndDynamicTexture* PtrDestReadTexture;
		TRndDynamicTexture* PtrResultRenderTarget;
		TRndDynamicTextureFormat TextureFormat;
		bool AlphaMaskBlit;
		TRndDynamicTextureMaskChannel SourceReadMask;
		TRndDynamicTextureMaskChannel DestinationReadMask;
		TRndDynamicTextureMaskChannel ResultRenderWriteMask;

		BlitInfo()
			: BlendAmount(0.0f), PtrSrcReadTexture(0), PtrDestReadTexture(0),
			  PtrResultRenderTarget(0), AlphaMaskBlit(false)
		{
		}
	};

	void SetupBlit(const BlitInfo& blitInfo);
	virtual void Execute();
	virtual TRndTextureOperator* CreateInstance() const;
	static void LoadShaders();
	static void UnloadShaders();
	static void CopyBufferAlphaMask(TRndTexture* pSrc, TRndTexture* pDest, TRndDynamicTextureMaskChannel colorReadMask, TRndDynamicTextureMaskChannel colorWriteMask);

private:
	bool m_blitInitialized;
	BlitInfo m_BlitInfo;
	static TRndPShader* m_pPxlShader_TextureBlendDiffuse;
	static TRndPShader* m_pPxlShader_TextureBlendAlphaMask;
	static TRndPShader* m_pPxlShader_CopyColorWithMask;
};

#endif
