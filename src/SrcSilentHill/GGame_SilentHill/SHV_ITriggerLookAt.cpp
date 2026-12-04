#include "SHV_ITriggerLookAt.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects




INSTANCE_IMPLEMENT(ITriggerLookAt, IBound) // FUNCTION: SHH 0x10e39550 // FUNCTION: SHH 0x10e39560 // FUNCTION: SHH 0x10e39570 // FUNCTION: SHH 0x10e39580 // FUNCTION: SHH 0x10e39590









ITriggerLookAt::ITriggerLookAt() : m_fFOV(115.0f), m_fDelayBeforeLook(0.0f), m_fLookDuration(-1.0f), m_bTrackGhosted(false), m_bMustHaveLineOfSight(true), m_nPriority(0), m_pLookAtObject(0), m_pBlurObject(0) // FUNCTION: SHH 0x10e395d0
{
}

void ITriggerLookAt::Prop_Serialize() // STUB: SHH 0x10e39680
{
	// Pending the original property registrations and defaults.

































}

void ITriggerLookAt::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x10e398a0
{
	// Pending registration of the touched object's tracking record.





























}

void ITriggerLookAt::Event_UnTouch(const TEventParams_UnTouch& params) // STUB: SHH 0x10e39af0
{
	// Pending removal of the touched object's tracking record.



















}

void ITriggerLookAt::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e39cd0
{
	// Pending the editor visualization and object references.












}

const char* ITriggerLookAt::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3a060
{
	return "target";
}









INSTANCE_IMPLEMENT(ICharHeadTracker, IEntity) // FUNCTION: SHH 0x10e3a070 // FUNCTION: SHH 0x10e3a080 // FUNCTION: SHH 0x10e3a090 // FUNCTION: SHH 0x10e3a0a0 // FUNCTION: SHH 0x10e3a0b0








ICharHeadTracker::ICharHeadTracker() : m_fFOV(115.0f), m_fLookDuration(-1.0f), m_bMustHaveLineOfSight(true), m_nPriority(0), m_fTrackingDistance(400.0f), m_pTracker(0), m_pTracked(0) // FUNCTION: SHH 0x10e3a0f0
{
}

void ICharHeadTracker::Prop_Serialize() // STUB: SHH 0x10e3a190
{
	// Pending the original property registrations and defaults.





























}

void ICharHeadTracker::Trigger() // STUB: SHH 0x10e3a380
{
	// Pending the target lookup and trigger effects.



























}

void ICharHeadTracker::UnTrigger() // STUB: SHH 0x10e3a5e0
{
	// Pending restoration of the target state.

























}

void ICharHeadTracker::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e3a830
{
	// Pending the editor visualization and object references.












}

const char* ICharHeadTracker::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3abe0
{
	return "target";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e3b2d0 ??_EITriggerLookAt@@UAEPAXI@Z
// FUNCTION: SHH 0x10e3b430 ??_GICharHeadTracker@@UAEPAXI@Z
// FUNCTION: SHH 0x10e3b7c0 ??_G?$TScriptDefTemplate@UITriggerLookAt@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e3bb60 ??_E?$TScriptDefTemplate@UICharHeadTracker@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e3b470 ?CreateInstance@?$TScriptDefTemplate@UITriggerLookAt@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e3b5f0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerLookAt@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e3b620 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerLookAt@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e3b810 ?CreateInstance@?$TScriptDefTemplate@UICharHeadTracker@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e3b990 ?GetTypeInfo@?$TScriptDefTemplate@UICharHeadTracker@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e3b9c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharHeadTracker@@@@MAEPAUIInstance@@XZ
