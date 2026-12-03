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

#endif
