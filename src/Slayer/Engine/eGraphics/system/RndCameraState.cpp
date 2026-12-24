#include "RenderAPI.h"
#include "System/RndCameraState.hpp"
#include "RndDriver_DX9.hpp"
#include "./PC/StdMathHomogeneousMatrix_pc.hpp"
#include "System/RndDisplayManager.h"
TRndCameraBase* TRndCameraState::s_ppCameraStack[8];
TRndCameraBase** TRndCameraState::s_ppCurrentCamera = s_ppCameraStack;
TRndCameraBase* TRndCameraState::s_pCurrentCamera = 0;
unsigned int TRndCameraState::s_mtxDirty = 0;
float TRndCameraState::s_zMax = 1.0f;
float TRndCameraState::s_zMatrixScale = 1.0f;
bool TRndCameraState::s_bWorldMtxIsIdentity = false;
unsigned int TRndCameraState::s_hwDirty = 0;
float TRndCameraState::s_zMatrixOffset = 0.0f;
float TRndCameraState::s_zMin = 0.0f;
float TRndCameraState::s_vpDepthScale = 0.0f;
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
float TRndCameraState::s_vpDepthOffset = 0.0f;

// FUNCTION: SHH 0x11145b60 ??0TRectangle@@QAE@MMMM@Z

#include "Material/RndMaterial.h"
#include "Scene/RndCamera.hpp"

























































// Sets the world, camera, view and projection matrices to identity, the viewport to 640 by 480 with a depth
// range of 0 to 1, and empties the camera stack.
void TRndCameraState::Init() // FUNCTION: SHH 0x11143ab0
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

// Forgets the current camera and empties the camera stack.
void TRndCameraState::Clean() // FUNCTION: SHH 0x11143cd0
{
	s_pCurrentCamera = 0;
	s_ppCurrentCamera = s_ppCameraStack;

}

// Nothing to release: all state is static.
void TRndCameraState::ShutDown() // FUNCTION: SHH 0x11143cf0
{
}

// Recalculates the combined world, view and projection matrices and their transposed copies for the shaders.
void TRndCameraState::Update() // FUNCTION: SHH 0x11143d00
{
	// The precedence groups the view flag alone, so the 4 always passes: the original's quirk.
	if (s_mtxDirty & 2 | 4)
	{
		s_viewProjMtx = TMatrix4x4(s_viewMtx) * s_projMtx;
		Matrix4x4Transpose(&s_shaderProjMtx, &s_projMtx);
		TMatrix4x4 viewMtx(s_viewMtx);
		Matrix4x4Transpose(&s_shaderViewMtx, &viewMtx);
		TMatrix4x4 cameraMtx(s_cameraMtx);
		Matrix4x4Transpose(&s_shaderCameraMtx, &cameraMtx);
		Matrix4x4Transpose(&s_shaderViewProjMtx, &s_viewProjMtx);
	}
	if (!s_bWorldMtxIsIdentity)
	{
		s_worldViewProjMtx = TMatrix4x4(s_worldMtx) * s_viewProjMtx;
		s_worldViewMtx = s_worldMtx * s_viewMtx;
		s_viewProjMatrixWithViewport = s_worldViewProjMtx;
		s_viewProjMatrixWithViewport.rx.x *= s_widthScale;
		s_viewProjMatrixWithViewport.ry.y *= s_heightScale;
		Matrix4x4Transpose(&s_shaderWorldViewProjMtx, &s_worldViewProjMtx);
		Matrix4Inverse(&s_invWorldViewMtx, &s_worldViewMtx);
	}
	else
	{
		s_worldViewMtx = s_viewMtx;
		s_worldViewProjMtx = s_viewProjMtx;
		s_viewProjMatrixWithViewport = s_worldViewProjMtx;
		Matrix4x4Transpose(&s_shaderWorldViewProjMtx, &s_viewProjMtx);
		s_invWorldViewMtx = s_cameraMtx;
	}
	s_worldViewMtx4x4 = TMatrix4x4(s_worldViewMtx);
	Matrix4x4Transpose(&s_shaderWorldViewMtx, &s_worldViewMtx4x4);
	TMatrix4x4 invWorldViewMtx(s_invWorldViewMtx);
	Matrix4x4Transpose(&s_shaderInvWorldViewMtx, &invWorldViewMtx);
	Matrix4x4Transpose(&s_shaderViewProjMatrixWithViewport, &s_viewProjMatrixWithViewport);
	s_mtxDirty &= ~7;























}

// Opens a scene for the current camera: sets target, viewport, matrices and clip planes, clears if asked.
void TRndCameraState::BeginContext(unsigned int defaultClearFlags, bool bEnableAntiAliasing) // FUNCTION: SHH 0x11143ff0
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_GPUPROFILER))
		bEnableAntiAliasing = false;


	TRndDriver::BeginScene(bEnableAntiAliasing);



















	TRndDriver::RenderStates_PushAll();


	TRndMaterial::s_pLastBoneData = 0;
	TRndMaterial::s_lastBoneGroup = 0;


	TRndCamera* pCamera = TRndCameraState::GetCurrent();

	if (pCamera)
	{
		TRndTexture* pCameraBuffer = pCamera->GetRenderTarget();
		TRndTexture* pRenderTarget = pCameraBuffer ? pCameraBuffer : TRndDisplayManager::GetBackBufferRenderTarget();
		TRectangle viewport(0.0f, 0.0f, pRenderTarget->Width(), pRenderTarget->Height());
		float minz, maxz;
		bool bClearMe = false;
		unsigned int clearFlags = defaultClearFlags;


		if (pCamera->m_clearFlags || defaultClearFlags)
		{
			unsigned short currentFrame = TRndDisplayManager::s_currentFrameCount;

			bClearMe = true;

			if (!defaultClearFlags)
			{
				clearFlags = pCamera->m_clearFlags;


				if ((pCamera->m_clearFlags & 0x40) && pCamera->m_clearFrame == currentFrame)
				{
					bClearMe = false;
				}
			}

			pCamera->m_clearFrame = currentFrame;
		}


		if (!bClearMe)
		{
			clearFlags = 0;
		}

		TRndTexture* pDepthTexture = pRenderTarget->m_pSharedDepth;

		if (pRenderTarget->m_flags & 0x40)
		{
			clearFlags |= 1;
			bClearMe = true;
		}

		if (pDepthTexture && (pDepthTexture->m_flags & 0x40))
		{
			clearFlags |= 0x30;
			bClearMe = true;
		}


		if (bClearMe)
		{
			TRndTexture* pDepthTexture = pRenderTarget->m_pSharedDepth;

			if (clearFlags & 1)
				pRenderTarget->SetDiscardFlag();

			if ((clearFlags & 0x10) && pDepthTexture)
				pDepthTexture->SetDiscardFlag();
		}


		SetWorldMtx(NULL);
		SetCameraMtx(pCamera->GetMatrix(), pCamera->GetViewMatrix());
		SetRenderTarget(pRenderTarget, false);


		pCamera->GetDepthMinMax(minz, maxz);

		if (!pCamera->GetViewport(viewport))
		{

			pCamera->SetViewport((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
		}

		SetViewport(viewport, pCamera->IsViewportScissored(), minz, maxz);
		SetProjectionMtx(pCamera->GetProjMatrix());


		TRndDriver::ZBias_Set(pCamera->IsProjector() ? 0.0f : pCamera->GetDepthBias(), pCamera->GetSlopeBias());
		TRndDriver::DepthTest_Set(true, true);
		TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);


		if (bClearMe)
		{
			TColor c = pCamera->GetClearColor();
			c.a = 0;
			TRndDriver::ClearFrameBuffer(clearFlags, c, pCamera->m_clearDepth, pCamera->m_clearStencil);
		}


		for (unsigned char clipPlaneID = 0; clipPlaneID < 6; clipPlaneID++)
		{
			TPlane clipPlane;
			if (pCamera->GetGPUClipPlane(clipPlaneID, clipPlane))
			{
				TVector4 clipPlaneTVector4;

				clipPlaneTVector4.x = clipPlane.n.x;
				clipPlaneTVector4.y = clipPlane.n.y;
				clipPlaneTVector4.z = clipPlane.n.z;
				clipPlaneTVector4.w = -clipPlane.d;


				if (pCamera->IsReflection())
					clipPlaneTVector4 = TVector4(-clipPlaneTVector4.x, -clipPlaneTVector4.y, -clipPlaneTVector4.z, -clipPlaneTVector4.w);


				TMatrix4x4 m = pCamera->GetViewProjMatrix();
				TMatrix4x4 mi;


				TMatrix4x4Methods::BuildInverse(m, mi);

				TMatrix4x4 mit;

				Matrix4x4Transpose(&mit, &mi);


				clipPlaneTVector4 = mit * clipPlaneTVector4;


				TRndDriver::EnableClipPlane(clipPlaneID, clipPlaneTVector4);
			}
			else
				TRndDriver::DisableClipPlane(clipPlaneID);
		}


		TRndDriver::SetInvertCulling(pCamera->IsReflection());
	}
	else
	{
		TRndDriver::SetInvertCulling(false);

		for (unsigned int i = 0; i < 6; i++)
			TRndDriver::DisableClipPlane(i);
	}



}

// Restores the render states that BeginContext saved and closes the scene.
void TRndCameraState::EndContext() // FUNCTION: SHH 0x11144a90
{
	TRndDriver::SetStreamSource(0, 0, 0, 0);
	TRndDriver::SetStreamSource(1, 0, 0, 0);
	TRndDriver::RenderStates_PopAll();
	TRndDriver::EndScene();











}





























































// Clips a viewport to the render target and builds the matrix that corrects the projection, so that the picture
// keeps its place and size. With bScissoredViewport the picture spans the whole target and the viewport only
// shows a part of it. Returns the dirty flags to set, or 0 when nothing had to be clipped.
unsigned int TRndCameraState::GetViewportProjectionFudgeMatrix(TMatrix4x4& fudgeMtx, TRectangle& correctedViewport, const TRectangle& scissorBound, const TRectangle& viewport, const bool bScissoredViewport) // FUNCTION: SHH 0x11144b20
{
	float vpx, vpy, vpw, vph;
	float bufferMinX = scissorBound.x;
	float bufferMaxX = bufferMinX + scissorBound.width;
	float bufferMinY = scissorBound.y;
	float bufferMaxY = bufferMinY + scissorBound.height;
	unsigned int updateFlags = 0;

	vpx = viewport.x;
	vpy = viewport.y;
	vpw = viewport.width;
	vph = viewport.height;

	if (vpx < bufferMinX)
	{
		vpw += vpx;
		vpx = 0.0f;
		updateFlags = 0x41;
	}
	else if (vpx > bufferMaxX)
	{
		vpx = bufferMaxX;
		updateFlags = 0x41;
	}

	if (vpy < bufferMinY)
	{
		vph += vpy;
		vpy = 0.0f;
		updateFlags = 0x41;
	}
	else if (vpy > bufferMaxY)
	{
		vpy = bufferMaxY;
		updateFlags = 0x41;
	}

	if (vpx + vpw > bufferMaxX)
	{
		vpw = bufferMaxX - vpx;
		updateFlags = 0x41;
	}
	if (vpy + vph > bufferMaxY)
	{
		vph = bufferMaxY - vpy;
		updateFlags = 0x41;
	}

	if (vpw < 1.0)
		vpw = 1.0f;
	if (vph < 1.0)
		vph = 1.0f;

	float desiredvpw;
	float desiredvph;
	float desiredvpox;
	float desiredvpoy;
	float actualvpw = (float)(vpw * 0.5);
	float actualvph = (float)(vph * 0.5);
	float actualvox = vpx + actualvpw;
	float actualvoy = vpy + actualvph;

	if (bScissoredViewport)
	{
		desiredvpw = (float)(scissorBound.width * 0.5);
		desiredvph = (float)(scissorBound.height * 0.5);
		desiredvpox = desiredvpw;
		desiredvpoy = desiredvph;
	}
	else
	{
		desiredvpw = (float)(viewport.width * 0.5);
		desiredvph = (float)(viewport.height * 0.5);
		desiredvpox = viewport.x + desiredvpw;
		desiredvpoy = viewport.y + desiredvph;
	}

	float vpScaleX = desiredvpw / actualvpw;
	float vpScaleY = desiredvph / actualvph;
	float vpOffsetX = (desiredvpox / actualvpw) - (actualvox / actualvpw);
	float vpOffsetY = (desiredvpoy / -actualvph) - (actualvoy / -actualvph);

	fudgeMtx.Identity();
	fudgeMtx.rx.x = vpScaleX;
	fudgeMtx.ry.y = vpScaleY;
	fudgeMtx.rl.x = vpOffsetX;
	fudgeMtx.rl.y = vpOffsetY;

	correctedViewport.x = vpx;
	correctedViewport.y = vpy;
	correctedViewport.width = vpw;
	correctedViewport.height = vph;

	return updateFlags;
























































































































}

// Clips the viewport to the render target after either changed, sends it if needed and fits the projection.
void TRndCameraState::UpdateInternal() // FUNCTION: SHH 0x11144f40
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
					s_vpMtxConstants.z = correctedViewport.x + correctedViewport.width / 2.0f;
					s_vpMtxConstants.w = correctedViewport.y + correctedViewport.height / 2.0f;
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

// Sets the part of the depth buffer range (0 to 1) to draw into and sends it with the current viewport.
void TRndCameraState::SetDepthMinMax(const float minz, const float maxz) // FUNCTION: SHH 0x11145340
{
	s_zMin = minz;
	s_zMax = maxz;
	float vpminz = minz;
	float vpmaxz = maxz;
	TRndDriver::SetViewport((int)s_usedViewport.x, (int)s_usedViewport.y, (int)s_usedViewport.width, (int)s_usedViewport.height, vpminz, vpmaxz);
	CalcDepthRangeCoeffs();















}

// Returns the depth range, and the projection's depth scale and offset with that range applied.
void TRndCameraState::GetDepthCoefficients(float& zMul, float& zAdd, float& minz, float& maxz) // FUNCTION: SHH 0x11145410
{
	minz = s_zMin;
	maxz = s_zMax;
	zMul = s_zMatrixScale;
	zAdd = s_zMatrixOffset;






}

// Returns the scale and offset of the depth range alone, without the projection; minz is always 0.1.
void TRndCameraState::GetDepthCoefficientsForDepthTextureRendering(float& zMul, float& zAdd, float& minz, float& maxz) // FUNCTION: SHH 0x11145460
{
	static float s_zMinForDepthTextureRendering = 0.1f; minz = s_zMin;
	maxz = s_zMax;
	zMul = s_vpDepthScale;
	zAdd = s_vpDepthOffset;
	minz = s_zMinForDepthTextureRendering;












}
