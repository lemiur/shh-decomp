#include "RenderAPI.h"
#include "SHV_IChangeClipPlane.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICameraControl.h"
#include "CameraPriorityNames.h"
INSTANCE_IMPLEMENT(IChangeClipPlane, IEntity) // FUNCTION: SHH 0x10e27e60 // FUNCTION: SHH 0x10e27e70 // FUNCTION: SHH 0x10e27e80 // FUNCTION: SHH 0x10e27e90 // FUNCTION: SHH 0x10e27ea0
#include "SHV_CharClassNames.h"
#include "CameraDebugModes.h"



// Starts with both clip distances at 0, which means that triggering it changes nothing.
IChangeClipPlane::IChangeClipPlane() : m_fNearClipValue(0.0f), m_fFarClipValue(0.0f), m_fOldNearClipValue(0.0f), m_fOldFarClipValue(0.0f), m_pSetOnCamera(0) // FUNCTION: SHH 0x10e27ee0
{

}
// Sets the camera's near and far clip distances to the non-zero ones given here and remembers the old ones.
void IChangeClipPlane::Trigger() // FUNCTION: SHH 0x10e27f60
{
	Parent::Trigger();

	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCamera)
	{
		TRndCamera* pRndCamera = pCamera->GetRenderCamera();
		if (pRndCamera)
		{
			if (m_fFarClipValue != 0.0)
			{
				m_fOldFarClipValue = pRndCamera->GetFarClip();
				pRndCamera->SetFarClip(m_fFarClipValue);
			}

			if (m_fNearClipValue != 0.0)
			{
				m_fOldNearClipValue = pRndCamera->GetNearClip();
				pRndCamera->SetNearClip(m_fNearClipValue);
			}

			m_pSetOnCamera = pRndCamera;
		}
	}
}
// Puts back the clip distances that Trigger replaced, on the same camera.
void IChangeClipPlane::UnTrigger() // FUNCTION: SHH 0x10e28050
{
	Parent::UnTrigger();

	if (m_pSetOnCamera)
	{
		if (m_fOldFarClipValue != 0.0)
			m_pSetOnCamera->SetFarClip(m_fOldFarClipValue);

		if (m_fOldNearClipValue != 0.0)
			m_pSetOnCamera->SetNearClip(m_fOldNearClipValue);
	}
}
// Exposes the near and far clip distances to the editor; 0 leaves the camera's own value alone.
void IChangeClipPlane::Prop_Serialize() // FUNCTION: SHH 0x10e280e0
{
	Parent::Prop_Serialize();


	GetClassScriptDef()->Prop_AddFlt("Near clip value", m_fNearClipValue, 0, -1.0e38f, 1.0e38f)->SetHelpText("If non-zero, the camera's near clip plane will be set to this distance.");


	GetClassScriptDef()->Prop_AddFlt("Far clip value", m_fFarClipValue, 0, -1.0e38f, 1.0e38f)->SetHelpText("If non-zero, the camera's far clip plane will be set to this distance.");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28370 ??_GIChangeClipPlane@@UAEPAXI@Z
// FUNCTION: SHH 0x10e28700 ??_G?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e283b0 ?CreateInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e28530 ?GetTypeInfo@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e28560 ?CreateDefaultInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@MAEPAUIInstance@@XZ
