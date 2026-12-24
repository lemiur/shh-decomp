#include "RenderAPI.h"
#include "SHV_SHELL_QuickInventory.h"
#include "SHV_ISilentHillGuiManager.h"
#include "IWeapon.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_WpncomSHVInfo.h"
#include "SHV_IInvestigation.h"
#include "SHV_TInspectItem.h"
#include "SHV_SHELL_GameScript.h"
#include "ICinematicsManager.h"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "CharacterInventory.h"
#include "CommandManager.h"
#include "GO.h"
#include "ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "StdMathInclude.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#define _NUMBER_OF_INVENTORY_NODES 12
#include "SHV_ISilentHillQuickInventoryBound.h"
















// Returns the dot product of two 2D vectors.
static inline float operator^(const TVector2& a, const TVector2& b) { return b.x * a.x + b.y * a.y; }
_UI::TInventoryWheelNode::TInventoryWheelNode() : m_pWeapon(0), m_pWeaponInfo(0) // FUNCTION: SHH 0x10db97a0
{

}
// Stores the names of the slot's icon and of the controllers that highlight, unhighlight and select it.
void _UI::TInventoryWheelNode::Setup(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController) // FUNCTION: SHH 0x10db9830
{
	m_screenItemName = screenItemName;
	m_turnOnControllerName = turnOnController;
	m_turnOffControllerName = turnOffController;
	m_selectControllerName = selectController;
}
// Puts an item in this slot of the wheel and shows its small icon.
void _UI::TInventoryWheelNode::SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo) // FUNCTION: SHH 0x10db9880
{
	m_pWeapon = pWeapon;
	m_pWeaponInfo = pWeaponInfo;

	TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
	{
		pScreenItem->SetVisible(true);
		pScreenItem->SetTexture(pWeaponInfo->GetSmallIconFileName());
	}
}
// Empties the slot, hides its icon and also releases the icon's texture.
void _UI::TInventoryWheelNode::Reset() // FUNCTION: SHH 0x10db99b0
{
	TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
	{
		pScreenItem->SetVisible(false);
		pScreenItem->ClearTexture(true);
	}

	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}
// Empties the slot and hides its icon. Unlike Reset, it keeps the texture.
void _UI::TInventoryWheelNode::Clear() // FUNCTION: SHH 0x10db9ab0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}
// Plays the controller that highlights this slot.
void _UI::TInventoryWheelNode::TurnOn() // FUNCTION: SHH 0x10db9ba0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOnControllerName));

	if (pController)
		pController->Trigger(0);
}
// Plays the controller that removes the highlight from this slot.
void _UI::TInventoryWheelNode::TurnOff() // FUNCTION: SHH 0x10db9c60
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOffControllerName));

	if (pController)
		pController->Trigger(0);
}
// Plays the controller that shows this slot being chosen.
void _UI::TInventoryWheelNode::Select() // FUNCTION: SHH 0x10db9d20
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_selectControllerName));

	if (pController)
		pController->Trigger(0);
}
// Returns true if there is an item in this slot.
bool _UI::TInventoryWheelNode::IsAvailable() const // FUNCTION: SHH 0x10db9de0
{
	return m_pWeapon.GetPtr() != 0;
}
// Returns the script interface of the in-game UI.
_UI::TUIScriptInterface* _UI::TInventoryWheelNode::GetScriptInterface() const // FUNCTION: SHH 0x10db9e00
{
	return ((ISilentHillUIManager*)ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}





// Starts without an item. Setup says which pickup and which icon belong to it.
_UI::TInventoryHealthItem::TInventoryHealthItem() : m_pWeapon(0), m_pWeaponInfo(0) // FUNCTION: SHH 0x10db9e20
{

}
// Stores the pickup's name and its icon. The icon that was set before is dimmed first.
void _UI::TInventoryHealthItem::Setup(const TString& pickupName, const TIDString& screenItemName) // FUNCTION: SHH 0x10db9e90
{
	Clear();
	m_pickupName = pickupName;
	m_screenItemName = screenItemName;
}
// Lights up the icon of the health item and shows how many of them the player carries.
void _UI::TInventoryHealthItem::SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo, int count) // FUNCTION: SHH 0x10db9ed0
{
	m_pWeapon = pWeapon;
	m_pWeaponInfo = pWeaponInfo;

	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
	{
		pScreenItem->SetBaseAlpha(1.0f);

		TUINonLocalizedTextScreenItem* pCountItem = rtti_cast<TUINonLocalizedTextScreenItem>(pScreenItem->GetChild(TIDStringLiteral("Count")));

		if (pCountItem)
		{
			TString healthCount("%d", count);
			pCountItem->SetNonLocalizedText(healthCount);
		}
	}
}
// Forgets the item without changing its icon.
void _UI::TInventoryHealthItem::Reset() // FUNCTION: SHH 0x10dba080
{
	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}
// Forgets the item, dims its icon and sets the number to 0.
void _UI::TInventoryHealthItem::Clear() // FUNCTION: SHH 0x10dba0d0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
	{
		pScreenItem->SetBaseAlpha(0.35f);

		TUINonLocalizedTextScreenItem* pCountItem = rtti_cast<TUINonLocalizedTextScreenItem>(pScreenItem->GetChild(TIDStringLiteral("Count")));

		if (pCountItem)
		{
			TString healthCount("%d", 0);
			pCountItem->SetNonLocalizedText(healthCount);
		}
	}

	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}
// Returns true if the player had this health item when the list was last filled.
bool _UI::TInventoryHealthItem::IsAvailable() const // FUNCTION: SHH 0x10dba280
{
	return m_pWeapon.GetPtr() != 0;
}
// Returns the script interface of the in-game UI.
_UI::TUIScriptInterface* _UI::TInventoryHealthItem::GetScriptInterface() const // FUNCTION: SHH 0x10dba2a0
{
	return ((ISilentHillUIManager*)ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}









// Starts with the wheel closed, no slot selected and nothing blocking it.
_UI::TUIInventoryWheelScript::TUIInventoryWheelScript(_UI::TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dba2c0
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_wheelButtonHeldElapsed(0.0f), m_currentSelectedIndex(-1), m_wheelDisabledCounter(0), m_bWheelActive(false), m_bLockedOn(false)
{
}
// Deletes the item that is being inspected, if any.
_UI::TUIInventoryWheelScript::~TUIInventoryWheelScript() // FUNCTION: SHH 0x10dba3a0
{
	if (m_pInspectItem)
	{
		delete m_pInspectItem;
		m_pInspectItem = 0;
	}
}
// Names the twelve slots of the wheel and the two health items at the start of a level.
void _UI::TUIInventoryWheelScript::InitInLevel() // FUNCTION: SHH 0x10dba4a0
{
	SetupNodeList();
	SetupHealthItems();
}
// Blocks or allows the wheel. Calls are counted, so each block needs its own release.
void _UI::TUIInventoryWheelScript::DisableWheel(bool bDisable) // FUNCTION: SHH 0x10dba4c0
{
	if (bDisable)
		m_wheelDisabledCounter++;
	else
		m_wheelDisabledCounter--;

	if (m_wheelDisabledCounter < 0)
		Log(TString("UIError: Input Disable Count reduced below 0"));

}
// Returns true while at least one block set by DisableWheel is in force.
bool _UI::TUIInventoryWheelScript::IsWheelDisabled() const // FUNCTION: SHH 0x10dba5b0
{
	return m_wheelDisabledCounter > 0;
}
// Opens the wheel so that it stays open without the button being held.
void _UI::TUIInventoryWheelScript::Activate() // FUNCTION: SHH 0x10dba5d0
{
	TurnOnWheel(true);
}
// Returns false when the wheel must stay closed, such as in cutscenes, movies and fades, or for a dead player.
bool _UI::TUIInventoryWheelScript::ShouldWheelTick() const // FUNCTION: SHH 0x10dba5f0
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
	if (IInteractiveMesh::IsPlayerInInteractiveMesh())
		return false;
	if (!IInvestigation::DoesCurrentInvestigationAllowInventory() && !IInvestigation::IsCurrentInvestigationInviting())
		return false;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return false;
	if (pPlayer->m_health.isDead || pPlayer->m_health.current <= 0.0 || pPlayer->m_isDeathInitiated)
		return false;
	if (pPlayer->m_script->GetCurrentState()->GetScore() == 5)
		return false;
	if (GetSilentHillScriptInterface()->Reticule_IsActive())
		return false;
	if (GetSilentHillScriptInterface()->CombatWheel_IsActive())
		return false;
	return true;
}
// Empties all slots and health items when the level is cleaned up, and releases the slots' textures.
void _UI::TUIInventoryWheelScript::CleanupLevelData() // FUNCTION: SHH 0x10dba7b0
{


	for (unsigned int i = 0; i < sizeof(m_dNodeList) / sizeof(m_dNodeList[0]); i++)
	{
		m_dNodeList[i].Reset();
	}

	for (unsigned int i = 0; i < sizeof(m_dHealthList) / sizeof(m_dHealthList[0]); i++)
	{
		m_dHealthList[i].Reset();
	}
}
// Closes the wheel when the map is unloaded, without using the selected item.
void _UI::TUIInventoryWheelScript::OnMapUnload() // FUNCTION: SHH 0x10dba820
{
	if (IsWheelActive())
		TurnOffWheel(false);
}

// Opens the wheel on a tap (stays open) or a hold (uses the item on release), and runs selection and use.
void _UI::TUIInventoryWheelScript::Tick(float elapsed) // FUNCTION: SHH 0x10dba850
{
	if (elapsed == 0.0f)
		return;

	unsigned char inputStream = GetSilentHillScriptInterface()->GetPlayerInputStream();
	bool bWheelButtonOn = TGO::GetButton(8, inputStream, false);

	if (!bWheelButtonOn && !IsWheelActive() && m_wheelButtonHeldElapsed <= 0.0f)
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
		if (TGO::GetButton(0xa, inputStream, true) == true)
		{
			if (!IInvestigation::AnInvestigationIsActive() || IInvestigation::IsCurrentInvestigationInviting())
			{
				TurnOffWheel(false);
				GetSilentHillScriptInterface()->CombatWheel_Activate();
			}
			return;
		}
		if (TGO::GetButton(0x31, inputStream, true))
		{
			TurnOffWheel(false);
			return;
		}
		TUICursorHoverController* pHealthDrink = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("QuickInventoryHover_HealthDrink")));
		if (TGO::GetButton(0x36, inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pHealthDrink && pHealthDrink->IsHovering()))
		{
			if (UseHealthItem(0))
			{
				ClearHealthItems();
				PopulateHealthItems();
			}
			return;
		}
		TUICursorHoverController* pFirstAidController = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(TIDStringLiteral("QuickInventoryHover_FirstAidKit")));
		if (TGO::GetButton(0x37, inputStream, true) || ((!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMousePressed && pFirstAidController && pFirstAidController->IsHovering()))
		{
			if (UseHealthItem(1))
			{
				ClearHealthItems();
				PopulateHealthItems();
			}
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
// Shows a close-up of the selected item with its name and description.
void _UI::TUIInventoryWheelScript::EnterInspectionMode() // FUNCTION: SHH 0x10dbaf70
{
	m_pInspectItem = new TInspectItem;
	IInstancePtr<IWeapon> pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();
	TWeaponComponentSHVInfo* pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetWeaponInfo();
	float inspectionDepth = pWeaponInfo->GetInspectionDepth();
	float inspectionXRotation = pWeaponInfo->GetInspectionXRotation();
	float inspectionYRotation = pWeaponInfo->GetInspectionYRotation();
	float inspectionZRotation = pWeaponInfo->GetInspectionZRotation();
	m_pInspectItem->Init(pWeapon, inspectionDepth, inspectionXRotation, inspectionYRotation, inspectionZRotation, true);
	m_pInspectItem->StartInspect();
	TUIWordWrappedTextScreenItem* pItemName = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemName"));
	TUIWordWrappedTextScreenItem* pItemDescription = rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("InspectionText_ItemDescription"));
	if (pItemName)
		pItemName->SetText(pWeaponInfo->GetTitleTextTag());
	if (pItemDescription)
		pItemDescription->SetText(pWeaponInfo->GetDescriptionTextTag());
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOn"));
	if (pController)
		pController->Trigger(0);
}
// Ends the close-up of the item, if there is one, and hides its text.
void _UI::TUIInventoryWheelScript::ClearInspectionMode() // FUNCTION: SHH 0x10dbb350
{
	if (m_pInspectItem)
	{
		m_pInspectItem->PlayerInput_Back();
		while (m_pInspectItem->Tick(TGO::Time_GetTrueElapsed()))
			m_pInspectItem->PlayerInput_Back();
		delete m_pInspectItem;
		m_pInspectItem = 0;
	}
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("InspectionText_TurnOff"));
	if (pController)
		pController->Trigger(0);
}
// Shows the name of the selected item, or "no items" if the wheel is empty.
void _UI::TUIInventoryWheelScript::UpdateCurrentItemTitle() // FUNCTION: SHH 0x10dbb4b0
{
	TUITextScreenItem* pTitle = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("QuickInventory_CurrentItem_Title"));
	if (pTitle)
	{
		if (GetNumberOfActiveNodes() == 0)
		{
			pTitle->SetVisible(true);
			pTitle->SetText(TIDStringLiteral("IDS_SHELL_NO_ITEMS"));
		}
		else if (m_currentSelectedIndex == -1 || !m_dNodeList[m_currentSelectedIndex].IsAvailable())
		{
			pTitle->SetVisible(false);
		}
		else
		{
			pTitle->SetVisible(true);
			pTitle->SetText(m_dNodeList[m_currentSelectedIndex].GetWeaponInfo()->GetTitleTextTag());
		}
	}
}
// Returns the filled slot nearest to this one, or -1 if there is none. Wraps round only upward, from 11 to 0.
int _UI::TUIInventoryWheelScript::GetClosestSelectedIndex(int index) const // FUNCTION: SHH 0x10dbb670
{
	if (m_dNodeList[index].IsAvailable())
		return index;
	int closestDist = 12;
	int closestIndex = -1;
	for (int i = 0; i < 12; ++i)
	{
		if (!m_dNodeList[i].IsAvailable())
			continue;
		int dist = MAbs(index - i);
		int wrapDist = MAbs(index - i - 12);
		if (dist < closestDist)
		{
			closestDist = dist;
			closestIndex = i;
		}
		if (wrapDist < closestDist)
		{
			closestDist = wrapDist;
			closestIndex = i;
		}
	}
	return closestIndex;
}
// Returns the slot under the mouse cursor, or the one a stick points at (slot 0 is up). Returns -1 if none.
int _UI::TUIInventoryWheelScript::GetSelectedIndex() const // FUNCTION: SHH 0x10dbb790
{
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TIDString hoverNames[12] = {
			TIDString("QuickInventoryHover_Item1"),
			TIDString("QuickInventoryHover_Item2"),
			TIDString("QuickInventoryHover_Item3"),
			TIDString("QuickInventoryHover_Item4"),
			TIDString("QuickInventoryHover_Item5"),
			TIDString("QuickInventoryHover_Item6"),
			TIDString("QuickInventoryHover_Item7"),
			TIDString("QuickInventoryHover_Item8"),
			TIDString("QuickInventoryHover_Item9"),
			TIDString("QuickInventoryHover_Item10"),
			TIDString("QuickInventoryHover_Item11"),
			TIDString("QuickInventoryHover_Item12")
		};
		const int numItems = 12;
		int index = -1;
		for (int i = 0; i < numItems; ++i)
		{
			TUICursorHoverController* pController = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(hoverNames[i]));
			if (pController && pController->IsHovering())
			{
				index = i;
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
		int sizeofArc = 360 / 12;
		float selection = degrees / (float)sizeofArc;
		return (int)(selection + 0.5) % 12;
	}
}
// Returns the number of slots that hold an item.
int _UI::TUIInventoryWheelScript::GetNumberOfActiveNodes() const // FUNCTION: SHH 0x10dbbd70
{
	int nActive = 0;
	for (int i = 0; i < 12; i++)
	{
		if (m_dNodeList[i].IsAvailable())
			nActive++;
	}
	return nActive;
}
// Opens the wheel, fills it from the player's inventory, freezes the game and shows the health bar.
void _UI::TUIInventoryWheelScript::TurnOnWheel(bool bLockOn) // FUNCTION: SHH 0x10dbbdd0
{
	if (IsWheelActive())
		return;
	m_bWheelActive = true;
	m_bLockedOn = bLockOn;
	m_currentSelectedIndex = -1;
	ClearNodeList();
	ClearHealthItems();
	PopulateNodeList();
	PopulateHealthItems();
	UpdateCurrentItemTitle();
	GetSilentHillScriptInterface()->HealthBar_Activate(0.5f);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(false);
	unsigned char inputStream = GetSilentHillScriptInterface()->GetPlayerInputStream();
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, 0x36, true);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, 0x37, true);
	TGO::OverrideFreezeState(true, false, true, false);
	TUIController* pTurnOn = GetWheelTurnOnController();
	if (pTurnOn)
		pTurnOn->Trigger(0);
}
// Closes the wheel and lets the game go on. If asked to, also uses the selected item.
void _UI::TUIInventoryWheelScript::TurnOffWheel(bool bEquipSelectedItem) // FUNCTION: SHH 0x10dbbef0
{
	ClearInspectionMode();
	m_bWheelActive = false;
	m_bLockedOn = false;
	m_wheelButtonHeldElapsed = 0.0f;
	unsigned char inputStream = GetSilentHillScriptInterface()->GetPlayerInputStream();
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, 8, true);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(true);
	TGO::ResumeFreezeState();
	TurnOffController(m_currentSelectedIndex);
	TUIController* pTurnOff = GetWheelTurnOffController();
	if (pTurnOff)
		pTurnOff->Trigger(0);
	if (bEquipSelectedItem)
	{
		UseCurrentItem();
		AnimateSelectedWeapon(m_currentSelectedIndex);
	}
	else if (GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) || GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
	{
		GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"));
	}
}
// Highlights a slot of the wheel. The index is not checked.
void _UI::TUIInventoryWheelScript::TurnOnController(int nodeIndex) // FUNCTION: SHH 0x10dbc160
{
	m_dNodeList[nodeIndex].TurnOn();
}

// Removes the highlight from a slot. The index is not checked, though callers may pass -1 for no selection.
void _UI::TUIInventoryWheelScript::TurnOffController(int nodeIndex) // FUNCTION: SHH 0x10dbc180
{
	m_dNodeList[nodeIndex].TurnOff();
}

// Plays the "chosen" animation of a slot. The index is not checked, though it is -1 if none is selected.
void _UI::TUIInventoryWheelScript::AnimateSelectedWeapon(int nodeIndex) // FUNCTION: SHH 0x10dbc1a0
{
	m_dNodeList[nodeIndex].Select();
}

// Uses the selected item on the investigation, a bound object or the player. Returns false if it was not used.
bool _UI::TUIInventoryWheelScript::UseCurrentItem() // FUNCTION: SHH 0x10dbc1c0
{
	if (m_currentSelectedIndex == -1)
		return false;

	if (!m_dNodeList[m_currentSelectedIndex].IsAvailable())
		return false;

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pCharacter)
		return false;

	IWeapon* pWeapon = m_dNodeList[m_currentSelectedIndex].GetWeapon();
	TWeaponComponentSHVInfo* pWeaponInfo = m_dNodeList[m_currentSelectedIndex].GetWeaponInfo();

	if (IInvestigation::GetActiveInvestigation())
	{
		if (IInvestigation::GetActiveInvestigation()->InvitingOrOff() || IInvestigation::GetActiveInvestigation()->IsInvitingToFocusPoint())
		{
			if (IInvestigation::UseItemExternally(pWeapon))
			{
				if (pWeaponInfo->RemoveFromInventoryOnUse() == true)
					pCharacter->Inventory()->Remove(pWeapon);

				if (GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) ||
					GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
				{
					GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"));
				}

				return true;
			}
		}
		else
		{
			if (IInvestigation::UseItem(pWeapon))
			{
				if (pWeaponInfo->RemoveFromInventoryOnUse() == true)
					pCharacter->Inventory()->Remove(pWeapon);

				if (GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) ||
					GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
				{
					GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"));
				}

				return true;
			}
		}

		if (!GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) &&
			!GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
		{
			GetSilentHillScriptInterface()->TextMessage_Queue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"), TIDStringLiteral("White"), 2.0f, 1, 3, true);
		}

		return false;
	}
	else
	{
		if (ISilentHillQuickInventoryBound::UseItem(pWeapon))
		{
			if (pWeaponInfo->RemoveFromInventoryOnUse() == true || pWeaponInfo->DeleteOnUse() == true)
				pCharacter->Inventory()->Remove(pWeapon);

			if (pWeaponInfo->DeleteOnUse() == true)
				TGO::Object_Delete(pWeapon);

			if (GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) ||
				GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
			{
				GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"));
			}

			return true;
		}
	}

	TUsePickupMessage scriptMessage;
	pCharacter->ExecuteScript(pWeaponInfo->GetScriptFunctionWhenUsed(), 0.0f, &scriptMessage);
	if (scriptMessage.m_bSuccessful)
	{
		if (pWeaponInfo->RemoveFromInventoryOnUse() == true || pWeaponInfo->DeleteOnUse() == true)
			pCharacter->Inventory()->Remove(pWeapon);

		if (pWeaponInfo->DeleteOnUse() == true)
			TGO::Object_Delete(pWeapon);

		if (GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) ||
			GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
		{
			GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"));
		}

		return true;
	}

	if (!GetSilentHillScriptInterface()->TextMessage_IsCurrent(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")) &&
		!GetSilentHillScriptInterface()->TextMessage_IsInQueue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD")))
	{
		GetSilentHillScriptInterface()->TextMessage_Queue(TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD"), TIDStringLiteral("White"), 2.0f, 1, 3, true);
	}

	return false;
}











































































































































// Uses a health drink (0) or a first aid kit (1) by running its script, and then removes or deletes it as its
// settings say. Returns false if the player has none or the script reports no success.
bool _UI::TUIInventoryWheelScript::UseHealthItem(int healthItemIndex) // FUNCTION: SHH 0x10dbd180
{
	if (healthItemIndex < 0 || healthItemIndex >= 2)
		return false;

	if (!m_dHealthList[healthItemIndex].IsAvailable())
		return false;

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pCharacter)
		return false;

	IWeapon* pWeapon = m_dHealthList[healthItemIndex].GetWeapon();
	TWeaponComponentSHVInfo* pWeaponInfo = m_dHealthList[healthItemIndex].GetWeaponInfo();

	TUsePickupMessage scriptMessage;
	pCharacter->ExecuteScript(pWeaponInfo->GetScriptFunctionWhenUsed(), 0.0f, &scriptMessage);
	if (!scriptMessage.m_bSuccessful)
		return false;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(pWeaponInfo->GetScriptFunctionWhenUsed()));
	if (pController)
		pController->Trigger(0);

	if (pWeaponInfo->RemoveFromInventoryOnUse() == true || pWeaponInfo->DeleteOnUse() == true)
		pCharacter->Inventory()->Remove(pWeapon);

	if (pWeaponInfo->DeleteOnUse() == true)
		TGO::Object_Delete(pWeapon);

	return true;
}
// Names the icon and the controllers for each of the twelve slots.
void _UI::TUIInventoryWheelScript::SetupNodeList() // FUNCTION: SHH 0x10dbd400
{
	m_dNodeList[0].Setup(TIDStringLiteral("QuickInventory_Item_Container_1"), TIDStringLiteral("QuickInventory_Item_TurnOn_1"), TIDStringLiteral("QuickInventory_Item_TurnOff_1"), TIDStringLiteral("QuickInventory_Item_Select_1"));
	m_dNodeList[1].Setup(TIDStringLiteral("QuickInventory_Item_Container_2"), TIDStringLiteral("QuickInventory_Item_TurnOn_2"), TIDStringLiteral("QuickInventory_Item_TurnOff_2"), TIDStringLiteral("QuickInventory_Item_Select_2"));
	m_dNodeList[2].Setup(TIDStringLiteral("QuickInventory_Item_Container_3"), TIDStringLiteral("QuickInventory_Item_TurnOn_3"), TIDStringLiteral("QuickInventory_Item_TurnOff_3"), TIDStringLiteral("QuickInventory_Item_Select_3"));
	m_dNodeList[3].Setup(TIDStringLiteral("QuickInventory_Item_Container_4"), TIDStringLiteral("QuickInventory_Item_TurnOn_4"), TIDStringLiteral("QuickInventory_Item_TurnOff_4"), TIDStringLiteral("QuickInventory_Item_Select_4"));
	m_dNodeList[4].Setup(TIDStringLiteral("QuickInventory_Item_Container_5"), TIDStringLiteral("QuickInventory_Item_TurnOn_5"), TIDStringLiteral("QuickInventory_Item_TurnOff_5"), TIDStringLiteral("QuickInventory_Item_Select_5"));
	m_dNodeList[5].Setup(TIDStringLiteral("QuickInventory_Item_Container_6"), TIDStringLiteral("QuickInventory_Item_TurnOn_6"), TIDStringLiteral("QuickInventory_Item_TurnOff_6"), TIDStringLiteral("QuickInventory_Item_Select_6"));
	m_dNodeList[6].Setup(TIDStringLiteral("QuickInventory_Item_Container_7"), TIDStringLiteral("QuickInventory_Item_TurnOn_7"), TIDStringLiteral("QuickInventory_Item_TurnOff_7"), TIDStringLiteral("QuickInventory_Item_Select_7"));
	m_dNodeList[7].Setup(TIDStringLiteral("QuickInventory_Item_Container_8"), TIDStringLiteral("QuickInventory_Item_TurnOn_8"), TIDStringLiteral("QuickInventory_Item_TurnOff_8"), TIDStringLiteral("QuickInventory_Item_Select_8"));
	m_dNodeList[8].Setup(TIDStringLiteral("QuickInventory_Item_Container_9"), TIDStringLiteral("QuickInventory_Item_TurnOn_9"), TIDStringLiteral("QuickInventory_Item_TurnOff_9"), TIDStringLiteral("QuickInventory_Item_Select_9"));
	m_dNodeList[9].Setup(TIDStringLiteral("QuickInventory_Item_Container_10"), TIDStringLiteral("QuickInventory_Item_TurnOn_10"), TIDStringLiteral("QuickInventory_Item_TurnOff_10"), TIDStringLiteral("QuickInventory_Item_Select_10"));
	m_dNodeList[10].Setup(TIDStringLiteral("QuickInventory_Item_Container_11"), TIDStringLiteral("QuickInventory_Item_TurnOn_11"), TIDStringLiteral("QuickInventory_Item_TurnOff_11"), TIDStringLiteral("QuickInventory_Item_Select_11"));
	m_dNodeList[11].Setup(TIDStringLiteral("QuickInventory_Item_Container_12"), TIDStringLiteral("QuickInventory_Item_TurnOn_12"), TIDStringLiteral("QuickInventory_Item_TurnOff_12"), TIDStringLiteral("QuickInventory_Item_Select_12"));
}
// Empties all twelve slots and hides their icons.
void _UI::TUIInventoryWheelScript::ClearNodeList() // FUNCTION: SHH 0x10dbe110
{
	for (int i = 0; i < 12; i++)
		m_dNodeList[i].Clear();
}
// Puts the player's quick inventory items in the slots from the first one on. Serum goes in the last slot.
void _UI::TUIInventoryWheelScript::PopulateNodeList() // FUNCTION: SHH 0x10dbe150
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pCharacter)
		return;

	TArray<IPickup*> dInventoryList = pCharacter->Inventory()->Items();
	int currentItemIndex = 0;

	for (int i = 0, listLength = dInventoryList.Length(); i < listLength; ++i)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(dInventoryList[i]);
		if (!pWeapon)
			continue;

		TArray<TWeaponComponentBase*> dComponents;
		pWeapon->GetComponents("SHVInfo", dComponents);
		if (dComponents.Length() == 0)
			continue;

		TWeaponComponentSHVInfo* pWeaponInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);
		if (!pWeaponInfo)
			continue;

		if (!pWeaponInfo->IsQuickInventoryItem())
			continue;

		m_dNodeList[currentItemIndex].SetItem(pWeapon, pWeaponInfo);
		++currentItemIndex;
		ASSERT(currentItemIndex < (_NUMBER_OF_INVENTORY_NODES - 1));
	}

	IWeapon* pSerum = rtti_cast<IWeapon>(pCharacter->Inventory()->FindByName("serum"));
	if (pSerum)
	{
		TArray<TWeaponComponentBase*> dComponents;
		pSerum->GetComponents("SHVInfo", dComponents);
		TWeaponComponentSHVInfo* pSerumInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);
		m_dNodeList[11].SetItem(pSerum, pSerumInfo);

		TString stringNumberOfSerum("%d", pCharacter->Inventory()->FindItemCountByName("serum"));
		TUINonLocalizedTextScreenItem* pNumberOfSerum = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("NumberOfSerum"));
		if (pNumberOfSerum)
			pNumberOfSerum->SetNonLocalizedText(stringNumberOfSerum);
	}
}
// Assigns the health drink and the first aid kit to the two health items.
void _UI::TUIInventoryWheelScript::SetupHealthItems() // FUNCTION: SHH 0x10dbe590
{
	m_dHealthList[0].Setup("pill_bottle", TIDStringLiteral("QuickInventory_HealthDrink"));
	m_dHealthList[1].Setup("firstaid", TIDStringLiteral("QuickInventory_FirstAidKit"));
}
// Empties both health items, which dims their icons and sets their numbers to 0.
void _UI::TUIInventoryWheelScript::ClearHealthItems() // FUNCTION: SHH 0x10dbe690
{
	for (int i = 0; i < 2; i++)
		m_dHealthList[i].Clear();
}
// Fills in the health items the player carries, with their numbers.
void _UI::TUIInventoryWheelScript::PopulateHealthItems() // FUNCTION: SHH 0x10dbe6d0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;
	TArray<IPickup*> dInventoryList = pPlayer->Inventory()->Items();
	for (int i = 0; i < 2; ++i)
	{
		const char* pName = m_dHealthList[i].GetPickupName();
		IWeapon* pWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->FindByName(pName));
		if (pWeapon)
		{
			int count = pPlayer->Inventory()->FindItemCountByName(pName);
			TArray<TWeaponComponentBase*> dComponents;
			pWeapon->GetComponents("SHVInfo", dComponents);
			TWeaponComponentSHVInfo* pInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);
			m_dHealthList[i].SetItem(pWeapon, pInfo, count);
		}
	}
}
// Returns the HUD controller that opens the wheel.
_UI::TUIController* _UI::TUIInventoryWheelScript::GetWheelTurnOnController() const // FUNCTION: SHH 0x10dbe8a0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("QuickInventory_TurnOn"));
}
// Returns the HUD controller that closes the wheel.
_UI::TUIController* _UI::TUIInventoryWheelScript::GetWheelTurnOffController() const // FUNCTION: SHH 0x10dbe950
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("QuickInventory_TurnOff"));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dbffd0 ??_GTUIInventoryWheelScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dc0010 ??1TInventoryWheelNode@_UI@@QAE@XZ
// FUNCTION: SHH 0x10dc00a0 ??1TInventoryHealthItem@_UI@@QAE@XZ
