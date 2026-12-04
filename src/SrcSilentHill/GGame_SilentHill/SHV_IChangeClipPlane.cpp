#include "SHV_IChangeClipPlane.h"
#include "InstanceManager.h"




INSTANCE_IMPLEMENT(IChangeClipPlane, IEntity) // FUNCTION: SHH 0x10e27e60 // FUNCTION: SHH 0x10e27e70 // FUNCTION: SHH 0x10e27e80 // FUNCTION: SHH 0x10e27e90 // FUNCTION: SHH 0x10e27ea0






IChangeClipPlane::IChangeClipPlane() : m_fNearClipValue(0.0f), m_fFarClipValue(0.0f), m_fOldNearClipValue(0.0f), m_fOldFarClipValue(0.0f), m_pSetOnCamera(0) // FUNCTION: SHH 0x10e27ee0
{

}

void IChangeClipPlane::Trigger() // STUB: SHH 0x10e27f60
{
	// Pending the target lookup and trigger effects.






















}

void IChangeClipPlane::UnTrigger() // STUB: SHH 0x10e28050
{
	// Pending restoration of the target state.









}

void IChangeClipPlane::Prop_Serialize() // STUB: SHH 0x10e280e0
{
	// Pending the original property registrations and defaults.






}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28370 ??_GIChangeClipPlane@@UAEPAXI@Z
// FUNCTION: SHH 0x10e28700 ??_G?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e283b0 ?CreateInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e28530 ?GetTypeInfo@?$TScriptDefTemplate@UIChangeClipPlane@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e28560 ?CreateDefaultInstance@?$TScriptDefTemplate@UIChangeClipPlane@@@@MAEPAUIInstance@@XZ
