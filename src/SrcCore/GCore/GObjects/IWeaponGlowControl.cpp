#include "IWeaponGlowControl.h"
#include "InstanceManager.h"
#include "IWeapon.h"
#include "TInstRenderData.h"
#include "VariableOperationNames.h"
INSTANCE_IMPLEMENT(IWeaponGlowControl, IEntity) // FUNCTION: SHH 0x1044da00 // FUNCTION: SHH 0x1044da10 // FUNCTION: SHH 0x1044da20 // FUNCTION: SHH 0x1044da30 // FUNCTION: SHH 0x1044da40
// Starts without any weapons to control.
IWeaponGlowControl::IWeaponGlowControl() // FUNCTION: SHH 0x1044da80
{
	m_dPickups.Clear();
}

// Shows the "InterestPoints" sprite and blue lines to the weapons whose glow it controls.
void IWeaponGlowControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1044db00
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));
	if (m_dPickups.Length())
	{
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			dList.Add(new TInstRenderDataLink(this, m_dPickups[i], g_colorBlue, true, 1.0f, false));
		}
	}
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Exposes the list of up to 50 weapons whose glow this object controls.
void IWeaponGlowControl::Prop_Serialize() // FUNCTION: SHH 0x1044dd80
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	TProperty* pProp = pScriptDef->Prop_AddInstPtrList("Pickup Objects", m_dPickups, 50, 0);
	pProp->SetHelpText("The IWeapon (pickup) object(s) that you want to control. Max of 50 objects.\n Trigger = toggle the glow state\n Untrigger = restore to previous glow state.");
}

// Turns on the glow of each weapon that supports it and remembers whether the glow had been disabled.
void IWeaponGlowControl::Trigger() // FUNCTION: SHH 0x1044ddd0
{
	if (m_dPickups.Length())
	{
		m_dSaveBlockingState.Clear();
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			m_dSaveBlockingState.Add(m_dPickups[i]->GlowDisabled());
			if (m_dPickups[i]->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
			{
				m_dPickups[i]->GlowDisabled(false);
				m_dPickups[i]->BeginAction(WEAPON_ACTION_GLOW_TOGGLE, 0);
			}
		}
	}
}

// Turns the glow off and restores what Trigger() remembered. Must not be called before Trigger().
void IWeaponGlowControl::UnTrigger() // FUNCTION: SHH 0x1044df30
{
	if (m_dPickups.Length())
	{
		for (int i = 0; i < m_dPickups.Length(); ++i)
		{
			if (m_dPickups[i]->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
			{
				m_dPickups[i]->GlowDisabled(m_dSaveBlockingState[i]);
				m_dPickups[i]->EndAction(WEAPON_ACTION_GLOW_TOGGLE);
			}
		}
		m_dSaveBlockingState.Clear();
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1044e320 ??_GIWeaponGlowControl@@UAEPAXI@Z
// FUNCTION: SHH 0x1044e8b0 ??_G?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1044ed30 ??_E?$TScriptDefTemplate@UIWeaponGlowControl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1044e3c0 ?Clear@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x1044e440 ??0?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAE@XZ
// FUNCTION: SHH 0x1044e4c0 ??1?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAE@XZ
// FUNCTION: SHH 0x1044e5f0 ?Clear@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEXXZ
// FUNCTION: SHH 0x1044e6b0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e6f0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAEXXZ
// FUNCTION: SHH 0x1044e8f0 ?At@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAEAAU?$IInstancePtr@UIWeapon@@@@H@Z
