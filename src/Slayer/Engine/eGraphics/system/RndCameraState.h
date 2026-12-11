#ifndef RNDCAMERASTATE_H
#define RNDCAMERASTATE_H

#include "../../../Standard/StdMathMatrix.h"

#define RND_CAMERA_STACK 8

struct TRndCameraBase;
struct TRndTexture;
struct TMatrix4;
struct TMatrix4x4;
struct TVector4;
struct TRectangle;
struct TRndFrameBuffer;
struct TRndCamera;
struct TRndCameraState
{
private:
	static TRndCameraBase* s_ppCameraStack[RND_CAMERA_STACK];
	static TRndCameraBase** s_ppCurrentCamera;
	static TRndCameraBase* s_pCurrentCamera;
	static TRndTexture* s_pSavedRenderTarget;
	static unsigned int s_mtxDirty;
	static bool s_bWorldMtxIsIdentity;
	static TMatrix4 s_worldMtx;
	static TMatrix4 s_cameraMtx;
	static TMatrix4 s_viewMtx;
	static TMatrix4x4 s_baseProjMtx;
	static TMatrix4x4 s_viewProjMtx;
	static TMatrix4 s_worldViewMtx;
	static TMatrix4x4 s_worldViewMtx4x4;
	static TMatrix4 s_invWorldViewMtx;
	static TMatrix4x4 s_worldViewProjMtx;
	static TMatrix4x4 s_viewProjMatrixWithViewport;
	static TMatrix4x4 s_shaderCameraMtx;
	static TMatrix4x4 s_shaderViewMtx;
	static TMatrix4x4 s_shaderInvWorldViewMtx;
	static TMatrix4x4 s_shaderWorldViewMtx;
	static TMatrix4x4 s_shaderProjMtx;
	static TMatrix4x4 s_shaderViewProjMtx;
	static TMatrix4x4 s_shaderWorldViewProjMtx;
	static TMatrix4x4 s_shaderViewProjMatrixWithViewport;
	static TVector4 s_vpMtxConstants;
	static float s_vpDepthScale;
	static float s_vpDepthOffset;
	static TMatrix4x4 s_viewportFudgeMtx;
	static TMatrix4x4 s_projMtx;
	static TRectangle s_usedViewport;
	static TRectangle s_viewport;
	static TRectangle s_scissor;
	static float s_widthScale;
	static float s_heightScale;
	static unsigned int s_hwDirty;
	static float s_zMatrixScale;
	static float s_zMatrixOffset;
	static float s_zMin;
	static float s_zMax;
	static void Update();
	static void UpdateInternal();
	static void CalcDepthRangeCoeffs();
public:
	static void SetWorldMtx(const TMatrix4* pMatrix);
	static void SetCameraMtx(const TMatrix4& matrix);
	static void SetCameraMtx(const TMatrix4& camMatrix, const TMatrix4& viewMatrix);
	static void SetProjectionMtx(const TMatrix4x4& matrix);
	static void SetScissorBounds(const TRectangle&);
	static void SetViewport(const TRectangle& vp, const bool bIsScissored, const float minz, const float maxz);
	static void SetRenderTarget(const TRndFrameBuffer& newFrameBuffer, const bool bSetViewport);
	static void SetDepthMinMax(const float minz, const float maxz);
	static const TMatrix4& GetCameraMatrix() { return s_cameraMtx; }
	static const TMatrix4& GetViewMatrix() { return s_viewMtx; }
	static const TMatrix4& GetInvWorldViewMatrix();
	static const TMatrix4& GetWorldViewMatrix();
	static const TMatrix4x4& GetWorldViewProjMatrix()
	{
		if (s_mtxDirty)
			Update();
		return s_worldViewProjMtx;
	}
	static const TMatrix4x4& GetProjectionMatrix() { return s_baseProjMtx; }
	static const TMatrix4x4& GetScreenMatrix();
	static const TMatrix4x4& GetScreenViewportMatrix();
	static const TRectangle& GetViewport() { return s_viewport; }
	static const TRectangle& GetHardwareViewport();
	static const TVector4& GetViewportConstants() { return s_vpMtxConstants; }
	static const TMatrix4x4& GetShaderCameraMatrix() { if (s_mtxDirty) Update(); return s_shaderCameraMtx; }
	static const TMatrix4x4& GetShaderViewMatrix() { if (s_mtxDirty) Update(); return s_shaderViewMtx; }
	static const TMatrix4x4& GetShaderViewProjMatrix();
	static const TMatrix4x4& GetShaderInvWorldViewMatrix() { if (s_mtxDirty) Update(); return s_shaderInvWorldViewMtx; }
	static const TMatrix4x4& GetShaderWorldViewMatrix() { if (s_mtxDirty) Update(); return s_shaderWorldViewMtx; }
	static const TMatrix4x4& GetShaderScreenMatrix() { if (s_mtxDirty) Update(); return s_shaderWorldViewProjMtx; }
	static const TMatrix4x4& GetShaderScreenViewportMatrix() { if (s_mtxDirty) Update(); return s_shaderViewProjMatrixWithViewport; }
	static const TMatrix4x4& GetShaderProjMatrix() { if (s_mtxDirty) Update(); return s_shaderProjMtx; }
	static const TRndTexture* GetRenderTarget(const int);
	static const TRndTexture* GetDepthTarget();
	static void GetDepthCoefficients(float& zMul, float& zAdd, float& minz, float& maxz);
	static void GetDepthCoefficientsForDepthTextureRendering(float& zMul, float& zAdd, float& minz, float& maxz);
	static void GetDepthMinMax(float& minz, float& maxz) { minz = s_zMin; maxz = s_zMax; }
	static unsigned int GetViewportProjectionFudgeMatrix(TMatrix4x4& fudgeMtx, TRectangle& correctedViewport, const TRectangle& scissorBound, const TRectangle& viewport, const bool bScissoredViewport);
	static void Init();
	static void Clean();
	static void ShutDown();
	static TRndCameraBase* GetCurrentBase() { return s_pCurrentCamera; }
	static TRndCamera* GetCurrent();
	static void PushCurrent(TRndCameraBase* pCamera);
	static void PopCurrent();
	static void BeginContext(unsigned int defaultClearFlags, bool bEnableAntiAliasing);
	static void EndContext();
};
enum eRndCameraMatrixDirty
{
	RND_CAMERA_DIRTY_WORLD_MATRIX = 1
};

#endif
