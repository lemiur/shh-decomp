#include "RenderAPI.h"
#include "../../ViewportFX/RndVFXManager.h"
#include "RndShaderLib_DX9.h"
#include "Geometry/RndImm.h"
#include "RndDriver_DX9.hpp"
#include "RndStateStack_DX9.hpp"
#include "../../system/RndCameraState.h"
#include "../../material/RndTexture.h"
enum
{
	PIXEL_CORRECTION_OFFSET = 194,
	VFX_UV_MATRIX = 195,
	VFX_QUAD_ARRAY_SIZE = 16
};

static TRndVShader* s_pVtxShader = 0;
static TRndPShader* s_pPxlShaderCol = 0;
static TRndPShader* s_pPxlShaderDepth = 0;
static TRndImmGeometry* s_pQuad = 0;
static TRndImmGeometry* s_pQuadArray[VFX_QUAD_ARRAY_SIZE];






















// Loads the shaders shared by the screen effects and builds the shapes they draw: one quad that covers the
// screen, and the same area split into a grid of four by four quads.
void TRndVFX::InitCommon() // FUNCTION: SHH 0x11173110
{
	LoadShaders();
	if (!s_pQuad)
	{
		s_pQuad = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
		if (s_pQuad)
		{
			TRndImmStream& vtx = s_pQuad->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				vtx.SetPosition(TVector(-1.0f, 1.0f, 0.0f));
				vtx.SetUV(0.0f, 0.0f);
				vtx.Next();

				vtx.SetPosition(TVector(-1.0f, -1.0f, 0.0f));
				vtx.SetUV(0.0f, 1.0f);
				vtx.Next();

				vtx.SetPosition(TVector(1.0f, 1.0f, 0.0f));
				vtx.SetUV(1.0f, 0.0f);
				vtx.Next();

				vtx.SetPosition(TVector(1.0f, -1.0f, 0.0f));
				vtx.SetUV(1.0f, 1.0f);
				vtx.Next();

				vtx.Unlock();
			}
			s_pQuad->SynchronizeForMultiThreading();
		}
	}

	for (unsigned int j = 0; j < 4; ++j)
	{
		for (unsigned int i = 0; i < 4; ++i)
		{
			s_pQuadArray[j * 4 + i] = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
			TRndImmGeometry* pQuad = s_pQuadArray[j * 4 + i];
			if (pQuad)
			{
				TRndImmStream& vtx = pQuad->GetStream(IMMSTREAM_VERTEX);
				if (vtx.Lock(0, -1))
				{
					float PosLengthX = 0.5f;
					float PosLengthY = 0.5f;
					TVector PosUpperLeft(static_cast<float>(-1.0 + i * PosLengthX), static_cast<float>(1.0 - j * PosLengthX), 0.0f);
					TVector PosLowerRight(static_cast<float>(-1.0 + (i + 1) * PosLengthX), static_cast<float>(1.0 - (j + 1) * PosLengthX), 0.0f);
					float UVLengthX = 0.25f;
					float UVLengthY = 0.25f;
					TVector UVUpperLeft(i * UVLengthX, j * UVLengthY, 0.0f);
					TVector UVLowerRight((i + 1) * UVLengthX, (j + 1) * UVLengthY, 0.0f);

					vtx.SetPosition(PosUpperLeft.x, PosUpperLeft.y, 0.0f);
					vtx.SetUV(UVUpperLeft.x, UVUpperLeft.y);
					vtx.Next();

					vtx.SetPosition(PosUpperLeft.x, PosLowerRight.y, 0.0f);
					vtx.SetUV(UVUpperLeft.x, UVLowerRight.y);
					vtx.Next();

					vtx.SetPosition(PosLowerRight.x, PosUpperLeft.y, 0.0f);
					vtx.SetUV(UVLowerRight.x, UVUpperLeft.y);
					vtx.Next();

					vtx.SetPosition(PosLowerRight.x, PosLowerRight.y, 0.0f);
					vtx.SetUV(UVLowerRight.x, UVLowerRight.y);
					vtx.Next();

					vtx.Unlock();
				}
				pQuad->SynchronizeForMultiThreading();
			}
		}
	}

















































































}

// Draws a full-screen quad with the given texture area and the current pixel shader; ignores depth.
void TRndVFX::DrawQuad(float minU, float minV, float maxU, float maxV) // FUNCTION: SHH 0x11173800
{
	float uScale = maxU - minU;
	float vScale = maxV - minV;
	TVector4 uvMtx[2] = {
		TVector4(uScale, 0.0f, minU, 0.0f),
		TVector4(0.0f, vScale, minV, 0.0f)
	};
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
	TVector4 pixelCorrectionOffset(0.0f, 0.0f, 0.0f, 0.0f);
	pixelCorrectionOffset = TVector4(static_cast<float>(-1.0 / frameWidth), static_cast<float>(1.0 / frameHeight), 0.0f, 0.0f);
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, &pixelCorrectionOffset.x, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
	static_cast<TRndRenderable*>(s_pQuad)->Render();
	TRndDriver::DepthTest_Pop();



























}

// Like DrawQuad, but draws the screen as sixteen separate tiles.
void TRndVFX::DrawQuadArray(float minU, float minV, float maxU, float maxV) // FUNCTION: SHH 0x11173a40
{
	float uScale = maxU - minU;
	float vScale = maxV - minV;
	TVector4 uvMtx[2] = {
		TVector4(uScale, 0.0f, minU, 0.0f),
		TVector4(0.0f, vScale, minV, 0.0f)
	};
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
	float pixelCorrectionOffset[4] = { static_cast<float>(-1.0 / frameWidth), static_cast<float>(1.0 / frameHeight), 0.0f, 0.0f };
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, pixelCorrectionOffset, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
	for (unsigned int i = 0; i < VFX_QUAD_ARRAY_SIZE; ++i)
		static_cast<TRndRenderable*>(s_pQuadArray[i])->Render();
	TRndDriver::DepthTest_Pop();


























}

// Copies a texture into another by drawing it, scaled if the sizes differ. A null rectangle means the whole
// texture. If the destination is not a colour target, the picture is written as depth. rtIdx is not used.
void TRndVFX::CopyBuffer(TRndTexture* pSrc, TRndTexture* pDest, TRectangle* pSrcRect, TRectangle* pDestRect, unsigned int rtIdx) // FUNCTION: SHH 0x11173c30
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);

	bool bAutoViewport = (pDestRect == 0);
	TRndDriver::BlendEnable_Set(0);
	TRndDriver::AlphaTestEnable_Set(0);
	TRndDriver::CullMode_Set(1);
	TRndDriver::DepthFunc_Set(8);
	TRndDriver::SetVertexShader(s_pVtxShader);
	TRndDriver::SetTexture(0, pSrc);
	TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x10), 3);
	TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x21), 3);
	TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x76), 0);

	float vpWidth, vpHeight, vpX, vpY;
	if (bAutoViewport)
	{
		pDest->SetDiscardFlag();
		vpWidth = static_cast<float>(pDest->Width());
		vpHeight = static_cast<float>(pDest->Height());
		vpX = 0.0f;
		vpY = 0.0f;
	}
	else
	{
		vpWidth = pDestRect->width;
		vpHeight = pDestRect->height;
		vpX = pDestRect->x;
		vpY = pDestRect->y;
	}

	if (!(pDest->m_flags & RND_TEXTUREUSAGE_RENDERTARGET))
	{
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, true), bAutoViewport);
		TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x54), 1);
		TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x65), 1);
		TRndDriver::SetPixelShader(s_pPxlShaderDepth);
		TRndDriver::ColorWrite_Set(0, 0);
		TRndDriver::DepthTest_Set(1, 1);
	}
	else
	{
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDest, false), bAutoViewport);
		if ((pDestRect && pSrc->Width() == pDestRect->width && pSrc->Height() == pDestRect->height) ||
			(pSrc->Width() == pDest->Width() && pSrc->Height() == pDest->Height()))
		{
			TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x54), 1);
			TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x65), 1);
		}
		else
		{
			TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x54), 2);
			TRndDriver::SetSamplerState(0, static_cast<TRndSamplerState>(0x65), 2);
		}
		TRndDriver::SetPixelShader(s_pPxlShaderCol);
		TRndDriver::ColorWrite_Set(0, 0xF);
		TRndDriver::DepthTest_Set(0, 0);
	}

	if (!bAutoViewport)
		TRndCameraState::SetViewport(*pDestRect, false, 0.0f, 1.0f);

	TVector4 uvMtx[2];
	if (pSrcRect)
	{
		float fWidth = static_cast<float>(1.0 / static_cast<float>(pSrc->Width()));
		float fHeight = static_cast<float>(1.0 / static_cast<float>(pSrc->Height()));
		float scaleX = pSrcRect->width * fWidth;
		float scaleY = pSrcRect->height * fHeight;
		float offsetX = pSrcRect->x * fWidth;
		float offsetY = pSrcRect->y * fHeight;
		uvMtx[0] = TVector4(scaleX, 0.0f, offsetX, 0.0f);
		uvMtx[1] = TVector4(0.0f, scaleY, offsetY, 0.0f);
	}
	else
	{
		uvMtx[0] = TVector4(1.0f, 0.0f, 0.0f, 0.0f);
		uvMtx[1] = TVector4(0.0f, 1.0f, 0.0f, 0.0f);
	}

	float pixelCorrectionOffset[4] = { static_cast<float>(-1.0 / vpWidth), static_cast<float>(1.0 / vpHeight), 0.0f, 0.0f };
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, pixelCorrectionOffset, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
	static_cast<TRndRenderable*>(s_pQuad)->Render();
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();

































































































































}

// Releases the shared shaders and the full-screen quad, but not the sixteen quads of DrawQuadArray.
void TRndVFX::ReleaseCommon() // FUNCTION: SHH 0x11174320
{
	UnloadShaders();
	if (s_pQuad)
	{
		s_pQuad->MarkForDeletion();
		s_pQuad = 0;
	}

}
// Loads the shaders that draw a quad and copy colour or depth; does nothing if one is already loaded.
void TRndVFX::LoadShaders() // FUNCTION: SHH 0x11174350
{
	if (!s_pVtxShader && !s_pPxlShaderCol && !s_pPxlShaderDepth)
	{
		s_pVtxShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_Thru");
		s_pPxlShaderCol = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
		s_pPxlShaderDepth = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyDepth");
	}




}
// Gives back the shared effect shaders, so that LoadShaders can fetch them again.
void TRndVFX::UnloadShaders() // FUNCTION: SHH 0x111743c0
{
	if (s_pVtxShader)
	{
		TRndShaderLib::ReleaseVShader(s_pVtxShader);
		s_pVtxShader = 0;
	}
	if (s_pPxlShaderCol)
	{
		TRndShaderLib::ReleasePShader(s_pPxlShaderCol);
		s_pPxlShaderCol = 0;
	}
	if (s_pPxlShaderDepth)
	{
		TRndShaderLib::ReleasePShader(s_pPxlShaderDepth);
		s_pPxlShaderDepth = 0;
	}





}
