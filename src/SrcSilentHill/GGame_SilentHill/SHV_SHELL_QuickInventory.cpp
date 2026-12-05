#include "SHV_SHELL_QuickInventory.h"
#include "SHV_ISilentHillGuiManager.h"
#include "IWeapon.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_WpncomSHVInfo.h"







































_UI::TInventoryWheelNode::TInventoryWheelNode() : m_pWeapon(0), m_pWeaponInfo(0) // FUNCTION: SHH 0x10db97a0
{

}

void _UI::TInventoryWheelNode::Setup(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController) // FUNCTION: SHH 0x10db9830
{
	m_screenItemName = screenItemName;
	m_turnOnControllerName = turnOnController;
	m_turnOffControllerName = turnOffController;
	m_selectControllerName = selectController;
}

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

void _UI::TInventoryWheelNode::Clear() // FUNCTION: SHH 0x10db9ab0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_screenItemName));

	if (pScreenItem)
		pScreenItem->SetVisible(false);

	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}

void _UI::TInventoryWheelNode::TurnOn() // FUNCTION: SHH 0x10db9ba0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOnControllerName));

	if (pController)
		pController->Trigger(0);
}

void _UI::TInventoryWheelNode::TurnOff() // FUNCTION: SHH 0x10db9c60
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOffControllerName));

	if (pController)
		pController->Trigger(0);
}

void _UI::TInventoryWheelNode::Select() // FUNCTION: SHH 0x10db9d20
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_selectControllerName));

	if (pController)
		pController->Trigger(0);
}

bool _UI::TInventoryWheelNode::IsAvailable() const // FUNCTION: SHH 0x10db9de0
{
	return m_pWeapon.GetPtr() != 0;
}

_UI::TUIScriptInterface* _UI::TInventoryWheelNode::GetScriptInterface() const // FUNCTION: SHH 0x10db9e00
{
	return ((ISilentHillUIManager*)ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}






_UI::TInventoryHealthItem::TInventoryHealthItem() : m_pWeapon(0), m_pWeaponInfo(0) // FUNCTION: SHH 0x10db9e20
{

}

void _UI::TInventoryHealthItem::Setup(const TString& pickupName, const TIDString& screenItemName) // FUNCTION: SHH 0x10db9e90
{
	Clear();
	m_pickupName = pickupName;
	m_screenItemName = screenItemName;
}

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

void _UI::TInventoryHealthItem::Reset() // FUNCTION: SHH 0x10dba080
{
	m_pWeapon = 0;
	m_pWeaponInfo = 0;
}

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

bool _UI::TInventoryHealthItem::IsAvailable() const // FUNCTION: SHH 0x10dba280
{
	return m_pWeapon.GetPtr() != 0;
}

_UI::TUIScriptInterface* _UI::TInventoryHealthItem::GetScriptInterface() const // FUNCTION: SHH 0x10dba2a0
{
	return ((ISilentHillUIManager*)ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}










_UI::TUIInventoryWheelScript::TUIInventoryWheelScript(_UI::TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dba2c0
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_wheelButtonHeldElapsed(0.0f), m_currentSelectedIndex(-1), m_wheelDisabledCounter(0), m_bWheelActive(false), m_bLockedOn(false)
{
}

_UI::TUIInventoryWheelScript::~TUIInventoryWheelScript() // STUB: SHH 0x10dba3a0
{
	// statement

	// statement
	// statement

}

void _UI::TUIInventoryWheelScript::InitInLevel() // FUNCTION: SHH 0x10dba4a0
{
	SetupNodeList();
	SetupHealthItems();
}

void _UI::TUIInventoryWheelScript::DisableWheel(bool bDisable) // FUNCTION: SHH 0x10dba4c0
{
	if (bDisable)
		m_wheelDisabledCounter++;
	else
		m_wheelDisabledCounter--;

	if (m_wheelDisabledCounter < 0)
		Log(TString("UIError: Input Disable Count reduced below 0"));

}

bool _UI::TUIInventoryWheelScript::IsWheelDisabled() const // FUNCTION: SHH 0x10dba5b0
{
	return m_wheelDisabledCounter > 0;
}

void _UI::TUIInventoryWheelScript::Activate() // FUNCTION: SHH 0x10dba5d0
{
	TurnOnWheel(true);
}

bool _UI::TUIInventoryWheelScript::ShouldWheelTick() const // STUB: SHH 0x10dba5f0
{
	return 0;
}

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

void _UI::TUIInventoryWheelScript::OnMapUnload() // FUNCTION: SHH 0x10dba820
{
	if (IsWheelActive())
		TurnOffWheel(false);
}


void _UI::TUIInventoryWheelScript::Tick(float elapsed) // STUB: SHH 0x10dba850
{
	// statement




	// statement

	// statement

	// statement


	// statement

	// statement
	// statement

	// statement




	// statement


	// statement

	// statement

	// statement

	// statement
	// statement



	// statement



	// statement


	// statement

	// statement
	// statement
	// statement






	// statement

	// statement

	// statement

	// statement
	// statement





	// statement

	// statement



	// statement

	// statement

	// statement
	// statement





	// statement

	// statement

	// statement
	// statement





	// statement

	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement



	// statement

	// statement





	// statement

	// statement
	// statement


	// statement




	// statement

	// statement


	// statement


	// statement

	// statement

	// statement

	// statement
	// statement





	// statement

	// statement


	// statement

	// statement



}

void _UI::TUIInventoryWheelScript::EnterInspectionMode() // STUB: SHH 0x10dbaf70
{
	// statement


	// statement






	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::ClearInspectionMode() // STUB: SHH 0x10dbb350
{
	// statement

	// statement


	// statement

	// statement


	// statement
	// statement


	// statement

	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::UpdateCurrentItemTitle() // STUB: SHH 0x10dbb4b0
{
	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement



	// statement
	// statement


}

int _UI::TUIInventoryWheelScript::GetClosestSelectedIndex(int index) const // STUB: SHH 0x10dbb670
{
	return 0;
}

int _UI::TUIInventoryWheelScript::GetSelectedIndex() const // STUB: SHH 0x10dbb790
{
	return 0;
}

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

void _UI::TUIInventoryWheelScript::TurnOnWheel(bool bLockOn) // STUB: SHH 0x10dbbdd0
{
	// statement


	// statement



	// statement
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::TurnOffWheel(bool bEquipSelectedItem) // STUB: SHH 0x10dbbef0
{
	// statement



	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement




	// statement

	// statement


}

void _UI::TUIInventoryWheelScript::TurnOnController(int nodeIndex) // FUNCTION: SHH 0x10dbc160
{
	m_dNodeList[nodeIndex].TurnOn();
}


void _UI::TUIInventoryWheelScript::TurnOffController(int nodeIndex) // FUNCTION: SHH 0x10dbc180
{
	m_dNodeList[nodeIndex].TurnOff();
}


void _UI::TUIInventoryWheelScript::AnimateSelectedWeapon(int nodeIndex) // FUNCTION: SHH 0x10dbc1a0
{
	m_dNodeList[nodeIndex].Select();
}


bool _UI::TUIInventoryWheelScript::UseCurrentItem() // STUB: SHH 0x10dbc1c0
{
	return 0;
}

bool _UI::TUIInventoryWheelScript::UseHealthItem(int healthItemIndex) // STUB: SHH 0x10dbd180
{
	return 0;
}

void _UI::TUIInventoryWheelScript::SetupNodeList() // STUB: SHH 0x10dbd400
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::ClearNodeList() // FUNCTION: SHH 0x10dbe110
{
	for (int i = 0; i < 12; i++)
		m_dNodeList[i].Clear();
}

void _UI::TUIInventoryWheelScript::PopulateNodeList() // STUB: SHH 0x10dbe150
{
	// statement

	// statement


	// statement



	// statement

	// statement

	// statement


	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement


	// statement
	// statement


	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::SetupHealthItems() // STUB: SHH 0x10dbe590
{
	// statement
	// statement
}

void _UI::TUIInventoryWheelScript::ClearHealthItems() // FUNCTION: SHH 0x10dbe690
{
	for (int i = 0; i < 2; i++)
		m_dHealthList[i].Clear();
}

void _UI::TUIInventoryWheelScript::PopulateHealthItems() // STUB: SHH 0x10dbe6d0
{
	// statement

	// statement


	// statement




	// statement

	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

}

_UI::TUIController* _UI::TUIInventoryWheelScript::GetWheelTurnOnController() const // FUNCTION: SHH 0x10dbe8a0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("QuickInventory_TurnOn"));
}

_UI::TUIController* _UI::TUIInventoryWheelScript::GetWheelTurnOffController() const // FUNCTION: SHH 0x10dbe950
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("QuickInventory_TurnOff"));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dbffd0 ??_GTUIInventoryWheelScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dc0010 ??1TInventoryWheelNode@_UI@@QAE@XZ
// FUNCTION: SHH 0x10dc00a0 ??1TInventoryHealthItem@_UI@@QAE@XZ
