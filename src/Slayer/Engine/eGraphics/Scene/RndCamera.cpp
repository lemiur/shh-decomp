#include "RndCamera.hpp"
#include "RndScene.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../system/RndDisplayManager.h"
#include "../system/RndMemory.h"
// path: Slayer\Engine\eGraphics\scene\RndCamera.cpp
TRndCamera* TRndCamera::s_pCurrentCamera; // GLOBAL: SHH 0x11e06b94
int TRndCamID::s_id; // GLOBAL: SHH 0x11e06b98
static TArray<TRndCamera*> s_deferredCameraDeleteList; // GLOBAL: SHH 0x11e06b9c
static TRndStructPool<TRndCamera> s_clonedCameras; // GLOBAL: SHH 0x11e06bbc
static TRndStructPool<TRndCamID> s_IDPool; // GLOBAL: SHH 0x11e06bcc
#include "../ViewportFX/RndVFXHeatHaze.h"
#include "../ViewportFX/RndVFXMotionBlur.h"
#include "../ViewportFX/RndVFXCinemaFilters.h"
#include "../ViewportFX/RndVFXDepthOfField.h"
#include "../ViewportFX/RndVFXFog.h"
#include <math.h>
#include <new>
#include "../system/rndDeviceManager.h"
#include "../material/RndTexture.h"

















void TRndCamID::Init() // FUNCTION: SHH 0x110de3a0
{
	s_id = 0;
	s_IDPool.Init(128, RND_STRUCTPOOLFLAG_ALLOWARRAYBACKDOOR);
	s_clonedCameras.Init(8, 0);



}


void TRndCamID::Shutdown() // FUNCTION: SHH 0x110de3e0
{
	s_IDPool.Shutdown();
	s_clonedCameras.Shutdown();
}


TRndCameraBase* TRndCamID::GetCameraFromID(int id) // FUNCTION: SHH 0x110de400
{
	return s_IDPool[id].m_pCamera;
}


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


TRndCameraBase::~TRndCameraBase() // FUNCTION: SHH 0x110de830
{
	ReleaseID();
}


TRndCamera::~TRndCamera() // FUNCTION: SHH 0x110de890
{
}


void TRndCamera::MarkForDeletion() // FUNCTION: SHH 0x110de8b0
{
	ASSERTMSG(((m_usageFlags & RND_CAMUSAGE_PROJECTOR)==0) && ((m_usageFlags & RND_CAMUSAGE_POINTLIGHT)==0), "Cannot call this Delete for lights!");

	s_deferredCameraDeleteList.Add(this);
}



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


void TRndCameraBase::_SetFOV(const float fov) // FUNCTION: SHH 0x110deb20
{
	if (m_projection.m_fov != fov)
	{
		m_projection.m_fov = fov;
		m_bIsDirty = true;
	}
}


void TRndCamera::SetViewport(const TRectangle& dimensions) // FUNCTION: SHH 0x110deb70
{
	m_viewport = dimensions;
	if (!(m_dependencyFlags & 1))
	{
		SetAspectRatio(dimensions.height / dimensions.width);
	}
	m_dependencyFlags |= 2;


}


void TRndCamera::SetTextureViewport(const TRectangle& dimensions) // FUNCTION: SHH 0x110debf0
{
	m_textureViewport = dimensions;
	m_bIsDirty = true;

}


void TRndCameraBase::_SetAspectRatio(const float aspectRatio) // FUNCTION: SHH 0x110dec30
{
	if (m_projection.m_aspect != aspectRatio)
	{
		m_projection.m_aspect = aspectRatio;
		m_bIsDirty = true;
	}
	m_dependencyFlags |= 1;

}


void TRndCameraBase::_SetNearClip(const float innear) // FUNCTION: SHH 0x110dec90
{
	if (m_projection.m_near != innear)
	{
		m_projection.m_near = innear;
		m_bIsDirty = true;
	}

	ASSERT(m_projection.m_near >= 1.0f);
}


void TRndCamera::SetDepthRange(const float minz, const float maxz) // FUNCTION: SHH 0x110ded10
{
	m_projection.m_minz = minz;
	m_projection.m_maxz = maxz;
	float hwMinz = minz;
	float hwMaxz = maxz;
	m_vpDepthScale = hwMaxz - hwMinz;
	m_vpDepthOffset = hwMinz;

















}


void TRndCamera::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil) // FUNCTION: SHH 0x110ded80
{
	m_clearFlags = flags;
	m_clearColour = colour;
	m_clearDepth = depth;
	m_clearStencil = stencil;
}


void TRndCamera::SetClearColor(const TColor colour) // FUNCTION: SHH 0x110dedd0
{
	m_clearColour = colour;
}


void TRndCameraBase::_SetLookAtMatrix(const TVector& orig, const TVector& target) // STUB: SHH 0x110dedf0 // 614/624B: operator% copies from [eax] instead of [esp+0x70]/[esp+0x50].
{
	m_bIsDirty = true;
	TMatrix4& matrix = m_matrix;
	TVector z;
	z = target - orig;
	z.Normalize();
	TVector up;
	if ((z.y < 0.0 ? -z.y : z.y) >= 0.99999f)
		up.Set(0.0f, 0.0f, 1.0f);
	else
		up.Set(0.0f, 1.0f, 0.0f);
	TVector x;
	x = up % z;
	x.Normalize();
	up = z % x;
	matrix = TMatrix4(x, up, z, orig);
}



void TRndCameraBase::_SetFarClip(const float infar) // FUNCTION: SHH 0x110df060
{
	if (m_projection.m_far != infar)
	{
		m_projection.m_far = infar;
		m_bIsDirty = true;
	}

}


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


void TRndCamera::EnableGPUClipPlane(unsigned char clipPlaneID, const TPlane& plane) // FUNCTION: SHH 0x110df290
{
	m_gpuClipPlaneMask |= (1U << clipPlaneID);
	m_gpuClipPlanes[clipPlaneID] = plane;
}


void TRndCamera::DisableGPUClipPlane(unsigned char clipPlaneID) // FUNCTION: SHH 0x110df2f0
{
	m_gpuClipPlaneMask &= ~(1U << clipPlaneID);
}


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
void TRndCamera::Update() // STUB: SHH 0x110df380 // 1888/1888 (99.8% when TMatrix4x4::operator* is inline): 1 /Ob1 inline slot on projectedTextureMatrix (Set vs copy ctor).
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



	TMatrix4x4 viewMtx4x4;
	viewMtx4x4.Set(m_viewMatrix);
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




void TRndCameraBase::BuildClipPlanes(TPlane* pClipPlanes, const float xScale, const float yScale, const float nearScale, const float farScale) // STUB: SHH 0x110dfd00 // Blocked by StdMathMatrix.h TMatrix4::operator*(TVector) inline depth (TVector copy ctor vs Set)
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

		leftABC = p4 % p2;
		leftABC.Normalize();
		leftD = origin ^ leftABC;

		rightABC = p1 % p3;
		rightABC.Normalize();
		rightD = origin ^ rightABC;

		topABC = p2 % p1;
		topABC.Normalize();
		topD = origin ^ topABC;

		bottomABC = p3 % p4;
		bottomABC.Normalize();
		bottomD = origin ^ bottomABC;
	}

	TVector nearABC = tmpMtxNoTrans * TVector(0.0f, 0.0f, -1.0f);
	TVector farABC = tmpMtxNoTrans * TVector(0.0f, 0.0f, 1.0f);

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


void TRndCamera::BuildClipPlanesAndFrustumBox(const float xScale, const float yScale) // FUNCTION: SHH 0x110e0910
{
	BuildClipPlanes(m_clipPlanes, xScale, yScale, m_projection.m_near + 0.05f, m_projection.m_far);
	BuildFrustumBox(m_projection.m_near + 0.05f, m_projection.m_far, m_frustumPoints);








}



void TRndCamera::BuildFrustumBox(const float nearPlane, const float farPlane, TVector* pBox) // STUB: SHH 0x110e09b0 // 1759/1738 (96.0%): pBox[7] inlines TVector::Set while retail calls it (TVector copy ctor depth).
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

static bool CompareVFXLinks(TRndVFXLink* pLink0, TRndVFXLink* pLink1) // FUNCTION: SHH 0x110e16e0 static CompareVFXLinks
{


	ASSERT(pLink0 != NULL);
	ASSERT(pLink1 != NULL);
	if (static_cast<unsigned int>(pLink0->m_pFX->m_type) > static_cast<unsigned int>(pLink1->m_pFX->m_type))
		return true;
	else
		return false;
}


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



void TRndCamera::AddToRenderList(unsigned int group) const // FUNCTION: SHH 0x110e18d0
{
	if (group != RND_INVALID_LISTID)
	{
		TRndScene::GetSceneList(group)->AddCamera(this);
	}
}


void TRndCamera::SyncFromRenderer() // FUNCTION: SHH 0x110e1900
{




















}



template <class T> inline TRndVFX* DuplicateFX(T* pOriginal) // FUNCTION: SHH 0x110e3c50
{
	T* pDup = new (TRndStackPool::Alloc(sizeof(T), RND_MEM_ALIGN_16)) T;
	pDup->UnRegister();
	*pDup = *pOriginal;
	return pDup;





}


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


void TRndCamera::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110e1a70
{














































}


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
