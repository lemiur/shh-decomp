#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_ITriggerLookAt.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include <limits.h>
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "gobjects\ICharacter.h"
#include "SHV_ICharacterSilentHill.h"
#include "IMesh.h"
#include "GO.h"
#include "TInstRenderData.h"
INSTANCE_IMPLEMENT(ITriggerLookAt, IBound) // FUNCTION: SHH 0x10e39550 // FUNCTION: SHH 0x10e39560 // FUNCTION: SHH 0x10e39570 // FUNCTION: SHH 0x10e39580 // FUNCTION: SHH 0x10e39590

// Defaults: a character inside the bound looks at once, if the target is within 115 degrees of straight ahead
// and in clear sight, until he leaves.
ITriggerLookAt::ITriggerLookAt() : m_fFOV(115.0f), m_fDelayBeforeLook(0.0f), m_fLookDuration(-1.0f), m_bTrackGhosted(false), m_bMustHaveLineOfSight(true), m_nPriority(0), m_pLookAtObject(0), m_pBlurObject(0) // FUNCTION: SHH 0x10e395d0
{
}
// Exposes the view angle, delay, line of sight and targets. The duration and "Zone Priority" have no effect.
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
// Makes a character who enters look at the target, up to 400 units away. Skips a ghosted target unless allowed.
void ITriggerLookAt::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e398a0
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(params.m_pObject);
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pLookAtObject.GetPtr());

		if (!m_bTrackGhosted && pLookAtObj && pLookAtObj->Ghosted())
			return;

		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : this;
		IMesh* pBlurObj = rtti_cast<IMesh>(m_pBlurObject.GetPtr());
		if (pBlurObj)
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pBlurObj);
		else
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pLookAtObj);
		TrackingInfo.m_bTrackGhosted = m_bTrackGhosted;
		TrackingInfo.m_fDelayBeforeLook = m_fDelayBeforeLook;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = 160000.0f;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;


		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);


		pCharSHV->m_LookAtTracker.AddTrackable(TrackingInfo);

		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}
// Makes a character who leaves the bound stop looking at the target.
void ITriggerLookAt::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e39af0
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(params.m_pObject);
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pLookAtObject.GetPtr());
		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : this;
		IMesh* pBlurObj = rtti_cast<IMesh>(m_pBlurObject.GetPtr());
		if (pBlurObj)
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pBlurObj);
		else
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pLookAtObj);
		TrackingInfo.m_bTrackGhosted = m_bTrackGhosted;
		TrackingInfo.m_fDelayBeforeLook = m_fDelayBeforeLook;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = 160000.0f;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);
	}
}
// Draws the view cone and editor links to the look-at object (green) and the blur object (blue).
void ITriggerLookAt::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e39cd0
{
	dList.Add(new TInstRenderDataFOV(m_fFOV, 240.0f, 0.0f));

	if (m_pLookAtObject.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pLookAtObject, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	if (m_pBlurObject.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pBlurObject, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}
// Returns the name of the icon that marks the trigger in the editor.
const char* ITriggerLookAt::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3a060
{
	return "target";
}









INSTANCE_IMPLEMENT(ICharHeadTracker, IEntity) // FUNCTION: SHH 0x10e3a070 // FUNCTION: SHH 0x10e3a080 // FUNCTION: SHH 0x10e3a090 // FUNCTION: SHH 0x10e3a0a0 // FUNCTION: SHH 0x10e3a0b0






// Defaults: looks as soon as triggered, at targets within 400 units, within 115 degrees of straight ahead and
// in clear sight, until untriggered.
ICharHeadTracker::ICharHeadTracker() : m_fFOV(115.0f), m_fLookDuration(-1.0f), m_bMustHaveLineOfSight(true), m_nPriority(0), m_fTrackingDistance(400.0f), m_pTracker(0), m_pTracked(0) // FUNCTION: SHH 0x10e3a0f0
{
}
// Exposes who looks at whom, the view angle and distance. The duration and "Zone Priority" have no effect.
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
// Makes one character watch another. The player stands in for either one that is not set.
void ICharHeadTracker::Trigger() // FUNCTION: SHH 0x10e3a380
{
	ICharacterSilentHill* pCharSHV = 0;

	if (!m_pTracker)
		pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	else
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker.GetPtr());

	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pTracked.GetPtr());

		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : rtti_cast<IObject>(TGO::GetPlayer());

		ASSERT(pLookAtObj != m_pTracker.GetPtr());

		TrackingInfo.m_pBlurTarget = 0;
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = m_fTrackingDistance * m_fTrackingDistance;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.AddTrackable(TrackingInfo);

		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}
// Stops the look. By mistake, it stops the player if no target is set, and nobody if only a target is set.
void ICharHeadTracker::UnTrigger() // FUNCTION: SHH 0x10e3a5e0
{
	ICharacterSilentHill* pCharSHV = 0;

	if (!m_pTracked) // Original checks !m_pTracked instead of !m_pTracker.
		pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	else
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker.GetPtr());

	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pTracked.GetPtr());

		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : rtti_cast<IObject>(TGO::GetPlayer());

		ASSERT(pLookAtObj != m_pTracker.GetPtr());

		TrackingInfo.m_pBlurTarget = 0;
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = m_fTrackingDistance * m_fTrackingDistance;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);
	}
}
// Draws the view cone and editor links to the character who looks (green) and the one looked at (blue).
void ICharHeadTracker::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e3a830
{
	dList.Add(new TInstRenderDataFOV(m_fFOV, m_fTrackingDistance, 0.0f));

	if (m_pTracker.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTracker, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	if (m_pTracked.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTracked, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}
// Returns the name of the icon that marks the head tracker in the editor.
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
