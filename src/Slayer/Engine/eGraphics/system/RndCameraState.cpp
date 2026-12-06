#include "RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../../../Standard/StdMathHomogeneousMatrix.h"

TRndCameraBase* TRndCameraState::s_ppCameraStack[8];
TRndCameraBase** TRndCameraState::s_ppCurrentCamera = s_ppCameraStack;
TRndCameraBase* TRndCameraState::s_pCurrentCamera;
float TRndCameraState::s_zMin;
float TRndCameraState::s_zMax = 1.0f;
float TRndCameraState::s_zMatrixScale;
float TRndCameraState::s_zMatrixOffset;
float TRndCameraState::s_vpDepthScale;
float TRndCameraState::s_vpDepthOffset;
unsigned int TRndCameraState::s_mtxDirty;
bool TRndCameraState::s_bWorldMtxIsIdentity;
TMatrix4 TRndCameraState::s_worldMtx;
TMatrix4 TRndCameraState::s_cameraMtx;
TMatrix4 TRndCameraState::s_viewMtx;
TMatrix4x4 TRndCameraState::s_baseProjMtx;
TMatrix4x4 TRndCameraState::s_viewProjMtx;
TMatrix4 TRndCameraState::s_worldViewMtx;
TMatrix4x4 TRndCameraState::s_worldViewMtx4x4;
TMatrix4 TRndCameraState::s_invWorldViewMtx;
TMatrix4x4 TRndCameraState::s_worldViewProjMtx;
TMatrix4x4 TRndCameraState::s_viewProjMatrixWithViewport;
TMatrix4x4 TRndCameraState::s_shaderCameraMtx;
TMatrix4x4 TRndCameraState::s_shaderViewMtx;
TMatrix4x4 TRndCameraState::s_shaderInvWorldViewMtx;
TMatrix4x4 TRndCameraState::s_shaderWorldViewMtx;
TMatrix4x4 TRndCameraState::s_shaderProjMtx;
TMatrix4x4 TRndCameraState::s_shaderViewProjMtx;
TMatrix4x4 TRndCameraState::s_shaderWorldViewProjMtx;
TMatrix4x4 TRndCameraState::s_shaderViewProjMatrixWithViewport;
TVector4 TRndCameraState::s_vpMtxConstants;
TMatrix4x4 TRndCameraState::s_viewportFudgeMtx;
TMatrix4x4 TRndCameraState::s_projMtx;
TRectangle TRndCameraState::s_usedViewport;
TRectangle TRndCameraState::s_viewport;
TRectangle TRndCameraState::s_scissor;
float TRndCameraState::s_widthScale = 1.0f;
float TRndCameraState::s_heightScale = 1.0f;
unsigned int TRndCameraState::s_hwDirty;

// STUB: SHH 0x11145b30 ??0TMatrix4x4@@QAE@ABUTMatrix4@@@Z // The owning unit does not yet emit the matrix conversion constructor specialization.
// STUB: SHH 0x11145b60 ??0TRectangle@@QAE@MMMM@Z // The owning unit does not yet emit the four-float rectangle constructor.
static float s_zMinForDepthTextureRendering = 0.1f;





























































void TRndCameraState::Init() // STUB: SHH 0x11143ab0
{
	s_worldMtx.Identity();
	s_worldViewMtx.Identity();
	s_worldViewProjMtx.Identity();
	s_worldViewMtx4x4.Identity();
	s_cameraMtx.Identity();
	s_viewMtx.Identity();
	s_projMtx.Identity();
	s_baseProjMtx.Identity();
	s_bWorldMtxIsIdentity = true;
	s_mtxDirty = 0;
	s_hwDirty = 0;
	s_viewport = TRectangle(0.0f, 0.0f, 640.0f, 480.0f);
	s_usedViewport = TRectangle(0.0f, 0.0f, 640.0f, 480.0f);
	s_widthScale = 1.0f;
	s_heightScale = 1.0f;
	s_zMin = 0.0f;
	s_zMax = 1.0f;
	s_shaderCameraMtx.Identity();
	s_shaderViewMtx.Identity();
	s_shaderInvWorldViewMtx.Identity();
	s_shaderWorldViewMtx.Identity();
	s_shaderWorldViewProjMtx.Identity();
	s_shaderViewProjMatrixWithViewport.Identity();
	s_shaderProjMtx.Identity();
	s_viewportFudgeMtx.Identity();
	s_vpMtxConstants = TVector4(0.0f, 0.0f, 0.0f, 0.0f);
	Clean();






































}


void TRndCameraState::Clean() // FUNCTION: SHH 0x11143cd0
{
	s_pCurrentCamera = 0;
	s_ppCurrentCamera = s_ppCameraStack;

}


void TRndCameraState::ShutDown() // FUNCTION: SHH 0x11143cf0
{
}


void TRndCameraState::Update() // STUB: SHH 0x11143d00 // The matrix update and driver dirty-state propagation remain incomplete.
{
	// The PC camera matrix helpers and hardware dirty flags need recovery.

























































}


void TRndCameraState::BeginContext(unsigned int defaultClearFlags, bool bEnableAntiAliasing) // STUB: SHH 0x11143ff0 // The PC render-state stack and frame-buffer context setup remain incomplete.
{
	// The PC render-state and frame-buffer setup needs recovery.















































































































































































}


void TRndCameraState::EndContext() // FUNCTION: SHH 0x11144a90
{
	TRndDriver::SetStreamSource(0, 0, 0, 0);
	TRndDriver::SetStreamSource(1, 0, 0, 0);
	TRndDriver::RenderStates_PopAll();
	TRndDriver::EndScene();











}
































































unsigned int TRndCameraState::GetViewportProjectionFudgeMatrix(TMatrix4x4& fudgeMtx, TRectangle& correctedViewport, const TRectangle& scissorBound, const TRectangle& viewport, const bool bScissoredViewport) // STUB: SHH 0x11144b20
{
	float scissorLeft = scissorBound.x;
	float scissorRight = scissorLeft + scissorBound.width;
	float scissorTop = scissorBound.y;
	float scissorBottom = scissorTop + scissorBound.height;
	unsigned int dirtyFlags = 0;

	float vpX = viewport.x;
	float vpY = viewport.y;
	float vpW = viewport.width;
	float vpH = viewport.height;

	if (vpX < scissorLeft)
	{
		vpW += vpX;
		vpX = 0.0f;
		dirtyFlags = 0x41;
	}
	else if (vpX > scissorRight)
	{
		vpX = scissorRight;
		dirtyFlags = 0x41;
	}

	if (vpY < scissorTop)
	{
		vpH += vpY;
		vpY = 0.0f;
		dirtyFlags = 0x41;
	}
	else if (vpY > scissorBottom)
	{
		vpY = scissorBottom;
		dirtyFlags = 0x41;
	}

	if (vpX + vpW > scissorRight)
	{
		vpW = scissorRight - vpX;
		dirtyFlags = 0x41;
	}
	if (vpY + vpH > scissorBottom)
	{
		vpH = scissorBottom - vpY;
		dirtyFlags = 0x41;
	}

	if (vpW < 1.0)
		vpW = 1.0f;
	if (vpH < 1.0)
		vpH = 1.0f;

	float newHalfW = (float)(vpW * 0.5);
	float newHalfH = (float)(vpH * 0.5);
	float newCenterX = vpX + newHalfW;
	float newCenterY = vpY + newHalfH;

	float origHalfW;
	float origHalfH;
	float origCenterX;
	float origCenterY;
	if (bScissoredViewport)
	{
		origHalfW = (float)(scissorBound.width * 0.5);
		origHalfH = (float)(scissorBound.height * 0.5);
		origCenterX = origHalfW;
		origCenterY = origHalfH;
	}
	else
	{
		origHalfW = (float)(viewport.width * 0.5);
		origHalfH = (float)(viewport.height * 0.5);
		origCenterX = viewport.x + origHalfW;
		origCenterY = viewport.y + origHalfH;
	}

	float scaleX = origHalfW / newHalfW;
	float scaleY = origHalfH / newHalfH;
	float offsetX = (origCenterX / newHalfW) - (newCenterX / newHalfW);
	float offsetY = (origCenterY / -newHalfH) - (newCenterY / -newHalfH);

	fudgeMtx.Identity();
	fudgeMtx.rx.x = scaleX;
	fudgeMtx.ry.y = scaleY;
	fudgeMtx.rl.x = offsetX;
	fudgeMtx.rl.y = offsetY;

	correctedViewport.x = vpX;
	correctedViewport.y = vpY;
	correctedViewport.width = vpW;
	correctedViewport.height = vpH;

	return dirtyFlags;
























































































































}


void TRndCameraState::UpdateInternal() // STUB: SHH 0x11144f40 // 99.6% (1019/1019): 4B xmm0/xmm1 operand order in addsd for s_vpMtxConstants.z/w.
{
	if (s_hwDirty & 0x23)
	{
		unsigned int frameHeight;
		unsigned int frameWidth;
		bool bValid = TRndDriver::GetFrameBufferDimension(frameWidth, frameHeight);
		if (bValid)
		{
			TRectangle correctedViewport;
			unsigned int fudgeFlags = GetViewportProjectionFudgeMatrix(s_viewportFudgeMtx, correctedViewport,
				TRectangle(0.0f, 0.0f, (float)frameWidth, (float)frameHeight), s_viewport, (s_hwDirty & 0x80) ? 1 : 0);
			s_hwDirty &= ~0x40;
			s_hwDirty |= fudgeFlags;
			if (s_hwDirty & 1)
			{
				if (correctedViewport.x >= 0.0 && correctedViewport.y >= 0.0 &&
					correctedViewport.width > 0.0 && correctedViewport.height > 0.0)
				{
					s_usedViewport = correctedViewport;
					SetDepthMinMax(s_zMin, s_zMax);
					TRndDriver::SetScissor((int)correctedViewport.x, (int)correctedViewport.y,
						(int)correctedViewport.width, (int)correctedViewport.height);
					s_vpMtxConstants.x = (float)(correctedViewport.width / 2.0);
					s_vpMtxConstants.y = (float)(correctedViewport.height / -2.0);
					s_vpMtxConstants.z = (float)(correctedViewport.width / 2.0 + correctedViewport.x);
					s_vpMtxConstants.w = (float)(correctedViewport.height / 2.0 + correctedViewport.y);
				}
			}
		}
	}
	if (s_hwDirty & 0x2c0)
	{
		s_projMtx = s_baseProjMtx * s_viewportFudgeMtx;
		s_mtxDirty |= 4;
		CalcDepthRangeCoeffs();
	}
	s_hwDirty &= ~0x3f;






































































}


void TRndCameraState::SetDepthMinMax(const float minz, const float maxz) // STUB: SHH 0x11145340
{
	s_zMin = minz;
	s_zMax = maxz;
	TRndDriver::SetViewport((int)s_usedViewport.x, (int)s_usedViewport.y, (int)s_usedViewport.width, (int)s_usedViewport.height, minz, maxz);
	CalcDepthRangeCoeffs();

















}


void TRndCameraState::GetDepthCoefficients(float& zMul, float& zAdd, float& minz, float& maxz) // FUNCTION: SHH 0x11145410
{
	minz = s_zMin;
	maxz = s_zMax;
	zMul = s_zMatrixScale;
	zAdd = s_zMatrixOffset;






}


void TRndCameraState::GetDepthCoefficientsForDepthTextureRendering(float& zMul, float& zAdd, float& minz, float& maxz) // FUNCTION: SHH 0x11145460
{
	minz = s_zMin;
	maxz = s_zMax;
	zMul = s_vpDepthScale;
	zAdd = s_vpDepthOffset;
	minz = s_zMinForDepthTextureRendering;












}
