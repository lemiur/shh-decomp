#include "SHV_SHELL_Reticule.h"

#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "GO.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"

#include "SHV_ICharacterSilentHill.h"
#include "CharacterInventory.h"
#include "IPickup.h"















_UI::TUIReticuleScript::TUIReticuleScript(_UI::TUISilentHillScriptInterface* pMasterScript) : Parent(pMasterScript), m_bActive(false), m_bDisabled(false) // FUNCTION: SHH 0x10dc0250
{

}

_UI::TUIReticuleScript::~TUIReticuleScript() // FUNCTION: SHH 0x10dc02d0
{

}

bool _UI::TUIReticuleScript::ShouldReticuleBeActive() const // FUNCTION: SHH 0x10dc0350
{
	return StrICmp(TGO::GetCameraManager()->GetPrimaryCamera()->GetName(), "Precision") == 0;
}

bool _UI::TUIReticuleScript::ShouldOuterCircleBeActive() const // FUNCTION: SHH 0x10dc0390
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	if (!pPlayer)
		return false;

	IPickup* pHeldItem = pPlayer->Inventory()->HeldItem();

	if (!pHeldItem)
		return false;

	return !StrICmp("shotgun", pHeldItem->GetName());
}

float _UI::TUIReticuleScript::GetAccuracy() const // FUNCTION: SHH 0x10dc0410
{
	ICharacterSilentHill* unk1 = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (unk1) return unk1->m_accuracy;
	return 1.0f;



}

void _UI::TUIReticuleScript::Init() // FUNCTION: SHH 0x10dc0450
{
	SetupReticulePartList();
}


void _UI::TUIReticuleScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc0470
{
	if (TGO::Cine_IsCutsceneRunning())
	{
		if (IsActive())
			Deactivate();

		return;
	}

	if (IsDisabled())
	{
		if (IsActive())
			Deactivate();

		return;
	}

	if (IsActive())
	{
		if (!ShouldReticuleBeActive())
		{
			Deactivate();
			return;
		}

		UpdateReticuleSize();
	}
	else
	{
		if (ShouldReticuleBeActive())
			Activate();
	}
}

void _UI::TUIReticuleScript::UpdateReticuleSize() // STUB: SHH 0x10dc0530 // Needs the UI controller, sizing and visibility logic.
{


























}

void _UI::TUIReticuleScript::Activate() // FUNCTION: SHH 0x10dc07e0
{
	if (IsActive())
	{

		return;
	}
	m_bActive = true;

	UpdateReticuleSize();

	TUIController* pController = GetReticuleTurnOnController();
	if (pController) { pController->Trigger(0); }
}

void _UI::TUIReticuleScript::Deactivate() // FUNCTION: SHH 0x10dc0840
{
	if (!IsActive())
	{

		return;
	}
	m_bActive = false;

	TUIController* pController = GetReticuleTurnOffController();
	if (pController) { pController->Trigger(0); }
}

void _UI::TUIReticuleScript::SetColor(const TRGBA& color) // FUNCTION: SHH 0x10dc0890
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dReticuleDataList) / sizeof(m_dReticuleDataList[0])); ++i)
	{
		if (m_dReticuleDataList[i].pScreenItem)
			m_dReticuleDataList[i].pScreenItem->SetColor(TColor(color));
	}
}

void _UI::TUIReticuleScript::SetupReticulePartList() // STUB: SHH 0x10dc0900 // Needs the UI controller, sizing and visibility logic.
{




















































































}

_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOnController() const // FUNCTION: SHH 0x10dc11d0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("ReticuleActivate"));
}

_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOffController() const // FUNCTION: SHH 0x10dc1280
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("ReticuleDeactivate"));
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10dc18a0 ??_GTUIReticuleScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dc18e0 ??0TReticuleData@_UI@@QAE@XZ
// FUNCTION: SHH 0x10dc1900 ??1TReticuleData@_UI@@QAE@XZ
TIDString _UI::TUIReticuleScript::GetScriptName() // FUNCTION: SHH 0x10dc1760
{
	return TIDStringLiteral("ReticuleScript");
}
