#ifndef RNDCAMERASTATE_HPP
#define RNDCAMERASTATE_HPP

#include "RndCameraState.h"
#include "../Scene/RndCamera.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"









inline TRndCamera* TRndCameraState::GetCurrent()
{
	if (s_pCurrentCamera)
		ASSERTMSG(!s_pCurrentCamera->IsPointLight(), "This is not a valid camera!");
	return (TRndCamera*)s_pCurrentCamera;
}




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

inline void TRndCameraState::SetWorldMtx(const TMatrix4* pMatrix) // STUB: SHH 0x11160380 // The owning unit does not yet emit the inline world-matrix setter.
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

#endif
