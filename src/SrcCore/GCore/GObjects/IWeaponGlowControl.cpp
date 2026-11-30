#include "IWeaponGlowControl.h"
#include "InstanceManager.h"
#include "IWeapon.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
INSTANCE_IMPLEMENT(IWeaponGlowControl, IEntity) // FUNCTION: SHH 0x1044da00 // FUNCTION: SHH 0x1044da10 // FUNCTION: SHH 0x1044da20 // FUNCTION: SHH 0x1044da30 // FUNCTION: SHH 0x1044da40

IWeaponGlowControl::IWeaponGlowControl() // FUNCTION: SHH 0x1044da80
{
	m_dPickups.Clear();
}


void IWeaponGlowControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x1044db00
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));
	if (m_dPickups.Length())
	{
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			// The retail link uses the engine's g_colorBlue.
			dList.Add(new TInstRenderDataLink(this, m_dPickups[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
		}
	}
	Parent::SlayEd_QueryDrawInfo(dList);
}

void IWeaponGlowControl::Prop_Serialize() // FUNCTION: SHH 0x1044dd80
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	TProperty* pProp = pScriptDef->Prop_AddInstPtrList("Pickup Objects", m_dPickups, 50, 0);
	pProp->SetHelpText("The IWeapon (pickup) object(s) that you want to control. Max of 50 objects.\n Trigger = toggle the glow state\n Untrigger = restore to previous glow state.");
}


void IWeaponGlowControl::Trigger() // STUB: SHH 0x1044ddd0
{
	// Requires the IWeapon blocking-glow accessors and effect virtuals.












}


void IWeaponGlowControl::UnTrigger() // STUB: SHH 0x1044df30
{
	// Requires the IWeapon blocking-glow accessors and effect virtuals.











}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1044e320 ??_GIWeaponGlowControl@@UAEPAXI@Z
// FUNCTION: SHH 0x1044e8b0 ??_G?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1044ed30 ??_E?$TScriptDefTemplate@UIWeaponGlowControl@@@@UAEPAXI@Z

// STUB: SHH 0x1044e3c0 ?Clear@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x1044e440 ??0?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAE@XZ
// FUNCTION: SHH 0x1044e4c0 ??1?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAE@XZ
// FUNCTION: SHH 0x1044e5f0 ?Clear@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEXXZ
// FUNCTION: SHH 0x1044e6b0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e6f0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e8f0 ?At@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEAAU?$IInstancePtr@UIWeapon@@@@H@Z
