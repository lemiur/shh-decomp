#include "RenderAPI.h"
#include "Scene/RndCamera.hpp"
#include "Scene/RndScene.h"
#include "StdDynArray.hpp"
#include "System/RndDisplayManager.h"
#include "System/RndMemory.h"
// path: Slayer\Engine\eGraphics\scene\RndCamera.cpp
TRndCamera* TRndCamera::s_pCurrentCamera; // GLOBAL: SHH 0x11e06b94
int TRndCamID::s_id; // GLOBAL: SHH 0x11e06b98
static TRndStructPool<TRndCamID> s_IDPool; // GLOBAL: SHH 0x11e06bcc
static TRndStructPool<TRndCamera> s_clonedCameras; // GLOBAL: SHH 0x11e06bbc
static TArray<TRndCamera*> s_deferredCameraDeleteList; // GLOBAL: SHH 0x11e06b9c
#include "../ViewportFX/RndVFXHeatHaze.h"
#include "../ViewportFX/RndVFXMotionBlur.h"
#include "../ViewportFX/RndVFXCinemaFilters.h"
#include "../ViewportFX/RndVFXDepthOfField.h"
#include "../ViewportFX/RndVFXFog.h"
#include <math.h>
#include <new>
#include "../system/rndDeviceManager.h"
#include "../material/RndTexture.h"
#include "./PC/StdMathMatrix_pc.hpp"














// Creates the pools for 128 camera IDs and 8 cloned cameras.
void TRndCamID::Init() // FUNCTION: SHH 0x110de3a0
{
	s_id = 0;
	s_IDPool.Init(128, RND_STRUCTPOOLFLAG_ALLOWARRAYBACKDOOR);
	s_clonedCameras.Init(8, 0);



}

// Frees the pools of camera IDs and cloned cameras.
void TRndCamID::Shutdown() // FUNCTION: SHH 0x110de3e0
{
	s_IDPool.Shutdown();
	s_clonedCameras.Shutdown();
}

// Returns the camera that uses the given ID.
TRndCameraBase* TRndCamID::GetCameraFromID(int id) // FUNCTION: SHH 0x110de400
{
	return s_IDPool[id].m_pCamera;
}

// Starts at the world origin with clip planes at 1 and 65536 units, using depths from 0 to 0.9.
TRndCameraBase::TRndCameraBase() // FUNCTION: SHH 0x110de420
{
	m_matrix.Identity();
	m_viewMatrix.Identity();
	m_projection.m_near = 1.0f;
	m_projection.m_far = 65536.0f;
	m_projection.m_minz = 0.0f;
	m_projection.m_maxz = 0.9f;
	m_bIsDirty = true;
	m_dependencyFlags = 0;
	m_usageFlags = 0;
	m_pCamID = 0;
	m_pOwner = 0;
	m_bIsSynchronized = false;


}

// Creates a camera that draws to the back buffer, clears nothing and has no effects or extra clip planes.
TRndCamera::TRndCamera(unsigned short camUsageFlags) // FUNCTION: SHH 0x110de590
{
	SetCamUsage(camUsageFlags);

	m_vfx[RND_CAMFXPASS_PRE].Reset();
	m_vfx[RND_CAMFXPASS_POST].Reset();

	m_pRenderBuffer = 0;
	m_depthBias = 0.0f;
	m_slopeBias = 0.0f;
	m_clearFrame = static_cast<unsigned short>(-1);
	m_textureViewport.x = 0.0f;
	m_textureViewport.y = 0.0f;
	m_textureViewport.width = 1.0f;
	m_textureViewport.height = 1.0f;
	m_viewport.x = 0.0f;
	m_viewport.y = 0.0f;
	m_viewport.width = 0.0f;
	m_viewport.height = 0.0f;
	m_vpDepthScale = 1.0f;
	m_vpDepthOffset = 0.0f;

	m_frustumHull.InitPlanesAndVertices(6, m_clipPlanes, 0, 0);
	m_frustumHull.m_pVertices = m_frustumPoints;
	m_frustumHull.m_numVertices = 8;

	m_gpuClipPlaneMask = 0;

	SetClearFunction(0, TColor(0U), 1.0f, 0);
	SetDepthRange(m_projection.m_minz, m_projection.m_maxz);
}

// Gives the camera's ID back to the pool.
TRndCameraBase::~TRndCameraBase() // FUNCTION: SHH 0x110de830
{
	ReleaseID();
}

// Releases only the camera ID, through the base class. Effects still attached keep their list entries.
TRndCamera::~TRndCamera() // FUNCTION: SHH 0x110de890
{
}

// Queues the camera for deletion at the next synchronisation. Must not be used for the cameras of lights.
void TRndCamera::MarkForDeletion() // FUNCTION: SHH 0x110de8b0
{
	ASSERTMSG(((m_usageFlags & RND_CAMUSAGE_PROJECTOR)==0) && ((m_usageFlags & RND_CAMUSAGE_POINTLIGHT)==0), "Cannot call this Delete for lights!");

	s_deferredCameraDeleteList.Add(this);
}

// Deletes the cameras queued by MarkForDeletion after taking them out of this thread's scene lists. Their
// clones would be freed too, but no camera ever gets one.
void TRndCamera::DeleteDeferredCameras() // FUNCTION: SHH 0x110de980
{
	for (unsigned int i = 0; i < s_deferredCameraDeleteList.Length(); ++i)
	{
		TRndCamera* pDeadCamera = s_deferredCameraDeleteList.At(i);
		TRndCamera* pClone = static_cast<TRndCamera*>(pDeadCamera->m_pOwner);
		if (pClone)
		{
			pClone->m_pOwner = 0;
			s_clonedCameras.Free(pClone);
		}
		unsigned short numLists = TRndScene::GetNumActiveLists();
		for (unsigned short j = 0; j < numLists; ++j)
		{
			if (TRndScene::IsListOwnedByThisThread(j))
			{
				TRndSceneList* pList = TRndScene::GetSceneList(j);
				pList->RemoveCamera(pDeadCamera);
			}
		}
		if (s_pCurrentCamera == pDeadCamera)
		{
			s_pCurrentCamera = 0;
		}
		delete pDeadCamera;
	}
	s_deferredCameraDeleteList.Clear();








}

// Sets the usage flags and resets the view: 2 units high for a 2D camera, 90 degrees at 4:3 otherwise.
void TRndCamera::SetCamUsage(unsigned short camUsageFlags) // FUNCTION: SHH 0x110deaa0
{
	if (camUsageFlags & RND_CAMERA_2D)
	{
		m_projection.m_fov = 2.0f;
		m_projection.m_aspect = 1.0f;
	}
	else
	{
		m_projection.m_fov = 1.57079632679f;
		m_projection.m_aspect = 0.75f;
	}
	m_usageFlags = static_cast<unsigned char>(camUsageFlags);
	m_bIsDirty = true;

}

// Sets the vertical field of view in radians; for a 2D camera it is the height of the view in units.
void TRndCameraBase::_SetFOV(const float fov) // FUNCTION: SHH 0x110deb20
{
	if (m_projection.m_fov != fov)
	{
		m_projection.m_fov = fov;
		m_bIsDirty = true;
	}
}

// Sets the screen rectangle. Only the first one also sets the aspect ratio, and only if none was set before.
void TRndCamera::SetViewport(const TRectangle& dimensions) // FUNCTION: SHH 0x110deb70
{
	m_viewport = dimensions;
	if (!(m_dependencyFlags & 1))
	{
		SetAspectRatio(dimensions.height / dimensions.width);
	}
	m_dependencyFlags |= 2;


}

// Sets the part of the texture (0 to 1) that the projected texture coordinates cover.
void TRndCamera::SetTextureViewport(const TRectangle& dimensions) // FUNCTION: SHH 0x110debf0
{
	m_textureViewport = dimensions;
	m_bIsDirty = true;

}

// Sets the aspect ratio as height divided by width. Later viewports no longer change it.
void TRndCameraBase::_SetAspectRatio(const float aspectRatio) // FUNCTION: SHH 0x110dec30
{
	if (m_projection.m_aspect != aspectRatio)
	{
		m_projection.m_aspect = aspectRatio;
		m_bIsDirty = true;
	}
	m_dependencyFlags |= 1;

}

// Sets the distance to the near clip plane. Asserts if it is less than 1 unit.
void TRndCameraBase::_SetNearClip(const float innear) // FUNCTION: SHH 0x110dec90
{
	if (m_projection.m_near != innear)
	{
		m_projection.m_near = innear;
		m_bIsDirty = true;
	}

	ASSERT(m_projection.m_near >= 1.0f);
}

// Sets the range of the depth buffer that this camera writes, between 0 and 1.
void TRndCamera::SetDepthRange(const float minz, const float maxz) // FUNCTION: SHH 0x110ded10
{
	m_projection.m_minz = minz;
	m_projection.m_maxz = maxz;
	float hwMinz = minz;
	float hwMaxz = maxz;
	m_vpDepthScale = hwMaxz - hwMinz;
	m_vpDepthOffset = hwMinz;

















}

// Sets which buffers the camera clears before it draws, and the colour, depth and stencil values to use.
void TRndCamera::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil) // FUNCTION: SHH 0x110ded80
{
	m_clearFlags = flags;
	m_clearColour = colour;
	m_clearDepth = depth;
	m_clearStencil = stencil;
}

// Changes the clear colour and leaves the other clear settings alone.
void TRndCamera::SetClearColor(const TColor colour) // FUNCTION: SHH 0x110dedd0
{
	m_clearColour = colour;
}

// Places the camera at orig, looking at target with +Y up, or with +Z up when it looks straight up or down.
void TRndCameraBase::_SetLookAtMatrix(const TVector& orig, const TVector& target) // FUNCTION: SHH 0x110dedf0
{
	m_bIsDirty = true;
	TMatrix4& viewMtx = m_matrix;
	TVector z;
	z = target - orig;
	z.Normalize();
	TVector y;
	if ((z.y < 0.0 ? -z.y : z.y) >= 0.99999f)
		y.Set(0.0f, 0.0f, 1.0f);
	else
		y.Set(0.0f, 1.0f, 0.0f);
	TVector x;
	x = Cross(y, z);
	x.Normalize();
	y = Cross(z, x);

	viewMtx = TMatrix4(x, y, z, orig);
}

// Sets the distance to the far clip plane.
void TRndCameraBase::_SetFarClip(const float infar) // FUNCTION: SHH 0x110df060
{
	if (m_projection.m_far != infar)
	{
		m_projection.m_far = infar;
		m_bIsDirty = true;
	}

}

// Takes a camera ID from the pool and shares it with the owner, if any. Asserts when the pool is empty.
void TRndCameraBase::AllocID() // FUNCTION: SHH 0x110df0b0
{
	m_pCamID = s_IDPool.Alloc();

	ASSERTMSG(m_pCamID, "Too many cameras!");

	m_pCamID->m_pCamera = this;

	TRndCameraBase* pOriginal = m_pOwner;

	if (pOriginal)
	{
		ASSERT(!pOriginal->m_pCamID);


		pOriginal->m_pCamID = m_pCamID;
	}
}

// Returns the camera's ID to the pool and also clears the owner's copy of it.
void TRndCameraBase::ReleaseID() // FUNCTION: SHH 0x110df210
{
	TRndCameraBase* pOwner = m_pOwner;
	if (pOwner && pOwner->m_pCamID)
	{
		s_IDPool.Free(pOwner->m_pCamID);
		pOwner->m_pCamID = 0;
		m_pCamID = 0;
	}
	s_IDPool.Free(m_pCamID);
	m_pCamID = 0;


}

// Turns on one of the extra clip planes that the graphics card applies, and sets its plane.
void TRndCamera::EnableGPUClipPlane(unsigned char clipPlaneID, const TPlane& plane) // FUNCTION: SHH 0x110df290
{
	m_gpuClipPlaneMask |= (1U << clipPlaneID);
	m_gpuClipPlanes[clipPlaneID] = plane;
}

// Turns off one of the extra clip planes.
void TRndCamera::DisableGPUClipPlane(unsigned char clipPlaneID) // FUNCTION: SHH 0x110df2f0
{
	m_gpuClipPlaneMask &= ~(1U << clipPlaneID);
}

// Copies an extra clip plane into plane. Returns false, and leaves plane alone, if it is turned off.
bool TRndCamera::GetGPUClipPlane(unsigned char clipPlaneID, TPlane& plane) // FUNCTION: SHH 0x110df320
{
	if (m_gpuClipPlaneMask & (1U << clipPlaneID))
	{
		plane = m_gpuClipPlanes[clipPlaneID];
		return true;
	}
	else
	{
		return false;
	}
}
void TRndCamera::Update() // FUNCTION: SHH 0x110df380
{
	ASSERTMSG(m_projection.m_near < m_projection.m_far, TErrorString("Invalid camera data! Near %f, Far %f\n", m_projection.m_near, m_projection.m_far));


	Matrix4Inverse(&m_viewMatrix, &m_matrix);





	float xScale, yScale;
	if (!(m_usageFlags & 0x10))
		BuildProjectionMatrix(xScale, yScale);
	else
	{



		float tmpYScale = static_cast<float>(m_projection.m_fov * 0.5);

		if (!(m_usageFlags & RND_CAMERA_UNK8) && !(m_usageFlags & RND_CAMERA_2D))
		{
			tmpYScale = static_cast<float>(tan(tmpYScale));
		}



		float tmpXScale = static_cast<float>(tmpYScale / m_projection.m_aspect);

		xScale = tmpXScale;
		yScale = tmpYScale;
	}




	TMatrix4x4 viewMtx4x4(m_viewMatrix);
	m_viewProjMatrix = viewMtx4x4 * m_projMatrix;
	Matrix4x4Transpose(&m_transViewProjMatrix, &m_viewProjMatrix);




	{
		float halfWidth = static_cast<float>(m_textureViewport.width * 0.5);
		float halfHeight = static_cast<float>(m_textureViewport.height * 0.5);

		TMatrix4x4 textureMatrix;
		textureMatrix.rx = TVector4(halfWidth, 0.0f, 0.0f, 0.0f);


		textureMatrix.ry = TVector4(0.0f, -halfHeight, 0.0f, 0.0f);




















		float depthOffset = m_vpDepthOffset;

		if (!(m_usageFlags & RND_CAMERA_2D))
		{
			static float s_perspBiasEpsilon = 0.00002f;
			depthOffset -= GetDepthBias() * s_perspBiasEpsilon;
		}
		else
		{
			const float maxDepth = 16777215.0f;
			float depthDeltaPerWorldUnit = static_cast<float>(maxDepth / (m_projection.m_far - m_projection.m_near));
			static float s_orthoBiasEpsilon = 0.25f;
			const float bias = static_cast<float>(GetDepthBias() * depthDeltaPerWorldUnit * s_orthoBiasEpsilon);
			depthOffset -= bias / maxDepth;
		}




		textureMatrix.rz = TVector4(0.0f, 0.0f, m_vpDepthScale, 0.0f);
		textureMatrix.rl = TVector4(m_textureViewport.x + halfWidth, m_textureViewport.y + halfHeight, depthOffset, 1.0f);


		TMatrix4x4 screenMatrix = m_projMatrix * textureMatrix;
		m_shaderTextureProjMatrix = screenMatrix;
		TMatrix4x4 projectedTextureMatrix = viewMtx4x4 * screenMatrix;


		Matrix4x4Transpose(&m_shaderTextureMatrix, &projectedTextureMatrix);
	}







	m_bIsDirty = false;


	BuildClipPlanesAndFrustumBox(xScale, yScale);
}

// Builds the projection matrix from the field of view, aspect ratio and clip planes. xScale and yScale receive
// half the width and height of the view (at distance 1 for a perspective camera).
void TRndCamera::BuildProjectionMatrix(float& xScale, float& yScale) // FUNCTION: SHH 0x110dfae0
{
	float Q1 = 1.0f;
	float Q2 = 0.0f;
	float tmpYScale = static_cast<float>(m_projection.m_fov * 0.5);
	unsigned short bIsOrthogonal = m_usageFlags & RND_CAMERA_2D;

	if (!(m_usageFlags & RND_CAMERA_UNK8))
	{
		if (bIsOrthogonal)
		{
			Q1 = static_cast<float>(1.0 / (m_projection.m_far - m_projection.m_near));
			Q2 = static_cast<float>(m_projection.m_near / (m_projection.m_near - m_projection.m_far));
		}
		else
		{
			tmpYScale = static_cast<float>(tan(tmpYScale));
			Q1 = static_cast<float>(m_projection.m_far / (m_projection.m_far - m_projection.m_near));
			Q2 = static_cast<float>(-Q1 * m_projection.m_near);
		}
	}

	float tmpXScale = static_cast<float>(tmpYScale / m_projection.m_aspect);

	m_projMatrix.Identity();
	m_projMatrix.rx.x = static_cast<float>(m_projection.m_aspect / tmpYScale);
	m_projMatrix.ry.y = static_cast<float>(1.0 / tmpYScale);

	if (!bIsOrthogonal)
	{
		m_projMatrix.rz.w = 1.0f;
		m_projMatrix.rl.w = 0.0f;
	}

	m_projMatrix.rz.z = Q1;
	m_projMatrix.rl.z = Q2;

	xScale = tmpXScale;
	yScale = tmpYScale;

















}


// Builds the six frustum planes in world space, facing outwards, in the order left, right, top, bottom, far,
// near. The side planes are flipped for reflection cameras, whose matrix is mirrored.
void TRndCameraBase::BuildClipPlanes(TPlane* pClipPlanes, const float xScale, const float yScale, const float nearScale, const float farScale) // FUNCTION: SHH 0x110dfd00
{
	TMatrix4 tmpMtxNoTrans(m_matrix);
	tmpMtxNoTrans.rl.x = 0.0f;
	tmpMtxNoTrans.rl.y = 0.0f;
	tmpMtxNoTrans.rl.z = 0.0f;

	TVector origin;
	origin = m_matrix.rl;
	TVector leftABC, rightABC, topABC, bottomABC;
	float leftD, rightD, topD, bottomD;

	if (m_usageFlags & RND_CAMERA_2D)
	{
		leftABC = tmpMtxNoTrans * TVector(-1.0f, 0.0f, 0.0f);
		rightABC = tmpMtxNoTrans * TVector(1.0f, 0.0f, 0.0f);
		topABC = tmpMtxNoTrans * TVector(0.0f, 1.0f, 0.0f);
		bottomABC = tmpMtxNoTrans * TVector(0.0f, -1.0f, 0.0f);

		TVector someLeftPoint = origin + leftABC * xScale;
		TVector someRightPoint = origin + rightABC * xScale;
		TVector someTopPoint = origin + topABC * yScale;
		TVector someBottomPoint = origin + bottomABC * yScale;

		leftD = someLeftPoint ^ leftABC;
		rightD = someRightPoint ^ rightABC;
		topD = someTopPoint ^ topABC;
		bottomD = someBottomPoint ^ bottomABC;

		m_frustumHull.m_planeFlags |= 8;
	}
	else
	{
		TVector p1 = tmpMtxNoTrans * TVector(xScale, yScale, 1.0f);
		TVector p2 = tmpMtxNoTrans * TVector(-xScale, yScale, 1.0f);
		TVector p3 = tmpMtxNoTrans * TVector(xScale, -yScale, 1.0f);
		TVector p4 = tmpMtxNoTrans * TVector(-xScale, -yScale, 1.0f);

		leftABC = Cross(p4, p2);
		leftABC.Normalize();
		leftD = origin ^ leftABC;

		rightABC = Cross(p1, p3);
		rightABC.Normalize();
		rightD = origin ^ rightABC;

		topABC = Cross(p2, p1);
		topABC.Normalize();
		topD = origin ^ topABC;

		bottomABC = Cross(p3, p4);
		bottomABC.Normalize();
		bottomD = origin ^ bottomABC;
	}
	TVector nearABC, farABC;
	nearABC = tmpMtxNoTrans * TVector(0.0f, 0.0f, -1.0f);
	farABC = tmpMtxNoTrans * TVector(0.0f, 0.0f, 1.0f);

	TVector someNearPoint = origin + farABC * nearScale;
	TVector someFarPoint = origin + farABC * farScale;

	float nearD = someNearPoint ^ nearABC;
	float farD = someFarPoint ^ farABC;

	pClipPlanes[0] = TPlane(leftABC, leftD);
	pClipPlanes[1] = TPlane(rightABC, rightD);
	pClipPlanes[2] = TPlane(topABC, topD);
	pClipPlanes[3] = TPlane(bottomABC, bottomD);
	pClipPlanes[5] = TPlane(nearABC, nearD);
	pClipPlanes[4] = TPlane(farABC, farD);

	if (IsReflection())
	{
		pClipPlanes[0] = -pClipPlanes[0];
		pClipPlanes[1] = -pClipPlanes[1];
		pClipPlanes[2] = -pClipPlanes[2];
		pClipPlanes[3] = -pClipPlanes[3];
	}


















}

// Rebuilds the culling planes and frustum corners, with the near plane moved out by 0.05 units.
void TRndCamera::BuildClipPlanesAndFrustumBox(const float xScale, const float yScale) // FUNCTION: SHH 0x110e0910
{
	BuildClipPlanes(m_clipPlanes, xScale, yScale, m_projection.m_near + 0.05f, m_projection.m_far);
	BuildFrustumBox(m_projection.m_near + 0.05f, m_projection.m_far, m_frustumPoints);








}

// Computes the eight world-space corners of the view between two distances: four on the near side, then four on
// the far side, each in the order bottom left, top left, top right, bottom right.
void TRndCamera::BuildFrustumBox(const float nearPlane, const float farPlane, TVector* pBox) // FUNCTION: SHH 0x110e09b0
{
	if (m_bIsDirty)
		Update();

	const float recipXScale = static_cast<float>(1.0 / m_projMatrix.rx.x);
	const float recipYScale = static_cast<float>(1.0 / m_projMatrix.ry.y);

	float xNear, yNear, xFar, yFar;

	if (!(m_usageFlags & RND_CAMERA_2D))
	{
		xNear = static_cast<float>(nearPlane * recipXScale);
		yNear = static_cast<float>(nearPlane * recipYScale);
		xFar = static_cast<float>(farPlane * recipXScale);
		yFar = static_cast<float>(farPlane * recipYScale);
	}
	else
	{
		xNear = recipXScale;
		yNear = recipYScale;
		xFar = recipXScale;
		yFar = recipYScale;
	}

	TVector p1(-xNear, -yNear, nearPlane);
	TVector p2(-xNear, yNear, nearPlane);
	TVector p3(xNear, yNear, nearPlane);
	TVector p4(xNear, -yNear, nearPlane);

	TVector p5(-xFar, -yFar, farPlane);
	TVector p6(-xFar, yFar, farPlane);
	TVector p7(xFar, yFar, farPlane);
	TVector p8(xFar, -yFar, farPlane);

	pBox[0] = m_matrix * p1;
	pBox[1] = m_matrix * p2;
	pBox[2] = m_matrix * p3;
	pBox[3] = m_matrix * p4;
	pBox[4] = m_matrix * p5;
	pBox[5] = m_matrix * p6;
	pBox[6] = m_matrix * p7;
	pBox[7] = m_matrix * p8;



}

// Converts a world position to pixels in the viewport. Returns false, and leaves screenPoint alone, if the
// position is outside the view, unless ignoreFrustrum is set.
bool TRndCamera::ProjectWorld2Screen(TVector2& screenPoint, const TVector& worldPoint, const bool ignoreFrustrum) // FUNCTION: SHH 0x110e1080
{
	if (m_bIsDirty)
		Update();

	if (ignoreFrustrum || m_frustumHull.TestPoint(worldPoint) == VISIBILITY_FULL)
	{
		TRectangle viewport;
		if (m_dependencyFlags & 2)
		{
			viewport = m_viewport;
		}
		else
		{
			TRndTexture* pTex = m_pRenderBuffer;
			if (pTex)
			{
				viewport = TRectangle(0.0f, 0.0f, static_cast<float>(pTex->Width()), static_cast<float>(pTex->Height()));
			}
			else
			{
				viewport.x = 0.0f;
				viewport.y = 0.0f;
				TRndDeviceManager::GetDisplayResolution(viewport.width, viewport.height, 0);
			}
		}

		TVector4 finalVec = m_viewProjMatrix * TVector4(worldPoint.x, worldPoint.y, worldPoint.z, 1.0f);
		float invW = static_cast<float>(1.0 / finalVec.w);
		float halfW = static_cast<float>(viewport.width * 0.5);
		float halfH = static_cast<float>(viewport.height * 0.5);
		float centerX = static_cast<float>(viewport.x + halfW);
		float centerY = static_cast<float>(viewport.y + halfH);
		screenPoint.x = static_cast<float>(finalVec.x * halfW * invW + centerX);
		screenPoint.y = static_cast<float>(centerY - finalVec.y * halfH * invW);
		return true;
	}
	return false;
}

// Converts a pixel position to a world position at the given distance in front of the camera, or on the near
// clip plane if clipNearDepth is set.
void TRndCamera::ProjectScreen2World(TVector& worldPoint, const TVector2& screenPoint, const bool clipNearDepth, const float depth) // FUNCTION: SHH 0x110e1330
{
	if (m_bIsDirty)
		Update();

	float z;
	if (clipNearDepth)
		z = m_projection.m_near;
	else
		z = depth;

	TRectangle viewport;
	if (m_dependencyFlags & 2)
	{
		viewport = m_viewport;
	}
	else
	{
		TRndTexture* pTex = m_pRenderBuffer;
		if (pTex)
		{
			viewport = TRectangle(0.0f, 0.0f, static_cast<float>(pTex->Width()), static_cast<float>(pTex->Height()));
		}
		else
		{
			viewport.x = 0.0f;
			viewport.y = 0.0f;
			TRndDeviceManager::GetDisplayResolution(viewport.width, viewport.height, 0);
		}
	}

	float halfW = static_cast<float>(viewport.width * 0.5);
	float halfH = static_cast<float>(viewport.height * 0.5);
	float centerX = static_cast<float>(viewport.x + halfW);
	float centerY = static_cast<float>(viewport.y + halfH);

	TVector camPos;
	camPos.x = static_cast<float>((screenPoint.x - centerX) * z / (halfW * m_projMatrix.rx.x));
	camPos.y = static_cast<float>((centerY - screenPoint.y) * z / (halfH * m_projMatrix.ry.y));
	camPos.z = z;
	worldPoint = m_matrix * camPos;
}
// Returns true if the first effect has to be drawn after the second; the effect type sets the order.
static bool CompareVFXLinks(TRndVFXLink* pLink0, TRndVFXLink* pLink1) // FUNCTION: SHH 0x110e16e0 static CompareVFXLinks
{


	ASSERT(pLink0 != NULL);
	ASSERT(pLink1 != NULL);
	if (static_cast<unsigned int>(pLink0->m_pFX->m_type) > static_cast<unsigned int>(pLink1->m_pFX->m_type))
		return true;
	else
		return false;
}

// Adds an effect in drawing order, sorted by its type. Does nothing if the effect is already in the list.
void TRndCameraVFX::AddVisualFX(TRndVFX* pFX) // FUNCTION: SHH 0x110e15d0
{
	TRndVFXLink* pLink = m_pVFX;
	while (pLink)
	{
		if (pLink->m_pFX == pFX)
			break;
		pLink = pLink->m_pNext;
	}

	if (!pLink)
	{
		TRndVFXLink* pNewLink = TRndVFXLink::Alloc(pFX);
		TRndVFXLink* pCurrent = m_pVFX;
		TRndVFXLink* pPrevious = pNewLink;
		bool bWasAdded = false;

		while (pCurrent)
		{
			if (CompareVFXLinks(pCurrent, pNewLink))
			{
				if (pPrevious != pNewLink)
					pPrevious->m_pNext = pNewLink;
				else if (pPrevious == pNewLink)
					m_pVFX = pNewLink;
				pNewLink->m_pNext = pCurrent;
				pPrevious = pCurrent;
				bWasAdded = true;
				break;
			}
			pPrevious = pCurrent;
			pCurrent = pCurrent->m_pNext;
		}

		while (pCurrent)
		{
			pPrevious = pCurrent;
			pCurrent = pCurrent->m_pNext;
		}

		if (!bWasAdded)
		{
			pPrevious = pNewLink;
			*m_ppVFX = pPrevious;
		}

		m_ppVFX = &pPrevious->m_pNext;
	}


















}



// Returns the first effect of the given type in a pass, or null if there is none.
TRndVFX* TRndCamera::GetVisualFX(TRndVFXType vfxType, const eFXPassType pass) // FUNCTION: SHH 0x110e1760
{
	TRndCameraVFX* pFXQueue = &m_vfx[pass];
	TRndVFXLink* pLink = pFXQueue->m_pVFX;
	while (pLink)
	{
		if (pLink->m_pFX->GetType() == vfxType)
		{
			return pLink->m_pFX;
		}
		pLink = pLink->m_pNext;
	}
	return 0;

}


// Takes an effect out of both passes. The effect itself is not deleted.
void TRndCamera::RemoveVisualFX(const TRndVFX* pFX) // FUNCTION: SHH 0x110e17c0
{
	TRndCameraVFX* pPass = m_vfx;
	int passCount = RND_CAMFXPASS_NUMPASSES;
	while (passCount--)
	{
		TRndVFXLink* pLink = pPass->m_pVFX;
		TRndVFXLink** ppLink = &pPass->m_pVFX;
		while (pLink)
		{
			if (pLink->m_pFX == pFX)
			{
				*ppLink = pLink->m_pNext;
				if (pPass->m_ppVFX == &pLink->m_pNext)
				{
					pPass->m_ppVFX = ppLink;
				}
				pLink->Free();
				break;
			}
			ppLink = &pLink->m_pNext;
			pLink = pLink->m_pNext;
		}
		++pPass;
	}








}

// Renders the enabled effects of a pass, unless full-screen effects are switched off for debugging.
void TRndCamera::ActivateVisualFX(const eFXPassType pass) // FUNCTION: SHH 0x110e1860
{
	if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOFULLSCREENFX))
	{
		TRndCameraVFX* pFXQueue = &m_vfx[pass];
		TRndVFXLink* pLink = pFXQueue->m_pVFX;
		while (pLink)
		{
			TRndVFX* pFX = pLink->m_pFX;
			if (pFX->IsEnabled())
			{
				pFX->Render();
			}
			pLink = pLink->m_pNext;
		}
	}





}


// Adds the camera to a scene list. An invalid list ID is ignored.
void TRndCamera::AddToRenderList(unsigned int group) const // FUNCTION: SHH 0x110e18d0
{
	if (group != RND_INVALID_LISTID)
	{
		TRndScene::GetSceneList(group)->AddCamera(this);
	}
}

// Does nothing; the camera takes nothing back from the renderer.
void TRndCamera::SyncFromRenderer() // FUNCTION: SHH 0x110e1900
{




















}


// Copies an effect into memory that lasts for one frame. The copy is not registered with the effect manager.
template <class T> inline TRndVFX* DuplicateFX(T* pOriginal) // FUNCTION: SHH 0x110e3c50
{
	T* pDup = new (TRndStackPool::Alloc(sizeof(T), RND_MEM_ALIGN_16)) T;
	pDup->UnRegister();
	*pDup = *pOriginal;
	return pDup;





}

// Rebuilds this list from one-frame copies of the enabled effects in the original list.
void TRndCameraVFX::SynchronizeForMultithreading(TRndCameraVFX& original) // FUNCTION: SHH 0x110e1910
{
	Reset();

	TRndVFXLink* pLink = original.m_pVFX;
	while (pLink)
	{
		TRndVFX* pFX = pLink->m_pFX;
		if (pFX->IsEnabled())
		{
			TRndVFX* pDupFX = 0;

			switch (pFX->GetType())
			{
			case RND_VFX_HEATHAZE:
				pDupFX = DuplicateFX(static_cast<TRndVFXHeatHaze*>(pFX));
				break;
			case RND_VFX_MOTIONBLUR:
				pDupFX = DuplicateFX(static_cast<TRndVFXMotionBlur*>(pFX));
				break;
			case RND_VFX_CINEMAFILTERS:
				pDupFX = DuplicateFX(static_cast<TRndVFXCinemaFilters*>(pFX));
				break;
			case RND_VFX_DEPTHOFFIELD:
				pDupFX = DuplicateFX(static_cast<TRndVFXDepthOfField*>(pFX));
				break;
			case RND_VFX_FOG:
				pDupFX = DuplicateFX(static_cast<TRndVFXFog*>(pFX));
				break;
			}




















			ASSERT(pDupFX);

			TRndVFXLink* pNewLink = static_cast<TRndVFXLink*>(TRndStackPool::Alloc(sizeof(TRndVFXLink), RND_MEM_ALIGN_16));
			*m_ppVFX = pNewLink;
			pNewLink->m_pFX = pDupFX;
			pNewLink->m_pNext = 0;
			m_ppVFX = &pNewLink->m_pNext;
		}
		pLink = pLink->m_pNext;
	}






}

// Does nothing; the renderer uses the original camera directly.
void TRndCamera::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110e1a70
{














































}

// Returns the camera itself: no clone is needed, because the renderer uses the original.
TRndCamera* TRndCamera::CloneAndSynchronize() // FUNCTION: SHH 0x110e1a80
{
	return this;

















}

// FUNCTION: SHH 0x110e3a60 ??3TRndElement@?$TRndStructPool@UTRndCamera@@@@SAXPAXPAU01@@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x110e2850 ??_GTRndCameraBase@@MAEPAXI@Z
// FUNCTION: SHH 0x110e2ab0 ??_GTRndCamera@@UAEPAXI@Z
// FUNCTION: SHH 0x110e4000 ??4TRndVFXHeatHaze@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110e41e0 ??4TRndVFXCinemaFilters@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110e4480 ??4TRndVFXDepthOfField@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110e4520 ??4TRndVFXFog@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110e4c90 ??_E?$TArray@PAUTRndCamera@@@@UAEPAXI@Z

// Additional functions owned by this object.


// FUNCTION: SHH 0x110e3030 ?Free@?$TRndStructPool@UTRndCamID@@@@QAEXPAUTRndCamID@@@Z
// FUNCTION: SHH 0x110e31f0 ??A?$TRndStructPool@UTRndCamID@@@@QAEAAUTRndCamID@@H@Z
// FUNCTION: SHH 0x110e3360 ?Init@?$TRndStructPool@UTRndCamID@@@@QAEXII@Z
// FUNCTION: SHH 0x110e3500 ?Shutdown@?$TRndStructPool@UTRndCamID@@@@QAEXXZ
// FUNCTION: SHH 0x110e35d0 ?Free@?$TRndStructPool@UTRndCamera@@@@QAEXPAUTRndCamera@@@Z
// FUNCTION: SHH 0x110e37b0 ?Init@?$TRndStructPool@UTRndCamera@@@@QAEXII@Z
// FUNCTION: SHH 0x110e3980 ?Shutdown@?$TRndStructPool@UTRndCamera@@@@QAEXXZ
// FUNCTION: SHH 0x110e3a70 ?Clear@?$TArray@PAUTRndCamera@@@@QAEXXZ
// FUNCTION: SHH 0x110e3af0 ?Add@?$TArray@PAUTRndCamera@@@@QAEHABQAUTRndCamera@@@Z
// FUNCTION: SHH 0x110e45f0 ?At@?$TArray@PAUTRndCamera@@@@QAEAAPAUTRndCamera@@H@Z
// FUNCTION: SHH 0x110e46e0 ?Expand@?$TArray@PAUTRndCamera@@@@AAEXH@Z
// FUNCTION: SHH 0x110e4780 ?MoveToNewBuffer@?$TArray@PAUTRndCamera@@@@AAEXXZ
// FUNCTION: SHH 0x110e4830 ?SetAllocLength@?$TArray@PAUTRndCamera@@@@QAEXH@Z
// FUNCTION: SHH 0x110e49e0 ?Allocate@?$TArray@PAUTRndCamera@@@@CAPAPAUTRndCamera@@H@Z
// FUNCTION: SHH 0x110e4a30 ?Erase@?$TArray@PAUTRndCamera@@@@QAEXPAPAUTRndCamera@@0@Z
// FUNCTION: SHH 0x110e4b10 ??0?$TArray@PAUTRndCamera@@@@QAE@XZ
// FUNCTION: SHH 0x110e4b90 ?OnHeapSwitch@?$TArray@PAUTRndCamera@@@@UAEXXZ
// FUNCTION: SHH 0x110e4bd0 ?OnHeapReset@?$TArray@PAUTRndCamera@@@@UAEXXZ
// FUNCTION: SHH 0x110e4cd0 ??1?$TArray@PAUTRndCamera@@@@UAE@XZ
// FUNCTION: SHH 0x110e3d00 ??$DuplicateFX@UTRndVFXMotionBlur@@@@YAPAUTRndVFX@@PAUTRndVFXMotionBlur@@@Z
// FUNCTION: SHH 0x110e3df0 ??$DuplicateFX@UTRndVFXCinemaFilters@@@@YAPAUTRndVFX@@PAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH 0x110e3ea0 ??$DuplicateFX@UTRndVFXDepthOfField@@@@YAPAUTRndVFX@@PAUTRndVFXDepthOfField@@@Z
// FUNCTION: SHH 0x110e3f50 ??$DuplicateFX@UTRndVFXFog@@@@YAPAUTRndVFX@@PAUTRndVFXFog@@@Z
