#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
#include "SHV_SHELL_CombatWheel.h"
#include "IWeapon.h"
#include "SHV_TBlurJitter.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "GO.h"
#include "CommandManager.h"
#include "StdMathTrig.h"
#include "SHV_IRadio.h"
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
namespace
{
	const unsigned char COMBATWHEEL_COMMAND_RELOAD = 10;
	const int COMBATWHEEL_NUM_NODES = 8;
}
#include "ICinematicsManager.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "SHV_IInvestigation.h"
#include "IInteractiveMesh.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_IAlex.h"
#include "SHV_TFlashlight.h"
#include "SHV_TInspectItem.h"
#include "../GScript_SilentHill/SHV_AlexCharacter.h"
#include "CharacterInventory.h"
#include "SHV_WpncomSHVInfo.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "WpnComAmmo.h"







// Returns the dot product of two 2D vectors.
static inline float operator^(const TVector2& a, const TVector2& b) { return b.x * a.x + b.y * a.y; }
_UI::TCombatWheelNode::TCombatWheelNode() // FUNCTION: SHH 0x10d853a0
	: m_pWeapon(0), m_pWeaponInfo(0)
{
}
// Sets the weapon that belongs in this slot, and the HUD items and controllers that show it.
void _UI::TCombatWheelNode::Setup(const TString& pickupName, const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85490
{
	m_pickupName = pickupName;
	m_screenItemName = screenItemName;
	m_turnOnControllerName = turnOnController;
	m_turnOffControllerName = turnOffController;
	m_selectControllerName = selectController;
	m_ammoScreenItemName = ammoScreenItemName;
}

// Sets the HUD items and controllers that the slot uses once the weapon is upgraded.
void _UI::TCombatWheelNode::SetupUpgrade(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85500
{
	m_upgradedScreenItemName = screenItemName;
	m_upgradedTurnOnControllerName = turnOnController;
	m_upgradedTurnOffControllerName = turnOffController;
	m_upgradedSelectControllerName = selectController;
	m_upgradedAmmoScreenItemName = ammoScreenItemName;
}

// Puts the weapon in the slot: shows its normal or upgraded picture and its ammo.
void _UI::TCombatWheelNode::SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo) // FUNCTION: SHH 0x10d85560
{
	m_pWeapon = pWeapon;


	m_pWeaponInfo = pWeaponInfo;

	if (IsUpgraded())
	{



		TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedScreenItemName));
		if (pScreenItem)
			pScreenItem->SetVisible(true);
	} else {
		TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));
		if (pScreenItem) pScreenItem->SetVisible(true);
	}

	UpdateAmmoCount();
}
// Empties the slot and hides both of its pictures.
void _UI::TCombatWheelNode::Clear() // FUNCTION: SHH 0x10d85700
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedScreenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	m_pWeapon = NULL;
	m_pWeaponInfo = NULL;
}
// Highlights the slot, in its normal or upgraded look.
void _UI::TCombatWheelNode::TurnOn() // FUNCTION: SHH 0x10d85880
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOnControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOnControllerName));

		if (pController)
			pController->Trigger(0);
	}
}
// Removes the highlight from the slot, in its normal or upgraded look.
void _UI::TCombatWheelNode::TurnOff() // FUNCTION: SHH 0x10d859e0
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOffControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOffControllerName));

		if (pController)
			pController->Trigger(0);
	}
}
// Plays the animation for a chosen slot. No slot has one set up, so nothing is seen.
void _UI::TCombatWheelNode::Select() // FUNCTION: SHH 0x10d85b40
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedSelectControllerName));

		if (pController)
			pController->Trigger(0);
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_selectControllerName));

		if (pController)
			pController->Trigger(0);
	}
}
// Shows the weapon's ammo, in the clip and in reserve. Does nothing for slots without an ammo display.
void _UI::TCombatWheelNode::UpdateAmmoCount() // FUNCTION: SHH 0x10d85ca0
{


	TUIScreenItem* pAmmoScreenItem = NULL;

	if (IsUpgraded())
	{
		pAmmoScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_upgradedAmmoScreenItemName));
	}
	else
	{

		pAmmoScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_ammoScreenItemName));
	}
	if (pAmmoScreenItem)
	{
		TArray<TWeaponComponentBase *> dComponentList;
		m_pWeapon->GetComponents("Ammo", dComponentList);


		ASSERT(dComponentList.Length());
		TWeaponComponentAmmo* pAmmoComponent = static_cast<TWeaponComponentAmmo*>(dComponentList[0]);
		TUINonLocalizedTextScreenItem* pAmmoClip = rtti_cast<TUINonLocalizedTextScreenItem>(pAmmoScreenItem->GetChild(TIDStringLiteral("Clip")));
		TUINonLocalizedTextScreenItem* pAmmoTotal = rtti_cast<TUINonLocalizedTextScreenItem>(pAmmoScreenItem->GetChild(TIDStringLiteral("Total")));

		if (pAmmoComponent && pAmmoClip && pAmmoTotal)
		{
			TString ammoClip("%d", pAmmoComponent->GetCurrentAmmoInClip());
			TString ammoMax("%d", pAmmoComponent->GetUnloadedAmmo());
			pAmmoClip->SetNonLocalizedText(ammoClip);
			pAmmoTotal->SetNonLocalizedText(ammoMax);
		}
	}
}
// Returns the weapon that the slot's weapon was upgraded to, or 0. The slot must not be empty.
IInstancePtr<IWeapon> _UI::TCombatWheelNode::GetUpgradedWeapon() const // FUNCTION: SHH 0x10d86060
{
	return rtti_cast<IWeapon>(m_pWeapon->m_pUpgrade);
}
// Returns the texts and inspection view of the upgraded weapon. Only call it for an upgraded slot.
TWeaponComponentSHVInfo* _UI::TCombatWheelNode::GetUpgradedWeaponInfo() const // FUNCTION: SHH 0x10d860e0
{
	IInstancePtr<IWeapon> pUpgradedWeapon = GetUpgradedWeapon();

	TArray<TWeaponComponentBase *> dComponentList;
	pUpgradedWeapon->GetComponents("SHVInfo", dComponentList);

	return rtti_cast<TWeaponComponentSHVInfo>(dComponentList[0]);
}
// Returns true if the slot's weapon still exists. Picking up or dropping one only counts after a refill.
bool _UI::TCombatWheelNode::IsAvailable() const // FUNCTION: SHH 0x10d86190
{
	return m_pWeapon.GetPtr() != 0;
}
// Returns true if the slot holds a weapon that has been upgraded.
bool _UI::TCombatWheelNode::IsUpgraded() const // FUNCTION: SHH 0x10d861b0
{
	if (m_pWeapon.GetPtr())
		return m_pWeapon->m_bIsUpgraded;

	return false;
}
// Returns the game's UI script, through which the slot finds its HUD items.
_UI::TUIScriptInterface* _UI::TCombatWheelNode::GetScriptInterface() const // FUNCTION: SHH 0x10d861f0
{
	return static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}








// Starts with the wheel closed, nothing selected and no weapons in the slots.
_UI::TUICombatWheelScript::TUICombatWheelScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d86210
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_wheelButtonHeldElapsed(0.0f),
	  m_timeUntilNextDpadPress(0.0f), m_currentSelectedIndex(-1), m_wheelDisabledCounter(0),
	  m_bWheelActive(false), m_bLockedOn(false)
{
}
// Deletes the close-up view of a weapon, if one is still open.
_UI::TUICombatWheelScript::~TUICombatWheelScript() // FUNCTION: SHH 0x10d862e0
{
	if (m_pInspectItem)
	{
		delete m_pInspectItem;
		m_pInspectItem = NULL;
	}
}
// Assigns the weapons to their slots, and fills in those that the player already carries.
void _UI::TUICombatWheelScript::InitInLevel() // FUNCTION: SHH 0x10d863d0
{
	SetupNodeList();
	PopulateNodeList();
}
// Blocks the wheel, or lifts one block. The blocks are counted, so each needs its own release.
void _UI::TUICombatWheelScript::DisableWheel(bool bDisable) // FUNCTION: SHH 0x10d863f0
{
	if (bDisable)
		++m_wheelDisabledCounter;
	else
		--m_wheelDisabledCounter;

	if (m_wheelDisabledCounter < 0)
		Log(TString("UIError: Input Disable Count reduced below 0"));

}
// Returns true while at least one block from DisableWheel is in effect.
bool _UI::TUICombatWheelScript::IsWheelDisabled() const // FUNCTION: SHH 0x10d864e0
{
	return m_wheelDisabledCounter > 0;
}
// Opens the wheel and keeps it open without the button being held.
void _UI::TUICombatWheelScript::Activate() // FUNCTION: SHH 0x10d86500
{
	TurnOnWheel(true);
}
// Returns true if the wheel may be used now: on the HUD, with a living player who is free to act.
bool _UI::TUICombatWheelScript::ShouldWheelTick() const // FUNCTION: SHH 0x10d86520
{
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return false;

	if (IsWheelDisabled())
		return false;

	if (TGO::Cine_IsCutsceneRunning())
		return false;


	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		return false;

	if (TRndPlaybackInterface::GetFullscreenPlaybackInterface())
		return false;

	if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::IsCurrentInvestigationInviting())
		return false;

	if (IInteractiveMesh::IsPlayerInInteractiveMesh())
		return false;

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (!pCharacter)
		return false;

	if (pCharacter->m_health.isDead || pCharacter->m_health.current <= 0.0f || pCharacter->m_isDeathInitiated)
		return false;

	if (pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return false;

	if (pCharacter->m_script->GetCurrentState()->GetScore() == 5)
		return false;

	if (GetSilentHillScriptInterface()->QuickInventory_IsActive())
		return false;

	if (GetSilentHillScriptInterface()->Reticule_IsActive())
		return false;

	return true;
}
// Reads the player's input to open, use and close the wheel. Also runs the quick weapon and flashlight buttons.
void _UI::TUICombatWheelScript::Tick(float elapsed) // FUNCTION: SHH 0x10d86740
{
	if (elapsed == 0.0f)
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream());
	bool bWheelButtonOn = TGO::GetButton(0xa, inputStream, false);
	bool bDpadUpOn = TGO::GetButton(0x1a, inputStream, false);
	bool bDpadLeftOn = TGO::GetButton(0x1c, inputStream, false);
	bool bDpadRightOn = TGO::GetButton(0x1d, inputStream, false);

	int quickSlot = -1;
	if (TGO::GetButton(0x51, inputStream, false))
		quickSlot = 0;
	else if (TGO::GetButton(0x52, inputStream, false))
		quickSlot = 1;
	else if (TGO::GetButton(0x53, inputStream, false))
		quickSlot = 2;
	else if (TGO::GetButton(0x54, inputStream, false))
		quickSlot = 3;
	else if (TGO::GetButton(0x55, inputStream, false))
		quickSlot = 4;
	else if (TGO::GetButton(0x56, inputStream, false))
		quickSlot = 5;
	else if (TGO::GetButton(0x57, inputStream, false))
		quickSlot = 6;
	else if (TGO::GetButton(0x58, inputStream, false))
		quickSlot = 7;

	if (m_timeUntilNextDpadPress >= 0.0f)
		m_timeUntilNextDpadPress -= elapsed;

	if (!bWheelButtonOn && !bDpadUpOn && !bDpadLeftOn && !bDpadRightOn && quickSlot == -1 && !IsWheelActive() && m_wheelButtonHeldElapsed <= 0.0f)
		return;

	if (!ShouldWheelTick())
	{
		if (IsWheelActive())
			TurnOffWheel(false);
		m_wheelButtonHeldElapsed = 0.0f;
		return;
	}

	if (!IsWheelActive() && !GetScriptInterface()->GetManager()->IsInputEnabled())
		return;

	if (!IsWheelActive() && m_timeUntilNextDpadPress < 0.0f)
	{
		if (bDpadUpOn)
		{
			ToggleFlashlight();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
		if (bDpadLeftOn)
		{
			DecrementCurrentWeapon();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
		if (bDpadRightOn)
		{
			IncrementCurrentWeapon();
			m_timeUntilNextDpadPress = 0.5f;
			return;
		}
		if (quickSlot != -1)
		{
			ClearNodeList();
			PopulateNodeList();
			ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (pPlayer)
			{
				IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
				if (pAlex)
				{
					char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
					if (!(pAlexScript && pAlexScript->IV.Reloading))
					{
						if (m_dNodeList[quickSlot].IsAvailable())
						{
							bool bDummy = false;
							SendEquipMessageToScript(quickSlot, bDummy);
							m_timeUntilNextDpadPress = 0.5f;
							return;
						}
					}
				}
			}
		}
	}

	if (InInspectionMode())
	{
		m_pInspectItem->Tick(elapsed);
		if (TGO::GetButton(0x31, inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			return;
		}
		if (TGO::GetButton(0x44, inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			return;
		}
		if (TGO::GetButton(0x2e, inputStream, true))
		{
			ClearInspectionMode();
			UpdateCurrentItemTitle();
			TurnOffWheel(true);
			return;
		}
		return;
	}

	if (IsWheelActive())
	{
		bool bMousePressed = TGO::GetButton(0x4f, inputStream, true);
		if (TGO::GetButton(8, inputStream, true) == true)
		{
			TurnOffWheel(false);
			GetSilentHillScriptInterface()->QuickInventory_Activate();
			return;
		}
		if (TGO::GetButton(0x31, inputStream, true))
		{
			TurnOffWheel(false);
			return;
		}
		TUICursorHoverController* pFlashlightHover = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("CombatWheelHover_Flashlight")));
		if (TGO::GetButton(0x36, inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pFlashlightHover && pFlashlightHover->IsHovering()))
		{
			ToggleFlashlight();
			UpdateFlashlight();
			return;
		}
		TUICursorHoverController* pRadio = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("CombatWheelHover_Radio")));
		if (TGO::GetButton(0x37, inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pRadio && pRadio->IsHovering()))
		{
			ToggleRadio();
			UpdateRadio();
			return;
		}
		int selectedIndex = GetSelectedIndex();
		if (selectedIndex != -1 && !m_dNodeList[selectedIndex].IsAvailable())
			selectedIndex = GetClosestSelectedIndex(selectedIndex);
		if (IStandard->base.pIF->pDynamicParams->inputstream && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			if (m_currentSelectedIndex != -1 && selectedIndex == -1)
				selectedIndex = m_currentSelectedIndex;
		}
		if (selectedIndex == m_currentSelectedIndex)
		{
			if (selectedIndex != -1 && TGO::GetButton(0x44, inputStream, true))
			{
				EnterInspectionMode();
				UpdateCurrentItemTitle();
				return;
			}
			if (selectedIndex != -1 && (TGO::GetButton(0x2e, inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed)))
			{
				TurnOffWheel(true);
				return;
			}
		}
		else
		{
			if (selectedIndex != -1 && m_dNodeList[selectedIndex].IsAvailable())
			{
				TurnOffController(m_currentSelectedIndex);
				TurnOnController(selectedIndex);
			}
			m_currentSelectedIndex = selectedIndex;
			UpdateCurrentItemTitle();
		}
	}

	if (bWheelButtonOn)
	{
		if (IsWheelLockedOn())
		{
			TurnOffWheel(true);
			return;
		}
		m_wheelButtonHeldElapsed += elapsed;
		if (!IsWheelActive() && m_wheelButtonHeldElapsed > 0.25f)
		{
			TurnOnWheel(false);
			return;
		}
	}
	else
	{
		if (IsWheelActive() && !IsWheelLockedOn())
		{
			TurnOffWheel(true);
			return;
		}
		else if (m_wheelButtonHeldElapsed > 0.0f)
		{
			TurnOnWheel(true);
		}
	}
}



































































































































































































// Closes the wheel without equipping anything and empties its slots, because the weapons go away with the map.
void _UI::TUICombatWheelScript::OnMapUnload() // FUNCTION: SHH 0x10d87210
{

	if (IsWheelActive())
	{
		TurnOffWheel(false);
	}

	ClearNodeList();
}

// Opens a close-up view of the selected weapon, with its name and description.
void _UI::TUICombatWheelScript::EnterInspectionMode() // FUNCTION: SHH 0x10d87250
{
	m_pInspectItem = new TInspectItem;




	IInstancePtr<IWeapon> pWeapon;
	TWeaponComponentSHVInfo* pWeaponInfo;
	if (m_dNodeList[m_currentSelectedIndex].IsUpgraded()) {
		pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();

		pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetUpgradedWeaponInfo();
	}
	else {
		pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();
		pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetWeaponInfo();
	}



	float inspectionDepth = pWeaponInfo->GetInspectionDepth();
	float inspectionXRotation = pWeaponInfo->GetInspectionXRotation();
	float inspectionYRotation = pWeaponInfo->GetInspectionYRotation();
	float inspectionZRotation = pWeaponInfo->GetInspectionZRotation();

	m_pInspectItem->Init(pWeapon, inspectionDepth, inspectionXRotation, inspectionYRotation, inspectionZRotation, true);
	m_pInspectItem->StartInspect();

	TUIWordWrappedTextScreenItem* pItemTitle = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemName"));
	TUIWordWrappedTextScreenItem* pItemDescription = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemDescription"));

	if (pItemTitle)
		pItemTitle->SetText(pWeaponInfo->GetTitleTextTag());

	if (pItemDescription) pItemDescription->SetText(pWeaponInfo->GetDescriptionTextTag());

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOn"));
	if (pController) pController->Trigger(0);
}
// Closes the close-up view at once, without waiting for its closing animation, and hides its text.
void _UI::TUICombatWheelScript::ClearInspectionMode() // FUNCTION: SHH 0x10d876e0
{
	if (m_pInspectItem)
	{
		m_pInspectItem->PlayerInput_Back();


		while (m_pInspectItem->Tick(TGO::Time_GetTrueElapsed()))
		{
			m_pInspectItem->PlayerInput_Back();
		}

		delete m_pInspectItem;
		m_pInspectItem = NULL;
	}

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOff"));

	if (pController)
		pController->Trigger(0);
}
// Shows the selected weapon's name, a "no weapons" text if all slots are empty, or nothing.
void _UI::TUICombatWheelScript::UpdateCurrentItemTitle() // FUNCTION: SHH 0x10d87840
{
	TUITextScreenItem* pTitleScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_CurrentItem_Title"));

	if (pTitleScreenItem)
	{
		if (GetNumberOfActiveNodes() == 0)
		{
			pTitleScreenItem->SetVisible(true);
			pTitleScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_WEAPONS"));
		}
		else if (InInspectionMode())
		{
			pTitleScreenItem->SetVisible(false);
		}
		else if (m_currentSelectedIndex == -1 || !m_dNodeList[m_currentSelectedIndex].IsAvailable())
		{
			pTitleScreenItem->SetVisible(false);
		}
		else
		{
			pTitleScreenItem->SetVisible(true);

			if (m_dNodeList[m_currentSelectedIndex].IsUpgraded())
				pTitleScreenItem->SetText(m_dNodeList[m_currentSelectedIndex].GetUpgradedWeaponInfo()->GetTitleTextTag());
			else
				pTitleScreenItem->SetText(m_dNodeList[m_currentSelectedIndex].GetWeaponInfo()->GetTitleTextTag());
		}
	}
}
// Shows the wheel's flashlight icon if the player may switch the light, and marks it if the light is on.
void _UI::TUICombatWheelScript::UpdateFlashlight() // FUNCTION: SHH 0x10d87ac0
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());

	if (!pAlex) return;


	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Flashlight"));

	if (!IsFlashlightAvailable())
	{
		pScreenItem->SetBaseAlpha(0.0f);
	}
	else
	{
		pScreenItem->SetBaseAlpha(1.0f);
	}

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Flashlight_On"));

	if (pScreenItem)
	{
		if (!TFlashlight::m_bOn || !IsFlashlightAvailable())
			pScreenItem->SetVisible(false);
		else
			pScreenItem->SetVisible(true);
	}
}
// Shows the wheel's radio icon if the radio is enabled, and marks it if the radio is on.
void _UI::TUICombatWheelScript::UpdateRadio() // FUNCTION: SHH 0x10d87c50
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Radio"));

	if (!IsRadioAvailable())
	{
		pScreenItem->SetBaseAlpha(0.0f);
	}
	else
	{
		pScreenItem->SetBaseAlpha(1.0f);
	}

	pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("CombatWheel_Radio_On"));

	if (pScreenItem)
	{
		if (!ISilentHillRadio::s_bToggledOn || !IsRadioAvailable())
			pScreenItem->SetVisible(false);
		else
			pScreenItem->SetVisible(true);
	}
}
// Tells the player character's script to switch the flashlight on or off.
void _UI::TUICombatWheelScript::ToggleFlashlight() // FUNCTION: SHH 0x10d87dd0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_ToggleOnOffState"), 0.0f, 0);
}
// Switches the radio on or off, and tells the player character's script if the radio is enabled.
void _UI::TUICombatWheelScript::ToggleRadio() // FUNCTION: SHH 0x10d87e60
{
	if (ISilentHillRadio::s_bToggledOn == true) ISilentHillRadio::s_bToggledOn = false; else ISilentHillRadio::s_bToggledOn = true;




	if (IsRadioAvailable())
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		if (pPlayer)
			pPlayer->ExecuteScript(TIDStringLiteral("Radio_ToggleOnOffState"), 0.0f, 0);
	}

}
// Asks the player character's script whether the player may switch the flashlight right now.
bool _UI::TUICombatWheelScript::IsFlashlightAvailable() // FUNCTION: SHH 0x10d87f20
{
	TSlongMessage lightMessage(0, 0);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_IsPlayerInputAllowed"), 0.0f, &lightMessage);

	if (lightMessage.m_Value == 1)
		return true;

	return false;
}
// Returns the "RadioEnabled" game variable. Warns and returns false if there is no such variable.
bool _UI::TUICombatWheelScript::IsRadioAvailable() // FUNCTION: SHH 0x10d87fd0
{
	TVariableDefinition variableDef;

	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("RadioEnabled"), variableDef))
	{
		Warning(WARNING_LevelDesign, TString("The radio enabled variable '%s' was not found in the Variables.xml file.", TIDStringLiteral("RadioEnabled").ToCharPtr()));
		return false;
	}

	return variableDef.m_bValue;
}
// Returns the filled slot nearest to this one, or -1. Wraps from the last slot to the first, not back.
int _UI::TUICombatWheelScript::GetClosestSelectedIndex(int index) const // FUNCTION: SHH 0x10d88190
{
	if (m_dNodeList[index].IsAvailable())
		return index;

	int minDist = COMBATWHEEL_NUM_NODES;
	int closestIndex = -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (!m_dNodeList[i].IsAvailable())
			continue;

		int dist = MAbs(index - i);
		int wrapDist = MAbs(index - i - COMBATWHEEL_NUM_NODES);

		if (dist < minDist)
		{
			minDist = dist;
			closestIndex = i;
		}
		if (wrapDist < minDist)
		{
			minDist = wrapDist;
			closestIndex = i;
		}
	}

	return closestIndex;
}
int _UI::TUICombatWheelScript::GetSelectedIndex() const // FUNCTION: SHH 0x10d882b0
{
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TIDString hoverNames[14] = {
			TIDString("CombatWheelHover_Knife"),
			TIDString("CombatWheelHover_Dagger"),
			TIDString("CombatWheelHover_Pipe"),
			TIDString("CombatWheelHover_CrowBar"),
			TIDString("CombatWheelHover_Axe"),
			TIDString("CombatWheelHover_PulaskiAxe"),
			TIDString("CombatWheelHover_Saw"),
			TIDString("CombatWheelHover_HandGun"),
			TIDString("CombatWheelHover_LaserGun"),
			TIDString("CombatWheelHover_ShotGun"),
			TIDString("CombatWheelHover_Rifle"),
			TIDString("CombatWheelHover_HandGun_Upgrade"),
			TIDString("CombatWheelHover_ShotGun_Upgrade"),
			TIDString("CombatWheelHover_Rifle_Upgrade")
		};
		const int numItems = 14;
		int indexMap[14] = { 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 4, 6, 7 };
		int index = -1;
		for (int i = 0; i < numItems; ++i)
		{
			TUICursorHoverController* pController = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(hoverNames[i]));
			if (pController && pController->IsHovering())
			{
				index = indexMap[i];
				break;
			}
		}
		return index;
	}
	else
	{
		float x = TGO::GetControl(3, 0xff) + TGO::GetControl(2, 0xff);
		float y = TGO::GetControl(0, 0xff) + TGO::GetControl(1, 0xff);
		if (MAbs(x) < 0.1f && MAbs(y) < 0.1f)
		{
			x = TGO::GetControl(0x13, 0xff);
			y = TGO::GetControl(0x14, 0xff);
		}
		if (MAbs(x) < 0.1f && MAbs(y) < 0.1f)
		{
			return -1;
		}
		TVector2 point1(0.0f, 1.0f);
		TVector2 point(x, y);
		point.Normalize();
		float angle = point1 ^ point;
		float degrees = MACos(angle) * 57.29578f;
		if (x < 0.0f)
		{
			degrees = 360.0f - degrees;
		}
		degrees = (float)((int)degrees % 360);
		int sizeofArc = 360 / COMBATWHEEL_NUM_NODES;
		float selection = degrees / (float)sizeofArc;
		return (int)(selection + 0.5) % COMBATWHEEL_NUM_NODES;
	}
}
// Returns the slot that holds this weapon, or -1 if none does.
int _UI::TUICombatWheelScript::GetIndexOfWeapon(IInstancePtr<IWeapon> pWeapon) const // FUNCTION: SHH 0x10d88930
{
	if (!pWeapon.GetPtr())
		return -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (m_dNodeList[i].GetWeapon() == pWeapon)
			return i;
	}

	return -1;
}
// Returns how many slots hold a weapon.
int _UI::TUICombatWheelScript::GetNumberOfActiveNodes() const // FUNCTION: SHH 0x10d88a30
{
	int count = 0;

	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		if (m_dNodeList[i].IsAvailable())
			++count;
	}

	return count;
}

// Opens the wheel and pauses the game. With bLockOn, it stays open when the button is released.
void _UI::TUICombatWheelScript::TurnOnWheel(bool bLockOn) // FUNCTION: SHH 0x10d88a90
{
	if (IsWheelActive())
		return;

	if (!ShouldWheelTick())
		return;

	m_bWheelActive = true;
	m_bLockedOn = bLockOn;
	m_currentSelectedIndex = -1;

	ClearNodeList();
	PopulateNodeList();
	UpdateCurrentItemTitle();
	UpdateFlashlight();
	UpdateRadio();

	GetSilentHillScriptInterface()->HealthBar_Activate(0.5f);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(false);
	TGO::OverrideFreezeState(true, false, true, false);

	TUIController* pTurnOnController = GetWheelTurnOnController();
	if (pTurnOnController)
		pTurnOnController->Trigger(0);
}
// Closes the wheel and resumes the game. If asked to, equips the selected weapon.
void _UI::TUICombatWheelScript::TurnOffWheel(bool bEquipSelectedItem) // FUNCTION: SHH 0x10d88b80
{
	ClearInspectionMode();

	m_bWheelActive = false;
	m_timeUntilNextDpadPress = 0.5f;
	m_bLockedOn = false;
	m_wheelButtonHeldElapsed = 0.0f;

	unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream());
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMBATWHEEL_COMMAND_RELOAD, true);

	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(true);
	TGO::ResumeFreezeState();

	TurnOffController(m_currentSelectedIndex);

	TUIController* pTurnOffController = GetWheelTurnOffController();
	if (pTurnOffController)
		pTurnOffController->Trigger(0);

	if (bEquipSelectedItem)
	{
		SendEquipMessageToScript(m_currentSelectedIndex, bEquipSelectedItem);
		AnimateSelectedWeapon(m_currentSelectedIndex);
	}
}
// Highlights a slot. Ignores -1 and empty slots.
void _UI::TUICombatWheelScript::TurnOnController(int nodeIndex) // FUNCTION: SHH 0x10d88c80
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOn();
}
// Removes the highlight from a slot. Ignores -1 and empty slots.
void _UI::TUICombatWheelScript::TurnOffController(int nodeIndex) // FUNCTION: SHH 0x10d88cd0
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOff();
}
// Plays the selection animation of a filled slot. No slot has one set up, so nothing is seen.
void _UI::TUICombatWheelScript::AnimateSelectedWeapon(int nodeIndex) // FUNCTION: SHH 0x10d88d20
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].Select();
}





// Asks the player character's script to equip the weapon in this slot. bAlreadyEquipped tells whether it was
// already in the player's hands; for an empty slot it stays unchanged.
void _UI::TUICombatWheelScript::SendEquipMessageToScript(int nodeIndex, bool& bAlreadyEquipped) // FUNCTION: SHH 0x10d88d70
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	TSlongMessage equipMessage(0, m_dNodeList[nodeIndex].GetWeapon()->GetPickupID());

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_EquipEvent"), 0.0f, &equipMessage);

	if (equipMessage.m_Value == -1)
		bAlreadyEquipped = true;
	else
		bAlreadyEquipped = false;
}
// Equips the next weapon the player has, starting over after the last slot. Not while reloading.
void _UI::TUICombatWheelScript::IncrementCurrentWeapon() // FUNCTION: SHH 0x10d88ea0
{
	ClearNodeList();
	PopulateNodeList();

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	bool bDummy = false;

	if (pPlayer)
	{
		IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
		if (pAlex)
		{
			char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
			if (pAlexScript && pAlexScript->IV.Reloading) return;
		}
		IWeapon* pCurrentWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->HeldItem());
		int currentWeaponIndex = GetIndexOfWeapon(pCurrentWeapon);
		int index = currentWeaponIndex + 1;

		for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
		{
			if (index >= COMBATWHEEL_NUM_NODES) index = 0;

			if (m_dNodeList[index].IsAvailable())
			{ SendEquipMessageToScript(index, bDummy); return; }
			else
				++index;
		}
	}

}
// Equips the previous weapon the player has, going on from the last slot after the first. Not while reloading.
void _UI::TUICombatWheelScript::DecrementCurrentWeapon() // FUNCTION: SHH 0x10d89010
{
	ClearNodeList();
	PopulateNodeList();

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	bool bDummy = false;

	if (pPlayer)
	{
		IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
		if (pAlex)
		{
			char_script_Alex* pAlexScript = rtti_cast<char_script_Alex>(pAlex->m_script);
			if (pAlexScript && pAlexScript->IV.Reloading) return;
		}
		IWeapon* pCurrentWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->HeldItem());
		int currentWeaponIndex = GetIndexOfWeapon(pCurrentWeapon);
		int index = currentWeaponIndex - 1;

		for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
		{
			if (index < 0) index = COMBATWHEEL_NUM_NODES - 1;

			if (m_dNodeList[index].IsAvailable())
			{ SendEquipMessageToScript(index, bDummy); return; }
			else
				--index;
		}
	}

}
void _UI::TUICombatWheelScript::SetupNodeList() // FUNCTION: SHH 0x10d89180
{
	m_dNodeList[0].Setup("largeknife", TIDStringLiteral("CombatWheel_Knife_Container"), TIDStringLiteral("CombatWheel_Knife_TurnOn"), TIDStringLiteral("CombatWheel_Knife_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[1].Setup("pipe", TIDStringLiteral("CombatWheel_Pipe_Container"), TIDStringLiteral("CombatWheel_Pipe_TurnOn"), TIDStringLiteral("CombatWheel_Pipe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[4].Setup("pistol", TIDStringLiteral("CombatWheel_HandGun_Container"), TIDStringLiteral("CombatWheel_HandGun_TurnOn"), TIDStringLiteral("CombatWheel_HandGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_HandGun_Ammo"));
	m_dNodeList[2].Setup("axe", TIDStringLiteral("CombatWheel_Axe_Container"), TIDStringLiteral("CombatWheel_Axe_TurnOn"), TIDStringLiteral("CombatWheel_Axe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[3].Setup("saw", TIDStringLiteral("CombatWheel_Saw_Container"), TIDStringLiteral("CombatWheel_Saw_TurnOn"), TIDStringLiteral("CombatWheel_Saw_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[5].Setup("laser", TIDStringLiteral("CombatWheel_LaserGun_Container"), TIDStringLiteral("CombatWheel_LaserGun_TurnOn"), TIDStringLiteral("CombatWheel_LaserGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[7].Setup("rifle", TIDStringLiteral("CombatWheel_Rifle_Container"), TIDStringLiteral("CombatWheel_Rifle_TurnOn"), TIDStringLiteral("CombatWheel_Rifle_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_Rifle_Ammo"));
	m_dNodeList[6].Setup("shotgun", TIDStringLiteral("CombatWheel_ShotGun_Container"), TIDStringLiteral("CombatWheel_ShotGun_TurnOn"), TIDStringLiteral("CombatWheel_ShotGun_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_ShotGun_Ammo"));

	m_dNodeList[0].SetupUpgrade(TIDStringLiteral("CombatWheel_Dagger_Container"), TIDStringLiteral("CombatWheel_Dagger_TurnOn"), TIDStringLiteral("CombatWheel_Dagger_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[1].SetupUpgrade(TIDStringLiteral("CombatWheel_CrowBar_Container"), TIDStringLiteral("CombatWheel_CrowBar_TurnOn"), TIDStringLiteral("CombatWheel_CrowBar_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));
	m_dNodeList[2].SetupUpgrade(TIDStringLiteral("CombatWheel_PulaskiAxe_Container"), TIDStringLiteral("CombatWheel_PulaskiAxe_TurnOn"), TIDStringLiteral("CombatWheel_PulaskiAxe_TurnOff"), TIDStringLiteral(""), TIDStringLiteral(""));

	m_dNodeList[4].SetupUpgrade(TIDStringLiteral("CombatWheel_HandGun_Upgrade_Container"), TIDStringLiteral("CombatWheel_HandGun_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_HandGun_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_HandGun_Upgrade_Ammo"));
	m_dNodeList[7].SetupUpgrade(TIDStringLiteral("CombatWheel_Rifle_Upgrade_Container"), TIDStringLiteral("CombatWheel_Rifle_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_Rifle_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_Rifle_Upgrade_Ammo"));
	m_dNodeList[6].SetupUpgrade(TIDStringLiteral("CombatWheel_ShotGun_Upgrade_Container"), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_TurnOn"), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_TurnOff"), TIDStringLiteral(""), TIDStringLiteral("CombatWheel_ShotGun_Upgrade_Ammo"));
}
// Empties all slots and hides their pictures.
void _UI::TUICombatWheelScript::ClearNodeList() // FUNCTION: SHH 0x10d8a580
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		m_dNodeList[i].Clear();
	}
}
// Puts the weapons the player carries into their slots, unless "HideAllWeapons" is set.
void _UI::TUICombatWheelScript::PopulateNodeList() // FUNCTION: SHH 0x10d8a5c0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (!pPlayer)
		return;


	TVariableDefinition variableDef;

	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("HideAllWeapons"), variableDef))
	{
		if (variableDef.m_bValue)
			return;
	}

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->FindByName(m_dNodeList[i].GetPickupName()));

		if (!pWeapon)
			continue;

		TArray<TWeaponComponentBase *> dComponents;
		pWeapon->GetComponents("SHVInfo", dComponents);

		if (dComponents.Length() == 0)
			continue;

		TWeaponComponentSHVInfo* pWeaponInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);

		if (!pWeaponInfo)
			continue;

		m_dNodeList[i].SetItem(pWeapon, pWeaponInfo);
	}
}
// Returns the HUD controller that brings the wheel on screen.
_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOnController() const // FUNCTION: SHH 0x10d8a810
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOn"));
}
// Returns the HUD controller that takes the wheel off the screen.
_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOffController() const // FUNCTION: SHH 0x10d8a8c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOff"));
}

#include "StdDynArray.hpp"
struct IInvestigationFocusPoint;

// FUNCTION: SHH 0x10d8c600 ??1?$IInstancePtr@UIWeapon@@@@QAE@XZ


// FUNCTION: SHH 0x10d8c840 ??1?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAE@XZ

// FUNCTION: SHH 0x10d8c970 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ

// FUNCTION: SHH 0x10d8c9b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ

// FUNCTION: SHH 0x10d8cbd0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d8c610 ??1?$TArray@UTBlurJitter@@@@UAE@XZ

// FUNCTION: SHH 0x10d8c720 ?OnHeapSwitch@?$TArray@UTBlurJitter@@@@UAEXXZ

// FUNCTION: SHH 0x10d8c760 ?OnHeapReset@?$TArray@UTBlurJitter@@@@UAEXXZ

// FUNCTION: SHH 0x10d8cb90 ??_E?$TArray@UTBlurJitter@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d8cab0 ??$rtti_cast@UTUINonLocalizedTextScreenItem@_UI@@@@YAPAUTUINonLocalizedTextScreenItem@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10d8c1a0 ??_GTUICombatWheelScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d8c1e0 ??1TCombatWheelNode@_UI@@QAE@XZ
// FUNCTION: SHH 0x10d8c010 ??_ETUISilentHillScript@_UI@@UAEPAXI@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x10d8c2f0 ??1IInvestigationFocusState@@QAE@XZ
// FUNCTION: SHH 0x10d8c560 ?GetTitleTextTag@TWeaponComponentSHVInfo@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x10d8c5b0 ?GetDescriptionTextTag@TWeaponComponentSHVInfo@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x10d8cb20 ??$rtti_cast@UTWeaponComponentSHVInfo@@@@YAPAUTWeaponComponentSHVInfo@@PAUTRTTI@@@Z
