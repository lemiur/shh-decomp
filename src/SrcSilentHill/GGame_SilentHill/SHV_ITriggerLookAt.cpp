#include "SHV_ITriggerLookAt.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include <limits.h>
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
INSTANCE_IMPLEMENT(ITriggerLookAt, IBound) // FUNCTION: SHH 0x10e39550 // FUNCTION: SHH 0x10e39560 // FUNCTION: SHH 0x10e39570 // FUNCTION: SHH 0x10e39580 // FUNCTION: SHH 0x10e39590









ITriggerLookAt::ITriggerLookAt() : m_fFOV(115.0f), m_fDelayBeforeLook(0.0f), m_fLookDuration(-1.0f), m_bTrackGhosted(false), m_bMustHaveLineOfSight(true), m_nPriority(0), m_pLookAtObject(0), m_pBlurObject(0) // FUNCTION: SHH 0x10e395d0
{
}

void ITriggerLookAt::Prop_Serialize() // FUNCTION: SHH 0x10e39680
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();
	TProperty* pProp;

	pProp = pScriptDef->Prop_AddFlt("Char FOV", m_fFOV, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Angle from character forward to object.  Outside of this angle the character will not look at this trigger.");

	pProp = pScriptDef->Prop_AddFlt("Delay before looking", m_fDelayBeforeLook, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to delay before looking here. Zero (0) or less means instantaneous.");

	pProp = pScriptDef->Prop_AddFlt("Duration of look", m_fLookDuration, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to looking at our objects. Zero (0) or less means continue to look until you exit the bound.");

	pProp = pScriptDef->Prop_AddBool("Track Ghosted", m_bTrackGhosted, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - does the character look at our objects if they are ghosted.");

	pProp = pScriptDef->Prop_AddBool("Test line of sight", m_bMustHaveLineOfSight, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - is line of sight required for this item.");

	pProp = pScriptDef->Prop_AddInt("Zone Priority", m_nPriority, 0, INT_MIN, INT_MAX);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("What is the priority of this zone.  If this zone overlaps another bound zone the one with the higher priority wins.");

	pProp = pScriptDef->Prop_AddInstPtr("Look At Object", m_pLookAtObject, 0);
	pProp->SetHelpText("If assigned, the character will headtrack this object instead of the ITriggerLookAt.");

	pProp = pScriptDef->Prop_AddInstPtr("Blur Object", m_pBlurObject, 0);
	pProp->SetHelpText("If assigned, the object will motion blur when looked at.");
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

void ICharHeadTracker::Prop_Serialize() // FUNCTION: SHH 0x10e3a190
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();
	TProperty* pProp;

	pProp = pScriptDef->Prop_AddFlt("Char FOV", m_fFOV, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Angle from character forward to object.  Outside of this angle the character will not look at the target character.");

	pProp = pScriptDef->Prop_AddFlt("Duration of look", m_fLookDuration, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to looking at the target character. Zero (0) or less means continue to look until untriggered.");

	pProp = pScriptDef->Prop_AddBool("Test line of sight", m_bMustHaveLineOfSight, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - TRUE means line of sight is required to maintain looking at the target character.  FALSE means look always.");

	pProp = pScriptDef->Prop_AddFlt("Tracking distance", m_fTrackingDistance, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Max tracking distance in inches.");

	pProp = pScriptDef->Prop_AddInt("Zone Priority", m_nPriority, 0, INT_MIN, INT_MAX);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("What is the priority of this zone.  If this zone overlaps another bound zone the one with the higher priority wins.");

	pProp = pScriptDef->Prop_AddInstPtr("Char doing the looking", m_pTracker, 0);
	pProp->SetHelpText("This character is the one doing the headtracking.  [none] mean the player character.");

	pProp = pScriptDef->Prop_AddInstPtr("Look At Character", m_pTracked, 0);
	pProp->SetHelpText("This is the character that will be looked at. [none] means the player character.");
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
