#ifndef XMLSPECIALFXDISPLAYOBJECT_HPP
#define XMLSPECIALFXDISPLAYOBJECT_HPP

#include "XMLSpecialFXDisplayObject.h"

template <class TRndVFXType, class TFXType, bool PostPass>
void TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXType, TFXType, PostPass>::Init(const TXMLSpecialFX* pInitialState)
{
	if (m_Initialised)
		return;
	m_Initialised = true;

	DisplayObjectBase<TFXType>::PushNewState(pInitialState, 0);

	m_CurrentState.InitRnDEffect(&m_VFX);
	m_CurrentState.LockResources();
}

template <class TRndVFXType, class TFXType, bool PostPass>
void TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXType, TFXType, PostPass>::Release()
{
	m_CurrentState.UnlockResources();
	m_CurrentState.Release(&m_VFX);
	m_Initialised = false;

	TRndCamera* pCamera = TRndCamera::GetCurrent();
	if (pCamera)
	{
		pCamera->RemoveVisualFX(&m_VFX);
	}

	m_bAddedToCamera = false;
}

#include "GO.h"
#include "ICameraControl.h"

template <class TRndVFXType, class TFXType, bool PostPass>
void TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXType, TFXType, PostPass>::UpdateEffect()
{
	m_CurrentState.SetRnDEffect(&m_VFX);

	if (!m_bAddedToCamera)
	{
		ICameraControlManager* pCameraManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		if (pCameraManager)
		{
			TRndCamera* pCamera = pCameraManager->GetRenderCamera();
			if (pCamera)
			{
				pCamera->AddVisualFX(&m_VFX, GetFXPassType());
				m_bAddedToCamera = true;
			}
		}
	}

	ICameraControlManager* pMCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pMCam)
		m_CurrentState.SetCameraAttributes(pMCam);
}

#endif
