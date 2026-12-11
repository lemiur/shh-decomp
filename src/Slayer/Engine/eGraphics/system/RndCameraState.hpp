#ifndef RNDCAMERASTATE_HPP
#define RNDCAMERASTATE_HPP

#include "RndCameraState.h"
#include "../Scene/RndCamera.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../../../Standard/StdMathHomogeneousMatrix.h"








inline TRndCamera* TRndCameraState::GetCurrent()
{
	if (s_pCurrentCamera)
		ASSERTMSG(!s_pCurrentCamera->IsPointLight(), "This is not a valid camera!");
	return (TRndCamera*)s_pCurrentCamera;
}

inline const TRndTexture* TRndCameraState::GetRenderTarget(const int rtIdx) { return TRndDriver::GetRenderTarget(rtIdx); }


inline void TRndCameraState::PushCurrent(TRndCameraBase* pCamera)
{
	ASSERT(s_ppCurrentCamera < (s_ppCameraStack+RND_CAMERA_STACK));


	*s_ppCurrentCamera = s_pCurrentCamera;
	s_ppCurrentCamera++;
	s_pCurrentCamera = pCamera;
}


inline void TRndCameraState::PopCurrent()
{
	ASSERT(s_ppCurrentCamera > s_ppCameraStack);

	s_ppCurrentCamera--;
	s_pCurrentCamera = *s_ppCurrentCamera;
}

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
	TMatrix4x4 temp;
	Matrix4x4Mul(&temp, &s_projMtx, &depthMtx);
	TMatrix4x4 result(temp);
	s_zMatrixScale = result.rz.z;
	s_zMatrixOffset = result.rl.z;
	s_vpDepthScale = zScale;
	s_vpDepthOffset = zOffset;
}

inline void TRndCameraState::SetCameraMtx(const TMatrix4& matrix)
{
	s_cameraMtx = matrix;
	s_viewMtx = matrix;
	s_mtxDirty |= 2;
}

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

inline void TRndCameraState::SetCameraMtx(const TMatrix4& camMatrix, const TMatrix4& viewMatrix)
{
	s_cameraMtx = camMatrix;
	s_viewMtx = viewMatrix;
	s_mtxDirty |= 2;
}

#endif
