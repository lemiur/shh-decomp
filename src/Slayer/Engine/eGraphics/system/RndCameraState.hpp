#ifndef RNDCAMERASTATE_HPP
#define RNDCAMERASTATE_HPP

#include "RndCameraState.h"
#include "../Scene/RndCamera.h"
#include "RndDriver_DX9.hpp"
#include "../../../Standard/StdMathHomogeneousMatrix.h"






// Returns the camera used for drawing, or null when there is none. Asserts when the current entry is a point
// light.
inline TRndCamera* TRndCameraState::GetCurrent()
{
	if (s_pCurrentCamera)
		{ ASSERTMSG(!s_pCurrentCamera->IsPointLight(), "This is not a valid camera!"); }
	return (TRndCamera*)s_pCurrentCamera;
}
// Returns the texture bound as the given colour target (slot 4 is the depth buffer), or null.
inline const TRndTexture* TRndCameraState::GetRenderTarget(const int rtIdx) { return TRndDriver::GetRenderTarget(rtIdx); }

// Makes a camera current and remembers the previous one for PopCurrent; null means drawing without a camera.
inline void TRndCameraState::PushCurrent(TRndCameraBase* pCamera)
{
	ASSERT(s_ppCurrentCamera < (s_ppCameraStack+RND_CAMERA_STACK));


	*s_ppCurrentCamera = s_pCurrentCamera;
	s_ppCurrentCamera++;
	s_pCurrentCamera = pCamera;
}

// Goes back to the camera that was current before the last PushCurrent.
inline void TRndCameraState::PopCurrent()
{
	ASSERT(s_ppCurrentCamera > s_ppCameraStack);

	s_ppCurrentCamera--;
	s_pCurrentCamera = *s_ppCurrentCamera;
}
// Sets the screen area and depth range. A scissored area shows a cut-out of the full-size picture.
inline void TRndCameraState::SetViewport(const TRectangle& vp, const bool bIsScissored, const float minz, const float maxz)
{
	unsigned int hwFlags;
	if (bIsScissored)
	{
		hwFlags = 0x81;
	}
	else
	{
		s_hwDirty &= ~0x80;
		hwFlags = 1;
	}
	s_mtxDirty |= 4;
	s_hwDirty |= hwFlags;
	s_viewport = vp;
	s_zMin = minz;
	s_zMax = maxz;
	UpdateInternal();
	s_widthScale = (float)(1.0 / s_viewport.width);
	s_heightScale = (float)(1.0 / s_viewport.height);
}
// Switches to new render targets if any slot differs; bSetViewport also makes the viewport cover the target.
inline void TRndCameraState::SetRenderTarget(const TRndFrameBuffer& newFrameBuffer, const bool bSetViewport)
{
	for (unsigned int i = 0; i < 5; ++i)
	{
		if (newFrameBuffer.m_buffer[i].m_description != TRndPlatformDriver::m_frameBuffer.m_buffer[i].m_description)
		{
			s_hwDirty |= (1 << (i + 1));
		}
	}
	if (s_hwDirty & 0x3e)
	{
		TRndDriver::SetFrameBuffer(newFrameBuffer);
		unsigned int width, height;
		bool valid = TRndDriver::GetFrameBufferDimension(width, height);
		if (bSetViewport && valid)
		{
			SetViewport(TRectangle(0.0f, 0.0f, (float)width, (float)height), false, 0.0f, 1.0f);
		}
		else
		{
			UpdateInternal();
		}
	}
}
// Sets the matrix from object to world space; null means the identity matrix.
inline void TRndCameraState::SetWorldMtx(const TMatrix4* pMatrix) // FUNCTION: SHH 0x11160380
{
	if (pMatrix)
	{
		s_worldMtx = *pMatrix;
		s_bWorldMtxIsIdentity = false;
		s_mtxDirty |= RND_CAMERA_DIRTY_WORLD_MATRIX;
	}
	else
	{
		if (!s_bWorldMtxIsIdentity)
			s_mtxDirty |= RND_CAMERA_DIRTY_WORLD_MATRIX;
		s_bWorldMtxIsIdentity = true;
	}
}
// Recalculates the depth scale and offset after the projection or the depth range has changed.
inline void TRndCameraState::CalcDepthRangeCoeffs()
{
	float minz = s_zMin;
	float maxz = s_zMax;
	float zScale = (float)(maxz - minz);
	float zOffset = minz;
	TMatrix4x4 depthMtx;
	depthMtx.rx = TVector4(0.0f, 0.0f, 0.0f, 0.0f);
	depthMtx.ry = TVector4(0.0f, 0.0f, 0.0f, 0.0f);
	depthMtx.rz = TVector4(0.0f, 0.0f, zScale, 0.0f);
	depthMtx.rl = TVector4(0.0f, 0.0f, zOffset, 1.0f);

	TMatrix4x4 result = s_projMtx * depthMtx;

	s_zMatrixScale = result.rz.z;
	s_zMatrixOffset = result.rl.z;
	s_vpDepthScale = zScale;
	s_vpDepthOffset = zOffset;
}
// Uses one matrix as both camera and view matrix. That only fits the identity, which the callers pass.
inline void TRndCameraState::SetCameraMtx(const TMatrix4& matrix)
{
	s_cameraMtx = matrix;
	s_viewMtx = matrix;
	s_mtxDirty |= 2;
}
// Sets the projection matrix, adjusted when the viewport is clipped by the target's edge or scissored.
inline void TRndCameraState::SetProjectionMtx(const TMatrix4x4& matrix)
{
	s_mtxDirty |= 4;
	s_baseProjMtx = matrix;
	if (s_hwDirty & 0x2c3)
	{
		UpdateInternal();
	}
	else
	{
		s_projMtx = matrix;
		CalcDepthRangeCoeffs();
	}
}
// Sets the camera's matrix in the world and its inverse, the view matrix.
inline void TRndCameraState::SetCameraMtx(const TMatrix4& camMatrix, const TMatrix4& viewMatrix)
{
	s_cameraMtx = camMatrix;
	s_viewMtx = viewMatrix;
	s_mtxDirty |= 2;
}

#endif
