#include "RndCamera.hpp"
#include "RndScene.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../system/RndDisplayManager.h"
#include "../system/RndMemory.h"

TRndCamera* TRndCamera::s_pCurrentCamera; // GLOBAL: SHH 0x11e06b94
int TRndCamID::s_id; // GLOBAL: SHH 0x11e06b98
static TArray<TRndCamera*> s_deferredCameraDeleteList; // GLOBAL: SHH 0x11e06b9c
static TRndStructPool<TRndCamera> s_clonedCameras; // GLOBAL: SHH 0x11e06bbc
static TRndStructPool<TRndCamID> s_IDPool; // GLOBAL: SHH 0x11e06bcc


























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


TRndCameraBase* TRndCamID::GetCameraFromID(int id) // STUB: SHH 0x110de400 // The camera ID pool subscript still leaves one fewer temporary slot.
{
	return s_IDPool[id].m_pCamera;
}


TRndCameraBase::TRndCameraBase() // STUB: SHH 0x110de420 // The camera base initializer still differs in member construction and unwind code.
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


TRndCamera::TRndCamera(unsigned short camUsageFlags) // STUB: SHH 0x110de590 // Initial camera flags, frustum initialization, and clear-state construction still differ.
{
	SetCamUsage(camUsageFlags);
	m_vfx[RND_CAMFXPASS_PRE].Reset();
	m_vfx[RND_CAMFXPASS_POST].Reset();
	m_pRenderBuffer = 0;
	m_depthBias = 0.0f;
	m_slopeBias = 0.0f;
	m_textureViewport.Set(0.0f, 0.0f, 1.0f, 1.0f);
	m_viewport.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_vpDepthScale = 1.0f;
	m_vpDepthOffset = 0.0f;
	m_frustumHull.InitPlanesAndVertices(6, m_clipPlanes, 0, 0);
	m_frustumHull.m_pVertices = m_frustumPoints;
	m_frustumHull.m_numVertices = 8;
	m_gpuClipPlaneMask = 0;
	SetClearFunction(0, TColor(0U), 1.0f, 0);
	SetDepthRange(m_projection.m_minz, m_projection.m_maxz);












}


TRndCameraBase::~TRndCameraBase() // STUB: SHH 0x110de830 // The camera base destructor still differs in the inline member cleanup and unwind code.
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


void TRndCamera::SetViewport(const TRectangle& dimensions) // STUB: SHH 0x110deb70 // Viewport assignment and aspect update have a smaller frame from an unrecovered inline helper.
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


void TRndCameraBase::_SetLookAtMatrix(const TVector& orig, const TVector& target) // STUB: SHH 0x110dedf0 // The projection or clipping math and its inline vector operations are incomplete.
{















}



void TRndCameraBase::_SetFarClip(const float infar) // FUNCTION: SHH 0x110df060
{
	if (m_projection.m_far != infar)
	{
		m_projection.m_far = infar;
		m_bIsDirty = true;
	}

}


void TRndCameraBase::AllocID() // STUB: SHH 0x110df0b0 // The original PC camera state or lifetime path is incomplete.
{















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
void TRndCamera::Update() // STUB: SHH 0x110df380 // The original PC camera state or lifetime path is incomplete.
{















































































































}



void TRndCamera::BuildProjectionMatrix(float& xScale, float& yScale) // STUB: SHH 0x110dfae0 // The projection or clipping math and its inline vector operations are incomplete.
{























































}




void TRndCameraBase::BuildClipPlanes(TPlane* pClipPlanes, const float xScale, const float yScale, const float nearScale, const float farScale) // STUB: SHH 0x110dfd00 // The projection or clipping math and its inline vector operations are incomplete.
{






























































































}


void TRndCamera::BuildClipPlanesAndFrustumBox(const float xScale, const float yScale) // FUNCTION: SHH 0x110e0910
{
	BuildClipPlanes(m_clipPlanes, xScale, yScale, m_projection.m_near + 0.05f, m_projection.m_far);
	BuildFrustumBox(m_projection.m_near + 0.05f, m_projection.m_far, m_frustumPoints);








}



void TRndCamera::BuildFrustumBox(const float nearPlane, const float farPlane, TVector* pBox) // STUB: SHH 0x110e09b0 // The projection or clipping math and its inline vector operations are incomplete.
{













































}



bool TRndCamera::ProjectWorld2Screen(TVector2& screenPoint, const TVector& worldPoint, const bool ignoreFrustrum) // STUB: SHH 0x110e1080 // The projection or clipping math and its inline vector operations are incomplete.
{
	return false;



































}



void TRndCamera::ProjectScreen2World(TVector& worldPoint, const TVector2& screenPoint, const bool clipNearDepth, const float depth) // STUB: SHH 0x110e1330 // The projection or clipping math and its inline vector operations are incomplete.
{





































}



static bool CompareVFXLinks(TRndVFXLink* pLink0, TRndVFXLink* pLink1) // static: not in the PC map
{









}


void TRndCameraVFX::AddVisualFX(TRndVFX* pFX) // STUB: SHH 0x110e15d0 // The effect or render-list state propagation path is incomplete.
{

































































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



template <class T> TRndVFX* DuplicateFX(T* pOriginal) // STUB: SHH 0x110e3c50 // The effect duplication body and its original caller have not both been recovered.
{









}


void TRndCameraVFX::SynchronizeForMultithreading(TRndCameraVFX& original) // STUB: SHH 0x110e1910 // The effect or render-list state propagation path is incomplete.
{





























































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
// STUB: SHH 0x110e4000 ??4TRndVFXHeatHaze@@QAEAAU0@ABU0@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e41e0 ??4TRndVFXCinemaFilters@@QAEAAU0@ABU0@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e4480 ??4TRndVFXDepthOfField@@QAEAAU0@ABU0@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e4520 ??4TRndVFXFog@@QAEAAU0@ABU0@@Z // The PC helper body and its original caller have not both been recovered.
// FUNCTION: SHH 0x110e4c90 ??_E?$TArray@PAUTRndCamera@@@@UAEPAXI@Z

// Additional functions owned by this object.
// STUB: SHH 0x110e2890 ?InitPlanesAndVertices@TRndConvexHull@@QAEXIPAUTPlane@@IPAUTVector@@@Z // The sector data, bounds, or renderer ownership path is incomplete.

// STUB: SHH 0x110e2b70 ?Matrix4x4Transpose@@YAXPAUTMatrix4x4@@PBU1@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e2c70 ??GTPlane@@QBE?AU0@XZ // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e2de0 ??DTMatrix4x4@@QBE?AUTVector4@@ABU1@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e3030 ?Free@?$TRndStructPool@UTRndCamID@@@@QAEXPAUTRndCamID@@@Z // The camera ID pool free operation still differs in its ownership checks.
// STUB: SHH 0x110e31f0 ??A?$TRndStructPool@UTRndCamID@@@@QAEAAUTRndCamID@@H@Z // The struct pool subscript still differs in the bounds assertion and element access.
// FUNCTION: SHH 0x110e3360 ?Init@?$TRndStructPool@UTRndCamID@@@@QAEXII@Z
// FUNCTION: SHH 0x110e3500 ?Shutdown@?$TRndStructPool@UTRndCamID@@@@QAEXXZ
// STUB: SHH 0x110e35d0 ?Free@?$TRndStructPool@UTRndCamera@@@@QAEXPAUTRndCamera@@@Z // The camera clone pool free operation still differs in its ownership checks.
// FUNCTION: SHH 0x110e37b0 ?Init@?$TRndStructPool@UTRndCamera@@@@QAEXII@Z
// FUNCTION: SHH 0x110e3980 ?Shutdown@?$TRndStructPool@UTRndCamera@@@@QAEXXZ
// FUNCTION: SHH 0x110e3a70 ?Clear@?$TArray@PAUTRndCamera@@@@QAEXXZ
// STUB: SHH 0x110e3af0 ?Add@?$TArray@PAUTRndCamera@@@@QAEHABQAUTRndCamera@@@Z // The container specialization still differs in the allocation, bounds checking, or ownership path.
// FUNCTION: SHH 0x110e45f0 ?At@?$TArray@PAUTRndCamera@@@@QAEAAPAUTRndCamera@@H@Z
// FUNCTION: SHH 0x110e46e0 ?Expand@?$TArray@PAUTRndCamera@@@@AAEXH@Z
// FUNCTION: SHH 0x110e4780 ?MoveToNewBuffer@?$TArray@PAUTRndCamera@@@@AAEXXZ
// STUB: SHH 0x110e4830 ?SetAllocLength@?$TArray@PAUTRndCamera@@@@QAEXH@Z // The container specialization still differs in the allocation, bounds checking, or ownership path.
// STUB: SHH 0x110e49e0 ?Allocate@?$TArray@PAUTRndCamera@@@@CAPAPAUTRndCamera@@H@Z // The container specialization still differs in the allocation, bounds checking, or ownership path.
// FUNCTION: SHH 0x110e4a30 ?Erase@?$TArray@PAUTRndCamera@@@@QAEXPAPAUTRndCamera@@0@Z
// FUNCTION: SHH 0x110e4b10 ??0?$TArray@PAUTRndCamera@@@@QAE@XZ
// FUNCTION: SHH 0x110e4b90 ?OnHeapSwitch@?$TArray@PAUTRndCamera@@@@UAEXXZ
// STUB: SHH 0x110e4bd0 ?OnHeapReset@?$TArray@PAUTRndCamera@@@@UAEXXZ // The container specialization still differs in the allocation, bounds checking, or ownership path.
// STUB: SHH 0x110e4cd0 ??1?$TArray@PAUTRndCamera@@@@UAE@XZ // The container specialization still differs in the allocation, bounds checking, or ownership path.
// STUB: SHH 0x110e3d00 ??$DuplicateFX@UTRndVFXMotionBlur@@@@YAPAUTRndVFX@@PAUTRndVFXMotionBlur@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e3df0 ??$DuplicateFX@UTRndVFXCinemaFilters@@@@YAPAUTRndVFX@@PAUTRndVFXCinemaFilters@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e3ea0 ??$DuplicateFX@UTRndVFXDepthOfField@@@@YAPAUTRndVFX@@PAUTRndVFXDepthOfField@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110e3f50 ??$DuplicateFX@UTRndVFXFog@@@@YAPAUTRndVFX@@PAUTRndVFXFog@@@Z // The PC helper body and its original caller have not both been recovered.
