#include "../../ViewportFX/RndVFXManager.h"
#include "RndShaderLib_DX9.h"
#include "../../Geometry/RndIMM.h"
#include "RndDriver_DX9.hpp"

enum
{
	PIXEL_CORRECTION_OFFSET = 194,
	VFX_UV_MATRIX = 195,
	VFX_QUAD_ARRAY_SIZE = 16
};

static TRndVShader* gs_pCopyVertexShader;
static TRndPShader* gs_pCopyColorShader;
static TRndPShader* gs_pCopyDepthShader;
static TRndImmGeometry* gs_pQuadMesh;
static TRndImmGeometry* gs_pQuadArray[VFX_QUAD_ARRAY_SIZE];
























void TRndVFX::InitCommon() // STUB: SHH 0x11173110 // The shared immediate-geometry setup and texture-coordinate streams remain incomplete.
{
	// The shared immediate geometry and texture-coordinate setup need recovery.

















































































}


void TRndVFX::DrawQuad(float minU, float minV, float maxU, float maxV) // STUB: SHH 0x11173800 // The quad state setup and the temporaries for transformed texture coordinates and shader constants still differ.
{
	TVector4 uvMtx[2];
	uvMtx[0].Set(maxU - minU, 0.0f, minU, 0.0f);
	uvMtx[1].Set(0.0f, maxV - minV, minV, 0.0f);
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
	TVector4 pixelCorrectionOffset = { 0.0f, 0.0f, 0.0f, 0.0f };
	TVector4 offset;
	offset.Set(-1.0f / frameWidth, 1.0f / frameHeight, 0.0f, 0.0f);
	pixelCorrectionOffset = offset;
	TRndDriver::SetVertexShader(gs_pCopyVertexShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, &pixelCorrectionOffset.x, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
	static_cast<TRndRenderable*>(gs_pQuadMesh)->Render();
	TRndDriver::DepthTest_Pop();



























}


void TRndVFX::DrawQuadArray(float minU, float minV, float maxU, float maxV) // STUB: SHH 0x11173a40 // The array quad path still differs in shader-constant and draw-state setup.
{
	TVector4 uvMtx[2];
	uvMtx[0].Set(maxU - minU, 0.0f, minU, 0.0f);
	uvMtx[1].Set(0.0f, maxV - minV, minV, 0.0f);
	unsigned int frameWidth, frameHeight;
	TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
	float pixelCorrectionOffset[4] = { -1.0f / frameWidth, 1.0f / frameHeight, 0.0f, 0.0f };
	TRndDriver::SetVertexShader(gs_pCopyVertexShader);
	TRndDriver::SetVertexShaderConstant(PIXEL_CORRECTION_OFFSET, pixelCorrectionOffset, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VFX_UV_MATRIX, &uvMtx[0].x, 0, 1, 2);
	TRndDriver::DepthTest_Push();
	TRndDriver::DepthTest_Set(0, 0);
	for (unsigned int i = 0; i < VFX_QUAD_ARRAY_SIZE; ++i)
		static_cast<TRndRenderable*>(gs_pQuadArray[i])->Render();
	TRndDriver::DepthTest_Pop();


























}



void TRndVFX::CopyBuffer(TRndTexture* pSrc, TRndTexture* pDest, TRectangle* pSrcRect, TRectangle* pDestRect, unsigned int rtIdx) // STUB: SHH 0x11173c30 // The DX9 color-target and depth-copy branches remain incomplete.
{
	// The DX9 target and depth-copy branches need recovery.

































































































































}


void TRndVFX::ReleaseCommon() // FUNCTION: SHH 0x11174320
{
	UnloadShaders();
	if (gs_pQuadMesh)
	{
		gs_pQuadMesh->MarkForDeletion();
		gs_pQuadMesh = 0;
	}

}

void TRndVFX::LoadShaders() // FUNCTION: SHH 0x11174350
{
	if (!gs_pCopyVertexShader && !gs_pCopyColorShader && !gs_pCopyDepthShader)
	{
		gs_pCopyVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_Thru");
		gs_pCopyColorShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
		gs_pCopyDepthShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyDepth");
	}




}

void TRndVFX::UnloadShaders() // FUNCTION: SHH 0x111743c0
{
	if (gs_pCopyVertexShader)
	{
		TRndShaderLib::ReleaseVShader(gs_pCopyVertexShader);
		gs_pCopyVertexShader = 0;
	}
	if (gs_pCopyColorShader)
	{
		TRndShaderLib::ReleasePShader(gs_pCopyColorShader);
		gs_pCopyColorShader = 0;
	}
	if (gs_pCopyDepthShader)
	{
		TRndShaderLib::ReleasePShader(gs_pCopyDepthShader);
		gs_pCopyDepthShader = 0;
	}





}
