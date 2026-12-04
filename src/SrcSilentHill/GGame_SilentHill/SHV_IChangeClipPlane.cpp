#include "SHV_IChangeClipPlane.h"
#include "InstanceManager.h"




INSTANCE_IMPLEMENT(IChangeClipPlane, IEntity) // FUNCTION: SHH 0x10e27e60 // FUNCTION: SHH 0x10e27e70 // FUNCTION: SHH 0x10e27e80 // FUNCTION: SHH 0x10e27e90 // FUNCTION: SHH 0x10e27ea0






IChangeClipPlane::IChangeClipPlane() : m_fNearClipValue(0.0f), m_fFarClipValue(0.0f), m_fOldNearClipValue(0.0f), m_fOldFarClipValue(0.0f), m_pSetOnCamera(0) // FUNCTION: SHH 0x10e27ee0
{

}

void IChangeClipPlane::Trigger() // STUB: SHH 0x10e27f60
{
	// Pending the TRndCamera definition in RndCamera.hpp.






















}

void IChangeClipPlane::UnTrigger() // STUB: SHH 0x10e28050
{
	// Pending the TRndCamera definition in RndCamera.hpp.









}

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
