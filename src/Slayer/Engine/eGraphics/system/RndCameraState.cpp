#include "RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../../../Standard/PC/StdMathHomogeneousMatrix_pc.hpp"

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


// STUB: SHH 0x11145b60 ??0TRectangle@@QAE@MMMM@Z // The owning unit does not yet emit the four-float rectangle constructor.
static float s_zMinForDepthTextureRendering = 0.1f;





























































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


void TRndCameraState::Clean() // FUNCTION: SHH 0x11143cd0
{
	s_pCurrentCamera = 0;
	s_ppCurrentCamera = s_ppCameraStack;

}


void TRndCameraState::ShutDown() // FUNCTION: SHH 0x11143cf0
{
}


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


void TRndCameraState::SetDepthMinMax(const float minz, const float maxz) // STUB: SHH 0x11145340 // every instruction matches; retail reserves 0x128 bytes of frame, ours 0x174 (the declined inline CalcDepthRangeCoeffs reserves 0x4c more here than in UpdateInternal)
{
	s_zMin = minz;
	s_zMax = maxz;
	float vpminz = minz;
	float vpmaxz = maxz;
	TRndDriver::SetViewport((int)s_usedViewport.x, (int)s_usedViewport.y, (int)s_usedViewport.width, (int)s_usedViewport.height, vpminz, vpmaxz);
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
